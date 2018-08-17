/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include "psa_initial_attestation_api.h"
#include "attestation.h"
#include "tfm_api.h"
#include "tfm_secure_api.h"
#include "psa_client.h"
#include "bl2/include/tfm_boot_status.h"

#define MAX_BOOT_STATUS 512

uint8_t boot_status[MAX_BOOT_STATUS];

enum psa_attest_err_t attest_init(void)
{
    enum tfm_status_e res;

    res = tfm_core_get_boot_data(TLV_MAJOR_IAS, boot_status, MAX_BOOT_STATUS);

    if (res != TFM_SUCCESS) {
        return PSA_ATTEST_ERR_INIT_FAILED;
    }
    return PSA_ATTEST_ERR_SUCCESS;
}

/* FixMe: Boot seed must provided by platform service and must port per target
 *        platform.
 */
static uint32_t tfm_plat_get_boot_seed(uint8_t *buf, size_t size)
{
    static uint8_t boot_seed[BOOT_SEED_SIZE] = {BOOT_SEED_FOR_TEST};

    if (size < BOOT_SEED_SIZE) {
        return 1;
    }

    memcpy(buf, boot_seed, BOOT_SEED_SIZE);
    return 0;
}

/* FixMe: Device_ID must provided by platform service and must port per target
 *        platform.
 */
static uint32_t tfm_plat_get_device_id(uint8_t *buf, size_t size)
{
    static uint8_t device_id[DEVICE_ID_SIZE] = {DEVICE_ID_FOR_TEST};

    if (size < DEVICE_ID_SIZE) {
        return 1;
    }

    memcpy(buf, device_id, DEVICE_ID_SIZE);
    return 0;
}

static uint32_t attest_get_tlv(uint8_t   minor_type,
                               uint8_t  **tlv_ptr,
                               uint16_t *tlv_len)
{
    struct shared_data_tlv_header *tlv_header;
    struct shared_data_tlv_entry  *tlv_entry;
    uint8_t *tlv_end;
    uint8_t *tlv_curr;
    uint32_t found = 0;

    tlv_header = (struct shared_data_tlv_header *)boot_status;
    if (tlv_header->tlv_magic != SHARED_DATA_TLV_INFO_MAGIC) {
        return 1;
    }

    /* Get the boundaries of TLV section */
    tlv_end  = &boot_status[0] + tlv_header->tlv_tot_len;
    tlv_curr = &boot_status[0] + sizeof(struct shared_data_tlv_header);

    /* Iterates over the TLV section and copy TLVs with requested major
     * type to the provided buffer.
     */
    for(; tlv_curr < tlv_end; tlv_curr += tlv_entry->tlv_len) {
        tlv_entry = (struct shared_data_tlv_entry *)tlv_curr;
        if (tlv_entry->tlv_minor_type == minor_type) {
            *tlv_ptr = (uint8_t *)tlv_entry;
            *tlv_len = tlv_entry ->tlv_len;
            found = 1;
            break;
        }
    }

    if (found != 1) {
        return 1;
    }

    return 0;
}

static uint32_t attest_copy_tlv(uint8_t *token_buf,
                                uint32_t token_buf_size,
                                uint8_t *tlv_ptr,
                                uint16_t tlv_len)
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
    memcpy(next_tlv, tlv_ptr, tlv_len);
    return 0;
}

static uint32_t attest_add_tlv(uint8_t *token_buf,
                               uint32_t token_buf_size,
                               uint8_t  minor_type,
                               uint32_t size,
                               uint8_t *data)
{
    struct shared_data_tlv_header *tlv_header;
    struct shared_data_tlv_entry  *tlv_entry;
    uint8_t *next_tlv = token_buf;

    tlv_header = (struct shared_data_tlv_header *)token_buf;
    if (tlv_header->tlv_magic != SHARED_DATA_TLV_INFO_MAGIC) {
        return 1;
    }

    if (tlv_header->tlv_tot_len + size +
        sizeof(struct shared_data_tlv_entry) > token_buf_size) {
        return 1;
    }

    next_tlv += tlv_header->tlv_tot_len;
    tlv_header->tlv_tot_len += (size + sizeof(struct shared_data_tlv_entry));

    tlv_entry = (struct shared_data_tlv_entry *)next_tlv;
    tlv_entry->tlv_major_type = TLV_MAJOR_IAS;
    tlv_entry->tlv_minor_type = minor_type;
    tlv_entry->tlv_len = size + sizeof(struct shared_data_tlv_entry);

    next_tlv += sizeof(struct shared_data_tlv_entry);
    memcpy(next_tlv, data, size);

    return 0;
}

