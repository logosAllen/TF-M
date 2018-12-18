//
//  t_cose_sign1_verify.h
/*
 *  t_cose_common.h
 *
 * Copyright 2019, Laurence Lundblade
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * See BSD-3-Clause license in README.mdE.
 */


#ifndef __T_COSE_SIGN1_VERIFY_H__
#define __T_COSE_SIGN1_VERIFY_H__

#include <stdint.h>
#include "useful_buf.h"
#include "t_cose_common.h"

/*

 T H E  C O M M E N T S

 in this file are truthful, but not expansive,
 complete of formatted yet...

 */


enum t_cose_err_t  t_cose_sign1_verify(int32_t key_select,
                                       struct useful_buf_c sign1,
                                       struct useful_buf_c *payload);


#endif /* __T_COSE_SIGN1_VERIFY_H__ */
