/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __INTERRUPT_DEFS_H__
#define __INTERRUPT_DEFS_H__

#include <stdint.h>
#include "tfm_hal_defs.h"
#include "psa/service.h"

/* FLIH Function */
typedef psa_flih_result_t (*psa_flih_t)(void);

/*
 * Initialization function per interrupt.
 * args: irq_load_info, owner Partition
 */
typedef enum tfm_hal_status_t (*irq_init_t)(void *, void *);

/* IRQ static load info */
struct irq_load_info_t {
    irq_init_t   init;      /* Interrupt init function                  */
    psa_flih_t   flih_func; /* FLIH function addr, NULL for SLIH        */
    int32_t      pid;       /* Owner Partition ID                       */
    uint32_t     source;    /* IRQ source (number/index)                */
    psa_signal_t signal;    /* The signal assigned for IRQ              */
};

/* IRQ runtime data */
struct irq_t {
    void *p_pt;     /* The owner Partition struct partition_t */
    void *p_ildi;   /* The load info */
};

#endif /* __INTERRUPT_DEFS_H__ */
