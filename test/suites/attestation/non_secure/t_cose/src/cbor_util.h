/*
 * cbor_util.h
 *
 * Copyright (c) 2019, Laurence Lundblade. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * See BSD-3-Clause license in README.md
 */

#ifndef __CBOR_UTILS_H__
#define __CBOR_UTILS_H__


#include "qcbor.h"
#include "useful_buf.h"
/* For error codes. TODO: stop using attest_token error codes
  so this is a more general cbor util */
#include "attest_token.h"



/*
 TODO:

 The comments and documentation in this file
 are truthful, but not complete.

 They will be completed relatively soon, but
 it takes time to write them, check that they
 render correct in Doxygen, spell and grammar
 check them in Word and format them with
 the leading "*", line up parameter columns,
 wrap to 80 colums in a pretty way.

 The code is checked in in this incomplete
 state to meet deadlines and facilitate
 code reviews.

 So review the code, not the formatting
 and comments.
 */



/**
 Descriptor for labeled item to be searched for */
struct cbor_util_items_to_get_t {
    /** The integer label to seach for. List terminated
     by label 0. */
    int64_t   label;
    /** Where found item is returned. Item.uDataType
     is QCBOR_TYPE_NONE if not found */
    QCBORItem item;
};



QCBORError
cbor_util_consume_map_or_array(QCBORDecodeContext *decode_context,
                               int nesting_level,
                               int *next_nest_level);


enum attest_token_err_t
cbor_util_get_items_in_map(QCBORDecodeContext *decode_context,
                           struct cbor_util_items_to_get_t *items);


enum attest_token_err_t
cbor_util_decode_to_labeled_item(QCBORDecodeContext *decode_context,
                                 int32_t label,
                                 QCBORItem *item);

enum attest_token_err_t
cbor_util_get_item_in_map(QCBORDecodeContext *decode_context,
                          int32_t label,
                          QCBORItem *item);


enum attest_token_err_t
cbor_util_get_top_level_item_in_map(struct useful_buf_c payload,
                                    int32_t label,
                                    int qcbor_type,
                                    QCBORItem *item);

#endif /* __CBOR_UTILS_H__ */
