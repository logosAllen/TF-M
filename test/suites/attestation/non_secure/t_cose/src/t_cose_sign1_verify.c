//
//  t_cose_sign1_verify.c
/*
 *  t_cose_common.h
 *
 * Copyright 2019, Laurence Lundblade
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * See BSD-3-Clause license in README.mdE.
 */


#include "t_cose_sign1_verify.h"
#include "qcbor.h"
#include "t_cose_crypto.h"
#include "t_cose_defines.h"
#include "useful_buf.h"
#include "t_cose_util.h"


/*

 T H E  C O M M E N T S

 in this file are truthful, but not expansive,
 complete of formatted yet...

 */

enum t_cose_err_t
t_cose_crypto_short_circuit_verify(int32_t cose_alg_id,
                                   struct useful_buf_c hash_to_verify,
                                   struct useful_buf_c signature)
{
    struct useful_buf_c hash_from_sig;
    enum t_cose_err_t   return_value;

    (void)cose_alg_id;

    hash_from_sig = useful_buf_head(signature, hash_to_verify.len);
    if(useful_buf_c_is_null(hash_from_sig)) {
        return_value = T_COSE_ERR_SIG_VERIFY;
        goto Done;
    }

    if(useful_buf_compare(hash_from_sig, hash_to_verify)) {
        return_value = T_COSE_ERR_SIG_VERIFY;
    } else {
        return_value = T_COSE_SUCCESS;
    }

Done:
    return return_value;
}




/* label 0 terminates list. Label 0 is not used by CWT and probably
   not by EAT */
/* Item.uDataType is QCBOR_TYPE_NONE if not found */
struct items_to_get_t {
    int64_t label;
    QCBORItem item;
};


/*
 errors
 - not a map  1
 - not-well-formed -1
 - success 0
 */
static int get_items_in_map(QCBORDecodeContext *decode_context,
                            struct items_to_get_t *items)
{
    int                     item_index;
    QCBORItem               item;
    struct items_to_get_t  *item_iterator;

    for(item_iterator = items; item_iterator->label != 0; item_iterator++) {
        item_iterator->item.uDataType = QCBOR_TYPE_NONE;
    }

    QCBORDecode_GetNext(decode_context, &item);
    if(item.uDataType != QCBOR_TYPE_MAP) {
        /* Isn't a map */
        return 1;
    }

    /* TODO: make this loop work for indefinite length maps */
    for(item_index = item.val.uCount; item_index != 0; item_index--) {
        if(QCBORDecode_GetNext(decode_context, &item) != QCBOR_SUCCESS) {
            /* Got non-well-formed CBOR */
            return -1;
        }
        if(item.uLabelType != QCBOR_TYPE_INT64) {
            continue;
        }

        for(item_iterator = items; item_iterator->label != 0; item_iterator++) {
            if(item.label.int64 == item_iterator->label) {
                item_iterator->item = item;
            }
        }
    }
    return 0;
}


/*
 errors
 - not found 1
 - not well-formed -1
 - not a map 1
 - success
 */
static int get_item_in_map(QCBORDecodeContext *decode_context,
                           int32_t label,
                           QCBORItem *item)
{
    struct items_to_get_t   one_item[2];
    int                     return_value;

    one_item[0].label = label;
    one_item[1].label = 0;

    return_value = get_items_in_map(decode_context, one_item);
    if(return_value) {
        goto Done;
    }

    if(one_item[0].item.uDataType == QCBOR_TYPE_NONE) {
        return_value = 1;
        goto Done;
    }

    *item = one_item[0].item;

Done:
    return return_value;
}


/*
 errors
 - CBOR invalid
 - alg id not found
 - alg id of wrong type

 */
static int parse_protected_headers(struct useful_buf_c protected_headers,
                                   int32_t *algorithm_id)
{
    QCBORDecodeContext  decode_context;
    QCBORItem           item;

    QCBORDecode_Init(&decode_context, protected_headers, 0);

    if(get_item_in_map(&decode_context, COSE_HEADER_PARAM_ALG, &item)) {
        return 1;
    }

    if(QCBORDecode_Finish(&decode_context)) {
        return 1;
    }

    if(item.uDataType != QCBOR_TYPE_INT64 || item.val.int64 > INT32_MAX) {
        return 1;
    }

    *algorithm_id = (int32_t)item.val.int64;

    return 0;
}


/*
 errors:
 -1 not well-formed
 1 not a map or kid not found
 0 success
 */
