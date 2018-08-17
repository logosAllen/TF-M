/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __ATTESTATION_H__
#define __ATTESTATION_H__

#include "psa_initial_attestation_api.h"
#include "psa_client.h"

#ifdef __cplusplus
extern "C" {
#endif

/* FixMe: boot_seed and device_id only used for test, remove later */

/*!
 * \def BOOT_SEED_SIZE
 *
 * \brief Size of boot seed in bytes used for test.
 */
#define BOOT_SEED_SIZE (32u)

/*!
 * \def BOOT_SEED_FOR_TEST
 *
 * \brief Fixed value for boot seed used for test.
 */
#define BOOT_SEED_FOR_TEST    0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, \
                              0xA8, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF, \
                              0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, \
                              0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF

/*!
 * \def DEVICE_ID_SIZE
 *
 * \brief Size of device ID in bytes used for test.
 */
#define DEVICE_ID_SIZE (16u)

/*!
 * \def DEVICE_ID_FOR_TEST
 *
 * \brief Fixed value for device ID used for test.
 */
#define DEVICE_ID_FOR_TEST    0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, \
                              0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF

/* Extension of shared data TLVs defined in bl2/include/tfm_boot_status.h */
#define TLV_MINOR_IAS_BOOT_SEED       0x0f
#define TLV_MINOR_IAS_DEVICE_ID       0x10
#define TLV_MINOR_IAS_CHALLENGE       0x11
#define TLV_MINOR_IAS_CALLER_ID       0x12

/*!
 * \brief Initialise the initial attestation service during the TF-M boot up
 *        process.
 *
 * \return Returns PSA_ATTEST_ERR_SUCCESS if init has been completed,
 *         otherwise error as specified in \ref psa_attest_err_t
 */
enum psa_attest_err_t attest_init(void);

/*!
 * \brief Get initial attestation token
 *
 * \param[in]     in_vec     Pointer to in_vec array, which contains input data
 *                           to attestation service
 * \param[in]     num_invec  Number of elements in in_vec array
 * \param[in/out] out_vec    Pointer out_vec array, which contains output data
 *                           to attestation service
 * \param[in]     num_outvec Number of elements in out_vec array
 *
 * \return Returns error code as specified in \ref psa_attest_err_t
 */
enum psa_attest_err_t
initial_attest_get_token(const psa_invec  *in_vec,  uint32_t num_invec,
                               psa_outvec *out_vec, uint32_t num_outvec);


#ifdef __cplusplus
}
#endif

#endif /* __ATTESTATION_H__ */
