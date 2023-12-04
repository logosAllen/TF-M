/*
 * Copyright (c) 2023-2024 Arm Limited. All rights reserved.
 *
 * Licensed under the Apache License Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing software
 * distributed under the License is distributed on an "AS IS" BASIS
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "rss_handshake.h"

#include "device_definition.h"
#include "mhu.h"
#include "tfm_plat_otp.h"
#include "rss_key_derivation.h"
#include "rss_kmu_slot_ids.h"
#include "crypto.h"
#include "cc3xx_aes.h"
#include "cc3xx_rng.h"
#include "log.h"
#include "cmsis.h"
#include "dpa_hardened_word_copy.h"

#include <string.h>

#define RSS_SERVER_ID            0
#define SESSION_KEY_IV_SIZE      32
#define SESSION_KEY_IV_WORD_SIZE 8
#define VHUK_SEED_SIZE           32
#define VHUK_SEED_WORD_SIZE      8

uint32_t sending_mhu[RSS_AMOUNT];
uint32_t receiving_mhu[RSS_AMOUNT];

enum rss_handshake_msg_type {
    RSS_HANDSHAKE_SESSION_KEY_MSG,
    RSS_HANDSHAKE_SESSION_KEY_REPLY,
    RSS_HANDSHAKE_VHUK_MSG,
    RSS_HANDSHAKE_VHUK_REPLY,
    RSS_HANDSHAKE_MAX_MSG = UINT32_MAX,
};

enum rss_handshake_crypt_type {
    RSS_HANDSHAKE_ENCRYPT_MESSAGE,
    RSS_HANDSHAKE_DONT_ENCRYPT_MESSAGE,
};

__PACKED_STRUCT rss_handshake_header {
    enum rss_handshake_msg_type type;
    uint32_t rss_id;
    uint32_t ccm_iv[3];
};

__PACKED_STRUCT rss_handshake_trailer {
    uint32_t ccm_tag[4];
};

struct __attribute__((__packed__)) rss_handshake_msg {
    struct rss_handshake_header header;
    __PACKED_UNION {
        __PACKED_STRUCT {
            uint32_t session_key_iv[SESSION_KEY_IV_WORD_SIZE];
        } session_key_msg;
        __PACKED_STRUCT {
            uint32_t session_key_ivs[SESSION_KEY_IV_WORD_SIZE * RSS_AMOUNT];
        } session_key_reply;
        __PACKED_STRUCT {
            uint32_t vhuk_contribution[VHUK_SEED_WORD_SIZE];
        } vhuk_msg;
        __PACKED_STRUCT {
            uint32_t vhuk_contributions[VHUK_SEED_WORD_SIZE * RSS_AMOUNT];
        } vhuk_reply;
    } body;
    struct rss_handshake_trailer trailer;
};

static int32_t header_init(struct rss_handshake_msg *msg,
                           enum rss_handshake_msg_type type)
{
    int32_t err;

    msg->header.type = type;

    err = tfm_plat_otp_read(PLAT_OTP_ID_RSS_ID,
                            sizeof(msg->header.rss_id),
                            (uint8_t*)&msg->header.rss_id);
    if (err != 0)
        return err;

    err = cc3xx_lowlevel_rng_get_random((uint8_t *)&msg->header.ccm_iv,
                                        sizeof(msg->header.ccm_iv));
    if (err != 0) {
        return err;
    }

    return 0;
}

static int32_t construct_session_key_msg(struct rss_handshake_msg *msg,
                                         uint32_t *session_key_iv)
{
    int32_t err;

    err = header_init(msg, RSS_HANDSHAKE_SESSION_KEY_MSG);
    if (err) {
        return err;
    }

    dpa_hardened_word_copy(msg->body.session_key_msg.session_key_iv,
                           session_key_iv, SESSION_KEY_IV_WORD_SIZE);

    return 0;
}

static int32_t construct_vhuk_msg(struct rss_handshake_msg *msg,
                                  uint32_t *vhuk_seed)
{
    int32_t err;

    err = header_init(msg, RSS_HANDSHAKE_VHUK_MSG);
    if (err) {
        return err;
    }

    dpa_hardened_word_copy(msg->body.vhuk_msg.vhuk_contribution,
                           vhuk_seed, VHUK_SEED_WORD_SIZE);

    return 0;
}

static int32_t construct_session_key_reply(struct rss_handshake_msg *msg,
                                           uint32_t *session_key_ivs)
{
    int32_t err;

    err = header_init(msg, RSS_HANDSHAKE_SESSION_KEY_REPLY);
    if (err) {
        return err;
    }

    dpa_hardened_word_copy(msg->body.session_key_reply.session_key_ivs,
                           session_key_ivs, SESSION_KEY_IV_WORD_SIZE * RSS_AMOUNT);

    return 0;
}

static int32_t construct_vhuk_reply(struct rss_handshake_msg *msg,
                                    uint32_t *vhuk_seeds)
{
    int32_t err;

    err = header_init(msg, RSS_HANDSHAKE_VHUK_REPLY);
    if (err) {
        return err;
    }

    dpa_hardened_word_copy(msg->body.vhuk_reply.vhuk_contributions,
                           vhuk_seeds, VHUK_SEED_WORD_SIZE * RSS_AMOUNT);

    return 0;
}

static int32_t rss_handshake_msg_crypt(cc3xx_aes_direction_t direction,
                                       struct rss_handshake_msg *msg)
{
    int32_t err;

    err = cc3xx_lowlevel_aes_init(direction, CC3XX_AES_MODE_CCM, RSS_KMU_SLOT_SESSION_KEY_0,
                                  NULL, CC3XX_AES_KEYSIZE_256,
                                  (uint32_t *)msg->header.ccm_iv, sizeof(msg->header.ccm_iv));
    if (err != 0) {
        return err;
    }

    cc3xx_lowlevel_aes_set_tag_len(sizeof(msg->trailer.ccm_tag));
    cc3xx_lowlevel_aes_set_data_len(sizeof(msg->body),
                                    sizeof(msg->header));

    cc3xx_lowlevel_aes_update_authed_data((uint8_t *)msg,
                                          sizeof(msg->header));

    cc3xx_lowlevel_aes_set_output_buffer((uint8_t*)&msg->body,
                                         sizeof(msg->body));

    err = cc3xx_lowlevel_aes_update((uint8_t*)&msg->body,
                                    sizeof(msg->body));
    if (err != 0) {
        return err;
    }

    err = cc3xx_lowlevel_aes_finish((uint32_t *)&msg->trailer.ccm_tag,
                                    (size_t *)sizeof(msg->trailer.ccm_tag));
    if (err != 0) {
        return err;
    }

    return 0;
}

static int32_t rss_handshake_msg_send(void *mhu_sender_dev,
                                      struct rss_handshake_msg *msg,
                                      enum rss_handshake_crypt_type crypt)
{
    int32_t err;

    err = mhu_init_sender(mhu_sender_dev);
    if (err != MHU_ERR_NONE && err != MHU_ERR_ALREADY_INIT) {
        return err;
    }

    if (crypt == RSS_HANDSHAKE_ENCRYPT_MESSAGE) {
        err = rss_handshake_msg_crypt(CC3XX_AES_DIRECTION_ENCRYPT, msg);
        if (err != 0) {
            return err;
        }
    }

    err = mhu_send_data(mhu_sender_dev,
                        (uint8_t *)msg,
                        sizeof(struct rss_handshake_msg));
    if (err != 0) {
        return err;
    }

    return 0;
}

static int32_t rss_handshake_msg_receive(void *mhu_receiver_dev,
                                         struct rss_handshake_msg *msg,
                                         enum rss_handshake_crypt_type crypt)
{
    int32_t err;
    size_t size;

    err = mhu_init_receiver(mhu_receiver_dev);
    if (err != MHU_ERR_NONE && err != MHU_ERR_ALREADY_INIT) {
        return err;
    }

    err = mhu_wait_data(mhu_receiver_dev);
    if (err != 0) {
        return err;
    }

    size = sizeof(struct rss_handshake_msg);
    err = mhu_receive_data(mhu_receiver_dev, (uint8_t*)msg, &size);
    if (err != 0) {
        return err;
    }

    if (crypt == RSS_HANDSHAKE_ENCRYPT_MESSAGE) {
        err = rss_handshake_msg_crypt(CC3XX_AES_DIRECTION_DECRYPT, msg);
        if (err != 0) {
            return err;
        }
    }

    return 0;
}

static int32_t calculate_session_key_client(uint32_t rss_id)
{
    int32_t err;
    uint32_t session_key_iv[SESSION_KEY_IV_WORD_SIZE];
    struct rss_handshake_msg msg;

    /* Calculate our session key */
    err = cc3xx_lowlevel_rng_get_random((uint8_t *)session_key_iv, SESSION_KEY_IV_SIZE);
    if (err) {
        return err;
    }

    /* Send our session key IV to the server */
    err = construct_session_key_msg(&msg, session_key_iv);
    if (err) {
        return err;
    }
    err = rss_handshake_msg_send(&MHU_RSS_TO_RSS_SENDER_DEVS[sending_mhu[RSS_SERVER_ID]],
                                 &msg, RSS_HANDSHAKE_DONT_ENCRYPT_MESSAGE);
    if (err) {
        return err;
    }

    /* Receive back the session key IVs */
    err = rss_handshake_msg_receive(&MHU_RSS_TO_RSS_RECEIVER_DEVS[receiving_mhu[RSS_SERVER_ID]],
                                    &msg, RSS_HANDSHAKE_DONT_ENCRYPT_MESSAGE);
    if (err) {
        return err;
    }

    if (msg.header.type != RSS_HANDSHAKE_SESSION_KEY_REPLY) {
        return 1;
    }

    /*
     * Overwrite our session key in the array, in case the sender has
     * overwritten it.
     */
    dpa_hardened_word_copy(msg.body.session_key_reply.session_key_ivs + SESSION_KEY_IV_WORD_SIZE * rss_id,
                           session_key_iv, SESSION_KEY_IV_WORD_SIZE);

    /* Finally construct the session key */
    err = rss_derive_session_key((uint8_t *)&msg.body.session_key_reply.session_key_ivs,
                                 SESSION_KEY_IV_SIZE * RSS_AMOUNT,
                                 RSS_KMU_SLOT_SESSION_KEY_0);

    return 0;
}

