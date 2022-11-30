/*
 * Copyright (c) 2016, ARM Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef GPT_H
#define GPT_H

#include "stdint.h"
#include "stddef.h"
#include "uuid.h"

#define PARTITION_TYPE_GPT     0xee
#define EFI_NAMELEN_MAX        36
#define GPT_HEADER_OFFSET      PLAT_PARTITION_BLOCK_SIZE
#define GPT_ENTRY_OFFSET       (GPT_HEADER_OFFSET + PLAT_PARTITION_BLOCK_SIZE)
#define GPT_SIGNATURE          "EFI PART"
#define PRIMARY_FIP_GPT_NAME   "FIP_A"
#define SECONDARY_FIP_GPT_NAME "FIP_B"

typedef struct gpt_entry {
    struct efi_guid type_uuid;
    struct efi_guid unique_uuid;
    uint64_t        first_lba;
    uint64_t        last_lba;
    uint64_t        attr;
    uint16_t        name[EFI_NAMELEN_MAX];
} gpt_entry_t;

typedef struct gpt_header {
    uint8_t         signature[8];
    uint32_t        revision;
    uint32_t        size;
    uint32_t        header_crc;
    uint32_t        reserved;
    uint64_t        current_lba;
    uint64_t        backup_lba;
    uint64_t        first_lba;
    uint64_t        last_lba;
    struct efi_guid disk_uuid;
    /* starting LBA of array of partition entries */
    uint64_t        list_lba;
    /* number of partition entries in array */
    uint32_t        list_num;
    /* size of a single partition entry (usually 128) */
    uint32_t        list_entry_size;
    uint32_t        list_crc;
} gpt_header_t;

int gpt_get_header(uint32_t table_offset, gpt_header_t *header,
                   size_t atu_slot_size);
int gpt_get_list_entry_by_name(uint32_t list_offset, uint32_t list_num_entries,
                               size_t list_entry_size, uint8_t *name,
                               size_t name_size, size_t atu_slot_size,
                               gpt_entry_t *entry);

#endif /* GPT_H */
