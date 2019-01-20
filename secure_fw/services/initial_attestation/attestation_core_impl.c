/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include "attestation_core_impl.h"

/*!
 * \brief Static function to look up all entry in the shared data area
 *       (boot status) which belongs to a specific module.
 *
 * \param[in]     module  The identifier of SW module to look up based on this
 * \param[out]    claim   The type of SW module's attribute
 * \param[out]    tlv_len Length of the shared data entry
 * \param[in/out] tlv_ptr Pointer to the shared data entry. If its value NULL as
 *                        input then it will starts the look up from the
 *                        beginning of the shared data section. If not NULL then
 *                        it continue look up from the next entry. It returns
 *                        the address of next found entry which belongs to
 *                        module.
 *
 * \retval    -1          Error, boot status is malformed
 * \retval     0          Entry not found
 * \retval     1          Entry found
 */
static int32_t attest_get_tlv_by_module(uint8_t    module,
                                         uint8_t   *claim,
                                         uint16_t  *tlv_len,
                                         uint8_t  **tlv_ptr,
                                         void      *boot_status)
{
    struct shared_data_tlv_header *tlv_header;
    struct shared_data_tlv_entry  *tlv_entry;
    uintptr_t tlv_end;
    uintptr_t tlv_curr;

    tlv_header = (struct shared_data_tlv_header *)boot_status;
    if (tlv_header->tlv_magic != SHARED_DATA_TLV_INFO_MAGIC) {
        return -1;
    }

    /* Get the boundaries of TLV section where to lookup*/
    tlv_end  = (uintptr_t)boot_status + tlv_header->tlv_tot_len;
    if (*tlv_ptr == NULL) {
        /* At first call set to the beginning of the TLV section */
        tlv_curr = (uintptr_t)boot_status + SHARED_DATA_HEADER_SIZE;
    } else {
        /* Any subsequent call set to the next TLV entry */
        tlv_curr = (uintptr_t)(*tlv_ptr);
        tlv_entry = (struct shared_data_tlv_entry *)(*tlv_ptr);
        tlv_curr  = tlv_curr + tlv_entry->tlv_len;
    }

    /* Iterates over the TLV section and copy TLVs with requested module
     * identifier to the provided buffer.
     */
    for(; tlv_curr < tlv_end; tlv_curr += tlv_entry->tlv_len) {
        tlv_entry = (struct shared_data_tlv_entry *)tlv_curr;
        if (GET_IAS_MODULE(tlv_entry->tlv_type) == module) {
            *claim   = GET_IAS_CLAIM(tlv_entry->tlv_type);
            *tlv_ptr = (uint8_t *)tlv_entry;
            *tlv_len = tlv_entry ->tlv_len;
            return 1;
        }
    }

    return 0;
}

/*!
 * \brief Static function to copy a TLV entry from shared data section to the
 *        attestation token.
 *
 * \param[in]  tlv_len        The length of TLV entry in bytes
 * \param[in]  tlv_ptr        Pointer from where to copy the TLV entry
 * \param[in]  token_buf_size Size of token buffer in bytes
 * \param[out] token_buf      Pointer to buffer which stores the token
 *
 * \return Returns 0 on success. Otherwise, 1.
 */
static uint32_t attest_copy_tlv(uint16_t       tlv_len,
                                const uint8_t *tlv_ptr,
                                uint32_t       token_buf_size,
                                uint8_t       *token_buf)
{
    struct shared_data_tlv_header *tlv_header;
    uint8_t *next_tlv = token_buf;

    tlv_header = (struct shared_data_tlv_header *)token_buf;
    if (tlv_header->tlv_magic != SHARED_DATA_TLV_INFO_MAGIC) {
        return 1;
    }

    if (tlv_header->tlv_tot_len + tlv_len > token_buf_size) {
        return 1;
    }

    next_tlv += tlv_header->tlv_tot_len;
    tlv_header->tlv_tot_len += tlv_len;
    tfm_memcpy(next_tlv, tlv_ptr, tlv_len);

    return 0;
}

/*!
 * \brief Static function to add a TLV entry to the attestation token.
 *
 * \param[in]  minor_type     The identifier of the TLV entry
 * \param[in]  size           Size of the TLV entry in bytes
 * \param[in]  data           Pointer to the buffer which stores the TLV entry
 * \param[in]  token_buf_size Size of token buffer in bytes
 * \param[out] token_buf      Pointer to buffer which stores the token
 *
 * \return Returns 0 on success. Otherwise, 1.
 */
