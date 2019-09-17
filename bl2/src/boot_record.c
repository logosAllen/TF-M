/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "boot_record.h"
#include "region_defs.h"
#include "tfm_boot_status.h"
#include "target.h"
#include "../ext/mcuboot/bootutil/include/bootutil/image.h"
#include "../ext/mcuboot/include/flash_map/flash_map.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>

/*!
 * \var shared_memory_init_done
 *
 * \brief Indicates whether shared memory area was already initialized.
 *
 */
static uint32_t shared_memory_init_done;

/*!
 * \def SHARED_MEMORY_UNINITIALZED
 *
 * \brief Indicates that shared memory is uninitialized.
 */
#define SHARED_MEMORY_UNINITIALZED (0u)

/*!
 * \def SHARED_MEMORY_INITIALZED
 *
 * \brief Indicates that shared memory was already initialized.
 */
#define SHARED_MEMORY_INITIALZED   (1u)

/* See in boot_record.h */
enum shared_memory_err_t
boot_add_data_to_shared_area(uint8_t        major_type,
                             uint16_t       minor_type,
                             size_t         size,
                             const uint8_t *data)
{
    struct shared_data_tlv_entry tlv_entry = {0};
    struct tfm_boot_data *boot_data;
    uint8_t *next_tlv;
    uintptr_t tlv_end, offset;

    boot_data = (struct tfm_boot_data *)BOOT_TFM_SHARED_DATA_BASE;

    /* Check whether first time to call this function. If does then initialise
     * shared data area.
     */
    if (shared_memory_init_done == SHARED_MEMORY_UNINITIALZED) {
        memset((void *)BOOT_TFM_SHARED_DATA_BASE, 0, BOOT_TFM_SHARED_DATA_SIZE);
        boot_data->header.tlv_magic   = SHARED_DATA_TLV_INFO_MAGIC;
        boot_data->header.tlv_tot_len = SHARED_DATA_HEADER_SIZE;
        shared_memory_init_done = SHARED_MEMORY_INITIALZED;
    }

    /* Check whether TLV entry is already added.
     * Get the boundaries of TLV section
     */
    tlv_end = BOOT_TFM_SHARED_DATA_BASE + boot_data->header.tlv_tot_len;
    offset  = BOOT_TFM_SHARED_DATA_BASE + SHARED_DATA_HEADER_SIZE;

    /* Iterates over the TLV section looks for the same entry if found then
     * returns with error: SHARED_MEMORY_OVERWRITE
     */
    for (; offset < tlv_end; offset += tlv_entry.tlv_len) {
        /* Create local copy to avoid unaligned access */
        memcpy(&tlv_entry, (const void *)offset, SHARED_DATA_ENTRY_HEADER_SIZE);
        if (GET_MAJOR(tlv_entry.tlv_type) == major_type &&
            GET_MINOR(tlv_entry.tlv_type) == minor_type) {
            return SHARED_MEMORY_OVERWRITE;
        }
    }

    /* Add TLV entry */
    tlv_entry.tlv_type = SET_TLV_TYPE(major_type, minor_type);
    tlv_entry.tlv_len  = SHARED_DATA_ENTRY_SIZE(size);

    /* Verify overflow of shared area */
    if ((boot_data->header.tlv_tot_len + tlv_entry.tlv_len) >
         BOOT_TFM_SHARED_DATA_SIZE){
        return SHARED_MEMORY_OVERFLOW;
    }

    next_tlv = (uint8_t *)boot_data + boot_data->header.tlv_tot_len;
    memcpy(next_tlv, &tlv_entry, SHARED_DATA_ENTRY_HEADER_SIZE);

    next_tlv += SHARED_DATA_ENTRY_HEADER_SIZE;
    memcpy(next_tlv, data, size);

    boot_data->header.tlv_tot_len += tlv_entry.tlv_len;

    return SHARED_MEMORY_OK;
}