static int32_t exchange_vhuk_seeds_client(uint32_t rss_id, uint32_t *vhuk_seeds_buf)
{
    int32_t err;
    uint32_t vhuk_seed[VHUK_SEED_WORD_SIZE];
    struct rss_handshake_msg msg;

    /* Calculate our VHUK contribution key */
    err = cc3xx_lowlevel_rng_get_random((uint8_t *)vhuk_seed, VHUK_SEED_SIZE);
    if (err) {
        return err;
    }

    /* Send our VHUK contribution to the server */
    err = construct_vhuk_msg(&msg, vhuk_seed);
    if (err) {
        return err;
    }
    err = rss_handshake_msg_send(&MHU_RSS_TO_RSS_SENDER_DEVS[sending_mhu[RSS_SERVER_ID]],
                                 &msg, RSS_HANDSHAKE_ENCRYPT_MESSAGE);
    if (err) {
        return err;
    }

    /* Receive back the VHUK contributions */
    err = rss_handshake_msg_receive(&MHU_RSS_TO_RSS_RECEIVER_DEVS[receiving_mhu[RSS_SERVER_ID]],
                                    &msg, RSS_HANDSHAKE_ENCRYPT_MESSAGE);
    if (err) {
        return err;
    }

    if (msg.header.type != RSS_HANDSHAKE_VHUK_REPLY) {
        return 1;
    }

    dpa_hardened_word_copy(vhuk_seeds_buf, msg.body.vhuk_reply.vhuk_contributions,
                           VHUK_SEED_WORD_SIZE * RSS_AMOUNT);
    /* Overwrite our VHUK contribution in the array, in case the sender has
     * overwritten it.
     */
    dpa_hardened_word_copy(vhuk_seeds_buf + VHUK_SEED_WORD_SIZE * rss_id,
                           vhuk_seed, VHUK_SEED_WORD_SIZE);

    return 0;
}