static uint32_t attest_add_tlv(uint16_t       minor_type,
                               uint32_t       size,
                               const uint8_t *data,
                               uint32_t       token_buf_size,
                               uint8_t       *token_buf)
{
    struct shared_data_tlv_header *tlv_header;
    struct shared_data_tlv_entry  *tlv_entry;
    uint8_t *next_tlv = token_buf;

    tlv_header = (struct shared_data_tlv_header *)token_buf;
    if (tlv_header->tlv_magic != SHARED_DATA_TLV_INFO_MAGIC) {
        return 1;
    }

    if (tlv_header->tlv_tot_len + SHARED_DATA_ENTRY_SIZE(size) >
        token_buf_size) {
        return 1;
    }

    next_tlv += tlv_header->tlv_tot_len;
    tlv_header->tlv_tot_len += SHARED_DATA_ENTRY_SIZE(size);

    tlv_entry = (struct shared_data_tlv_entry *)next_tlv;
    tlv_entry->tlv_type = SET_TLV_TYPE(TLV_MAJOR_IAS, minor_type);
    tlv_entry->tlv_len = SHARED_DATA_ENTRY_SIZE(size);

    next_tlv += SHARED_DATA_ENTRY_HEADER_SIZE;
    tfm_memcpy(next_tlv, data, size);

    return 0;
}

/*!
 * \brief Static function to initalise the token buffer. Add TLV data header to
 *        it.
 *
 * \param[in]  token_buf_size Size of token buffer in bytes
 * \param[out] token_buf      Pointer to buffer which stores the token
 *
 * \return Returns error code as specified in \ref psa_attest_err_t
 */
static enum psa_attest_err_t
attest_init_token(uint32_t token_buf_size, uint8_t *token_buf)
{
    struct shared_data_tlv_header *tlv_header;

    if (SHARED_DATA_HEADER_SIZE > token_buf_size) {
        return PSA_ATTEST_ERR_TOKEN_BUFFER_OVERFLOW;
    }

    tlv_header = (struct shared_data_tlv_header *)token_buf;
    tlv_header->tlv_magic = SHARED_DATA_TLV_INFO_MAGIC;
    tlv_header->tlv_tot_len = SHARED_DATA_HEADER_SIZE;

    return PSA_ATTEST_ERR_SUCCESS;
}

/*!
 * \brief Static function to add SW modules related claims to attestation token.
 *
 * \param[in]  token_buf_size Size of token buffer in bytes
 * \param[out] token_buf      Pointer to buffer which stores the token
 *
 * \return Returns error code as specified in \ref psa_attest_err_t
 */
static enum psa_attest_err_t
attest_add_sw_module_claims(uint32_t token_buf_size, uint8_t *token_buf,
                            void *boot_status)
{
    uint16_t tlv_len;
    uint8_t *tlv_ptr;
    uint8_t  claim;
    int32_t found;
    uint32_t res;
    int module;

    /* Starting from module 1, because module 0 contains general claims which
     * are not related to SW module(i.e: boot_seed)
     */
    for (module = 1; module < MODULE_MAX; ++module) {
        /* Indicates to restart the look up from the beginning of the shared
         * data section
         */
        tlv_ptr = NULL;

        /*Look up all entry which belongs to the same SW module */
        do {
            found = attest_get_tlv_by_module(module, &claim,
                                             &tlv_len, &tlv_ptr, boot_status);

            if (found == -1) {
                return PSA_ATTEST_ERR_CLAIM_UNAVAILABLE;
            }

            if (found) {
                switch (claim) {
                /* Intentional fall through
                 * Claims are handled in the same way with TLV encoding, they
                 * are just copied to the token buffer.
                 * But later in case of CBOR encoding they must be
                 * differentiated in order to apply the corresponding claim
                 * label.
                 *
                 * FixMe: Handle cases individually and apply the proper EAT
                 *        label
                 */
                case MODULE_MEASUREMENT:
                case MODULE_VERSION:
                case MODULE_SIGNER_ID:
                case MODULE_EPOCH:
                case MODULE_TYPE:
                    res = attest_copy_tlv(tlv_len, tlv_ptr,
                                          token_buf_size, token_buf);
                    if (res != 0) {
                        return PSA_ATTEST_ERR_TOKEN_BUFFER_OVERFLOW;
                    }
                    break;
                default:
                    return PSA_ATTEST_ERR_GENERAL;
                }
            }
        } while (found);
    }

    return PSA_ATTEST_ERR_SUCCESS;
}

