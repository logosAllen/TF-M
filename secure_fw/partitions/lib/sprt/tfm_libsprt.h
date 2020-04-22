/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_LIBSPRT_H__
#define __TFM_LIBSPRT_H__

#include "spm_partition_defs.h"

struct partition_meta_t {
    uint32_t heap_sa;               /* Start address of the heap  */
    uint32_t heap_sz;               /* Size of the heap           */
    sp_entry_point thread_entry;    /* Thread entry for partition */
};

/**
 * \brief   Main function for SPRT.
 */
void sprt_main(void);

#endif /* __TFM_LIBSPRT_H__ */