static int32_t rss_handshake_client(uint32_t rss_id, uint32_t *vhuk_seeds_buf)
{
    int err;

    err = calculate_session_key_client(rss_id);
    if (err) {
        return err;
    }

    err = exchange_vhuk_seeds_client(rss_id, vhuk_seeds_buf);
    if (err) {
        return err;
    }
}

static int32_t calculate_session_key_server()
{
    uint32_t idx;
    int32_t err;
    uint32_t session_key_ivs[SESSION_KEY_IV_WORD_SIZE * RSS_AMOUNT];
    struct rss_handshake_msg msg;

    /* Calculate the session key for RSS 0 */
    err = cc3xx_lowlevel_rng_get_random((uint8_t *)session_key_ivs, SESSION_KEY_IV_SIZE);
    if (err) {
        return err;
    }

    /* Receive all the other session keys */
    for (idx = 0; idx < RSS_AMOUNT; idx++) {
        if (idx == RSS_SERVER_ID) {
            continue;
        }

        memset(&msg, 0, sizeof(msg));
        err = rss_handshake_msg_receive(&MHU_RSS_TO_RSS_RECEIVER_DEVS[receiving_mhu[idx]],
                                        &msg, RSS_HANDSHAKE_DONT_ENCRYPT_MESSAGE);
        if (err != 0) {
            return err;
        }

        if (msg.header.type != RSS_HANDSHAKE_SESSION_KEY_MSG) {
            return 1;
        }

        dpa_hardened_word_copy(session_key_ivs + (SESSION_KEY_IV_WORD_SIZE * idx),
                               msg.body.session_key_msg.session_key_iv,
                               SESSION_KEY_IV_WORD_SIZE);
    }

    /* Construct the reply */
    memset(&msg, 0, sizeof(msg));
    err = construct_session_key_reply(&msg, session_key_ivs);
    if (err != 0) {
        return err;
    }

    /* Send the session key reply to all other RSSes */
    for (idx = 0; idx < RSS_AMOUNT; idx++) {
        if (idx == RSS_SERVER_ID) {
            continue;
        }

        err = rss_handshake_msg_send(&MHU_RSS_TO_RSS_SENDER_DEVS[sending_mhu[idx]],
                                     &msg, RSS_HANDSHAKE_DONT_ENCRYPT_MESSAGE);
        if (err != 0) {
            return err;
        }
    }

    /* Finally derive our own key */
    err = rss_derive_session_key((uint8_t *)session_key_ivs, sizeof(session_key_ivs),
                                 RSS_KMU_SLOT_SESSION_KEY_0);
    return err;
}

