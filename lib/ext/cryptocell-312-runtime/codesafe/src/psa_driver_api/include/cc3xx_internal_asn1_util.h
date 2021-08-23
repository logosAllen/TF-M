/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_PSA_DRIVER_ASN1_H
#define CC3XX_PSA_DRIVER_ASN1_H

#include "psa/crypto.h"

#include "cc_common.h"
#include "cc_ecc_internal.h"
#include "cc_ecpki_error.h"
#include "cc_pal_abort.h"
#include "cc_pal_mem.h"
#include "cc_pal_types.h"
#include "mbedtls_cc_ec_mont_edw_error.h"

#include "cc_ecpki_build.h"
#include "cc_ecpki_domain.h"
#include "cc_ecpki_ecdsa.h"
#include "cc_ecpki_kg.h"
#include "cc_ecpki_local.h"
#include "pka_ec_wrst.h"

/**
 * \name DER constants
 * These constants comply with the DER encoded ASN.1 type tags.
 * DER encoding uses hexadecimal representation.
 * An example DER sequence is:\n
 * - 0x02 -- tag indicating INTEGER
 * - 0x01 -- length in octets
 * - 0x05 -- value
 * Such sequences are typically read into \c ::mbedtls_x509_buf.
 */
#define CC3XX_TAG_ASN1_BOOLEAN 0x01
#define CC3XX_TAG_ASN1_INTEGER 0x02
#define CC3XX_TAG_ASN1_BIT_STRING 0x03
#define CC3XX_TAG_ASN1_OCTET_STRING 0x04
#define CC3XX_TAG_ASN1_NULL 0x05
#define CC3XX_TAG_ASN1_OID 0x06
#define CC3XX_TAG_ASN1_ENUMERATED 0x0A
#define CC3XX_TAG_ASN1_UTF8_STRING 0x0C
#define CC3XX_TAG_ASN1_SEQUENCE 0x10
#define CC3XX_TAG_ASN1_SET 0x11
#define CC3XX_TAG_ASN1_PRINTABLE_STRING 0x13
#define CC3XX_TAG_ASN1_T61_STRING 0x14
#define CC3XX_TAG_ASN1_IA5_STRING 0x16
#define CC3XX_TAG_ASN1_UTC_TIME 0x17
#define CC3XX_TAG_ASN1_GENERALIZED_TIME 0x18
#define CC3XX_TAG_ASN1_UNIVERSAL_STRING 0x1C
#define CC3XX_TAG_ASN1_BMP_STRING 0x1E
#define CC3XX_TAG_ASN1_PRIMITIVE 0x00
#define CC3XX_TAG_ASN1_CONSTRUCTED 0x20
#define CC3XX_TAG_ASN1_CONTEXT_SPECIFIC 0x80

int cc3xx_asn1_write_len(unsigned char **p, unsigned char *start, size_t len);

int cc3xx_asn1_write_tag(unsigned char **p, unsigned char *start,
                         unsigned char tag);

int cc3xx_asn1_write_raw_buffer(unsigned char **p, unsigned char *start,
                                const unsigned char *buf, size_t size);

int cc3xx_asn1_write_big_integer(unsigned char **p, unsigned char *start,
                                 uint8_t *data, size_t data_size);

int cc3xx_asn1_write_null(unsigned char **p, unsigned char *start);

int cc3xx_asn1_write_oid(unsigned char **p, unsigned char *start,
                         const char *oid, size_t oid_len);

int cc3xx_asn1_write_algorithm_identifier(unsigned char **p,
                                          unsigned char *start, const char *oid,
                                          size_t oid_len, size_t par_len);

int cc3xx_asn1_write_bool(unsigned char **p, unsigned char *start, int boolean);

int cc3xx_asn1_write_int(unsigned char **p, unsigned char *start, int val);

int cc3xx_asn1_write_enum(unsigned char **p, unsigned char *start, int val);

int cc3xx_asn1_write_tagged_string(unsigned char **p, unsigned char *start,
                                   int tag, const char *text, size_t text_len);

int cc3xx_asn1_write_utf8_string(unsigned char **p, unsigned char *start,
                                 const char *text, size_t text_len);

int cc3xx_asn1_write_printable_string(unsigned char **p, unsigned char *start,
                                      const char *text, size_t text_len);

int cc3xx_asn1_write_ia5_string(unsigned char **p, unsigned char *start,
                                const char *text, size_t text_len);

int cc3xx_asn1_write_named_bitstring(unsigned char **p, unsigned char *start,
                                     const unsigned char *buf, size_t bits);

int cc3xx_asn1_write_bitstring(unsigned char **p, unsigned char *start,
                               const unsigned char *buf, size_t bits);

int cc3xx_asn1_get_tag(unsigned char **p, const unsigned char *end, size_t *len,
                       int tag);

int cc3xx_asn1_get_len(unsigned char **p, const unsigned char *end,
                       size_t *len);

int cc3xx_asn1_get_int(unsigned char **p, const unsigned char *end, int *val);

int cc3xx_asn1_get_big_integer(unsigned char **p, unsigned char *end,
                               uint8_t *data, size_t data_size);

#endif /* CC3XX_PSA_DRIVER_ASN1_H */