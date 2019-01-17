/*
 * attest_token_decode.c
 *
 * Copyright (c) 2019, Laurence Lundblade. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * See BSD-3-Clause license in README.md
 */

#include "attest_token_decode.h"
#include "t_cose_sign1_verify.h"
#include "useful_buf.h"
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
 Public function. See attest_token_decode.h
 */
void attest_token_decode_init(struct attest_token_decode_context *me,
                              uint32_t options)
{
/*    memset(me, sizeof(struct attest_token_decode_context), 0);*/
    me->options = options;
}


/*
 Public function. See attest_token_decode.h
 */
enum attest_token_err_t
attest_token_decode_set_pub_key(struct attest_token_decode_context *me,
                                struct useful_buf cose_pub_key) {
    /* TODO: fill this in */
    (void)me; /* unused parameter */
    (void)cose_pub_key; /* unused parameter */

    return 0;
}



static enum attest_token_err_t t_cose_verify_error_map[] = {
    /*     T_COSE_SUCCESS = 0 */
    ATTEST_TOKEN_ERR_SUCCESS,
    /*     T_COSE_ERR_UNSUPPORTED_SIGNING_ALG */
    ATTEST_TOKEN_ERR_UNSUPPORTED_SIG_ALG,
    /*     T_COSE_ERR_PROTECTED_HEADERS */
    ATTEST_TOKEN_ERR_GENERAL,
    /*     T_COSE_ERR_UNSUPPORTED_HASH */
    ATTEST_TOKEN_ERR_HASH_UNAVAILABLE,
    /*     T_COSE_ERR_HASH_GENERAL_FAIL */
    ATTEST_TOKEN_ERR_GENERAL,
    /*     T_COSE_ERR_HASH_BUFFER_SIZE */
    ATTEST_TOKEN_ERR_GENERAL,
    /*     T_COSE_ERR_SIG_BUFFER_SIZE */
    ATTEST_TOKEN_ERR_GENERAL,
    /*     T_COSE_ERR_KEY_BUFFER_SIZE */
    ATTEST_TOKEN_ERR_GENERAL,
    /*     T_COSE_ERR_SIGN1_FORMAT */
    ATTEST_TOKEN_ERR_COSE_SIGN1_FORMAT,
    /*     T_COSE_ERR_CBOR_NOT_WELL_FORMED */
    ATTEST_TOKEN_ERR_CBOR_NOT_WELL_FORMED,
    /*     T_COSE_ERR_NO_ALG_ID */
    ATTEST_TOKEN_ERR_COSE_SIGN1_FORMAT,
    /*     T_COSE_ERR_NO_KID */
    ATTEST_TOKEN_ERR_COSE_SIGN1_FORMAT,
    /*     T_COSE_ERR_SIG_VERIFY */
    ATTEST_TOKEN_ERR_COSE_SIGN1_VALIDATION,
    /*     T_COSE_ERR_BAD_SHORT_CIRCUIT_KID */
    ATTEST_TOKEN_ERR_COSE_SIGN1_FORMAT,
    /*     T_COSE_ERR_INVALID_ARGUMENT */
    ATTEST_TOKEN_ERR_GENERAL,
    /*     T_COSE_ERR_INSUFFICIENT_MEMORY */
    ATTEST_TOKEN_ERR_INSUFFICIENT_MEMORY,
    /*     T_COSE_ERR_FAIL */
    ATTEST_TOKEN_ERR_GENERAL,
    /*     T_COSE_ERR_TAMPERING_DETECTED */
    ATTEST_TOKEN_ERR_TAMPERING_DETECTED,
    /*     T_COSE_ERR_UNKNOWN_KEY */
    ATTEST_TOKEN_ERR_VERIFICATION_KEY,
    /*     T_COSE_ERR_WRONG_TYPE_OF_KEY */
    ATTEST_TOKEN_ERR_VERIFICATION_KEY,
    /*     T_COSE_ERR_SIG_STRUCT */
    ATTEST_TOKEN_ERR_COSE_SIGN1_FORMAT,
    /*     T_COSE_ERR_SHORT_CIRCUIT_SIG */
    ATTEST_TOKEN_ERR_COSE_SIGN1_VALIDATION
};