static enum psa_attest_err_t
attest_init_token(uint8_t *token_buf, uint32_t token_buf_size)
{
    struct shared_data_tlv_header *tlv_header;

    if (sizeof(struct shared_data_tlv_header) > token_buf_size) {
        return PSA_ATTEST_ERR_TOKEN_BUFFER_OVERFLOW;
    }

    tlv_header = (struct shared_data_tlv_header *)token_buf;
    tlv_header->tlv_magic = SHARED_DATA_TLV_INFO_MAGIC;
    tlv_header->tlv_tot_len = sizeof(struct shared_data_tlv_header);

    return PSA_ATTEST_ERR_SUCCESS;
}

static enum psa_attest_err_t
attest_add_s_ns_sha256_claim(uint8_t *token_buf, uint32_t token_buf_size)
{
    uint16_t tlv_len;
    uint8_t *tlv_ptr;
    uint32_t res;

    res = attest_get_tlv(TLV_MINOR_IAS_S_NS_SHA256, &tlv_ptr, &tlv_len);
    if(res != 0) {
        return PSA_ATTEST_ERR_CLAIM_UNAVAILABLE;
    }

    res = attest_copy_tlv(token_buf, token_buf_size, tlv_ptr, tlv_len);
    if(res != 0) {
        return PSA_ATTEST_ERR_TOKEN_BUFFER_OVERFLOW;
    }

    return PSA_ATTEST_ERR_SUCCESS;
}
static enum psa_attest_err_t
attest_add_boot_seed_claim(uint8_t *token_buf, uint32_t token_buf_size)
{
    uint32_t res;
    uint8_t boot_seed[BOOT_SEED_SIZE];

    res = tfm_plat_get_boot_seed(boot_seed, BOOT_SEED_SIZE);
    if(res != 0) {
        return PSA_ATTEST_ERR_CLAIM_UNAVAILABLE;
    }

    res = attest_add_tlv(token_buf,
                         token_buf_size,
                         TLV_MINOR_IAS_BOOT_SEED,
                         BOOT_SEED_SIZE,
                         boot_seed);
    if(res != 0) {
        return PSA_ATTEST_ERR_TOKEN_BUFFER_OVERFLOW;
    }

    return PSA_ATTEST_ERR_SUCCESS;
}

static enum psa_attest_err_t
attest_add_device_id_claim(uint8_t *token_buf, uint32_t token_buf_size)
{
    uint32_t res;
    uint8_t device_id[DEVICE_ID_SIZE];

    res = tfm_plat_get_device_id(device_id, DEVICE_ID_SIZE);
    if(res != 0) {
        return PSA_ATTEST_ERR_CLAIM_UNAVAILABLE;
    }

    res = attest_add_tlv(token_buf,
                         token_buf_size,
                         TLV_MINOR_IAS_DEVICE_ID,
                         DEVICE_ID_SIZE,
                         device_id);
    if(res != 0) {
        return PSA_ATTEST_ERR_TOKEN_BUFFER_OVERFLOW;
    }

    return PSA_ATTEST_ERR_SUCCESS;
}