/*!
 * \brief Static function to add boot seed claim to attestation token.
 *
 * \param[in]  token_buf_size Size of token buffer in bytes
 * \param[out] token_buf      Pointer to buffer which stores the token
 *
 * \return Returns error code as specified in \ref psa_attest_err_t
 */
static enum psa_attest_err_t
attest_add_boot_seed_claim(uint32_t token_buf_size, uint8_t *token_buf,
                            void* boot_seed)
{
    /* FixMe: Enforcement of 4 byte alignment can be removed as soon as memory
     *        type is configured in the MPU to be normal, instead of device,
     *        which prohibits unaligned access.
     */
    __attribute__ ((aligned(4)))
    uint32_t res;
    res = attest_add_tlv(TLV_MINOR_IAS_BOOT_SEED,
                         BOOT_SEED_SIZE,
                         boot_seed,
                         token_buf_size,
                         token_buf);
    if (res != 0) {
        return PSA_ATTEST_ERR_TOKEN_BUFFER_OVERFLOW;
    }

    return PSA_ATTEST_ERR_SUCCESS;
}

/* FixMe: Remove this #if when MPU will be configured properly. Currently
 *        in case of TFM_LVL == 3 unaligned access triggers a usage fault
 *        exception.
 */
#if TFM_LVL == 1
/*!
 * \brief Static function to add instance id claim to attestation token.
 *
 * \param[in]  token_buf_size Size of token buffer in bytes
 * \param[out] token_buf      Pointer to buffer which stores the token
 *
 * \return Returns error code as specified in \ref psa_attest_err_t
 */
static enum psa_attest_err_t
attest_add_instance_id_claim(uint32_t token_buf_size, uint8_t *token_buf,
                            void *instance_id)
{
    /* FixMe: Enforcement of 4 byte alignment can be removed as soon as memory
     *        type is configured in the MPU to be normal, instead of device,
     *        which prohibits unaligned access.
     */
    __attribute__ ((aligned(4)))
    uint32_t res;
    uint32_t size = sizeof(instance_id);

    res = attest_add_tlv(TLV_MINOR_IAS_INSTANCE_ID,
                         size,
                         instance_id,
                         token_buf_size,
                         token_buf);
    if (res != 0) {
        return PSA_ATTEST_ERR_TOKEN_BUFFER_OVERFLOW;
    }

    return PSA_ATTEST_ERR_SUCCESS;
}

/*!
 * \brief Static function to add implementation id claim to attestation token.
 *
 * \param[in]  token_buf_size Size of token buffer in bytes
 * \param[out] token_buf      Pointer to buffer which stores the token
 *
 * \return Returns error code as specified in \ref psa_attest_err_t
 */
static enum psa_attest_err_t
attest_add_implementation_id_claim(uint32_t token_buf_size, uint8_t *token_buf,
                                    void *implementation_id)
{
    /* FixMe: Enforcement of 4 byte alignment can be removed as soon as memory
     *        type is configured in the MPU to be normal, instead of device,
     *        which prohibits unaligned access.
     */
    __attribute__ ((aligned(4)))
    uint32_t res;
    uint32_t size = sizeof(implementation_id);

    res = attest_add_tlv(TLV_MINOR_IAS_IMPLEMENTATION_ID,
                         size,
                         implementation_id,
                         token_buf_size,
                         token_buf);
    if (res != 0) {
        return PSA_ATTEST_ERR_TOKEN_BUFFER_OVERFLOW;
    }

    return PSA_ATTEST_ERR_SUCCESS;
}

/*!
 * \brief Static function to add hardware version claim to attestation token.
 *
 * \param[in]  token_buf_size Size of token buffer in bytes
 * \param[out] token_buf      Pointer to buffer which stores the token
 *
 * \return Returns error code as specified in \ref psa_attest_err_t
 */
static enum psa_attest_err_t
attest_add_hw_version_claim(uint32_t token_buf_size, uint8_t *token_buf,
                            void *hw_version)
{
    /* FixMe: Enforcement of 4 byte alignment can be removed as soon as memory
     *        type is configured in the MPU to be normal, instead of device,
     *        which prohibits unaligned access.
     */
    __attribute__ ((aligned(4)))
    uint32_t res;
    uint32_t size = sizeof(hw_version);

    res = attest_add_tlv(TLV_MINOR_IAS_HW_VERSION,
                         size,
                         hw_version,
                         token_buf_size,
                         token_buf);
    if (res != 0) {
        return PSA_ATTEST_ERR_TOKEN_BUFFER_OVERFLOW;
    }

    return PSA_ATTEST_ERR_SUCCESS;
}
#endif /* TFM_LVL == 1 */