/*
 Object code is smaller by using the mapping array,
 assuming compiler makes enums as small as possible.
 */
static inline enum attest_token_err_t
map_t_cose_errors(enum t_cose_err_t t_cose_error)
{
    enum attest_token_err_t return_value;
    const size_t map_size = sizeof(t_cose_verify_error_map)/
                                sizeof(enum attest_token_err_t);

    if(t_cose_error > map_size) {
        return_value = ATTEST_TOKEN_ERR_GENERAL;
    } else {
        return_value = t_cose_verify_error_map[t_cose_error];
    }

    return return_value;
}


/*
 Public function. See attest_token_decode.h
 */
enum attest_token_err_t
attest_token_decode_validate_token(struct attest_token_decode_context *me,
                                   struct useful_buf_c token)
{
    enum t_cose_err_t       t_cose_error;
    enum attest_token_err_t return_value;

    // TODO: check for CWT/EAT CBOR tag if requested
    // TODO: deal with the public key per t_cose_crypto.h
    // TODO: may have to map options flags here.

    t_cose_error = t_cose_sign1_verify(me->options, 0, token, &me->payload);

    return_value = map_t_cose_errors(t_cose_error);

    return return_value;
}


/*
 Public function. See attest_token_decode.h
 */
enum attest_token_err_t
attest_token_decode_get_map(struct attest_token_decode_context *me,
                            int32_t label,
                            QCBORItem *item)
{
    return  cbor_util_get_top_level_item_in_map(me->payload,
                                                label,
                                                QCBOR_TYPE_MAP,
                                                item);
}


/*
 Public function. See attest_token_decode.h
 */
/*
 Search the token for a binary string with a particular label
 */
enum attest_token_err_t
attest_token_decode_get_bstr(struct attest_token_decode_context *me,
                             int32_t label,
                             struct useful_buf_c *claim)
{
    enum attest_token_err_t return_value;
    QCBORItem               item;

    return_value = cbor_util_get_top_level_item_in_map(me->payload,
                                                       label,
                                                       QCBOR_TYPE_BYTE_STRING,
                                                       &item);
    if(return_value != ATTEST_TOKEN_ERR_SUCCESS) {
        goto Done;
    }

    *claim = item.val.string;

Done:
    return return_value;
}

/*
 Public function. See attest_token_decode.h
 */
/*
 Search the token for a text string with a particular label
 */
enum attest_token_err_t
attest_token_decode_get_tstr(struct attest_token_decode_context *me,
                             int32_t label,
                             struct useful_buf_c *claim)
{
    enum attest_token_err_t return_value;
    QCBORItem               item;

    return_value = cbor_util_get_top_level_item_in_map(me->payload,
                                                       label,
                                                       QCBOR_TYPE_TEXT_STRING,
                                                       &item);
    if(return_value != ATTEST_TOKEN_ERR_SUCCESS) {
        goto Done;
    }

    *claim = item.val.string;

Done:
    return return_value;
}


/*
 Public function. See attest_token_decode.h
 */
/*
 Search the token for a signed integer with a particular label
 */
