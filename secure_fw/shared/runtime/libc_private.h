/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __RUNTIME_LIBC_PRIVATE_H__
#define __RUNTIME_LIBC_PRIVATE_H__

#include <stdint.h>
#include <stddef.h>

/*
 * The memory operating functions may be shared between multiple modules,
 * there may be isolation boundaries between these modules which prevents
 * executing the same code for each module.
 * Provide a chance to let the module rename these functions to avoid
 * duplicated symbol problem while linking.
 * To do this, a module private 'runtime/libc_forward.h' is needed and the
 * content can be:
 *
 *  #define tfm_libc_memcpy customized_memcpy
 *  #define TFM_FORWARD_RUNTIME_API_NAME
 */
#include "runtime/libc_forward.h"

#ifndef TFM_FORWARD_RUNTIME_API_NAME
#include "libc_string.h"
#endif

#define GET_MEM_ADDR_BIT0(x)        ((x) & 0x1)
#define GET_MEM_ADDR_BIT1(x)        ((x) & 0x2)

/*
 * Consider 3 conditions.
 * 1) quad-byte copy (qbyte)
 * 2) double-byte copy (dbyte)
 * 3) byte copy
 */

union tfm_mem_addr_t {
    uintptr_t uint_addr;
    uint8_t *p_byte;
    uint16_t *p_dbyte;
    uint32_t *p_qbyte;
};

#endif /*__RUNTIME_LIBC_PRIVATE_H__*/
