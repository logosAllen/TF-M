/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __ATTESTATION_H__
#define __ATTESTATION_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "psa_initial_attestation_api.h"
#include "psa_client.h"

#define TEST_TOKEN_SIZE PSA_INITIAL_ATTEST_TOKEN_SIZE

/* FixMe: boot_seed and device_id only used for test, remove later */
#define BOOT_SEED_SIZE  32
#define BOOT_SEED_FOR_TEST    0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, \
                              0xA8, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF, \
                              0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, \
                              0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF

#define DEVICE_ID_SIZE  16
#define DEVICE_ID_FOR_TEST    0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, \
                              0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF

/* Extension of shared data TLVs defined in bl2/include/tfm_boot_status.h */
#define TLV_MINOR_IAS_BOOT_SEED       0x0f
#define TLV_MINOR_IAS_DEVICE_ID       0x10
#define TLV_MINOR_IAS_CHALLENGE       0x11
#define TLV_MINOR_IAS_CALLER_ID       0x12


enum psa_attest_err_t
initial_attest_get_token(psa_invec  *in_vec,  uint32_t num_invec,
                         psa_outvec *out_vec, uint32_t num_outvec);


#ifdef __cplusplus
}
#endif

#endif /* __ATTESTATION_H__ */
