/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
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

#include "rse_handshake.h"

#include "device_definition.h"
#include "mhu.h"
#include "tfm_plat_otp.h"
#include "rse_kmu_keys.h"
#include "rse_kmu_slot_ids.h"
#include "crypto.h"
#include "cc3xx_aes.h"
#include "cc3xx_rng.h"
#include "cmsis.h"
#include "dpa_hardened_word_copy.h"
#include "rse_comms.h"
#include "rse_get_rse_id.h"

#include <string.h>
#include <assert.h>

#define RSE_SERVER_ID            0
#define SESSION_KEY_IV_SIZE      32
#define SESSION_KEY_IV_WORD_SIZE 8
#define VHUK_SEED_SIZE           32
#define VHUK_SEED_WORD_SIZE      8

enum rse_handshake_msg_type {
    RSE_HANDSHAKE_SESSION_KEY_MSG,
    RSE_HANDSHAKE_SESSION_KEY_REPLY,
    RSE_HANDSHAKE_VHUK_MSG,
    RSE_HANDSHAKE_VHUK_REPLY,
    RSE_HANDSHAKE_MAX_MSG = UINT32_MAX,
};

enum rse_handshake_crypt_type {
    RSE_HANDSHAKE_ENCRYPT_MESSAGE,
    RSE_HANDSHAKE_DONT_ENCRYPT_MESSAGE,
};

__PACKED_STRUCT rse_handshake_header {
    enum rse_handshake_msg_type type;
    uint32_t rse_id;
    uint32_t ccm_iv[3];
};

__PACKED_STRUCT rse_handshake_trailer {
    uint32_t ccm_tag[4];
};

struct __attribute__((__packed__)) rse_handshake_msg {
    struct rse_handshake_header header;
    __PACKED_UNION {
        __PACKED_STRUCT {
            uint32_t session_key_iv[SESSION_KEY_IV_WORD_SIZE];
        } session_key_msg;
        __PACKED_STRUCT {
            uint32_t session_key_ivs[SESSION_KEY_IV_WORD_SIZE * RSE_AMOUNT];
        } session_key_reply;
        __PACKED_STRUCT {
            uint32_t vhuk_contribution[VHUK_SEED_WORD_SIZE];
        } vhuk_msg;
        __PACKED_STRUCT {
            uint32_t vhuk_contributions[VHUK_SEED_WORD_SIZE * RSE_AMOUNT];
        } vhuk_reply;
    } body;
    struct rse_handshake_trailer trailer;
};

/* Can use the same buffer for the msg and reply. Specify the buffer size to the largest possible message */
static __ALIGNED(4) uint8_t
    rse_comms_buf[(RSE_COMMS_PROTOCOL_STRUCTURED_REPLY_SIZE(RSE_COMMS_CRYPTOGRAPHY_NONE, false) >
                           RSE_COMMS_PROTOCOL_STRUCTURED_MSG_SIZE(RSE_COMMS_CRYPTOGRAPHY_NONE,
                                                                  false) ?
                       RSE_COMMS_PROTOCOL_STRUCTURED_REPLY_SIZE(RSE_COMMS_CRYPTOGRAPHY_NONE, false) :
                       RSE_COMMS_PROTOCOL_STRUCTURED_MSG_SIZE(RSE_COMMS_CRYPTOGRAPHY_NONE, false)) +
                  sizeof(struct rse_handshake_msg)];

static inline struct rse_structured_msg_t *get_structured_msg(struct rse_msg_t *msg)
{
    return &msg->cryptography_none.optional_client_id_payload.client_id_not_used.payload.structured;
}

static inline struct rse_structured_reply_t *get_structured_reply(struct rse_reply_t *reply)
{
    return &reply->cryptography_none.optional_client_id_payload.client_id_not_used.payload
                .structured;
}

static enum tfm_plat_err_t header_init(struct rse_handshake_msg *msg,
                                       enum rse_handshake_msg_type type)
{
    enum tfm_plat_err_t plat_err;
    cc3xx_err_t cc_err;
    uint32_t rse_id;

    msg->header.type = type;

    plat_err = rse_get_rse_id(&rse_id);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    msg->header.rse_id = rse_id;

    cc_err = cc3xx_lowlevel_rng_get_random((uint8_t *)&msg->header.ccm_iv,
                                           sizeof(msg->header.ccm_iv),
                                           CC3XX_RNG_DRBG);
    if (cc_err != CC3XX_ERR_SUCCESS) {
        return cc_err;
    }

