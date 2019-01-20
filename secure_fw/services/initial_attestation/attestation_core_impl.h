/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __ATTESTATION_CORE_IMPL_H__
#define __ATTESTATION_CORE_IMPL_H__

#include "attestation_includes.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Extension of shared data TLVs, defined in bl2/include/tfm_boot_status.h */
/* #define GENERAL_BOOT_SEED          0x00 */ /* Defined in tfm_boot_status.h */
#define GENERAL_INSTANCE_ID        0x01
#define GENERAL_CHALLENGE          0x02
#define GENERAL_CALLER_ID          0x03
#define GENERAL_IMPLEMENTATION_ID  0x04
#define GENERAL_HW_VERSION         0x05
#define GENERAL_SECURITY_LIFECYCLE 0x06
#define GENERAL_IAT_VERSION        0x07

#define TLV_MINOR_IAS_INSTANCE_ID \
                            ((MODULE_GENERAL << 6) | GENERAL_INSTANCE_ID)
#define TLV_MINOR_IAS_CHALLENGE \
                            ((MODULE_GENERAL << 6) | GENERAL_CHALLENGE)
#define TLV_MINOR_IAS_CALLER_ID \
                            ((MODULE_GENERAL << 6) | GENERAL_CALLER_ID)
#define TLV_MINOR_IAS_IMPLEMENTATION_ID \
                            ((MODULE_GENERAL << 6) | GENERAL_IMPLEMENTATION_ID)
#define TLV_MINOR_IAS_HW_VERSION \
                            ((MODULE_GENERAL << 6) | GENERAL_HW_VERSION)
#define TLV_MINOR_IAS_SECURITY_LIFECYCLE \
                            ((MODULE_GENERAL << 6) | GENERAL_SECURITY_LIFECYCLE)
#define TLV_MINOR_IAS_IAT_VERSION \
                            ((MODULE_GENERAL << 6) | GENERAL_IAT_VERSION)


/*!
 * \brief Verify the input challenge size
 *
 * Only discrete sizes are accepted.
 *
 * \param[in] challenge_size  Size of challenge object in bytes.
 *
 * \retval  PSA_ATTEST_ERR_SUCCESS
 * \retval  PSA_ATTEST_ERR_INVALID_INPUT
 */
enum psa_attest_err_t attest_verify_challenge_size(size_t challenge_size);

/*!
 * \brief Get initial attestation token
 *
 * \param[in]     challenge_buf
 * \param[in]     challenge_buf_size
 * \param[in/out] token_buf
 * \param[in]     token_buf_size
 * \param[in]     boot_status
 * \param[in]     boot_seed
 * \param[in]     instance_id
 * \param[in]     hw_version
 * \param[in]     implementation_id
 * \param[in]     iat_version
 * \param[in]     caller_id
 * \param[in]     security_lifecycle
 * 
 * \return Returns error code as specified in \ref psa_attest_err_t
 */
enum psa_attest_err_t
initial_attest_get_token_impl(const uint8_t *challenge_buf,
                              size_t         challenge_buf_size,
                              uint8_t       *token_buf,
                              size_t        *token_buf_size,
                              void          *boot_status,
                              void          *boot_seed,
                              void          *instance_id,
                              void          *hw_version,
                              void          *implementation_id,
                              uint32_t       iat_version,
                              int32_t        caller_id,
                              enum tfm_spm_security_lifecycle_t security_lifecycle);

/**
 * \brief Get the size of the initial attestation token
 *
 * \param[in]     in_vec     Pointer to in_vec array, which contains input data
 *                           to attestation service
 * \param[in]     num_invec  Number of elements in in_vec array
 * \param[out]    out_vec    Pointer to out_vec array, which contains pointer
 *                           where to store the output data
 * \param[in]     num_outvec Number of elements in out_vec array
 *
 * \return Returns error code as specified in \ref psa_attest_err_t
 */
enum psa_attest_err_t
initial_attest_get_token_size_impl(uint32_t  challenge_size,
                                   uint32_t *token_buf_size);
#ifdef __cplusplus
}
#endif

#endif /* __ATTESTATION_CORE_IMPL_H__ */
