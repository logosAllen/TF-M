/*
 * Copyright (c) 2017-2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_PLAT_DEFS_H__
#define __TFM_PLAT_DEFS_H__
/**
 * \note The interfaces defined in this file must be implemented for each
 *       target.
 */

#include <stdint.h>
#include <limits.h>

#ifdef TFM_UNIQUE_ERROR_CODES
#include "error_codes_mapping.h"
#else
#define TFM_PLAT_ERROR_BASE 0x1u
#endif /* TFM_UNIQUE_ERROR_CODES */

enum tfm_plat_err_t {
    TFM_PLAT_ERR_SUCCESS = 0,
    TFM_PLAT_ERR_OTP_EMULATION_UNSUPPORTED = TFM_PLAT_ERROR_BASE,
    TFM_PLAT_ERR_OTP_READ_UNSUPPORTED,
    TFM_PLAT_ERR_OTP_READ_ENCRYPTED_UNSUPPORTED,
    TFM_PLAT_ERR_OTP_READ_ENCRYPTED_INVALID_INPUT,
    TFM_PLAT_ERR_OTP_WRITE_INVALID_INPUT,
    TFM_PLAT_ERR_OTP_WRITE_ENCRYPTED_INVALID_INPUT,
    TFM_PLAT_ERR_OTP_READ_LCS_INVALID_INPUT,
    TFM_PLAT_ERR_OTP_WRITE_LCS_INVALID_INPUT,
    TFM_PLAT_ERR_OTP_WRITE_LCS_SYSTEM_ERR,
    TFM_PLAT_ERR_OTP_INIT_SYSTEM_ERR,
    TFM_PLAT_ERR_PLAT_OTP_READ_INVALID_INPUT,
    TFM_PLAT_ERR_PLAT_OTP_READ_UNSUPPORTED,
    TFM_PLAT_ERR_PLAT_OTP_READ_MFG_DATA_UNSUPPORTED,
    TFM_PLAT_ERR_PLAT_OTP_WRITE_INVALID_INPUT,
    TFM_PLAT_ERR_PLAT_OTP_WRITE_UNSUPPORTED,
    TFM_PLAT_ERR_PLAT_OTP_GET_SIZE_INVALID_INPUT,
    TFM_PLAT_ERR_PLAT_OTP_GET_SIZE_UNSUPPORTED,
    /* RSE BL1 provisioning error codes */
    TFM_PLAT_ERR_BL1_PROVISIONING_INVALID_TP_MODE,
    /* RSE key derivation error codes */
    TFM_PLAT_ERR_KEY_DERIVATION_BOOT_STATE_BUFFER_TOO_SMALL,
    TFM_PLAT_ERR_KEY_DERIVATION_INVALID_TP_MODE,
    /* RSE NV counters */
    TFM_PLAT_ERR_READ_OTP_COUNTER_SYSTEM_ERR,
    TFM_PLAT_ERR_READ_NV_COUNTER_INVALID_COUNTER_SIZE,
    TFM_PLAT_ERR_READ_NV_COUNTER_UNSUPPORTED,
    TFM_PLAT_ERR_SET_OTP_COUNTER_MAX_VALUE,
    TFM_PLAT_ERR_SET_NV_COUNTER_UNSUPPORTED,
    TFM_PLAT_ERR_ICREMENT_NV_COUNTER_MAX_VALUE,
    /* RSE GPT parser error codes */
    TFM_PLAT_ERR_GPT_STRNCMP_INVALID_INPUT,
    TFM_PLAT_ERR_GPT_STRNCMP_COMPARISON_FAILED,
    TFM_PLAT_ERR_GPT_HEADER_INVALID_SIZE,
    TFM_PLAT_ERR_GPT_HEADER_INVALID_READ,
    TFM_PLAT_ERR_GPT_HEADER_INVALID_SIGNATURE,
    TFM_PLAT_ERR_GPT_ENTRY_INVALID_SIZE,
    TFM_PLAT_ERR_GPT_ENTRY_OVERFLOW,
    TFM_PLAT_ERR_GPT_ENTRY_INVALID_READ,
    TFM_PLAT_ERR_GPT_ENTRY_NOT_FOUND,
    /* RSE FIP parser error codes */
    TFM_PLAT_ERR_FIP_TOC_HEADER_INVALID_READ,
    TFM_PLAT_ERR_FIP_TOC_HEADER_INVALID_NAME,
    TFM_PLAT_ERR_FIP_TOC_ENTRY_OVERFLOW,
    TFM_PLAT_ERR_FIP_TOC_ENTRY_INVALID_READ,
    TFM_PLAT_ERR_FIP_TOC_ENTRY_INVALID_SIZE,
    TFM_PLAT_ERR_GPT_TOC_ENTRY_NOT_FOUND,
    /* Generic errors */
    TFM_PLAT_ERR_SYSTEM_ERR,
    TFM_PLAT_ERR_MAX_VALUE,
    TFM_PLAT_ERR_INVALID_INPUT,
    TFM_PLAT_ERR_UNSUPPORTED,
    TFM_PLAT_ERR_NOT_PERMITTED,
    /* Following entry is only to ensure the error code of int size */
    TFM_PLAT_ERR_FORCE_INT_SIZE = UINT_MAX
};

