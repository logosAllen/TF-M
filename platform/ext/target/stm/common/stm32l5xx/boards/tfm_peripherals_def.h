/*
 * Copyright (c) 2018-2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stddef.h>

#ifndef __TFM_PERIPHERALS_DEF_H__
#define __TFM_PERIPHERALS_DEF_H__

struct platform_data_t;

struct plat_numbered_mmio_t {
    uintptr_t   base;
    size_t      size;
    uint32_t    attr;
};

#define TFM_PERIPHERAL_STD_UART     (0)
#define TFM_PERIPHERAL_TIMER0       (0)
#define TFM_PERIPHERAL_FPGA_IO      (0)

#endif /* __TFM_PERIPHERALS_DEF_H__ */
