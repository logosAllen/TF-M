/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_CORE_TEST_2_SIGNAL_H__
#define __TFM_CORE_TEST_2_SIGNAL_H__

/* FixMe: hardcode it for the tool cannot support now */
#ifdef TFM_PSA_API

#define SPM_CORE_TEST_2_SIGNAL_SLAVE_SERVICE            (1 << (0  + 4))
#define SPM_CORE_TEST_2_SIGNAL_CHECK_CALLER_CLIENT_ID   (1 << (1  + 4))
#define SPM_CORE_TEST_2_SIGNAL_GET_EVERY_SECOND_BYTE    (1 << (2  + 4))
#define SPM_CORE_TEST_2_SIGNAL_INVERT                   (1 << (3  + 4))
#define SPM_CORE_TEST_2_SIGNAL_PREPARE_TEST_SCENARIO    (1 << (4  + 4))
#define SPM_CORE_TEST_2_SIGNAL_EXECUTE_TEST_SCENARIO    (1 << (5  + 4))

#endif /* TFM_PSA_API */

#endif /* __TFM_CORE_TEST_2_SIGNAL_H__ */