/*!
 * \brief Static function to add version claim to attestation token.
 *
 * \param[in]  token_buf_size Size of token buffer in bytes
 * \param[out] token_buf      Pointer to buffer which stores the token
 *
 * \return Returns error code as specified in \ref psa_attest_err_t
 */
static enum psa_attest_err_t
attest_add_iat_version_claim(uint32_t token_buf_size, uint8_t *token_buf,
                             uint32_t iat_version )
{
    uint32_t res;

    res = attest_add_tlv(TLV_MINOR_IAS_IAT_VERSION,
                         sizeof(uint32_t),
                         (uint8_t *)&iat_version,
                         token_buf_size,
                         token_buf);
    if (res != 0) {
        return PSA_ATTEST_ERR_TOKEN_BUFFER_OVERFLOW;
    }

    return PSA_ATTEST_ERR_SUCCESS;
}

/*!
 * \brief Static function to add caller id claim to attestation token.
 *
 * \param[in]  token_buf_size Size of token buffer in bytes
 * \param[out] token_buf      Pointer to buffer which stores the token
 *
 * \return Returns error code as specified in \ref psa_attest_err_t
 */
static enum psa_attest_err_t
attest_add_caller_id_claim(uint32_t token_buf_size, uint8_t *token_buf,
                           int32_t caller_id)
{
    uint32_t res;

    res = attest_add_tlv(TLV_MINOR_IAS_CALLER_ID,
                         sizeof(int32_t),
                         (uint8_t *)&caller_id,
                         token_buf_size,
                         token_buf);
    if (res != 0) {
        return PSA_ATTEST_ERR_TOKEN_BUFFER_OVERFLOW;
    }

    return PSA_ATTEST_ERR_SUCCESS;
}

/*!
 * \brief Static function to add security lifecycle claim to attestation token.
 *
 * \param[in]  token_buf_size Size of token buffer in bytes
 * \param[out] token_buf      Pointer to buffer which stores the token
 *
 * \return Returns error code as specified in \ref psa_attest_err_t
 */
static enum psa_attest_err_t
attest_add_security_lifecycle_claim(uint32_t token_buf_size,
                                    uint8_t *token_buf,
                                    enum tfm_spm_security_lifecycle_t security_lifecycle)
{
    uint32_t res;

    res = attest_add_tlv(TLV_MINOR_IAS_SECURITY_LIFECYCLE,
                         sizeof(enum tfm_spm_security_lifecycle_t),
                         (uint8_t *)&security_lifecycle,
                         token_buf_size,
                         token_buf);
    if (res != 0) {
        return PSA_ATTEST_ERR_TOKEN_BUFFER_OVERFLOW;
    }

    return PSA_ATTEST_ERR_SUCCESS;
}

/*!
 * \brief Static function to add challenge claim to attestation token.
 *
 * \param[in]  challenge_buf_size Size of challenge object in bytes
 * \param[in]  challenge_buf      Pointer to buffer which stores the challenge
 *                                object
 * \param[in]  token_buf_size     Size of token buffer in bytes
 * \param[out] token_buf          Pointer to buffer which stores the token
 *
 * \return Returns error code as specified in \ref psa_attest_err_t
 */
static enum psa_attest_err_t
attest_add_challenge_claim(uint32_t       challenge_buf_size,
                           const uint8_t *challenge_buf,
                           uint32_t       token_buf_size,
                           uint8_t       *token_buf)
{
    uint32_t res;

    res = attest_add_tlv(TLV_MINOR_IAS_CHALLENGE,
                         challenge_buf_size,
                         challenge_buf,
                         token_buf_size,
                         token_buf);
    if (res != 0) {
        return PSA_ATTEST_ERR_TOKEN_BUFFER_OVERFLOW;
    }

    return PSA_ATTEST_ERR_SUCCESS;
}

/*!
 * \brief Static function to retrieve the constructed attestation token's size.
 *
 * \param[in] token_buf Pointer to buffer which stores the token
 *
 * \return Returns the size of token in bytes
 */