    return TFM_PLAT_ERR_SUCCESS;
}

static enum tfm_plat_err_t construct_session_key_msg(struct rse_handshake_msg *msg,
                                                     uint32_t *session_key_iv)
{
    enum tfm_plat_err_t plat_err;

    plat_err = header_init(msg, RSE_HANDSHAKE_SESSION_KEY_MSG);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    dpa_hardened_word_copy(msg->body.session_key_msg.session_key_iv,
                           session_key_iv, SESSION_KEY_IV_WORD_SIZE);

    return TFM_PLAT_ERR_SUCCESS;
}

static enum tfm_plat_err_t construct_vhuk_msg(struct rse_handshake_msg *msg,
                                              uint32_t *vhuk_seed)
{
    enum tfm_plat_err_t plat_err;

    plat_err = header_init(msg, RSE_HANDSHAKE_VHUK_MSG);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    dpa_hardened_word_copy(msg->body.vhuk_msg.vhuk_contribution,
                           vhuk_seed, VHUK_SEED_WORD_SIZE);

    return TFM_PLAT_ERR_SUCCESS;
}

static enum tfm_plat_err_t construct_session_key_reply(struct rse_handshake_msg *msg,
                                                       uint32_t *session_key_ivs)
{
    enum tfm_plat_err_t plat_err;

    plat_err = header_init(msg, RSE_HANDSHAKE_SESSION_KEY_REPLY);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    dpa_hardened_word_copy(msg->body.session_key_reply.session_key_ivs,
                           session_key_ivs, SESSION_KEY_IV_WORD_SIZE * RSE_AMOUNT);

    return TFM_PLAT_ERR_SUCCESS;
}

static enum tfm_plat_err_t construct_vhuk_reply(struct rse_handshake_msg *msg,
                                                uint32_t *vhuk_seeds)
{
    enum tfm_plat_err_t plat_err;

    plat_err = header_init(msg, RSE_HANDSHAKE_VHUK_REPLY);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    dpa_hardened_word_copy(msg->body.vhuk_reply.vhuk_contributions,
                           vhuk_seeds, VHUK_SEED_WORD_SIZE * RSE_AMOUNT);

    return TFM_PLAT_ERR_SUCCESS;
}

static enum tfm_plat_err_t rse_handshake_msg_crypt(cc3xx_aes_direction_t direction,
                                                   struct rse_handshake_msg *msg)
{
    cc3xx_err_t cc_err;

    cc_err = cc3xx_lowlevel_aes_init(direction, CC3XX_AES_MODE_CCM, RSE_KMU_SLOT_SESSION_KEY_0,
                                     NULL, CC3XX_AES_KEYSIZE_256,
                                     (uint32_t *)msg->header.ccm_iv, sizeof(msg->header.ccm_iv));
    if (cc_err != CC3XX_ERR_SUCCESS) {
        return cc_err;
    }

    cc3xx_lowlevel_aes_set_tag_len(sizeof(msg->trailer.ccm_tag));
    cc3xx_lowlevel_aes_set_data_len(sizeof(msg->body),
                                    sizeof(msg->header));

    cc3xx_lowlevel_aes_update_authed_data((uint8_t *)msg,
                                          sizeof(msg->header));

    cc3xx_lowlevel_aes_set_output_buffer((uint8_t*)&msg->body,
                                         sizeof(msg->body));

    cc_err = cc3xx_lowlevel_aes_update((uint8_t*)&msg->body,
                                       sizeof(msg->body));
    if (cc_err != CC3XX_ERR_SUCCESS) {
        return cc_err;
    }

    cc_err = cc3xx_lowlevel_aes_finish((uint32_t *)&msg->trailer.ccm_tag, NULL);
    if (cc_err != CC3XX_ERR_SUCCESS) {
        return cc_err;
    }

    return TFM_PLAT_ERR_SUCCESS;
}

