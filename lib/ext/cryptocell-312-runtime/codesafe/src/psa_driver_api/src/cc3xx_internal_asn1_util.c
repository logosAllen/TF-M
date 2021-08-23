/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cc3xx_internal_asn1_util.h"
#include "psa/crypto.h"

#include "cc_common.h"
#include "cc_ecc_internal.h"
#include "cc_ecpki_error.h"
#include "cc_pal_abort.h"
#include "cc_pal_mem.h"
#include "cc_pal_types.h"

#include "cc_ecpki_build.h"
#include "cc_ecpki_domain.h"
#include "cc_ecpki_ecdsa.h"
#include "cc_ecpki_kg.h"
#include "cc_ecpki_local.h"
#include "pka_ec_wrst.h"

#define CC3XX_ASN1_CHK_ADD(g, f)                                               \
    do {                                                                       \
        if ((ret = (f)) < 0)                                                   \
            return (ret);                                                      \
        else                                                                   \
            (g) += ret;                                                        \
    } while (0)

int cc3xx_asn1_write_len(unsigned char **p, unsigned char *start, size_t len)
{
    if (len < 0x80) {
        if (*p - start < 1){
            return (PSA_ERROR_BUFFER_TOO_SMALL);
        }

        *--(*p) = (unsigned char)len;
        return (1);
    }

    if (len <= 0xFF) {
        if (*p - start < 2){
            return (PSA_ERROR_BUFFER_TOO_SMALL);
        }

        *--(*p) = (unsigned char)len;
        *--(*p) = 0x81;
        return (2);
    }

    if (len <= 0xFFFF) {
        if (*p - start < 3){
            return (PSA_ERROR_BUFFER_TOO_SMALL);
        }

        *--(*p) = (len)&0xFF;
        *--(*p) = (len >> 8) & 0xFF;
        *--(*p) = 0x82;
        return (3);
    }

    if (len <= 0xFFFFFF) {
        if (*p - start < 4){
            return (PSA_ERROR_BUFFER_TOO_SMALL);
        }

        *--(*p) = (len)&0xFF;
        *--(*p) = (len >> 8) & 0xFF;
        *--(*p) = (len >> 16) & 0xFF;
        *--(*p) = 0x83;
        return (4);
    }

    return PSA_ERROR_NOT_SUPPORTED;
}

int cc3xx_asn1_write_tag(unsigned char **p, unsigned char *start,
                         unsigned char tag)
{
    if (*p - start < 1){
        return (PSA_ERROR_BUFFER_TOO_SMALL);
    }

    *--(*p) = tag;

    return (1);
}

int cc3xx_asn1_write_raw_buffer(unsigned char **p, unsigned char *start,
                                const unsigned char *buf, size_t size)
{
    size_t len = 0;

    if (*p < start || (size_t)(*p - start) < size){
        return (PSA_ERROR_BUFFER_TOO_SMALL);
    }

    len = size;
    (*p) -= len;
    CC_PalMemCopy(*p, buf, len);

    return ((int)len);
}

int cc3xx_asn1_write_big_integer(unsigned char **p, unsigned char *start,
                                 uint8_t *data, size_t data_size)
{
    int ret = PSA_ERROR_CORRUPTION_DETECTED;
    size_t len = data_size;

    if (*p < start || (size_t)(*p - start) < len){
        return (PSA_ERROR_BUFFER_TOO_SMALL);
    }

    (*p) -= len;
    CC_PalMemCopy(*p, data, data_size);

    /* DER format assumes 2s complement for numbers, so the leftmost bit
     * should be 0 for positive numbers and 1 for negative numbers.
     *
     * TODO: Check if there is any chance that we will use negative numbers. If
     * so this should be done (was X->s == 1)
     */
    if (**p & 0x80) {
        if (*p - start < 1){
            return (PSA_ERROR_BUFFER_TOO_SMALL);
        }

        *--(*p) = 0x00;
        len += 1;
    }

    CC3XX_ASN1_CHK_ADD(len, cc3xx_asn1_write_len(p, start, len));
    CC3XX_ASN1_CHK_ADD(len,
                       cc3xx_asn1_write_tag(p, start, CC3XX_TAG_ASN1_INTEGER));

    ret = (int)len;

    return (ret);
}

