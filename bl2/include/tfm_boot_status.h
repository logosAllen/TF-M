/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_BOOT_STATUS_H__
#define __TFM_BOOT_STATUS_H__

#include <stdint.h>
#include <stddef.h>


#ifdef __cplusplus
extern "C" {
#endif

/* Major numbers (4 bit) to identify
 * the consumer of shared data in runtime SW
 */
#define TLV_MAJOR_CORE     0x0
#define TLV_MAJOR_IAS      0x1

/**
 * |-------------------------------------|
 * |          tlv_type (16)              |
 * |-------------------------------------|
 * | tlv_major(4)|     tlv_minor(12)     |
 * |-------------------------------------|
 * | MAJOR_IAS   | module(6) | claim(6)  |
 * |-------------------------------------|
 * | MAJOR_CORE  |        TBD            |
 * |-------------------------------------|
 */

/* Initial attestation: SW modules - list can be adjusted per device */
#define MODULE_GENERAL     0x00
#define MODULE_BL2         0x01
#define MODULE_PROT        0x02
#define MODULE_AROT        0x03
#define MODULE_SPE         0x04
#define MODULE_NSPE        0x05
#define MODULE_S_NS        0x06
#define MODULE_MAX         0x07

/* Initial attestation: Claim per SW module */
#define MODULE_MEASUREMENT 0x00
#define MODULE_VERSION     0x01
#define MODULE_SIGNER_ID   0x02
#define MODULE_EPOCH       0x03
#define MODULE_TYPE        0x04

/* Initial attestation: General claim does not belong any particular SW module*/
#define GENERAL_BOOT_SEED  0x00

/* Minor numbers (12 bit) to identify attestation service related data*/

/* General claim does not belong any particular SW module */
#define TLV_MINOR_IAS_BOOT_SEED     ((MODULE_GENERAL << 6) | GENERAL_BOOT_SEED)

/* Bootloader - can be more stage */
#define TLV_MINOR_IAS_BL2_MEASURMNET   ((MODULE_BL2  << 6) | MODULE_MEASUREMENT)
#define TLV_MINOR_IAS_BL2_VERSION      ((MODULE_BL2  << 6) | MODULE_VERSION)
#define TLV_MINOR_IAS_BL2_SIGNER_ID    ((MODULE_BL2  << 6) | MODULE_SIGNER_ID)
#define TLV_MINOR_IAS_BL2_EPOCH        ((MODULE_BL2  << 6) | MODULE_EPOCH)
#define TLV_MINOR_IAS_BL2_TYPE         ((MODULE_BL2  << 6) | MODULE_TYPE)

/* PSA Root of Trust */
#define TLV_MINOR_IAS_PRoT_MEASURMNET  ((MODULE_PROT << 6) | MODULE_MEASUREMENT)
#define TLV_MINOR_IAS_PRoT_VERSION     ((MODULE_PROT << 6) | MODULE_VERSION)
#define TLV_MINOR_IAS_PRoT_SIGNER_ID   ((MODULE_PROT << 6) | MODULE_SIGNER_ID)
#define TLV_MINOR_IAS_PRoT_EPOCH       ((MODULE_PROT << 6) | MODULE_EPOCH)
#define TLV_MINOR_IAS_PRoT_TYPE        ((MODULE_PROT << 6) | MODULE_TYPE)

/* Application Root of Trust */
#define TLV_MINOR_IAS_AROT_MEASURMNET  ((MODULE_AROT << 6) | MODULE_MEASUREMENT)
#define TLV_MINOR_IAS_AROT_VERSION     ((MODULE_AROT << 6) | MODULE_VERSION)
#define TLV_MINOR_IAS_AROT_SIGNER_ID   ((MODULE_AROT << 6) | MODULE_SIGNER_ID)
#define TLV_MINOR_IAS_AROT_EPOCH       ((MODULE_AROT << 6) | MODULE_EPOCH)
#define TLV_MINOR_IAS_AROT_TYPE        ((MODULE_AROT << 6) | MODULE_TYPE)

/* Non-secure processing environment - single non-secure image */
#define TLV_MINOR_IAS_NSPE_MEASURMNET  ((MODULE_NSPE << 6) | MODULE_MEASUREMENT)
#define TLV_MINOR_IAS_NSPE_VERSION     ((MODULE_NSPE << 6) | MODULE_VERSION)
#define TLV_MINOR_IAS_NSPE_SIGNER_ID   ((MODULE_NSPE << 6) | MODULE_SIGNER_ID)
#define TLV_MINOR_IAS_NSPE_EPOCH       ((MODULE_NSPE << 6) | MODULE_EPOCH)
#define TLV_MINOR_IAS_NSPE_TYPE        ((MODULE_NSPE << 6) | MODULE_TYPE)

/* Secure processing environment (ARoT + PRoT) - single secure image */
#define TLV_MINOR_IAS_SPE_MEASURMNET   ((MODULE_SPE  << 6) | MODULE_MEASUREMENT)
#define TLV_MINOR_IAS_SPE_VERSION      ((MODULE_SPE  << 6) | MODULE_VERSION)
#define TLV_MINOR_IAS_SPE_SIGNER_ID    ((MODULE_SPE  << 6) | MODULE_SIGNER_ID)
#define TLV_MINOR_IAS_SPE_EPOCH        ((MODULE_SPE  << 6) | MODULE_EPOCH)
#define TLV_MINOR_IAS_SPE_TYPE         ((MODULE_SPE  << 6) | MODULE_TYPE)

/* SPE + NSPE - combined secure and non-secure image */
#define TLV_MINOR_IAS_S_NS_MEASURMNET  ((MODULE_S_NS << 6) | MODULE_MEASUREMENT)
#define TLV_MINOR_IAS_S_NS_VERSION     ((MODULE_S_NS << 6) | MODULE_VERSION)
#define TLV_MINOR_IAS_S_NS_SIGNER_ID   ((MODULE_S_NS << 6) | MODULE_SIGNER_ID)
#define TLV_MINOR_IAS_S_NS_EPOCH       ((MODULE_S_NS << 6) | MODULE_EPOCH)
#define TLV_MINOR_IAS_S_NS_TYPE        ((MODULE_S_NS << 6) | MODULE_TYPE)

/* General macros to handle TLV type */
#define MAJOR_MASK 0xF     /* 4  bit */
#define MAJOR_POS  12      /* 12 bit */
#define MINOR_MASK 0xFFF   /* 12 bit */

#define SET_TLV_TYPE(major, minor) \
        (((major & MAJOR_MASK) << MAJOR_POS) | (minor & MINOR_MASK))
#define GET_MAJOR(tlv_type) (tlv_type >> MAJOR_POS)
#define GET_MINOR(tlv_type) (tlv_type &  MINOR_MASK)

/* Initial attestation specific macros */
#define MODULE_POS 6       /* 6 bit */
#define CLAIM_MASK 0x3F    /* 6 bit */

#define GET_IAS_MODULE(tlv_type) (GET_MINOR(tlv_type) >> MODULE_POS)
#define GET_IAS_CLAIM(tlv_type)  (GET_MINOR(tlv_type) &  CLAIM_MASK)

/* Magic value which marks the beginning of shared data area in memory */
#define SHARED_DATA_TLV_INFO_MAGIC    0x2016

/**
 * Shared data TLV header.  All fields in little endian.
 *
 *    -----------------------------------
 *    | tlv_magic(16) | tlv_tot_len(16) |
 *    -----------------------------------
 */
struct shared_data_tlv_header {
    uint16_t tlv_magic;
    uint16_t tlv_tot_len; /* size of whole TLV area (including this header) */
};

#define SHARED_DATA_HEADER_SIZE sizeof(struct shared_data_tlv_header)

/**
 * Shared data TLV entry header format. All fields in little endian.
 *
 *    -------------------------------
 *    | tlv_type(16) |  tlv_len(16) |
 *    -------------------------------
 *    |         Raw data            |
 *    -------------------------------
 */
struct shared_data_tlv_entry {
    uint16_t tlv_type;
    uint16_t tlv_len; /* size of single TLV entry (including this header). */
};

#define SHARED_DATA_ENTRY_HEADER_SIZE sizeof(struct shared_data_tlv_entry)
#define SHARED_DATA_ENTRY_SIZE(size) (size + SHARED_DATA_ENTRY_HEADER_SIZE)

#ifdef __cplusplus
}
#endif

#endif /* __TFM_BOOT_STATUS_H__ */