static enum tfm_plat_err_t rse_handshake_reply_send(uint8_t remote_id, uint8_t local_id,
                                                    struct rse_reply_t *reply,
                                                    enum rse_handshake_crypt_type crypt,
                                                    uint8_t seq_num, uint32_t error)
{
    enum tfm_plat_err_t plat_err;
    struct rse_structured_reply_t *structured_reply = get_structured_reply(reply);

    /* TODO: We should be able to use the encryption in the
     * rse_comms module when that is available, but for now just encrypt the payload */
    if (crypt == RSE_HANDSHAKE_ENCRYPT_MESSAGE) {
        plat_err = rse_handshake_msg_crypt(CC3XX_AES_DIRECTION_ENCRYPT,
                                           (struct rse_handshake_msg *)structured_reply->payload);
        if (plat_err != TFM_PLAT_ERR_SUCCESS) {
            return plat_err;
        }
    }

    reply->header = (struct rse_comms_header_t){ .metadata = SET_ALL_METADATA_FIELDS(
                                                     RSE_COMMS_PROTOCOL_STRUCTURED, false,
                                                     RSE_COMMS_CRYPTOGRAPHY_NONE),
                                                 .sender_id = remote_id,
                                                 .receiver_id = local_id,
                                                 .seq_num = seq_num };
    reply->cryptography_none.optional_client_id_payload.client_id_not_used.status = error;
    structured_reply->size = sizeof(struct rse_handshake_msg);

    return rse_comms_send_reply(
        reply, RSE_COMMS_PROTOCOL_STRUCTURED_REPLY_SIZE(RSE_COMMS_CRYPTOGRAPHY_NONE, false) +
                   structured_reply->size);
}

static enum tfm_plat_err_t rse_handshake_msg_send(uint8_t remote_id, uint8_t local_id,
                                                  struct rse_msg_t *msg,
                                                  enum rse_handshake_crypt_type crypt,
                                                  uint8_t seq_num)
{
    enum tfm_plat_err_t plat_err;
    struct rse_structured_msg_t *structured_msg = get_structured_msg(msg);

    /* TODO: We should be able to use the encryption in the
     * rse_comms module when that is available, but for now just encrypt the payload */
    if (crypt == RSE_HANDSHAKE_ENCRYPT_MESSAGE) {
        plat_err = rse_handshake_msg_crypt(CC3XX_AES_DIRECTION_ENCRYPT,
                                           (struct rse_handshake_msg *)structured_msg->payload);
        if (plat_err != TFM_PLAT_ERR_SUCCESS) {
            return plat_err;
        }
    }

    msg->header = (struct rse_comms_header_t){ .metadata = SET_ALL_METADATA_FIELDS(
                                                   RSE_COMMS_PROTOCOL_STRUCTURED, false,
                                                   RSE_COMMS_CRYPTOGRAPHY_NONE),
                                               .sender_id = local_id,
                                               .receiver_id = remote_id,
                                               .seq_num = seq_num };
    structured_msg->size = sizeof(struct rse_handshake_msg);

    return rse_comms_send_msg(
        msg, RSE_COMMS_PROTOCOL_STRUCTURED_MSG_SIZE(RSE_COMMS_CRYPTOGRAPHY_NONE, false) +
                 structured_msg->size);
}

static enum tfm_plat_err_t rse_handshake_msg_receive(uint8_t node_id, struct rse_msg_t *msg,
                                                     size_t buffer_size,
                                                     enum rse_handshake_crypt_type crypt)
{
    enum tfm_plat_err_t plat_err;
    size_t msg_size;
    struct rse_structured_msg_t *structured_msg = get_structured_msg(msg);

    plat_err = rse_comms_wait_msg(node_id);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    plat_err = rse_comms_receive_msg(node_id, msg, buffer_size, &msg_size);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    if (structured_msg->size != sizeof(struct rse_handshake_msg)) {
        return TFM_PLAT_ERR_RSE_HANDSHAKE_INVALID_MESSAGE;
    }

    if (crypt == RSE_HANDSHAKE_ENCRYPT_MESSAGE) {
        plat_err = rse_handshake_msg_crypt(CC3XX_AES_DIRECTION_DECRYPT,
                                           (struct rse_handshake_msg *)structured_msg->payload);
        if (plat_err != TFM_PLAT_ERR_SUCCESS) {
            return plat_err;
        }
    }

    return TFM_PLAT_ERR_SUCCESS;
}

static enum tfm_plat_err_t rse_handshake_reply_receive(uint8_t node_id, struct rse_reply_t *reply,
                                                       size_t buffer_size,
                                                       enum rse_handshake_crypt_type crypt)
{
    enum tfm_plat_err_t plat_err;
    size_t reply_size;
    struct rse_structured_reply_t *structured_reply = get_structured_reply(reply);

    plat_err = rse_comms_wait_msg(node_id);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    plat_err = rse_comms_receive_reply(node_id, reply, buffer_size, &reply_size);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    if (structured_reply->size != sizeof(struct rse_handshake_msg)) {
        return TFM_PLAT_ERR_RSE_HANDSHAKE_INVALID_REPLY;
    }