int cc3xx_asn1_write_null(unsigned char **p, unsigned char *start)
{
    int ret = PSA_ERROR_CORRUPTION_DETECTED;
    size_t len = 0;

    /* Write NULL */
    CC3XX_ASN1_CHK_ADD(len, cc3xx_asn1_write_len(p, start, 0));
    CC3XX_ASN1_CHK_ADD(len,
                       cc3xx_asn1_write_tag(p, start, CC3XX_TAG_ASN1_NULL));

    return ((int)len);
}

int cc3xx_asn1_write_oid(unsigned char **p, unsigned char *start,
                         const char *oid, size_t oid_len)
{
    int ret = PSA_ERROR_CORRUPTION_DETECTED;
    size_t len = 0;

    CC3XX_ASN1_CHK_ADD(len, cc3xx_asn1_write_raw_buffer(
                                p, start, (const unsigned char *)oid, oid_len));
    CC3XX_ASN1_CHK_ADD(len, cc3xx_asn1_write_len(p, start, len));
    CC3XX_ASN1_CHK_ADD(len, cc3xx_asn1_write_tag(p, start, CC3XX_TAG_ASN1_OID));

    return ((int)len);
}

int cc3xx_asn1_write_algorithm_identifier(unsigned char **p,
                                          unsigned char *start, const char *oid,
                                          size_t oid_len, size_t par_len)
{
    int ret = PSA_ERROR_CORRUPTION_DETECTED;
    size_t len = 0;

    if (par_len == 0){
        CC3XX_ASN1_CHK_ADD(len, cc3xx_asn1_write_null(p, start));
    }
    else{
        len += par_len;
    }

    CC3XX_ASN1_CHK_ADD(len, cc3xx_asn1_write_oid(p, start, oid, oid_len));

    CC3XX_ASN1_CHK_ADD(len, cc3xx_asn1_write_len(p, start, len));
    CC3XX_ASN1_CHK_ADD(len, cc3xx_asn1_write_tag(p, start,
                                                 CC3XX_TAG_ASN1_CONSTRUCTED |
                                                     CC3XX_TAG_ASN1_SEQUENCE));

    return ((int)len);
}

int cc3xx_asn1_write_bool(unsigned char **p, unsigned char *start, int boolean)
{
    int ret = PSA_ERROR_CORRUPTION_DETECTED;
    size_t len = 0;

    if (*p - start < 1){
        return (PSA_ERROR_BUFFER_TOO_SMALL);
    }

    *--(*p) = (boolean) ? 255 : 0;
    len++;

    CC3XX_ASN1_CHK_ADD(len, cc3xx_asn1_write_len(p, start, len));
    CC3XX_ASN1_CHK_ADD(len,
                       cc3xx_asn1_write_tag(p, start, CC3XX_TAG_ASN1_BOOLEAN));

    return ((int)len);
}

static int asn1_write_tagged_int(unsigned char **p, unsigned char *start,
                                 int val, int tag)
{
    int ret = PSA_ERROR_CORRUPTION_DETECTED;
    size_t len = 0;

    do {
        if (*p - start < 1){
            return (PSA_ERROR_BUFFER_TOO_SMALL);
        }
        len += 1;
        *--(*p) = val & 0xff;
        val >>= 8;
    } while (val > 0);

    if (**p & 0x80) {
        if (*p - start < 1){
            return (PSA_ERROR_BUFFER_TOO_SMALL);
        }
        *--(*p) = 0x00;
        len += 1;
    }

    CC3XX_ASN1_CHK_ADD(len, cc3xx_asn1_write_len(p, start, len));
    CC3XX_ASN1_CHK_ADD(len, cc3xx_asn1_write_tag(p, start, tag));

    return ((int)len);
}

