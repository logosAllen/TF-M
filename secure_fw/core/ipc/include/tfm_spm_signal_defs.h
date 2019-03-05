/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __TFM_SPM_SIGNAL_DEFS_H__
#define __TFM_SPM_SIGNAL_DEFS_H__

#include "psa_service.h"

struct tfm_irq_signal_data_t {
    int32_t partition_id;
    psa_signal_t signal_value;
    int32_t irq_line;
};

extern struct tfm_irq_signal_data_t tfm_irq_signals[];
extern const size_t tfm_irq_signals_count;

#include "test/test_services/tfm_ipc_service/tfm_ipc_service_partition.h"
#include "test/test_services/tfm_core_test/tfm_ss_core_test_signal.h"
#include "test/test_services/tfm_core_test_2/tfm_ss_core_test_2_signal.h"
#include "test/test_services/tfm_irq_test_service_1/tfm_irq_test_service_1_signal.h"

#endif