static enum psa_attest_err_t
attest_add_caller_id_claim(uint8_t *token_buf, uint32_t token_buf_size)
{
    uint32_t res;
    int32_t  caller_id;

    res = tfm_core_get_caller_client_id(&caller_id);
    if(res != 0) {
        return PSA_ATTEST_ERR_CLAIM_UNAVAILABLE;
    }

    res = attest_add_tlv(token_buf,
                         token_buf_size,
                         TLV_MINOR_IAS_CALLER_ID,
                         sizeof(int32_t),
                         (uint8_t *)&caller_id);
    if(res != 0) {
        return PSA_ATTEST_ERR_TOKEN_BUFFER_OVERFLOW;
    }

    return PSA_ATTEST_ERR_SUCCESS;
}

static enum psa_attest_err_t
attest_add_challenge_claim(uint8_t *token_buf, uint32_t token_buf_size,
                           uint8_t *challenge_buf, uint32_t challenge_size)
{
    uint32_t res;

    if (challenge_size == 0) {
       return PSA_ATTEST_ERR_INVALID_INPUT;
    }
    res = attest_add_tlv(token_buf,
                         token_buf_size,
                         TLV_MINOR_IAS_CHALLENGE,
                         challenge_size,
                         challenge_buf);
    if(res != 0) {
        return PSA_ATTEST_ERR_TOKEN_BUFFER_OVERFLOW;
    }

    return PSA_ATTEST_ERR_SUCCESS;
}

uint32_t attest_get_token_size(uint8_t *token_buf)
{
    struct shared_data_tlv_header *tlv_header;
    tlv_header = (struct shared_data_tlv_header *)token_buf;

    return tlv_header->tlv_tot_len;
}

/* Initial implementation of attestation service:
 *  - data is TLV encoded
 *  - token is not signed yet
 *  - only fixed set of claims are supported
 *  - external claims are not handled, expect challenge object
 */
enum psa_attest_err_t
initial_attest_get_token(psa_invec  *in_vec,  uint32_t num_invec,
                         psa_outvec *out_vec, uint32_t num_outvec)
{
    enum tfm_status_e res2;
    enum psa_attest_err_t res = PSA_ATTEST_ERR_SUCCESS;

    size_t  *token_buf_size = &(out_vec[0].len);
    uint8_t *token_buf      = (uint8_t *)out_vec[0].base;

    res2 = tfm_core_memory_permission_check((void *)in_vec[0].base,
                                            PSA_INITIAL_ATTEST_CHALLENGE_SIZE,
                                            TFM_MEMORY_ACCESS_RO);
    if (res2 != TFM_SUCCESS) {
        res =  PSA_ATTEST_ERR_INVALID_INPUT;
        goto error;
    }

    res2 = tfm_core_memory_permission_check(token_buf,
                                            *token_buf_size,
                                            TFM_MEMORY_ACCESS_RW);
    if (res2 != TFM_SUCCESS) {
        res =  PSA_ATTEST_ERR_INVALID_INPUT;
        goto error;
    }

    res = attest_init_token(token_buf, *token_buf_size);
    if (res != PSA_ATTEST_ERR_SUCCESS) {
        goto error;
    }

    res = attest_add_s_ns_sha256_claim(token_buf, *token_buf_size);
    if (res != PSA_ATTEST_ERR_SUCCESS) {
        goto error;
    }

    res = attest_add_boot_seed_claim(token_buf, *token_buf_size);
    if (res != PSA_ATTEST_ERR_SUCCESS) {
        goto error;
    }

    res = attest_add_device_id_claim(token_buf, *token_buf_size);
    if (res != PSA_ATTEST_ERR_SUCCESS) {
        goto error;
    }

    res = attest_add_challenge_claim(token_buf, *token_buf_size,
                                     (uint8_t *)in_vec[0].base, in_vec[0].len);
    if (res != PSA_ATTEST_ERR_SUCCESS) {
        goto error;
    }

    res = attest_add_caller_id_claim(token_buf, *token_buf_size);
    if (res != PSA_ATTEST_ERR_SUCCESS) {
        goto error;
    }
     /* FixMe: Token should be signed with attestation key */

    *token_buf_size = attest_get_token_size(token_buf);

error:
    return res;
}