#if defined(TFM_ISOLATION_LEVEL) && (TFM_ISOLATION_LEVEL != 1)

/*!
 * \def TFM_LINK_SET_RO_IN_PARTITION_SECTION(TFM_PARTITION_NAME)
 *
 * \brief This macro provides a mechanism to place a function code or a data
 *        variable in the code section (e.g. RO) of a specific secure partition
 *        at linker time.
 *
 * \param[in] TFM_PARTITION_NAME  TF-M partition name assigned in the manifest
 *                                file "name" field.
 * \param[in] TFM_PARTITION_TYPE  TF-M partition type assigned in the manifest
 *                                file "type" field.
 */
#define TFM_LINK_SET_RO_IN_PARTITION_SECTION(TFM_PARTITION_NAME, \
                                             TFM_PARTITION_TYPE) \
    __attribute__((section(TFM_PARTITION_NAME "_" TFM_PARTITION_TYPE "_ATTR_FN")))

/*!
 * \def TFM_LINK_SET_RW_IN_PARTITION_SECTION(TFM_PARTITION_NAME)
 *
 * \brief This macro provides a mechanism to place data variables in the RW data
 *        section of a specific secure partition at linker time.
 *
 * \param[in] TFM_PARTITION_NAME  TF-M partition name assigned in the manifest
 *                                file "name" field.
 * \param[in] TFM_PARTITION_TYPE  TF-M partition type assigned in the manifest
 *                                file "type" field.
 */
#define TFM_LINK_SET_RW_IN_PARTITION_SECTION(TFM_PARTITION_NAME, \
                                             TFM_PARTITION_TYPE) \
    __attribute__((section(TFM_PARTITION_NAME "_" TFM_PARTITION_TYPE "_ATTR_RW")))

/*!
 * \def TFM_LINK_SET_ZI_IN_PARTITION_SECTION(TFM_PARTITION_NAME)
 *
 * \brief This macro provides a mechanism to place data variables in the ZI data
 *        section of a specific secure partition at linker time.
 *
 * \param[in] TFM_PARTITION_NAME  TF-M partition name assigned in the manifest
 *                                file "name" field.
 * \param[in] TFM_PARTITION_TYPE  TF-M partition type assigned in the manifest
 *                                file "type" field.
 */
#define TFM_LINK_SET_ZI_IN_PARTITION_SECTION(TFM_PARTITION_NAME, \
                                             TFM_PARTITION_TYPE) \
    __attribute__((section(TFM_PARTITION_NAME "_" TFM_PARTITION_TYPE "_ATTR_ZI")))
#else
#define TFM_LINK_SET_RO_IN_PARTITION_SECTION(TFM_PARTITION_NAME, TFM_PARTITION_TYPE)
#define TFM_LINK_SET_RW_IN_PARTITION_SECTION(TFM_PARTITION_NAME, TFM_PARTITION_TYPE)
#define TFM_LINK_SET_ZI_IN_PARTITION_SECTION(TFM_PARTITION_NAME, TFM_PARTITION_TYPE)
#endif
#endif /* __TFM_PLAT_DEFS_H__ */
