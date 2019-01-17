/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_CORE_TEST_SIGNAL_H__
#define __TFM_CORE_TEST_SIGNAL_H__

/* FixMe: hardcode it for the tool cannot support now */
#ifdef TFM_PSA_API

#define SPM_CORE_TEST_SIGNAL_INIT_SUCCESS          (1 << (0  + 4))
#define SPM_CORE_TEST_SIGNAL_DIRECT_RECURSION      (1 << (1  + 4))
#define SPM_CORE_TEST_SIGNAL_MPU_ACCESS            (1 << (2  + 4))
#define SPM_CORE_TEST_SIGNAL_MEMORY_PERMISSIONS    (1 << (3  + 4))
#define SPM_CORE_TEST_SIGNAL_SHARE_REDIRECTION     (1 << (4  + 4))
#define SPM_CORE_TEST_SIGNAL_SS_TO_SS              (1 << (5  + 4))
#define SPM_CORE_TEST_SIGNAL_SS_TO_SS_BUFFER       (1 << (6  + 4))
#define SPM_CORE_TEST_SIGNAL_OUTVEC_WRITE          (1 << (7  + 4))
#define SPM_CORE_TEST_SIGNAL_PERIPHERAL_ACCESS     (1 << (8  + 4))
#define SPM_CORE_TEST_SIGNAL_GET_CALLER_CLIENT_ID  (1 << (9  + 4))
#define SPM_CORE_TEST_SIGNAL_SPM_REQUEST           (1 << (10 + 4))
#define SPM_CORE_TEST_SIGNAL_BLOCK                 (1 << (11 + 4))
#define SPM_CORE_TEST_SIGNAL_NS_THREAD             (1 << (12 + 4))
#endif /* TFM_PSA_API */

#endif /* __TFM_CORE_TEST_SIGNAL_H__ */
