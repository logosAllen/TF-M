/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cmsis_compiler.h"

#define FLASH_NV_COUNTER_AM 3

__PACKED_STRUCT flash_otp_nv_counters_region_t {
    uint32_t init_value;

#ifdef PLATFORM_DEFAULT_OTP
    __PACKED_STRUCT {
        uint8_t huk[32];
        uint8_t iak[32];
        uint8_t iak_len[4];
        uint8_t iak_type[4];
        uint8_t iak_id[32];

        uint8_t boot_seed[32];
        uint8_t lcs[4];
        uint8_t implementation_id[32];
        uint8_t hw_version[18];
        uint8_t verification_service_url[32];
        uint8_t profile_definition[32];

        uint8_t bl2_rotpk_0[32];
        uint8_t bl2_rotpk_1[32];

        uint8_t bl2_nv_counter_0[64];
        uint8_t bl2_nv_counter_1[64];

    #if MCUBOOT_IMAGE_NUMBER >= 3
        uint8_t bl2_nv_counter_2[64];
        uint8_t bl2_rotpk_2[32];
    #endif /* MCUBOOT_IMAGE_NUMBER >= 3 */
    #if MCUBOOT_IMAGE_NUMBER >= 4
        uint8_t bl2_nv_counter_3[64];
        uint8_t bl2_rotpk_3[32];
    #endif /* MCUBOOT_IMAGE_NUMBER >= 4 */

        uint8_t entropy_seed[64];
    } flash_otp_layout;
#endif /* PLATFORM_DEFAULT_OTP */

#ifdef PLATFORM_DEFAULT_NV_COUNTERS
    __PACKED_STRUCT {
        uint32_t nv_counters[FLASH_NV_COUNTER_AM];
    } flash_nv_counters_layout;
#endif /* PLATFORM_DEFAULT_NV_COUNTERS */

    /* Must be last item, so that it can be written separately after the main
     * write operation has succeeded
     */
    uint32_t is_valid;
};

/**
 * \brief                               Initialise the OTP / NV counter flash
 *                                      area.
 *
 * \return                              TFM_PLAT_ERR_SUCCESS if the
 *                                      initialization succeeds, otherwise
 *                                      TFM_PLAT_ERR_SYSTEM_ERR
 */
enum tfm_plat_err_t init_otp_nv_counters_flash(void);

/**
 * \brief                               Reads the entire OTP / NV counter area
 *                                      into the given struct.
 *
 * \param[out] values                   struct to read the data into.
 *
 *
 * \retval TFM_PLAT_ERR_SUCCESS         The data is read successfully.
 * \retval TFM_PLAT_ERR_INVALID_INPUT   An input parameter has an invalid value.
 * \retval TFM_PLAT_ERR_SYSTEM_ERR      An unspecified error occurred.
 */
enum tfm_plat_err_t read_otp_nv_counters_flash(struct flash_otp_nv_counters_region_t *values);

/**
 * \brief                               Write the data from the given struct
 *                                      into the OTP / NV counter area.
 *
 * \param[out] values                   struct to read the data from.
 *
 *
 * \retval TFM_PLAT_ERR_SUCCESS         The data is written successfully.
 * \retval TFM_PLAT_ERR_INVALID_INPUT   An input parameter has an invalid value.
 * \retval TFM_PLAT_ERR_SYSTEM_ERR      An unspecified error occurred.
 */
enum tfm_plat_err_t write_otp_nv_counters_flash(struct flash_otp_nv_counters_region_t *values);