static int asn1_get_tagged_int(unsigned char **p, const unsigned char *end,
                               int tag, int *val)
{
    int ret = PSA_ERROR_CORRUPTION_DETECTED;
    size_t len;

    if ((ret = cc3xx_asn1_get_tag(p, end, &len, tag)) != 0){
        return (ret);
    }

    /*
     * len==0 is malformed (0 must be represented as 020100 for INTEGER,
     * or 0A0100 for ENUMERATED tags
     */
    if (len == 0){
        return (PSA_ERROR_BUFFER_TOO_SMALL);
    }

    if ((**p & 0x80) != 0){
        return (PSA_ERROR_BUFFER_TOO_SMALL);
    }

    /* Skip leading zeros. */
    while (len > 0 && **p == 0) {
        ++(*p);
        --len;
    }

    /* Reject integers that don't fit in an int. This code assumes that
     * the int type has no padding bit. */
    if (len > sizeof(int)){
        return (PSA_ERROR_BUFFER_TOO_SMALL);
    }
    if (len == sizeof(int) && (**p & 0x80) != 0){
        return (PSA_ERROR_BUFFER_TOO_SMALL);
    }

    *val = 0;
    while (len-- > 0) {
        *val = (*val << 8) | **p;
        (*p)++;
    }

    return (0);
}

int cc3xx_asn1_get_tag(unsigned char **p, const unsigned char *end, size_t *len,
                       int tag)
{
    if ((end - *p) < 1){
        return (PSA_ERROR_BUFFER_TOO_SMALL);
    }

    if (**p != tag){
        return (PSA_ERROR_GENERIC_ERROR);
    }

    (*p)++;

    return (cc3xx_asn1_get_len(p, end, len));
}

int cc3xx_asn1_get_len(unsigned char **p, const unsigned char *end, size_t *len)
{
    if ((end - *p) < 1){
        return (PSA_ERROR_BUFFER_TOO_SMALL);
    }

    if ((**p & 0x80) == 0){
        *len = *(*p)++;
    }
    else {
        switch (**p & 0x7F) {
        case 1:
            if ((end - *p) < 2){
                return (PSA_ERROR_BUFFER_TOO_SMALL);
            }

            *len = (*p)[1];
            (*p) += 2;
            break;

        case 2:
            if ((end - *p) < 3){
                return (PSA_ERROR_BUFFER_TOO_SMALL);
            }

            *len = ((size_t)(*p)[1] << 8) | (*p)[2];
            (*p) += 3;
            break;

        case 3:
            if ((end - *p) < 4){
                return (PSA_ERROR_BUFFER_TOO_SMALL);
            }

            *len = ((size_t)(*p)[1] << 16) | ((size_t)(*p)[2] << 8) | (*p)[3];
            (*p) += 4;
            break;

        case 4:
            if ((end - *p) < 5){
                return (PSA_ERROR_BUFFER_TOO_SMALL);
            }

            *len = ((size_t)(*p)[1] << 24) | ((size_t)(*p)[2] << 16) |
                   ((size_t)(*p)[3] << 8) | (*p)[4];
            (*p) += 5;
            break;

        default:
            return (PSA_ERROR_BUFFER_TOO_SMALL);
        }
    }

    if (*len > (size_t)(end - *p)){
        return (PSA_ERROR_BUFFER_TOO_SMALL);
    }

    return (0);
}

int cc3xx_asn1_get_int(unsigned char **p, const unsigned char *end, int *val)
{
    return (asn1_get_tagged_int(p, end, CC3XX_TAG_ASN1_INTEGER, val));
}

int cc3xx_asn1_get_big_integer(unsigned char **p, unsigned char *end,
                               uint8_t *data, size_t data_size)
{
    int ret = PSA_ERROR_CORRUPTION_DETECTED;
    size_t len;

    if ((ret = cc3xx_asn1_get_tag(p, end, &len, CC3XX_TAG_ASN1_INTEGER)) != 0){
        return (ret);
    }

    if (len < data_size) {
        return PSA_ERROR_BUFFER_TOO_SMALL;
    }

    CC_PalMemCopy(data, *p, len);

    *p += len;

    return (ret);
}

int cc3xx_asn1_write_int(unsigned char **p, unsigned char *start, int val)
{
    return (asn1_write_tagged_int(p, start, val, CC3XX_TAG_ASN1_INTEGER));
}

int cc3xx_asn1_write_enum(unsigned char **p, unsigned char *start, int val)
{
    return (asn1_write_tagged_int(p, start, val, CC3XX_TAG_ASN1_ENUMERATED));
}

