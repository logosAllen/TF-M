/*
 * Copyright (c) 2017-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CORE_TEST_DEFS_H__
#define __CORE_TEST_DEFS_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <inttypes.h>
#include <limits.h>
#include "tfm_api.h"

/* These definitions are used in symbols, only digits are permitted */
#define CORE_TEST_ID_NS_THREAD            1001
#define CORE_TEST_ID_CHECK_INIT           1003
#define CORE_TEST_ID_RECURSION            1004
#define CORE_TEST_ID_MEMORY_PERMISSIONS   1005
#define CORE_TEST_ID_MPU_ACCESS           1006
#define CORE_TEST_ID_BUFFER_CHECK         1007
#define CORE_TEST_ID_SS_TO_SS             1008
#define CORE_TEST_ID_SHARE_REDIRECTION    1009
#define CORE_TEST_ID_SS_TO_SS_BUFFER      1010
#define CORE_TEST_ID_PERIPHERAL_ACCESS    1012
#define CORE_TEST_ID_GET_CALLER_CLIENT_ID 1013
#define CORE_TEST_ID_SPM_REQUEST          1014
#define CORE_TEST_ID_IOVEC_SANITIZATION   1015
#define CORE_TEST_ID_OUTVEC_WRITE         1016
#define CORE_TEST_ID_SECURE_IRQ           1017
#define CORE_TEST_ID_BLOCK                2001

#define SPM_CORE_TEST_SID_INIT_SUCCESS                 0x00002100
#define SPM_CORE_TEST_SID_DIRECT_RECURSION             0x00002101
#define SPM_CORE_TEST_SID_MPU_ACCESS                   0x00002102
#define SPM_CORE_TEST_SID_MEMORY_PERMISSIONS           0x00002103
#define SPM_CORE_TEST_SID_SHARE_REDIRECTION            0x00002104
#define SPM_CORE_TEST_SID_SS_TO_SS                     0x00002105
#define SPM_CORE_TEST_SID_SS_TO_SS_BUFFER              0x00002106
#define SPM_CORE_TEST_SID_OUTVEC_WRITE                 0x00002107
#define SPM_CORE_TEST_SID_PERIPHERAL_ACCESS            0x00002108
#define SPM_CORE_TEST_SID_GET_CALLER_CLIENT_ID         0x00002109
#define SPM_CORE_TEST_SID_SPM_REQUEST                  0x0000210A
#define SPM_CORE_TEST_SID_BLOCK                        0x0000210B
#define SPM_CORE_TEST_SID_NS_THREAD                    0x0000210C
#define SPM_CORE_TEST_MIN_VER_INIT_SUCCESS                 0x0001
#define SPM_CORE_TEST_MIN_VER_DIRECT_RECURSION             0x0001
#define SPM_CORE_TEST_MIN_VER_MPU_ACCESS                   0x0001
#define SPM_CORE_TEST_MIN_VER_MEMORY_PERMISSIONS           0x0001
#define SPM_CORE_TEST_MIN_VER_SHARE_REDIRECTION            0x0001
#define SPM_CORE_TEST_MIN_VER_SS_TO_SS                     0x0001
#define SPM_CORE_TEST_MIN_VER_SS_TO_SS_BUFFER              0x0001
#define SPM_CORE_TEST_MIN_VER_OUTVEC_WRITE                 0x0001
#define SPM_CORE_TEST_MIN_VER_PERIPHERAL_ACCESS            0x0001
#define SPM_CORE_TEST_MIN_VER_GET_CALLER_CLIENT_ID         0x0001
#define SPM_CORE_TEST_MIN_VER_SPM_REQUEST                  0x0001
#define SPM_CORE_TEST_MIN_VER_BLOCK                        0x0001
#define SPM_CORE_TEST_MIN_VER_NS_THREAD                    0x0001

