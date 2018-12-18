/*
 * cbor_util.c
 *
 * Copyright (c) 2019, Laurence Lundblade. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * See BSD-3-Clause license in README.md
 */

#include "cbor_util.h"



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



/*
 Skip a map or array by consuming all data items in it.

 All data items at or deeper than nesting_level
 will be consumed here. Pass uNextNestLevel from
 the map or array that is to be consumed here as
 it is the nesting level of the members of the
 map or array that is to be consumed.
 */
QCBORError
cbor_util_consume_map_or_array(QCBORDecodeContext *decode_context,
                               int nesting_level,
                               int *next_nest_level)
{
    QCBORError return_value;
    QCBORItem  item;

    do {
        return_value = QCBORDecode_GetNext(decode_context, &item);
        if(return_value != QCBOR_SUCCESS) {
            goto Done;
        }
    } while(item.uNextNestLevel >= nesting_level);

    if(next_nest_level != NULL) {
        *next_nest_level = item.uNextNestLevel;
    }

Done:
    return return_value;
}


/**
 * \brief Search a CBOR map for integer-labeled items.
 *
 * \param[in,out] decode_context  The QCBOR decode context to
 *                                consume and look through.
 * \param[in,out] items           The list of labels to search for
 *                                and the place to return what was
 *                                found.
 *
 * \retval ATTEST_TOKEN_ERR_CBOR_STRUCTURE
 *         The next item in the decode context is not a map
 * \retval ATTEST_TOKEN_ERR_CBOR_NOT_WELL_FORMED
 *         The CBOR is not well-formed.
 * \retval ATTEST_TOKEN_ERR_SUCCESS
 *         Success. This just means the map was searched, not that
 *         anything was found. The contents of \citems must be
 *         checked to see what was found.
 */
enum attest_token_err_t
cbor_util_get_items_in_map(QCBORDecodeContext *decode_context,
                           struct cbor_util_items_to_get_t *items)
{
    QCBORItem                         item;
    struct cbor_util_items_to_get_t  *iterator;
    enum attest_token_err_t           return_value;
    QCBORError                        decode_error;
    int                               map_nest_level;
    int                               next_nest_level;

    for(iterator = items; iterator->label != 0; iterator++) {
        iterator->item.uDataType = QCBOR_TYPE_NONE;
    }

    return_value = ATTEST_TOKEN_ERR_SUCCESS;

    QCBORDecode_GetNext(decode_context, &item);
    if(item.uDataType != QCBOR_TYPE_MAP) {
        /* Isn't a map */
        return_value = ATTEST_TOKEN_ERR_CBOR_STRUCTURE;
        goto Done;
    }

    /* Loop over all the items in the map. They could be
     deeply nested and this should handle both definite
     and indefinte length maps and arrays, so this
     adds some complexity. */
    map_nest_level = item.uNextNestLevel;
    while(1) {
        if(QCBORDecode_GetNext(decode_context, &item) != QCBOR_SUCCESS) {
            /* Got non-well-formed CBOR */
            return_value = ATTEST_TOKEN_ERR_CBOR_NOT_WELL_FORMED;
            goto Done;
        }

        /* Only look at labels that are integers */
        if(item.uLabelType == QCBOR_TYPE_INT64) {
            /* See if it is one we are looking for */
            for(iterator = items; iterator->label != 0; iterator++) {
                if(item.label.int64 == iterator->label) {
                    /* It is one we are looking for. Record it.
                     This was the point of the whole loop! */
                    iterator->item = item;
                }
            }
        }



        /* Only looking at top-level data items, so just consume any
           map or array encountered */
        if(item.uDataType==QCBOR_TYPE_MAP || item.uDataType==QCBOR_TYPE_ARRAY) {
            decode_error = cbor_util_consume_map_or_array(decode_context,
                                                          item.uNextNestLevel,
                                                          &next_nest_level);
            if(decode_error) {
                return_value = ATTEST_TOKEN_ERR_CBOR_NOT_WELL_FORMED;
                goto Done;;
            }
            if(next_nest_level< map_nest_level) {
                /* End of loop over items in this map as the
                 next item QCBORDecode_GetNext() will be not
                 in the map.
                 */
                break;
            }
       } else {
           if(item.uNextNestLevel < map_nest_level) {
               /* End of loop over items in this map as the
                next item QCBORDecode_GetNext() will be not
                in the map.
                */
               break;
           }
       }
    }

Done:
    return return_value;
}