enum attest_token_err_t
attest_token_decode_get_int(struct attest_token_decode_context *me,
                            int32_t label,
                            int64_t *integer)
{
    enum attest_token_err_t return_value;
    QCBORItem               item;
    QCBORDecodeContext      decode_context;

    return_value = ATTEST_TOKEN_ERR_SUCCESS;

    if(useful_buf_c_is_null(me->payload)) {
        return_value = ATTEST_TOKEN_ERR_COSE_SIGN1_VALIDATION;
        goto Done;
    }

    QCBORDecode_Init(&decode_context, me->payload, 0);

    return_value = cbor_util_get_item_in_map(&decode_context,
                                             label,
                                             &item);
    if(return_value != ATTEST_TOKEN_ERR_SUCCESS) {
        goto Done;
    }

    if(QCBORDecode_Finish(&decode_context)) {
        /* TODO, right error code? */
        return_value = ATTEST_TOKEN_ERR_CBOR_STRUCTURE;
    }

    if(item.uDataType == QCBOR_TYPE_INT64) {
        *integer = item.val.int64;
    } else if(item.uDataType == QCBOR_TYPE_UINT64) {
        if(item.val.uint64 < INT64_MAX) {
            *integer = (int64_t)item.val.uint64;
        } else {
            return_value = ATTEST_TOKEN_ERR_INTEGER_VALUE;
        }
    } else {
        return_value = ATTETST_TOKEN_ERR_CBOR_TYPE;
    }

Done:
    return return_value;
}


/*
 Public function. See attest_token_decode.h
 */
/*
 Search the token for an unsigned integer with a particular label
 */
enum attest_token_err_t
attest_token_decode_get_uint(struct attest_token_decode_context *me,
                             int32_t label,
                             uint64_t *integer)
{
    enum attest_token_err_t return_value;
    QCBORItem               item;
    QCBORDecodeContext      decode_context;

    return_value = ATTEST_TOKEN_ERR_SUCCESS;

    if(useful_buf_c_is_null(me->payload)) {
        return_value = ATTEST_TOKEN_ERR_COSE_SIGN1_VALIDATION;
        goto Done;
    }

    QCBORDecode_Init(&decode_context, me->payload, 0);

    return_value = cbor_util_get_item_in_map(&decode_context,
                                             label,
                                             &item);
    if(return_value != 0) {
        goto Done;
    }

    if(QCBORDecode_Finish(&decode_context)) {
        /* TODO, right error code? */
        return_value = ATTEST_TOKEN_ERR_CBOR_STRUCTURE;
    }

    if(item.uDataType == QCBOR_TYPE_UINT64) {
        *integer = item.val.uint64;
    } else if(item.uDataType == QCBOR_TYPE_INT64) {
        if(item.val.int64 >= 0) {
            *integer = (uint64_t)item.val.int64;
        } else {
            return_value = ATTEST_TOKEN_ERR_INTEGER_VALUE;
        }
    } else {
        return_value = ATTETST_TOKEN_ERR_CBOR_TYPE;
    }

Done:
    return return_value;
}


/*
 Public function. See attest_token_decode.h
 */
#define NONCE_INDEX              0
#define UEID_INDEX               1
#define BOOT_SEED_INDEX          2
#define HW_VERSION_INDEX         3
#define IMPLEMENTATION_ID_INDEX  4
#define CALLER_ID_INDEX          5
#define SECURITY_LIFECYCLE_INDEX 6
#define NUMBER_OF_ITEMS          7

