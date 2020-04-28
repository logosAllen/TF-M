/*
 * Copyright (c) 2017-2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __TFM_NS_INTERFACE_H__
#define __TFM_NS_INTERFACE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "tfm_api.h"

#define IOVEC_LEN(arr) (sizeof(arr)/sizeof((arr)[0]))

#ifndef TFM_PSA_API
#include "tfm_veneers.h"
/* used for ns API dispatching */
#define API_DISPATCH(sfn_id)                                      \
    tfm_ns_sfc_dispatch(sfn_id,                                   \
        in_vec, IOVEC_LEN(in_vec),                                \
        out_vec, IOVEC_LEN(out_vec))

#define API_DISPATCH_NO_INVEC(sfn_id)                             \
    tfm_ns_sfc_dispatch(sfn_id,                                   \
        NULL, 0,                                                  \
        out_vec, IOVEC_LEN(out_vec))

#define API_DISPATCH_NO_OUTVEC(sfn_id)                            \
    tfm_ns_sfc_dispatch(sfn_id,                                   \
        in_vec, IOVEC_LEN(in_vec),                                \
        NULL, 0)
#endif /* !defined(TFM_PSA_API) */

typedef int32_t (*veneer_fn) (uint32_t arg0, uint32_t arg1,
                              uint32_t arg2, uint32_t arg3);

#ifndef TFM_PSA_API
/**
 * \brief NS interface, veneer function dispatcher for secure functions
 *
 * \details This function packages the in/out parameters, and implements
 *          the dispatching mechanism for the desired veneer function,
 *          to be called with the parameters described from arg0 to arg3.
 *
 * \param[in] index         Index of the requested secure functon from table.
 * \param[in] in_vec        Array of input \ref psa_invec structures.
 * \param[in] in_len        Number of input \ref psa_invec structures.
 * \param[in/out] out_vec   Array of output \ref psa_outvec structures.
 * \param[in] out_len       Number of output \ref psa_outvec structures.
 *
 * \return Returns the same return value of the requested secure function
 */
int32_t tfm_ns_sfc_dispatch(enum veneer_func_index_e index,
                            psa_invec *in_vec, uint32_t in_len,
                            psa_outvec *out_vec, uint32_t out_len);
#endif /* !defined(TFM_PSA_API) */

/**
 * \brief NS interface, veneer function dispatcher for PSA API
 *
 * \details This function implements the dispatching mechanism for the
 *          desired veneer function, to be called with the parameters
 *          described from arg0 to arg3.
 *
 * \param[in] fn   Function pointer to the veneer function desired
 * \param[in] arg0 Argument 0
 * \param[in] arg1 Argument 1
 * \param[in] arg2 Argument 2
 * \param[in] arg3 Argument 3
 *
 * \return Returns the same return value of the requested veneer function
 */
int32_t tfm_ns_interface_dispatch(veneer_fn fn,
                                  uint32_t arg0, uint32_t arg1,
                                  uint32_t arg2, uint32_t arg3);

/**
 * \brief NS interface, Initialise the NS interface
 *
 * \details This function needs to be called from the NS world to
 *          properly initialise the NS interface towards TF-M. This
 *          function will initialise all the objects required for
 *          runtime dispatching of TF-M requests to services
 *
 * \return  A value according to \ref enum tfm_status_e
 */
enum tfm_status_e tfm_ns_interface_init(void);
#ifdef __cplusplus
}
#endif

#endif /* __TFM_NS_INTERFACE_H__ */
