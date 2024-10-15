/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_plat_otp.h"
#include "rse_provisioning_values.h"
#include "device_definition.h"
#include "rse_otp_dev.h"
#include "region_defs.h"
#include "cc3xx_drv.h"
#include "tfm_log.h"

#ifndef RSE_COMBINED_PROVISIONING_BUNDLES
static const struct rse_cm_provisioning_values_t *values =
    (const struct rse_cm_provisioning_values_t *)PROVISIONING_BUNDLE_VALUES_START;

/* This is a stub to make the linker happy */
void __Vectors(){}
#else

static const struct rse_cm_provisioning_values_t *values =
    &((const struct rse_combined_provisioning_values_t *)PROVISIONING_BUNDLE_VALUES_START)->cm;
#endif

static uint32_t calc_uint32_zero_count(uint32_t val)
{
    uint32_t zero_bits = 0;

    for (uint32_t bit_index = 0; bit_index < sizeof(uint32_t) * 8; bit_index++) {
        zero_bits += 1 - ((val >> bit_index) & 1);
    }

    return zero_bits;
}

/* static enum tfm_plat_err_t provision_or_generate_key(enum tfm_otp_element_id_t otp_id, */
/*                                                      uint32_t key, size_t key_size) */
/* { */
/*     uint8_t generated_key_buf[key_size]; */

/*     err = tfm_plat_otp_write(PLAT_OTP_ID_CM_PROVISIONING_KEY, */
/*                              sizeof(values->kp_cm), */
/*                              values->kp_cm); */
/* } */

#ifndef RSE_COMBINED_PROVISIONING_BUNDLES
__attribute__((section("DO_PROVISION"))) enum tfm_plat_err_t do_provision(void) {
#else
enum tfm_plat_err_t do_cm_provision(void) {
#endif
    enum tfm_plat_err_t err;
    uint32_t new_lcs;
    uint8_t generated_key_buf[32];
    enum lcm_error_t lcm_err;
    cc3xx_err_t cc_err;

    INFO("Provisioning GUK\n");
    err = tfm_plat_otp_write(PLAT_OTP_ID_GUK,
                             sizeof(values->guk),
                             values->guk);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    INFO("Provisioning KP_CM\n");
    err = tfm_plat_otp_write(PLAT_OTP_ID_CM_PROVISIONING_KEY,
                             sizeof(values->kp_cm),
                             values->kp_cm);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }


    INFO("Provisioning KCE_CM\n");
    err = tfm_plat_otp_write(PLAT_OTP_ID_CM_CODE_ENCRYPTION_KEY,
                             sizeof(values->kce_cm),
                             values->kce_cm);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    INFO("Provisioning DMA ICS\n");
    err = tfm_plat_otp_write(PLAT_OTP_ID_DMA_ICS,
                             values->otp_dma_ics_size,
                             (uint8_t*)&values->otp_dma_ics);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    /* The OTP system hasn't got the area_infos set up yet, so this has to
     * bypass the OTP HAL and directly use the LCM.
     */

    INFO("Writing CM area info\n");
    lcm_err = lcm_otp_write(&LCM_DEV_S,
                            offsetof(struct rse_otp_header_area_t, cm_area_info),
                            sizeof(values->cm_area_info),
                            (uint8_t *)&values->cm_area_info.raw_data);
    if (lcm_err != LCM_ERROR_NONE) {
        return (enum tfm_plat_err_t)lcm_err;
    }

    INFO("Writing BL1_2 area info\n");
    lcm_err = lcm_otp_write(&LCM_DEV_S,
                            offsetof(struct rse_otp_header_area_t, bl1_2_area_info),
                            sizeof(values->bl1_2_area_info),
                            (uint8_t *)&values->bl1_2_area_info);
    if (lcm_err != LCM_ERROR_NONE) {
        return (enum tfm_plat_err_t)lcm_err;
    }

    INFO("Writing SOC area info\n");
    struct rse_otp_area_info_t soc_area_info = {
        .offset = RSE_OTP_SIZE - sizeof(struct rse_otp_soc_area_t),
        .size = sizeof(struct rse_otp_soc_area_t)
    };
    lcm_err = lcm_otp_write(&LCM_DEV_S,
                            offsetof(struct rse_otp_header_area_t, soc_area_info),
                            sizeof(soc_area_info),
                            (uint8_t *)&soc_area_info);
    if (lcm_err != LCM_ERROR_NONE) {
        return (enum tfm_plat_err_t)lcm_err;
    }

#ifndef OTP_CONFIG_DM_SETS_DM_AND_DYNAMIC_AREA_SIZE
    INFO("Writing DM area info\n");
    lcm_err = lcm_otp_write(&LCM_DEV_S,
                            offsetof(struct rse_otp_header_area_t, dm_area_info),
                            sizeof(values->dm_area_info),
                            (uint8_t *)&values->dm_area_info);
    if (lcm_err != LCM_ERROR_NONE) {
        return (enum tfm_plat_err_t)lcm_err;
    }

    INFO("Writing dynamic area info\n");
    lcm_err = lcm_otp_write(&LCM_DEV_S,
                            offsetof(struct rse_otp_header_area_t, dynamic_area_info),
                            sizeof(values->dynamic_area_info),
                            (uint8_t *)&values->dynamic_area_info);
    if (lcm_err != LCM_ERROR_NONE) {
        return (enum tfm_plat_err_t)lcm_err;
    }
#endif /* OTP_CONFIG_DM_SETS_DM_AND_DYNAMIC_AREA_SIZE */

    INFO("Writing CM provisioning values\n");
    lcm_err = lcm_otp_write(&LCM_DEV_S, values->cm_area_info.offset,
                            sizeof(values->cm), (uint8_t *)(&values->cm));
    if (lcm_err != LCM_ERROR_NONE) {
        return (enum tfm_plat_err_t)lcm_err;
    }

    INFO("Writing BL1_2 provisioning values\n");
    lcm_err = lcm_otp_write(&LCM_DEV_S, values->bl1_2_area_info.offset,
                            sizeof(values->bl1_2), (uint8_t *)(&values->bl1_2));
    if (lcm_err != LCM_ERROR_NONE) {
        return (enum tfm_plat_err_t)lcm_err;
    }

    cc_err = cc3xx_lowlevel_rng_get_random(generated_key_buf,
                                      sizeof(generated_key_buf),
                                      CC3XX_RNG_CRYPTOGRAPHICALLY_SECURE);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    INFO("Provisioning HUK\n");
    err = tfm_plat_otp_write(PLAT_OTP_ID_HUK,
                             sizeof(generated_key_buf), generated_key_buf);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    INFO("Transitioning to DM LCS\n");
    new_lcs = PLAT_OTP_LCS_PSA_ROT_PROVISIONING;
    err = tfm_plat_otp_write(PLAT_OTP_ID_LCS, sizeof(new_lcs),
                             (uint8_t*)&new_lcs);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    return err;
}