    if (reply->cryptography_none.optional_client_id_payload.client_id_not_used.status != TFM_PLAT_ERR_SUCCESS) {
        return reply->cryptography_none.optional_client_id_payload.client_id_not_used.status;
    }

    if (crypt == RSE_HANDSHAKE_ENCRYPT_MESSAGE) {
        plat_err = rse_handshake_msg_crypt(CC3XX_AES_DIRECTION_DECRYPT,
                                           (struct rse_handshake_msg *)structured_reply->payload);
        if (plat_err != TFM_PLAT_ERR_SUCCESS) {
            return plat_err;
        }
    }

    return TFM_PLAT_ERR_SUCCESS;
}

static enum tfm_plat_err_t calculate_session_key_client(uint32_t rse_id)
{
    enum tfm_plat_err_t plat_err;
    cc3xx_err_t cc_err;
    uint32_t session_key_iv[SESSION_KEY_IV_WORD_SIZE];
    struct rse_handshake_msg *rse_handshake_msg =
        (struct rse_handshake_msg *)get_structured_msg((struct rse_msg_t *)rse_comms_buf)->payload;
    struct rse_handshake_msg *rse_handshake_reply =
        (struct rse_handshake_msg *)get_structured_reply((struct rse_reply_t *)rse_comms_buf)
            ->payload;

    /* Calculate our session key */
    cc_err = cc3xx_lowlevel_rng_get_random((uint8_t *)session_key_iv,
                                           SESSION_KEY_IV_SIZE,
                                           CC3XX_RNG_DRBG);
    if (cc_err != CC3XX_ERR_SUCCESS) {
        return cc_err;
    }

    /* Send our session key IV to the server */
    plat_err = construct_session_key_msg(rse_handshake_msg, session_key_iv);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    plat_err = rse_handshake_msg_send(RSE_SERVER_ID, rse_id, (struct rse_msg_t *)rse_comms_buf,
                                      RSE_HANDSHAKE_DONT_ENCRYPT_MESSAGE, 0x0);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    /* Receive back the session key IVs */
    plat_err = rse_handshake_reply_receive(RSE_SERVER_ID, (struct rse_reply_t *)rse_comms_buf,
                                           sizeof(rse_comms_buf),
                                           RSE_HANDSHAKE_DONT_ENCRYPT_MESSAGE);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    if (rse_handshake_reply->header.type != RSE_HANDSHAKE_SESSION_KEY_REPLY) {
        return TFM_PLAT_ERR_RSE_HANDSHAKE_CLIENT_SESSION_INVALID_HEADER;
    }

    /* Finally construct the session key */
    plat_err = rse_setup_session_key(
        (uint8_t *)rse_handshake_reply->body.session_key_reply.session_key_ivs,
        SESSION_KEY_IV_SIZE * RSE_AMOUNT);

    return plat_err;
}

static enum tfm_plat_err_t exchange_vhuk_seeds_client(uint32_t rse_id, uint32_t *vhuk_seeds_buf)
{
    enum tfm_plat_err_t plat_err;
    cc3xx_err_t cc_err;
    uint32_t vhuk_seed[VHUK_SEED_WORD_SIZE];
    struct rse_handshake_msg *rse_handshake_msg =
        (struct rse_handshake_msg *)get_structured_msg((struct rse_msg_t *)rse_comms_buf)->payload;
    struct rse_handshake_msg *rse_handshake_reply =
        (struct rse_handshake_msg *)get_structured_reply((struct rse_reply_t *)rse_comms_buf)
            ->payload;

    /* Calculate our VHUK contribution key */
    cc_err = cc3xx_lowlevel_rng_get_random((uint8_t *)vhuk_seed,
                                           VHUK_SEED_SIZE,
                                           CC3XX_RNG_DRBG);
    if (cc_err != CC3XX_ERR_SUCCESS) {
        return cc_err;
    }

    /* Send our VHUK contribution to the server */
    plat_err = construct_vhuk_msg(rse_handshake_msg, vhuk_seed);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    plat_err = rse_handshake_msg_send(RSE_SERVER_ID, rse_id, (struct rse_msg_t *)rse_comms_buf,
                                      RSE_HANDSHAKE_ENCRYPT_MESSAGE, 0x0);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    /* Receive back the VHUK contributions */
    plat_err = rse_handshake_reply_receive(RSE_SERVER_ID, (struct rse_reply_t *)rse_comms_buf,
                                           sizeof(rse_comms_buf), RSE_HANDSHAKE_ENCRYPT_MESSAGE);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    if (rse_handshake_reply->header.type != RSE_HANDSHAKE_VHUK_REPLY) {
        return TFM_PLAT_ERR_RSE_HANDSHAKE_CLIENT_VHUK_INVALID_HEADER;
    }

