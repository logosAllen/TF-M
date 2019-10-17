/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/*********** WARNING: This is an auto-generated file. Do not edit! ***********/

#ifndef __PSA_MANIFEST_TFM_PSOC_TEST_SERVICE_H__
#define __PSA_MANIFEST_TFM_PSOC_TEST_SERVICE_H__

#ifdef __cplusplus
extern "C" {
#endif

#ifdef TFM_PARTITION_TEST_PSOC
#define PSOC_SERVICE_TEST_PSA_INIT_WD_SIGNAL                    (1U << ( 0 + 4))
#define PSOC_SERVICE_TEST_PSA_POKE_WD_SIGNAL                    (1U << ( 1 + 4))
#define PSOC_SERVICE_TEST_PSA_KILL_WD_SIGNAL                    (1U << ( 2 + 4))
#define PSOC_SERVICE_TEST_PSA_WRITE_FLASH_SIGNAL                (1U << ( 3 + 4))
#define PSOC_SERVICE_TEST_PSA_READ_FLASH_SIGNAL                 (1U << ( 4 + 4))
#define PSOC_SERVICE_TEST_PSA_GET_REBOOT_REASON_SIGNAL          (1U << ( 5 + 4))

#endif /* TFM_PARTITION_TEST_PSOC */
#ifdef __cplusplus
}
#endif

#endif /* __PSA_MANIFEST_TFM_PSOC_TEST_SERVICE_H__ */