/* See in boot_record.h */
enum boot_status_err_t
boot_copy_boot_record(uint8_t sw_module,
                      const struct image_header *hdr,
                      const struct flash_area *fap)
{
    struct image_tlv_info tlv_header;
    struct image_tlv tlv_entry;
    uintptr_t tlv_end, offset;
    size_t record_len;
    uint8_t image_hash[32] = {0};
    uint8_t buf[100] = {0};
    uint32_t boot_record_found = 0;
    uint16_t ias_minor;
    int32_t res;
    enum shared_memory_err_t res2;

    /* Manifest data is concatenated to the end of the image.
     * It is encoded in TLV format.
     */
    offset = hdr->ih_hdr_size + hdr->ih_img_size;

    /* The TLV area always starts with an image_tlv_info structure. */
    res = flash_area_read(fap, offset, &tlv_header, sizeof(tlv_header));
    if (res) {
        return BOOT_STATUS_ERROR;
    }
    if (tlv_header.it_magic != IMAGE_TLV_INFO_MAGIC) {
        return BOOT_STATUS_ERROR;
    }
    tlv_end = offset + (uintptr_t)tlv_header.it_tlv_tot;
    offset += sizeof(tlv_header);

    /* Traverse through the TLV area to find the boot record
     * and image hash TLVs.
     */
    while (offset < tlv_end) {
        res = flash_area_read(fap, offset, &tlv_entry, sizeof(tlv_entry));
        if (res) {
            return BOOT_STATUS_ERROR;
        }

        if (tlv_entry.it_type == IMAGE_TLV_BOOT_RECORD) {
            if (tlv_entry.it_len > sizeof(buf)) {
                return BOOT_STATUS_ERROR;
            }
            res = flash_area_read(fap, offset + sizeof(tlv_entry),
                                    buf, tlv_entry.it_len);
            if (res) {
                return BOOT_STATUS_ERROR;
            }

            record_len = tlv_entry.it_len;
            boot_record_found = 1;

        } else if (tlv_entry.it_type == IMAGE_TLV_SHA256) {
            /* Get the image's hash value from the manifest section.
             * It must be present as the image has already been validated.
             */
            if (tlv_entry.it_len > sizeof(image_hash)) {
                return BOOT_STATUS_ERROR;
            }
            res = flash_area_read(fap, offset + sizeof(tlv_entry),
                                    image_hash, tlv_entry.it_len);
            if (res) {
                return BOOT_STATUS_ERROR;
            }

            /* The boot record TLV is part of the protected TLV area which is
             * located before the other parts of the TLV area (including the
             * image hash) so at this point it is okay to break the loop
             * as the boot record TLV must have already been found.
             */
            break;
        }

        /* Avoid integer overflow. */
        if ((UINTPTR_MAX - offset) <
            (sizeof(tlv_entry) + tlv_entry.it_len)) {
            /* Potential overflow. */
            break;
        } else {
            offset += sizeof(tlv_entry) + tlv_entry.it_len;
        }
    }


    if (!boot_record_found) {
        return BOOT_STATUS_ERROR;
    }

    /* Update the measurement value (hash of the image) data item in the
     * boot record. It is always the last item in the structure to make
     * it easy to calculate its position.
     */
    offset = record_len - sizeof(image_hash);
    /* Avoid buffer overflow. */
    if ((offset + sizeof(image_hash)) > sizeof(buf)) {
        return BOOT_STATUS_ERROR;
    }
    memcpy(buf + offset, image_hash, sizeof(image_hash));

    /* Add the CBOR encoded boot record to the shared data area. */
    ias_minor = SET_IAS_MINOR(sw_module, SW_BOOT_RECORD);
    res2 = boot_add_data_to_shared_area(TLV_MAJOR_IAS,
                                       ias_minor,
                                       record_len,
                                       buf);
    if (res2) {
        return BOOT_STATUS_ERROR;
    }

    return BOOT_STATUS_OK;
}