/* Decode a map up to a particular label and stop */
enum attest_token_err_t
cbor_util_decode_to_labeled_item(QCBORDecodeContext *decode_context,
                                 int32_t label,
                                 QCBORItem *item)
{
    QCBORItem               map_item;
    enum attest_token_err_t return_value;

    return_value = ATTEST_TOKEN_ERR_SUCCESS;

    QCBORDecode_GetNext(decode_context, &map_item);
    if(map_item.uDataType != QCBOR_TYPE_MAP) {
        /* Isn't a map */
        return_value = ATTEST_TOKEN_ERR_CBOR_STRUCTURE;
        goto Done;
    }

    /* Loop over all the items in the map */
    while(1) {
        if(QCBORDecode_GetNext(decode_context, item) != QCBOR_SUCCESS) {
            /* Got non-well-formed CBOR */
            return_value = ATTEST_TOKEN_ERR_CBOR_NOT_WELL_FORMED;
            goto Done;
        }

        /* Only look at labels that are integers */
        if(item->uLabelType == QCBOR_TYPE_INT64) {
            /* See if it is one we are looking for */
            if(item->label.int64 == label) {
                return_value = ATTEST_TOKEN_ERR_SUCCESS;
                goto Done;
            }
        }

        if(item->uNextNestLevel < map_item.uNextNestLevel) {
            /* Fetched last item in the map. End the loop. */
            break;
        }
    }
    return_value = ATTEST_TOKEN_ERR_CBOR_STRUCTURE;

Done:
    return return_value;
}


/**
 * \brief Search a map for one particular integer labeled item.
 *
 * \param[in,out] decode_context The QCBOR decode context to
 *                               consume and look through.
 * \param[in] label              The label of the item being sought.
 * \param[out] item              The item that is filled in with the when
 *                               the match is found.
 *
 * \retval ATTEST_TOKEN_ERR_CBOR_NOT_WELL_FORMED
 *         CBOR was not well-formed
 * \retval ATTEST_TOKEN_ERR_CBOR_STRUCTURE
 *         Not a map or labeled item was not found.
 * \retval 0
 *        The labeled item was found and returned.
 */
enum attest_token_err_t
cbor_util_get_item_in_map(QCBORDecodeContext *decode_context,
                          int32_t label,
                          QCBORItem *item)
{
    struct cbor_util_items_to_get_t   one_item[2];
    enum attest_token_err_t           return_value;

    one_item[0].label = label;
    one_item[1].label = 0;

    return_value = cbor_util_get_items_in_map(decode_context, one_item);
    if(return_value) {
        goto Done;
    }

    if(one_item[0].item.uDataType == QCBOR_TYPE_NONE) {
        return_value = ATTEST_TOKEN_ERR_CBOR_STRUCTURE;
        goto Done;
    }

    *item = one_item[0].item;

Done:
    return return_value;
}


/*
 */
enum attest_token_err_t
cbor_util_get_top_level_item_in_map(struct useful_buf_c payload,
                                    int32_t label,
                                    int qcbor_type,
                                    QCBORItem *item)
{
    enum attest_token_err_t return_value;
    QCBORItem               search_item;
    QCBORDecodeContext      decode_context;

    if(useful_buf_c_is_null(payload)) {
        return_value = ATTEST_TOKEN_ERR_COSE_SIGN1_VALIDATION;
        goto Done;
    }

    QCBORDecode_Init(&decode_context, payload, 0);

    return_value = cbor_util_get_item_in_map(&decode_context,
                                             label,
                                             &search_item);
    if(return_value != ATTEST_TOKEN_ERR_SUCCESS) {
        goto Done;
    }

    if(QCBORDecode_Finish(&decode_context)) {
        /* TODO, right error code? */
        return_value = ATTEST_TOKEN_ERR_CBOR_STRUCTURE;
    }

    if(search_item.uDataType != qcbor_type) {
        return_value = ATTETST_TOKEN_ERR_CBOR_TYPE;
        goto Done;
    }
    *item = search_item;

Done:
    return return_value;
}