static int parse_unprotected_headers(QCBORDecodeContext *decode_context,
                                     struct useful_buf_c *kid,
                                     bool *short_circut)
{
    struct items_to_get_t   items[3];
    int                     return_value;

    items[0].label = COSE_HEADER_PARAM_KID; /* kid */
    items[1].label = T_COSE_SHORT_CIRCUIT_LABEL; /* short circuit */
    items[2].label = 0; /* terminate list */

    return_value = get_items_in_map(decode_context, items);
    if(return_value) {
        goto Done;
    }

    /* did we get a short circuit? */
    *short_circut = false;
    if(items[1].item.uDataType == QCBOR_TYPE_TRUE) {
        *short_circut = true;
    }

    /* did we get a proper kid */
    if(items[0].item.uDataType != QCBOR_TYPE_BYTE_STRING) {
        // have to get a kid, or is it fail
        return_value = 1;
        goto Done;
    }

    *kid = items[0].item.val.string;

Done:
    return return_value; /* have to get a kid, or is it fail */
}


/*
 Errors:
T_COSE_ERR_FORMAT something wrong with the COSE sign1 structure including
  wrong tag

 TODO: some sort of connection between kid and key_select.
 */

enum t_cose_err_t t_cose_sign1_verify(int32_t key_select,
                                      struct useful_buf_c sign1,
                                      struct useful_buf_c *payload)
{
    QCBORDecodeContext          decode_context;
    QCBORItem                   item;
    struct useful_buf_c         protected_headers;
    int32_t                     cose_algorithm_id;
    struct useful_buf_c         kid;
    bool                        short_circuit;
    enum t_cose_err_t           return_value;
    int                         result;
    /* Buffer for the tbs hash. Only big enough for SHA256 */
    USEFUL_BUF_MAKE_STACK_UB(   buffer_for_tbs_hash,
                                    T_COSE_CRYPTO_SHA256_SIZE);
    struct useful_buf_c         tbs_hash;
    struct useful_buf_c         signature;

    QCBORDecode_Init(&decode_context, sign1, QCBOR_DECODE_MODE_NORMAL);

    /* --  The array of four -- */
    QCBORDecode_GetNext(&decode_context, &item);
    if(item.uDataType != QCBOR_TYPE_ARRAY || item.val.uCount != 4 ||
       !QCBORDecode_IsTagged(&decode_context, &item, CBOR_TAG_COSE_SIGN1)) {
        return_value = T_COSE_ERR_FORMAT;
        goto Done;
    }


    /* --  Get the protected headers -- */
    QCBORDecode_GetNext(&decode_context, &item);
    if(item.uDataType != QCBOR_TYPE_BYTE_STRING) {
        return_value = T_COSE_ERR_FORMAT;
        goto Done;
    }

    protected_headers = item.val.string;

    result = parse_protected_headers(protected_headers, &cose_algorithm_id);
    if(result == -1) {
        return_value = T_COSE_ERR_CBOR_NOT_WELL_FORMED;
        goto Done;
    } else if (result == 1) {
        return_value = T_COSE_ERR_NO_ALG_ID;
        goto Done;
    }

    /* --  Get the unprotected headers -- */
    short_circuit = false;
    result = parse_unprotected_headers(&decode_context, &kid, &short_circuit);
    if(result == -1) {
        return_value = T_COSE_ERR_CBOR_NOT_WELL_FORMED;
        goto Done;
    } else if (result == 1) {
        return_value = T_COSE_ERR_NO_KID;
        goto Done;
    }


    /* -- Get the payload -- */
    QCBORDecode_GetNext(&decode_context, &item);
    if(item.uDataType != QCBOR_TYPE_BYTE_STRING) {
        return_value = T_COSE_ERR_FORMAT;
        goto Done;
    }
    *payload = item.val.string;


    /* -- Get the signature -- */
    QCBORDecode_GetNext(&decode_context, &item);
    if(item.uDataType != QCBOR_TYPE_BYTE_STRING) {
        return_value = T_COSE_ERR_FORMAT;
        goto Done;
    }
    signature = item.val.string;


    /* -- Compute the TBS bytes -- */
    return_value = create_tbs_hash(cose_algorithm_id,
                                   buffer_for_tbs_hash,
                                   &tbs_hash,
                                   protected_headers,
                                   *payload);
    if(return_value) {
        goto Done;
    }


    /* -- Verify the signature -- */
    if(short_circuit) {
        return_value = t_cose_crypto_short_circuit_verify(cose_algorithm_id,
                                                          tbs_hash,
                                                          signature);
    } else {
        return_value = t_cose_crypto_pub_key_verify(cose_algorithm_id,
                                                    key_select,
                                                    tbs_hash,
                                                    signature);
    }

Done:
    return return_value;
}