enum attest_token_err_t
attest_token_decode_get_iat_simple(struct attest_token_decode_context *me,
                                   struct useful_buf_c *nonce,
                                   struct useful_buf_c *ueid,
                                   struct useful_buf_c *boot_seed,
                                   struct useful_buf_c *hw_version,
                                   struct useful_buf_c *implementation_id,
                                   int32_t *caller_id,
                                   int64_t *security_lifecycle)
{
    struct cbor_util_items_to_get_t  seven_items[NUMBER_OF_ITEMS+1];
    QCBORDecodeContext               decode_context;
    int64_t                          caller_id_64;
    enum attest_token_err_t          return_value;

    seven_items[NONCE_INDEX].label              = EAT_CBOR_ARM_LABEL_NONCE;
    seven_items[UEID_INDEX].label               = EAT_CBOR_ARM_LABEL_UEID;
    seven_items[BOOT_SEED_INDEX].label          = EAT_CBOR_ARM_LABEL_BOOT_SEED;
    seven_items[HW_VERSION_INDEX].label         = EAT_CBOR_ARM_LABEL_HW_VERSION;
    seven_items[IMPLEMENTATION_ID_INDEX].label  =
        EAT_CBOR_ARM_LABEL_IMPLEMENTATION_ID;
    seven_items[CALLER_ID_INDEX].label          =
        EAT_CBOR_ARM_LABEL_CLIENT_ID;
    seven_items[SECURITY_LIFECYCLE_INDEX].label =
        EAT_CBOR_ARM_LABEL_SECURITY_LIFECYCLE;
    seven_items[NUMBER_OF_ITEMS].label          =
        0; /* terminate the list of items to get */

    if(useful_buf_c_is_null(me->payload)) {
        return_value = ATTEST_TOKEN_ERR_COSE_SIGN1_VALIDATION;
        goto Done;
    }

    QCBORDecode_Init(&decode_context, me->payload, 0);

    return_value = cbor_util_get_items_in_map(&decode_context,
                                              seven_items);
    if(return_value != ATTEST_TOKEN_ERR_SUCCESS) {
        goto Done;
    }


    /* ---- NONCE ---- */
    if(nonce != NULL) {
        if(seven_items[NONCE_INDEX].item.uDataType == QCBOR_TYPE_BYTE_STRING) {
            *nonce = seven_items[NONCE_INDEX].item.val.string;
        } else {
            *nonce = NULL_USEFUL_BUF_C;
        }
    }

    /* ---- UEID -------*/
    if(ueid != NULL) {
        if(seven_items[UEID_INDEX].item.uDataType ==
           QCBOR_TYPE_BYTE_STRING) {
            *ueid = seven_items[UEID_INDEX].item.val.string;
        } else {
            *ueid = NULL_USEFUL_BUF_C;
        }
    }

    /* ---- BOOT SEED -------*/
    if(boot_seed != NULL) {
        if(seven_items[BOOT_SEED_INDEX].item.uDataType ==
           QCBOR_TYPE_BYTE_STRING) {
            *boot_seed = seven_items[BOOT_SEED_INDEX].item.val.string;
        } else {
            *boot_seed = NULL_USEFUL_BUF_C;
        }
    }

    /* ---- HW VERSION -------*/
    if(hw_version != NULL) {
        if(seven_items[HW_VERSION_INDEX].item.uDataType ==
           QCBOR_TYPE_TEXT_STRING) {
            *hw_version = seven_items[HW_VERSION_INDEX].item.val.string;
        } else {
            *hw_version = NULL_USEFUL_BUF_C;
        }
    }

    /* ----IMPLEMENTATION ID -------*/
    if(implementation_id != NULL) {
        if(seven_items[IMPLEMENTATION_ID_INDEX].item.uDataType ==
           QCBOR_TYPE_BYTE_STRING) {
            *implementation_id =
                seven_items[IMPLEMENTATION_ID_INDEX].item.val.string;
        } else {
            *implementation_id = NULL_USEFUL_BUF_C;
        }
    }

    /* ----CALLER ID -------*/
    /* TODO: is it OK to return 0 when not found ? */
    if(caller_id != NULL) {
        if(seven_items[CALLER_ID_INDEX].item.uDataType ==
           QCBOR_TYPE_INT64) {
            caller_id_64 = seven_items[CALLER_ID_INDEX].item.val.int64;
            if(caller_id_64 < INT32_MAX || caller_id_64 > INT32_MIN) {
                *caller_id = (int32_t)caller_id_64;
            } else {
                *caller_id = 0;
            }
        } else {
            *caller_id = 0;
        }
    }

    /* ----SECURITY LIFECYCLE -------*/
    // TODO: is it OK to return 0 when not found ?
    if(security_lifecycle != NULL) {
        if(seven_items[SECURITY_LIFECYCLE_INDEX].item.uDataType ==
           QCBOR_TYPE_INT64) {
            *security_lifecycle =
                seven_items[SECURITY_LIFECYCLE_INDEX].item.val.int64;
        } else {
            *security_lifecycle = 0;
        }
    }

Done:
    return return_value;
}