static uint32_t attest_get_token_size(const uint8_t *token_buf)
{
    struct shared_data_tlv_header *tlv_header;

    tlv_header = (struct shared_data_tlv_header *)token_buf;

    return tlv_header->tlv_tot_len;
}

/*!
 * \brief function to verify the input challenge size
 *
 * Only discrete sizes are accepted.
 *
 * \param[in] challenge_size  Size of challenge object in bytes.
 *
 * \retval  PSA_ATTEST_ERR_SUCCESS
 * \retval  PSA_ATTEST_ERR_INVALID_INPUT
 */
enum psa_attest_err_t attest_verify_challenge_size(size_t challenge_size)
{
    switch (challenge_size) {
    /* Intentional fall through */
    case PSA_INITIAL_ATTEST_CHALLENGE_SIZE_32:
    case PSA_INITIAL_ATTEST_CHALLENGE_SIZE_48:
    case PSA_INITIAL_ATTEST_CHALLENGE_SIZE_64:
    case (PSA_INITIAL_ATTEST_CHALLENGE_SIZE_32 + 4): /* Test purpose */
        return PSA_ATTEST_ERR_SUCCESS;
    }

    return PSA_ATTEST_ERR_INVALID_INPUT;
}

/* Initial implementation of attestation service:
 *  - data is TLV encoded
 *  - token is not signed yet
 *  - only fixed set of claims are supported
 *  - external claims are not handled, expect challenge object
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
                              enum tfm_spm_security_lifecycle_t security_lifecycle)
{
    enum psa_attest_err_t attest_err = PSA_ATTEST_ERR_SUCCESS;

    attest_err = attest_init_token(*token_buf_size, token_buf);
    if (attest_err != PSA_ATTEST_ERR_SUCCESS) {
        goto error;
    }

    attest_err = attest_add_sw_module_claims(*token_buf_size, token_buf,
                                             boot_status);
    if (attest_err != PSA_ATTEST_ERR_SUCCESS) {
        goto error;
    }

    attest_err = attest_add_boot_seed_claim(*token_buf_size, token_buf,
                                            boot_seed);
    if (attest_err != PSA_ATTEST_ERR_SUCCESS) {
        goto error;
    }

    attest_err = attest_add_instance_id_claim(*token_buf_size, token_buf,
                                              instance_id);
    if (attest_err != PSA_ATTEST_ERR_SUCCESS) {
        goto error;
    }

    attest_err = attest_add_hw_version_claim(*token_buf_size, token_buf,
                                             hw_version);
    if (attest_err != PSA_ATTEST_ERR_SUCCESS) {
        goto error;
    }

    attest_err = attest_add_implementation_id_claim(*token_buf_size, token_buf,
                                                    implementation_id);
    if (attest_err != PSA_ATTEST_ERR_SUCCESS) {
        goto error;
    }

    attest_err = attest_add_iat_version_claim(*token_buf_size, token_buf,
                                              iat_version);
    if (attest_err != PSA_ATTEST_ERR_SUCCESS) {
        goto error;
    }

    attest_err = attest_add_challenge_claim(challenge_buf_size,
                                            challenge_buf,
                                            *token_buf_size,
                                            token_buf);
    if (attest_err != PSA_ATTEST_ERR_SUCCESS) {
        goto error;
    }

    attest_err = attest_add_caller_id_claim(*token_buf_size, token_buf,
                                            caller_id);
    if (attest_err != PSA_ATTEST_ERR_SUCCESS) {
        goto error;
    }

    attest_err = attest_add_security_lifecycle_claim(*token_buf_size,
                                                     token_buf,
                                                     security_lifecycle);
    if (attest_err != PSA_ATTEST_ERR_SUCCESS) {
        goto error;
    }

     /* FixMe: Token should be signed with attestation key */

    *token_buf_size = attest_get_token_size(token_buf);

error:
    return attest_err;
}

/* Initial implementation, just returns with hard coded value */
enum psa_attest_err_t
initial_attest_get_token_size_impl(uint32_t  challenge_size,
                                   uint32_t *token_buf_size)
{
    enum psa_attest_err_t attest_err = PSA_ATTEST_ERR_SUCCESS;

    attest_err = attest_verify_challenge_size(challenge_size);
    if (attest_err != PSA_ATTEST_ERR_SUCCESS) {
        goto error;
    }

    *token_buf_size = PSA_INITIAL_ATTEST_TOKEN_SIZE;

error:
    return attest_err;
}
