/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __MEASURED_BOOT_REQ_MNGR_H__
#define __MEASURED_BOOT_REQ_MNGR_H__

#include "psa/client.h"
#include "tfm_measured_boot_api.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief Handles the extend request.
 *
 * \param[in]  in_vec  Pointer to the input vector which contains the input
 *                     parameters.
 * \param[in]  in_len  Number of input parameters in the input vector.
 * \param[out] out_vec Pointer to the output vector which contains the output
 *                     parameters.
 * \param[in]  out_len Number of output parameters in the output vector.
 *
 * \return A status indicating the success/failure of the operation as specified
 *         in \ref psa_status_t
 */
psa_status_t measured_boot_extend_measurement_req(psa_invec *in_vec,
                                                  size_t in_len,
                                                  psa_outvec *out_vec,
                                                  size_t out_len);

/**
 * \brief Handles the read request.
 *
 * \param[in]  in_vec  Pointer to the input vector which contains the input
 *                     parameters.
 * \param[in]  in_len  Number of input parameters in the input vector.
 * \param[out] out_vec Pointer to the output vector which contains the output
 *                     parameters.
 * \param[in]  out_len Number of output parameters in the output vector.
 *
 * \return A status indicating the success/failure of the operation as specified
 *         in \ref psa_status_t
 */
psa_status_t measured_boot_read_measurements_req(psa_invec *in_vec,
                                                 size_t in_len,
                                                 psa_outvec *out_vec,
                                                 size_t out_len);

/*!
 * \brief Initialise the measured boot service during the TF-M boot up
 *        process.
 *
 * \return Returns PSA_SUCCESS if init has been completed,
 *         otherwise error as specified in \ref psa_status_t
 */
psa_status_t tfm_measured_boot_init(void);

#ifdef __cplusplus
}
#endif

#endif /* __MEASURED_BOOT_REQ_MNGR_H__ */
