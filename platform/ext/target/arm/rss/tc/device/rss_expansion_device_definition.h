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

/**
 * \file rss_expansion_device_definition.h
 * \brief The structure definitions in this file are exported based on the
 * peripheral definitions from rss_expansion_device_cfg.h and device_cfg.h.
 * This file is meant to be used as a helper for baremetal
 * applications and/or as an example of how to configure the generic
 * driver structures.
 */

#ifndef __RSS_EXPANSION_DEVICE_DEFINITION_H__
#define __RSS_EXPANSION_DEVICE_DEFINITION_H__

#include "device_cfg.h"

#include "host_device_definition.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ======= Defines sub-platform peripheral configuration structures ======= */

/* Message Handling Units (MHU) */
#ifdef MHU_AP_TO_RSS
#include "mhu_v2_x.h"
extern struct mhu_v2_x_dev_t MHU_AP_TO_RSS_DEV;
#endif

#ifdef MHU_RSS_TO_AP
#include "mhu_v2_x.h"
extern struct mhu_v2_x_dev_t MHU_RSS_TO_AP_DEV;
#endif

#ifdef MHU_SCP_TO_RSS
#include "mhu_v2_x.h"
extern struct mhu_v2_x_dev_t MHU_SCP_TO_RSS_DEV;
#endif

#ifdef MHU_RSS_TO_SCP
#include "mhu_v2_x.h"
extern struct mhu_v2_x_dev_t MHU_RSS_TO_SCP_DEV;
#endif

#ifdef __cplusplus
}
#endif

#endif  /* __RSS_EXPANSION_DEVICE_DEFINITION_H__ */