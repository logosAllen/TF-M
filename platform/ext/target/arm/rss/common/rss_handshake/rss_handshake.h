/*
 * Copyright (c) 2023 Arm Limited. All rights reserved.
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

#ifndef __RSS_HANDSHAKE_H__
#define __RSS_HANDSHAKE_H__

#include <stdint.h>

enum rss_handshake_msg_type {
    RSS_HANDSHAKE_SESSION_KEY_MSG,
    RSS_HANDSHAKE_VHUK_MSG,
    RSS_HANDSHAKE_MAX_MSG = UINT32_MAX,
};

struct __attribute__((__packed__)) rss_handshake_header {
    enum rss_handshake_msg_type type;
    uint32_t rss_id;
    uint8_t ccm_iv[12];
};

struct  __attribute__((__packed__)) rss_handshake_trailer {
    uint8_t ccm_tag[16];
};

struct __attribute__((__packed__)) rss_handshake_msg {
    struct rss_handshake_header header;
    union __attribute__((__packed__)) {
        uint8_t vhuk_contribution[32];
        uint8_t session_key_iv[32];
    } body;
    struct rss_handshake_trailer trailer;
};

int32_t tfm_rss_handshake(void);

#endif /* __RSS_HANDSHAKE_H__ */

