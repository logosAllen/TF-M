/*
 * t_cose_encode_paramters.h
 *
 * Copyright (c) 2018-2019, Laurence Lundblade. All rights reserved.
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * See BSD-3-Clause license in README.md
 */

#ifndef __T_COSE_ENCODE_PARAMETERS_H__
#define __T_COSE_ENCODE_PARAMETERS_H__

#include "t_cose_sign.h"
#include "qcbor.h"
#include "t_cose_standard_constants.h"
#include "t_cose_util.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \file t_cose_encode_parameters.h
 *
 * \brief This declares the common encoding of COSE Header parameters.
 */


/**
 * \brief  Output first part and parameters for a COSE message.
 *
 * \param[in] context          The t_cose signing context.
 * \param[in] cbor_encode_ctx  Encoding context to output to.
 *
 * This is the common process of encoding the Header and parameters in
 * a COSE message.
 *
 * When this is called, the opening parts of the COSE message
 * are output to the \c cbor_encode_ctx.
 *
 * After this is called, the CBOR-formatted payload must be written to
 * the \c cbor_encode_ctx by calling all the various
 * \c QCBOREncode_AddXxx calls. It can be as simple or complex as needed.
 */
enum t_cose_err_t
t_cose_encode_parameters(struct t_cose_sign_ctx *me,
                         QCBOREncodeContext     *cbor_encode_ctx);

#ifdef __cplusplus
}
#endif

#endif /* __T_COSE_ENCODE_PARAMETERS_H__ */
