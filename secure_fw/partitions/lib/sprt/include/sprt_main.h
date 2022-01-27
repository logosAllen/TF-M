/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __SPRT_MAIN_H__
#define __SPRT_MAIN_H__

struct sprt_metadata_t {
    void (*fn_entry)(void);    /* Thread entry function for partition */
};

/**
 * \brief Main function for SPRT.
 */
void sprt_main(void *p);

#endif /* __SPRT_MAIN_H__ */