int cc3xx_asn1_write_tagged_string(unsigned char **p, unsigned char *start,
                                   int tag, const char *text, size_t text_len)
{
    int ret = PSA_ERROR_CORRUPTION_DETECTED;
    size_t len = 0;

    CC3XX_ASN1_CHK_ADD(
        len, cc3xx_asn1_write_raw_buffer(p, start, (const unsigned char *)text,
                                         text_len));

    CC3XX_ASN1_CHK_ADD(len, cc3xx_asn1_write_len(p, start, len));
    CC3XX_ASN1_CHK_ADD(len, cc3xx_asn1_write_tag(p, start, tag));

    return ((int)len);
}

int cc3xx_asn1_write_utf8_string(unsigned char **p, unsigned char *start,
                                 const char *text, size_t text_len)
{
    return (cc3xx_asn1_write_tagged_string(p, start, CC3XX_TAG_ASN1_UTF8_STRING,
                                           text, text_len));
}

int cc3xx_asn1_write_printable_string(unsigned char **p, unsigned char *start,
                                      const char *text, size_t text_len)
{
    return (cc3xx_asn1_write_tagged_string(
        p, start, CC3XX_TAG_ASN1_PRINTABLE_STRING, text, text_len));
}

int cc3xx_asn1_write_ia5_string(unsigned char **p, unsigned char *start,
                                const char *text, size_t text_len)
{
    return (cc3xx_asn1_write_tagged_string(p, start, CC3XX_TAG_ASN1_IA5_STRING,
                                           text, text_len));
}

int cc3xx_asn1_write_named_bitstring(unsigned char **p, unsigned char *start,
                                     const unsigned char *buf, size_t bits)
{
    size_t unused_bits, byte_len;
    const unsigned char *cur_byte;
    unsigned char cur_byte_shifted;
    unsigned char bit;

    byte_len = (bits + 7) / 8;
    unused_bits = (byte_len * 8) - bits;

    /*
     * Named bitstrings require that trailing 0s are excluded in the encoding
     * of the bitstring. Trailing 0s are considered part of the 'unused' bits
     * when encoding this value in the first content octet
     */
    if (bits != 0) {
        cur_byte = buf + byte_len - 1;
        cur_byte_shifted = *cur_byte >> unused_bits;

        for (;;) {
            bit = cur_byte_shifted & 0x1;
            cur_byte_shifted >>= 1;

            if (bit != 0){
                break;
            }

            bits--;
            if (bits == 0){
                break;
            }

            if (bits % 8 == 0){
                cur_byte_shifted = *--cur_byte;
            }
        }
    }

    return (cc3xx_asn1_write_bitstring(p, start, buf, bits));
}

int cc3xx_asn1_write_bitstring(unsigned char **p, unsigned char *start,
                               const unsigned char *buf, size_t bits)
{
    int ret = PSA_ERROR_CORRUPTION_DETECTED;
    size_t len = 0;
    size_t unused_bits, byte_len;

    byte_len = (bits + 7) / 8;
    unused_bits = (byte_len * 8) - bits;

    if (*p < start || (size_t)(*p - start) < byte_len + 1){
        return (PSA_ERROR_BUFFER_TOO_SMALL);
    }

    len = byte_len + 1;

    /* Write the bitstring. Ensure the unused bits are zeroed */
    if (byte_len > 0) {
        byte_len--;
        *--(*p) = buf[byte_len] & ~((0x1 << unused_bits) - 1);
        (*p) -= byte_len;
        CC_PalMemCopy(*p, buf, byte_len);
    }

    /* Write unused bits */
    *--(*p) = (unsigned char)unused_bits;

    CC3XX_ASN1_CHK_ADD(len, cc3xx_asn1_write_len(p, start, len));
    CC3XX_ASN1_CHK_ADD(
        len, cc3xx_asn1_write_tag(p, start, CC3XX_TAG_ASN1_BIT_STRING));

    return ((int)len);
}

int cc3xx_asn1_write_octet_string(unsigned char **p, unsigned char *start,
                                  const unsigned char *buf, size_t size)
{
    int ret = PSA_ERROR_CORRUPTION_DETECTED;
    size_t len = 0;

    CC3XX_ASN1_CHK_ADD(len, cc3xx_asn1_write_raw_buffer(p, start, buf, size));

    CC3XX_ASN1_CHK_ADD(len, cc3xx_asn1_write_len(p, start, len));
    CC3XX_ASN1_CHK_ADD(
        len, cc3xx_asn1_write_tag(p, start, CC3XX_TAG_ASN1_OCTET_STRING));

    return ((int)len);
}