/*
 Public function. See attest_token_decode.h
 */
enum attest_token_err_t
attest_token_get_num_sw_components(struct attest_token_decode_context *me,
                                   uint32_t *num)
{
    enum attest_token_err_t return_value;
    QCBORItem               item;

    return_value = cbor_util_get_top_level_item_in_map(me->payload,
                                        EAT_CBOR_ARM_LABEL_SW_COMPONENTS,
                                                       QCBOR_TYPE_ARRAY,
                                                       &item);
    if(return_value != ATTEST_TOKEN_ERR_SUCCESS) {
        goto Done;
    }

    *num = item.val.uCount;
Done:
    return return_value;
}


/*
 Public function. See attest_token_decode.h
 */
enum attest_token_err_t
decode_sw_component(QCBORDecodeContext               *decode_context,
                    int nest_level,
                    struct attest_token_sw_component *sw_component)
{
    enum attest_token_err_t return_value;
    QCBORItem claim_item;
    QCBORError cbor_error;
    int next_nest_level;

    /* Zero it, setting booleans to false, pointers to NULL and lengths to 0 */
    memset(sw_component, 0, sizeof(struct attest_token_sw_component));

    return_value = ATTEST_TOKEN_ERR_SUCCESS;

    while(1) {
        cbor_error = QCBORDecode_GetNext(decode_context, &claim_item);
        if(cbor_error != QCBOR_SUCCESS) {
            /* no tolerance for any errors here */
            return_value = ATTEST_TOKEN_ERR_CBOR_NOT_WELL_FORMED;
            goto Done;
        }

        if(claim_item.uLabelType == QCBOR_TYPE_INT64) {
            switch(claim_item.label.int64) {
            case EAT_CBOR_SW_COMPONENT_TYPE:
                if(claim_item.uDataType != QCBOR_TYPE_TEXT_STRING) {
                    return_value = ATTETST_TOKEN_ERR_CBOR_TYPE;
                    goto Done;
                }
                sw_component->type = claim_item.val.string;
                break;

            case EAT_CBOR_SW_COMPONENT_MEASUREMENT:
                if(claim_item.uDataType != QCBOR_TYPE_BYTE_STRING) {
                    return_value = ATTETST_TOKEN_ERR_CBOR_TYPE;
                    goto Done;
                }
                sw_component->measurement = claim_item.val.string;
                break;

            case EAT_CBOR_SW_COMPONENT_EPOCH:
                if(claim_item.uDataType != QCBOR_TYPE_INT64) {
                    return_value = ATTETST_TOKEN_ERR_CBOR_TYPE;
                    goto Done;
                }
                if(claim_item.val.int64 < INT32_MAX &&
                   claim_item.val.int64 > INT32_MIN) {
                    sw_component->epoch.value = (int32_t)claim_item.val.int64;
                    sw_component->epoch.valid = true;
                }
                break;

            case EAT_CBOR_SW_COMPONENT_VERSION:
                if(claim_item.uDataType != QCBOR_TYPE_TEXT_STRING) {
                    return_value = ATTETST_TOKEN_ERR_CBOR_TYPE;
                    goto Done;
                }
                sw_component->version = claim_item.val.string;
                break;

            case EAT_CBOR_SW_COMPONENT_SIGNER_ID:
                if(claim_item.uDataType != QCBOR_TYPE_BYTE_STRING) {
                    return_value = ATTETST_TOKEN_ERR_CBOR_TYPE;
                    goto Done;
                }
                sw_component->signer_id = claim_item.val.string;
                break;

            case EAT_CBOR_SW_COMPONENT_MEASUREMENT_DESC:
                if(claim_item.uDataType != QCBOR_TYPE_TEXT_STRING) {
                    return_value = ATTETST_TOKEN_ERR_CBOR_TYPE;
                    goto Done;
                }
                sw_component->measurement_description = claim_item.val.string;
                break;
            }
        }

        if(claim_item.uDataType == QCBOR_TYPE_MAP ||
           claim_item.uDataType == QCBOR_TYPE_ARRAY) {
            cbor_error = cbor_util_consume_map_or_array(decode_context,
                                                  claim_item.uNextNestLevel,
                                                        &next_nest_level);
            if(cbor_error != QCBOR_SUCCESS) {
                return_value = ATTEST_TOKEN_ERR_CBOR_NOT_WELL_FORMED;
                goto Done;
            }
            if(next_nest_level < nest_level) {
                /* Got all the items in the map */
                break;
            }

        } else {
            if(claim_item.uNextNestLevel < nest_level) {
                /* Got all the items in the map */
                break;
            }
        }
    }

Done:
    return return_value;

}




