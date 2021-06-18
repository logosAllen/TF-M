/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_PLAT_OTP_H__
#define __TFM_PLAT_OTP_H__

#include <stdint.h>
#include <stddef.h>
#include "tfm_plat_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    PLAT_OTP_ID_HUK = 0,
    PLAT_OTP_ID_IAK,
    PLAT_OTP_ID_IAK_LEN,
    PLAT_OTP_ID_IAK_TYPE,
    PLAT_OTP_ID_IAK_ID,

    PLAT_OTP_ID_BOOT_SEED,
    PLAT_OTP_ID_LCS,
    PLAT_OTP_ID_IMPLEMENTATION_ID,
    PLAT_OTP_ID_HW_VERSION,
    PLAT_OTP_ID_VERIFICATION_SERVICE_URL,
    PLAT_OTP_ID_PROFILE_DEFINITION,

    PLAT_OTP_ID_BL2_ROTPK_0,
    PLAT_OTP_ID_BL2_ROTPK_1,
    PLAT_OTP_ID_BL2_ROTPK_2,
    PLAT_OTP_ID_BL2_ROTPK_3,

    PLAT_OTP_ID_NV_COUNTER_BL2_0,
    PLAT_OTP_ID_NV_COUNTER_BL2_1,
    PLAT_OTP_ID_NV_COUNTER_BL2_2,
    PLAT_OTP_ID_NV_COUNTER_BL2_3,

    PLAT_OTP_ID_ENTROPY_SEED,

    PLAT_OTP_ID_MAX,
    PLAT_OTP_ID_BOUNDARY = UINT32_MAX,
} tfm_otp_element_id_t;

/**
 * \brief Initialises OTP storage.
 *
 * \return  TFM_PLAT_ERR_SUCCESS if the initialization succeeds, otherwise
 *          TFM_PLAT_ERR_SYSTEM_ERR
 */
enum tfm_plat_err_t tfm_plat_otp_init(void);

/**
 * \brief Reads the given OTP element.
 *
 * \param[in]  id          ID of the element to read.
 * \param[in]  out_len     Size of the buffer to read the element into bytes.
 * \param[out] out         Buffer to read the element into.
 *
 *
 * \retval TFM_PLAT_ERR_SUCCESS         The element is read successfully.
 * \retval TFM_PLAT_ERR_UNSUPPORTED     The given element has not been
 *                                      instanciated in OTP memory by this
 *                                      particular platform.
 * \retval TFM_PLAT_ERR_SYSTEM_ERR      An unspecified error occurred.
 */
enum tfm_plat_err_t tfm_plat_otp_read(tfm_otp_element_id_t id, size_t out_len,
                                      uint8_t *out);

/**
 * \brief Writes the specified bytes to the given OTP element.
 *
 * \param[in]  id          ID of the element to write.
 * \param[in]  in_len      Size of the buffer to write to the element in bytes.
 * \param[in]  in          Pointer to the buffer to write to the element.
 *
 * \retval TFM_PLAT_ERR_SUCCESS         The OTP is written successfully
 * \retval TFM_PLAT_ERR_UNSUPPORTED     The given element has not been
 *                                      instanciated in OTP memory by this
 *                                      particular platform.
 * \retval TFM_PLAT_ERR_SYSTEM_ERR      An unspecified error occurred.
 */
enum tfm_plat_err_t tfm_plat_otp_write(tfm_otp_element_id_t id,
                                       size_t in_len, const uint8_t *in);

/**
 * \brief Returns the size of a given OTP element.
 *
 * \param[in]  id          ID of the element.
 * \param[out] size        Size of the element.
 *
 * \retval TFM_PLAT_ERR_SUCCESS         The size is return successfully.
 * \retval TFM_PLAT_ERR_UNSUPPORTED     The given element has not been
 *                                      instanciated in OTP memory by this
 *                                      particular platform.
 * \retval TFM_PLAT_ERR_SYSTEM_ERR      An unspecified error occurred.
 */
enum tfm_plat_err_t tfm_plat_otp_get_size(tfm_otp_element_id_t id,
                                          size_t *size);

#ifdef __cplusplus
}
#endif

#endif /* __TFM_PLAT_OTP_H__ */
