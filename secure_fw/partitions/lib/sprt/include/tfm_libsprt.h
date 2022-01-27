/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_LIBSPRT_H__
#define __TFM_LIBSPRT_H__

typedef void(*sp_entry_point)(void);

struct sprt_runtime_t {
    sp_entry_point thread_entry;    /* Thread entry for partition */
};

/**
 * \brief Main function for SPRT.
 */
void sprt_main(void);

#endif /* __TFM_LIBSPRT_H__ */