static int32_t exchange_vhuk_seeds_server(uint32_t *vhuk_seeds_buf)
{
    uint32_t idx;
    int32_t err;
    struct rss_handshake_msg msg;

    /* Receive all the other vhuk seeds */
    for (idx = 0; idx < RSS_AMOUNT; idx++) {
        if (idx == RSS_SERVER_ID) {
            continue;
        }

        memset(&msg, 0, sizeof(msg));
        err = rss_handshake_msg_receive(&MHU_RSS_TO_RSS_RECEIVER_DEVS[receiving_mhu[idx]],
                                        &msg, RSS_HANDSHAKE_ENCRYPT_MESSAGE);
        if (err != 0) {
            return err;
        }

        if (msg.header.type != RSS_HANDSHAKE_VHUK_MSG) {
            return 1;
        }

        dpa_hardened_word_copy(vhuk_seeds_buf + (SESSION_KEY_IV_WORD_SIZE * idx),
                               msg.body.vhuk_msg.vhuk_contribution,
                               VHUK_SEED_WORD_SIZE);
    }

    /* Construct the reply */
    memset(&msg, 0, sizeof(msg));
    err = construct_vhuk_reply(&msg, vhuk_seeds_buf);
    if (err != 0) {
        return err;
    }

    /* Send the VUHK reply to all other RSSes */
    for (idx = 0; idx < RSS_AMOUNT; idx++) {
        if (idx == RSS_SERVER_ID) {
            continue;
        }

        err = rss_handshake_msg_send(&MHU_RSS_TO_RSS_SENDER_DEVS[sending_mhu[idx]],
                                     &msg, RSS_HANDSHAKE_ENCRYPT_MESSAGE);
        if (err != 0) {
            return err;
        }
    }

    return 0;
}

static int32_t rss_handshake_server(uint32_t *vhuk_seeds_buf)
{
    int32_t err;

    err = calculate_session_key_server();
    if (err) {
        return err;
    }

    err = exchange_vhuk_seeds_server(vhuk_seeds_buf);
    if (err) {
        return err;
    }

    return 0;
}

int32_t rss_handshake(uint32_t *vhuk_seeds_buf)
{
    uint32_t rss_id;
    enum tfm_plat_err_t plat_err;

    plat_err = tfm_plat_otp_read(PLAT_OTP_ID_RSS_TO_RSS_SENDER_ROUTING_TABLE,
                                 sizeof(sending_mhu), (uint8_t *)sending_mhu);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return 1;
    }

    plat_err = tfm_plat_otp_read(PLAT_OTP_ID_RSS_TO_RSS_RECEIVER_ROUTING_TABLE,
                                 sizeof(receiving_mhu), (uint8_t *)receiving_mhu);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return 1;
    }

    plat_err = tfm_plat_otp_read(PLAT_OTP_ID_RSS_ID, sizeof(rss_id),
                                 (uint8_t*)&rss_id);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return 1;
    }

    if (rss_id == RSS_SERVER_ID) {
#if RSS_SERVER_ID != 0
        dpa_hardened_word_copy(vhuk_seeds_buf + VHUK_SEED_WORD_SIZE * rss_id,
                               vhuk_seeds_buf, VHUK_SEED_WORD_SIZE);
#endif /* RSS_SERVER_ID != 0 */

        return rss_handshake_server(vhuk_seeds_buf);
    } else {
        return rss_handshake_client(rss_id, vhuk_seeds_buf);
    }
}