/*
 Public function. See attest_token_decode.h
 */
enum attest_token_err_t
attest_token_get_sw_components(struct attest_token_decode_context *me,
                               struct attest_token_sw_component *sw_components,
                               size_t number_of_sw_components)
{
    enum attest_token_err_t return_value;
    QCBORItem               sw_components_map_item;
    QCBORDecodeContext      decode_context;
    size_t                  sw_component_count;
    QCBORItem               sw_component_item;
    QCBORError              qcbor_error;


    return_value = ATTEST_TOKEN_ERR_SUCCESS;

    if(useful_buf_c_is_null(me->payload)) {
        return_value = ATTEST_TOKEN_ERR_COSE_SIGN1_VALIDATION;
        goto Done;
    }

    QCBORDecode_Init(&decode_context, me->payload, 0);


    /* Find the map containing all the SW Components */
    return_value = cbor_util_decode_to_labeled_item(&decode_context,
                                            EAT_CBOR_ARM_LABEL_SW_COMPONENTS,
                                                    &sw_components_map_item);
    if(return_value != ATTEST_TOKEN_ERR_SUCCESS) {
        goto Done;
    }

    if(sw_components_map_item.uDataType != QCBOR_TYPE_ARRAY) {
        return_value = ATTETST_TOKEN_ERR_CBOR_TYPE;
        goto Done;
    }

    /* Loop over contents of SW Components array */
    // TODO: handle indefinite lengths here
    int x;
    sw_component_count = 0;
    for(x = 0; x < sw_components_map_item.val.uCount; x++) {

        qcbor_error = QCBORDecode_GetNext(&decode_context, &sw_component_item);
        if(qcbor_error) {
            /* no tolerance for any errors here */
            return_value = ATTEST_TOKEN_ERR_CBOR_NOT_WELL_FORMED;
            goto Done;
        }

        if(sw_component_item.uDataType != QCBOR_TYPE_MAP) {
            /* Not interested in it. Could error here
             on non-MAP SW components, but instead be
             tolerant of odd-things in the array */
            if(sw_component_item.uDataType == QCBOR_TYPE_ARRAY) {
                if(cbor_util_consume_map_or_array(&decode_context,
                                        sw_component_item.uNestingLevel,
                                                  NULL)) {
                    return_value = ATTEST_TOKEN_ERR_CBOR_NOT_WELL_FORMED;
                    goto Done;
                }
            }
            continue;
        }

        if(sw_component_count >= number_of_sw_components) {
            /* They didn't give us a big enough array of SW components */
            return_value = ATTEST_TOKEN_ERR_TOO_SMALL;
            goto Done;
        }
        return_value = decode_sw_component(&decode_context,
                                           sw_component_item.uNextNestLevel,
                                           &sw_components[sw_component_count]);
        if(return_value) {
            goto Done;
        }
        sw_component_count++;
    }

    /* To be super correct and pedantic, could consume the rest
     of the map and call QCBORDecode_Finish(), however that was
     probaby already done when other claims were fetched
     */

Done:
    return return_value;

}




