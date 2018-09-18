/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "boot_record.h"
#include "tfm_boot_status.h"
#include "target.h"
#include <string.h>

enum shared_memory_err_t
boot_add_data_to_shared_area(uint8_t        major_type,
                             uint8_t        minor_type,
                             size_t         size,
                             const uint8_t *data)
{
    struct shared_data_tlv_entry tlv_entry = {0};
    struct shared_data_tlv_header *tlv_header;
    uint8_t *next_tlv, *tlv_data;
    uintptr_t tlv_end, offset;

    tlv_header = (struct shared_data_tlv_header *)BOOT_TFM_SHARED_DATA_BASE;

    /* Check whether first time to call this function. If does then initialise
     * shared data area.
     */
    if (tlv_header->tlv_magic != SHARED_DATA_TLV_INFO_MAGIC) {
        memset((void *)BOOT_TFM_SHARED_DATA_BASE, 0, BOOT_TFM_SHARED_DATA_SIZE);
        tlv_header->tlv_magic   = SHARED_DATA_TLV_INFO_MAGIC;
        tlv_header->tlv_tot_len = sizeof(struct shared_data_tlv_header);
    }

    /* Check whether TLV entry is already added.
     * Get the boundaries of TLV section
     */
    tlv_end = BOOT_TFM_SHARED_DATA_BASE + tlv_header->tlv_tot_len;
    offset  = BOOT_TFM_SHARED_DATA_BASE + sizeof(struct shared_data_tlv_header);

    /* Iterates over the TLV section looks for the same entry if found then
     * compare their value and size.
     */
    for(; offset < tlv_end; offset += tlv_entry.tlv_len) {
        tlv_entry = *((struct shared_data_tlv_entry *)offset);
        if (tlv_entry.tlv_major_type == major_type &&
            tlv_entry.tlv_minor_type == minor_type ) {
            tlv_data = (uint8_t *)offset +
                       sizeof(struct shared_data_tlv_entry);
           if (memcmp(tlv_data, data, size) != 0 ||
               (tlv_entry.tlv_len - sizeof(struct shared_data_tlv_entry)) !=
               size) {
               /* Old value would be overwritten */
               return SHARED_MEMORY_OVERWRITE;
           } else {
               /* Old and new value is the same */
               return SHARED_MEMORY_OK;
           }
        }
    }

    /* Add TLV entry */
    tlv_entry.tlv_major_type = major_type;
    tlv_entry.tlv_minor_type = minor_type;
    tlv_entry.tlv_len        = size + sizeof(struct shared_data_tlv_entry);

    /* Verify overflow of shared area */
    if ((tlv_header->tlv_tot_len + tlv_entry.tlv_len) >
         BOOT_TFM_SHARED_DATA_SIZE){
        return SHARED_MEMORY_OVERFLOW;
    }

    next_tlv = (uint8_t *)tlv_header + tlv_header->tlv_tot_len;
    memcpy(next_tlv, &tlv_entry, sizeof(struct shared_data_tlv_entry));

    next_tlv += sizeof(struct shared_data_tlv_entry);
    memcpy(next_tlv, data, size);

    tlv_header->tlv_tot_len = tlv_header->tlv_tot_len + tlv_entry.tlv_len;

    return SHARED_MEMORY_OK;
}
