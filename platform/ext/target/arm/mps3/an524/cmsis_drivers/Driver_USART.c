/*
 * Copyright (c) 2013-2022 Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "Driver_USART_Cmsdk.h"
#include "cmsis_driver_config.h"
#include "RTE_Device.h"

#if (defined (RTE_USART0) && (RTE_USART0 == 1)) || \
    (defined (RTE_USART1) && (RTE_USART1 == 1)) || \
    (defined (RTE_USART2) && (RTE_USART2 == 1)) || \
    (defined (RTE_USART3) && (RTE_USART3 == 1)) || \
    (defined (RTE_USART4) && (RTE_USART4 == 1))

#if (defined (RTE_USART0) && (RTE_USART0 == 1))
/* USART0 Driver wrapper functions */
static UARTx_Resources USART0_DEV = {
    .dev = &UART0_CMSDK_DEV,
    .tx_nbr_bytes = 0,
    .rx_nbr_bytes = 0,
    .cb_event = NULL,
};

ARM_DRIVER_USART(USART0, USART0_DEV);

#endif /* RTE_USART0 */

#if (defined (RTE_USART1) && (RTE_USART1 == 1))
/* USART1 Driver wrapper functions */
static UARTx_Resources USART1_DEV = {
    .dev = &UART1_CMSDK_DEV,
    .tx_nbr_bytes = 0,
    .rx_nbr_bytes = 0,
    .cb_event = NULL,
};

ARM_DRIVER_USART(USART1, USART1_DEV);

#endif /* RTE_USART1 */

#if (defined (RTE_USART2) && (RTE_USART2 == 1))
/* USART2 Driver wrapper functions */
static UARTx_Resources USART2_DEV = {
    .dev = &UART2_CMSDK_DEV,
    .tx_nbr_bytes = 0,
    .rx_nbr_bytes = 0,
    .cb_event = NULL,
};

ARM_DRIVER_USART(USART2, USART2_DEV);

#endif /* RTE_USART2 */

#if (defined (RTE_USART3) && (RTE_USART3 == 1))
/* USART3 Driver wrapper functions */
static UARTx_Resources USART3_DEV = {
    .dev = &UART3_CMSDK_DEV,
    .tx_nbr_bytes = 0,
    .rx_nbr_bytes = 0,
    .cb_event = NULL,
};

ARM_DRIVER_USART(USART3, USART3_DEV);

#endif /* RTE_USART3 */

#if (defined (RTE_USART4) && (RTE_USART4 == 1))
/* USART4 Driver wrapper functions */
static UARTx_Resources USART4_DEV = {
    .dev = &UART4_CMSDK_DEV,
    .tx_nbr_bytes = 0,
    .rx_nbr_bytes = 0,
    .cb_event = NULL,
};

ARM_DRIVER_USART(USART4, USART4_DEV);

#endif /* RTE_USART4 */
#endif