    dpa_hardened_word_copy(vhuk_seeds_buf, rse_handshake_reply->body.vhuk_reply.vhuk_contributions,
                           VHUK_SEED_WORD_SIZE * RSE_AMOUNT);
    /* Overwrite our VHUK contribution in the array, in case the sender has
     * overwritten it.
     */
    dpa_hardened_word_copy(vhuk_seeds_buf + VHUK_SEED_WORD_SIZE * rse_id,
                           vhuk_seed, VHUK_SEED_WORD_SIZE);

    return TFM_PLAT_ERR_SUCCESS;
}

static enum tfm_plat_err_t rse_handshake_client(uint32_t rse_id, uint32_t *vhuk_seeds_buf)
{
    enum tfm_plat_err_t plat_err;

    plat_err = calculate_session_key_client(rse_id);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    plat_err = exchange_vhuk_seeds_client(rse_id, vhuk_seeds_buf);

    return plat_err;
}

static void server_reply_with_error(uint32_t node_idx, int32_t err)
{
    /* All messages require a response but given that we already have an error
     * ignore any further errors when attempting to send this message */
    (void)rse_handshake_reply_send(node_idx, RSE_SERVER_ID, (struct rse_reply_t *)rse_comms_buf,
                                   RSE_HANDSHAKE_DONT_ENCRYPT_MESSAGE, 0x0, err);
}

static enum tfm_plat_err_t calculate_session_key_server(void)
{
    enum tfm_plat_err_t plat_err;
    cc3xx_err_t cc_err;
    uint32_t idx;
    uint32_t session_key_ivs[SESSION_KEY_IV_WORD_SIZE * RSE_AMOUNT];
    struct rse_handshake_msg *rse_handshake_msg =
        (struct rse_handshake_msg *)get_structured_msg((struct rse_msg_t *)rse_comms_buf)->payload;
    struct rse_handshake_msg *rse_handshake_reply =
        (struct rse_handshake_msg *)get_structured_reply((struct rse_reply_t *)rse_comms_buf)
            ->payload;

    /* Calculate the session key for RSE 0 */
    cc_err = cc3xx_lowlevel_rng_get_random((uint8_t *)session_key_ivs,
                                           SESSION_KEY_IV_SIZE,
                                           CC3XX_RNG_DRBG);
    if (cc_err != CC3XX_ERR_SUCCESS) {
        return cc_err;
    }

    /* Receive all the other session keys */
    for (idx = 0; idx < RSE_AMOUNT; idx++) {
        if (idx == RSE_SERVER_ID) {
            continue;
        }

        memset(rse_handshake_msg, 0, sizeof(*rse_handshake_msg));
        plat_err = rse_handshake_msg_receive(idx, (struct rse_msg_t *)rse_comms_buf,
                                             sizeof(rse_comms_buf),
                                             RSE_HANDSHAKE_DONT_ENCRYPT_MESSAGE);
        if (plat_err != TFM_PLAT_ERR_SUCCESS) {
            return plat_err;
        }

        if (rse_handshake_msg->header.type != RSE_HANDSHAKE_SESSION_KEY_MSG) {
            server_reply_with_error(idx, plat_err);
            return TFM_PLAT_ERR_RSE_HANDSHAKE_SERVER_SESSION_INVALID_HEADER;
        }

        dpa_hardened_word_copy(session_key_ivs + (SESSION_KEY_IV_WORD_SIZE * idx),
                               rse_handshake_msg->body.session_key_msg.session_key_iv,
                               SESSION_KEY_IV_WORD_SIZE);
    }