#define SPM_CORE_TEST_2_SID_SLAVE_SERVICE              0x00002200
#define SPM_CORE_TEST_2_SID_CHECK_CALLER_CLIENT_ID     0x00002201
#define SPM_CORE_TEST_2_SID_GET_EVERY_SECOND_BYTE      0x00002202
#define SPM_CORE_TEST_2_SID_INVERT                     0x00002203
#define SPM_CORE_TEST_2_SID_PREPARE_TEST_SCENARIO      0x00002204
#define SPM_CORE_TEST_2_SID_EXECUTE_TEST_SCENARIO      0x00002205
#define SPM_CORE_TEST_2_MIN_VER_SLAVE_SERVICE              0x0001
#define SPM_CORE_TEST_2_MIN_VER_CHECK_CALLER_CLIENT_ID     0x0001
#define SPM_CORE_TEST_2_MIN_VER_GET_EVERY_SECOND_BYTE      0x0001
#define SPM_CORE_TEST_2_MIN_VER_INVERT                     0x0001
#define SPM_CORE_TEST_2_MIN_VER_PREPARE_TEST_SCENARIO      0x0001
#define SPM_CORE_TEST_2_MIN_VER_EXECUTE_TEST_SCENARIO      0x0001

#define SPM_CORE_IRQ_TEST_1_SID_PREPARE_TEST_SCENARIO  0x00002300
#define SPM_CORE_IRQ_TEST_1_SID_EXECUTE_TEST_SCENARIO  0x00002301
#define SPM_CORE_IRQ_TEST_1_MIN_VER_PREPARE_TEST_SCENARIO  0x0001
#define SPM_CORE_IRQ_TEST_1_MIN_VER_EXECUTE_TEST_SCENARIO  0x0001

enum irq_test_scenario_t {
    IRQ_TEST_SCENARIO_NONE,
    IRQ_TEST_SCENARIO_1,
    IRQ_TEST_SCENARIO_2,
    IRQ_TEST_SCENARIO_3,
};

extern uint8_t *tfm_scratch_area;
extern int32_t tfm_scratch_area_size;

struct irq_test_execution_data_t {
    volatile int32_t timer0_triggered;
};

/* Use lower 16 bits in return value for error code, upper 16 for line number
 * in test service
 */
#define CORE_TEST_RETURN_ERROR(x) return (((__LINE__) << 16) | x)
#define CORE_TEST_ERROR_GET_EXTRA(x) (x >> 16)
#define CORE_TEST_ERROR_GET_CODE(x) (x & 0xFFFF)

enum core_test_errno_t {
    CORE_TEST_ERRNO_SP_NOT_INITED              = -12,
    CORE_TEST_ERRNO_UNEXPECTED_CORE_BEHAVIOUR  = -11,
    CORE_TEST_ERRNO_SP_RECURSION_NOT_REJECTED  = -10,
    CORE_TEST_ERRNO_INVALID_BUFFER             = -9,
    CORE_TEST_ERRNO_SLAVE_SP_CALL_FAILURE      = -8,
    CORE_TEST_ERRNO_SLAVE_SP_BUFFER_FAILURE    = -7,
    CORE_TEST_ERRNO_FIRST_CALL_FAILED          = -6,
    CORE_TEST_ERRNO_SECOND_CALL_FAILED         = -5,
    CORE_TEST_ERRNO_PERIPHERAL_ACCESS_FAILED   = -4,
    CORE_TEST_ERRNO_TEST_FAULT                 = -3,
    CORE_TEST_ERRNO_INVALID_TEST_ID            = -2,
    CORE_TEST_ERRNO_INVALID_PARAMETER          = -1,

    CORE_TEST_ERRNO_SUCCESS                    =  0,

    CORE_TEST_ERRNO_SUCCESS_2                  =  1,

    /* Following entry is only to ensure the error code of int size */
    CORE_TEST_ERRNO_FORCE_INT_SIZE = INT_MAX
};

#ifdef __cplusplus
}
#endif

#endif /* __CORE_TEST_DEFS_H__ */
