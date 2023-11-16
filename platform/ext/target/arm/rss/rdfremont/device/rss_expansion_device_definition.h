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
 * \file  rss_expansion_device_definition.h
 * \brief The structure definitions in this file are exported based on the
 *        peripheral definitions from device_cfg.h.
 */

#ifndef __RSS_EXPANSION_DEVICE_DEFINITION_H__
#define __RSS_EXPANSION_DEVICE_DEFINITION_H__

#include "rss_expansion_device_cfg.h"

#ifdef __cplusplus
extern "C" {
#endif

/* UART PL011 driver structures */
#ifdef UART0_PL011_S
#include "uart_pl011_drv.h"
extern struct uart_pl011_dev_t UART0_PL011_DEV_S;
#endif

#if (defined(SPI_STRATAFLASHJ3_S) && defined(CFI_S))
#include "spi_strataflashj3_flash_lib.h"
extern struct cfi_strataflashj3_dev_t SPI_STRATAFLASHJ3_DEV;
#endif


#ifdef MHU_SIDE_RSS_TO_RSS_R0
#include "mhu_v2_x.h"
extern struct mhu_v2_x_dev_t MHU_SIDE_RSS_TO_RSS_R0_DEV;
#endif /* MHU_SIDE_RSS_TO_RSS_R0 */

#ifdef MHU_SIDE_RSS_TO_RSS_S0
#include "mhu_v2_x.h"
extern struct mhu_v2_x_dev_t MHU_SIDE_RSS_TO_RSS_S0_DEV;
#endif /* MHU_SIDE_RSS_TO_RSS_S0 */

#ifdef MHU_SIDE_RSS_TO_RSS_R1
#include "mhu_v2_x.h"
extern struct mhu_v2_x_dev_t MHU_SIDE_RSS_TO_RSS_R1_DEV;
#endif /* MHU_SIDE_RSS_TO_RSS_R1 */

#ifdef MHU_SIDE_RSS_TO_RSS_S1
#include "mhu_v2_x.h"
extern struct mhu_v2_x_dev_t MHU_SIDE_RSS_TO_RSS_S1_DEV;
#endif /* MHU_SIDE_RSS_TO_RSS_S1 */

#ifdef MHU_SIDE_RSS_TO_RSS_R2
#include "mhu_v2_x.h"
extern struct mhu_v2_x_dev_t MHU_SIDE_RSS_TO_RSS_R2_DEV;
#endif /* MHU_SIDE_RSS_TO_RSS_R2 */

#ifdef MHU_SIDE_RSS_TO_RSS_S2
#include "mhu_v2_x.h"
extern struct mhu_v2_x_dev_t MHU_SIDE_RSS_TO_RSS_S2_DEV;
#endif /* MHU_SIDE_RSS_TO_RSS_S2 */

#ifdef __cplusplus
}
#endif

#endif  /* __RSS_EXPANSION_DEVICE_DEFINITION_H__ */