    /* Construct the reply */
    memset(rse_handshake_reply, 0, sizeof(*rse_handshake_reply));
    plat_err = construct_session_key_reply(rse_handshake_reply, session_key_ivs);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        /* Reply to all other RSEs with error */
        for (idx = 0; idx < RSE_AMOUNT; idx++) {
            if (idx != RSE_SERVER_ID) {
                server_reply_with_error(idx, plat_err);
            }
        }
        return plat_err;
    }

    /* Send the session key reply to all other RSEes */
    for (idx = 0; idx < RSE_AMOUNT; idx++) {
        if (idx == RSE_SERVER_ID) {
            continue;
        }

        plat_err = rse_handshake_reply_send(idx, RSE_SERVER_ID, (struct rse_reply_t *)rse_comms_buf,
                                            RSE_HANDSHAKE_DONT_ENCRYPT_MESSAGE, 0x0, 0x0);
        if (plat_err != TFM_PLAT_ERR_SUCCESS) {
            return plat_err;
        }
    }

    /* Finally derive our own key */
    plat_err = rse_setup_session_key((uint8_t *)session_key_ivs, sizeof(session_key_ivs));

    return plat_err;
}

static enum tfm_plat_err_t exchange_vhuk_seeds_server(uint32_t *vhuk_seeds_buf)
{
    enum tfm_plat_err_t plat_err;
    uint32_t idx;
    struct rse_handshake_msg *rse_handshake_msg =
        (struct rse_handshake_msg *)get_structured_msg((struct rse_msg_t *)rse_comms_buf)->payload;
    struct rse_handshake_msg *rse_handshake_reply =
        (struct rse_handshake_msg *)get_structured_reply((struct rse_reply_t *)rse_comms_buf)
            ->payload;

    /* Receive all the other vhuk seeds */
    for (idx = 0; idx < RSE_AMOUNT; idx++) {
        if (idx == RSE_SERVER_ID) {
            continue;
        }

        memset(rse_handshake_msg, 0, sizeof(*rse_handshake_msg));
        plat_err = rse_handshake_msg_receive(idx, (struct rse_msg_t *)rse_comms_buf,
                                             sizeof(rse_comms_buf), RSE_HANDSHAKE_ENCRYPT_MESSAGE);
        if (plat_err != TFM_PLAT_ERR_SUCCESS) {
            return plat_err;
        }

        if (rse_handshake_msg->header.type != RSE_HANDSHAKE_VHUK_MSG) {
            server_reply_with_error(idx, plat_err);
            return TFM_PLAT_ERR_RSE_HANDSHAKE_SERVER_VHUK_INVALID_HEADER;
        }

        dpa_hardened_word_copy(vhuk_seeds_buf + (SESSION_KEY_IV_WORD_SIZE * idx),
                               rse_handshake_msg->body.vhuk_msg.vhuk_contribution,
                               VHUK_SEED_WORD_SIZE);
    }

    /* Construct the reply */
    memset(rse_handshake_reply, 0, sizeof(*rse_handshake_reply));
    plat_err = construct_vhuk_reply(rse_handshake_reply, vhuk_seeds_buf);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        /* Reply to all other RSEs with error */
        for (idx = 0; idx < RSE_AMOUNT; idx++) {
            if (idx != RSE_SERVER_ID) {
                server_reply_with_error(idx, plat_err);
            }
        }
        return plat_err;
    }

    /* Send the VUHK reply to all other RSEes */
    for (idx = 0; idx < RSE_AMOUNT; idx++) {
        if (idx == RSE_SERVER_ID) {
            continue;
        }

        plat_err = rse_handshake_reply_send(idx, RSE_SERVER_ID, (struct rse_reply_t *)rse_comms_buf,
                                            RSE_HANDSHAKE_ENCRYPT_MESSAGE, 0x0, 0x0);
        if (plat_err != TFM_PLAT_ERR_SUCCESS) {
            return plat_err;
        }
    }

    return TFM_PLAT_ERR_SUCCESS;
}

static enum tfm_plat_err_t rse_handshake_server(uint32_t *vhuk_seeds_buf)
{
    enum tfm_plat_err_t plat_err;

    plat_err = calculate_session_key_server();
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    plat_err = exchange_vhuk_seeds_server(vhuk_seeds_buf);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t rse_handshake(uint32_t *vhuk_seeds_buf)
{
    uint32_t rse_id;
    enum tfm_plat_err_t plat_err;

    plat_err = rse_get_rse_id(&rse_id);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    plat_err = rse_comms_init();
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    if (rse_id == RSE_SERVER_ID) {
#if RSE_SERVER_ID != 0
        dpa_hardened_word_copy(vhuk_seeds_buf + VHUK_SEED_WORD_SIZE * rse_id,
                               vhuk_seeds_buf, VHUK_SEED_WORD_SIZE);
#endif /* RSE_SERVER_ID != 0 */
        return rse_handshake_server(vhuk_seeds_buf);
    } else {
        return rse_handshake_client(rse_id, vhuk_seeds_buf);
    }
}
