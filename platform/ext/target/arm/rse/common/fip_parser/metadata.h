/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/**
 * \file    metadata.h
 * \brief   PSA FWU metadata from DEN0118
 */

#ifndef __METADATA_H__
#define __METADATA_H__

#include <stdint.h>
#include "flash_layout.h"

#define BANK_INVALID    0xffu  /* One or more images corrupted or partially written */
#define BANK_VALID      0xfeu  /* Valid images, but some are in unaccepted state */
#define BANK_ACCEPTED   0xfcu  /* All images valid and accepted */

#define METADATA_SIZE FLASH_LBA_SIZE

/* DEN0118 Metadata version 2 */
struct metadata_header_t {
    uint32_t crc_32;        /* Metadata crc value */
    uint32_t version;       /* Metadata version, must be 2 for this type */
    uint32_t active_index;  /* Bank index from which device boots   */
    uint32_t previous_active_index; /* Previous successfully booted bank index */
    uint32_t metadata_size; /* Size in bytes of complete metadata structure */
    uint16_t descriptor_offset; /* The offset, from the start of this data structure,
                                 * where the fw_store_desc starts (if one exists).
                                 * If the fw_store_desc does not exist, then this
                                 * field must be set to 0.
                                 */
    uint16_t reserved1;
    uint8_t bank_state[4];  /* The state of each bank */
    uint32_t reserved2;
    /* OPTIONAL fw_store_desc: not used */
} __PACKED;

/**
 * \brief                             Parse FWU metadata.
 *
 * \param[in]  md_offset              The host flash offset of the metadata to
 *                                    be parsed.
 * \param[out] boot_index             The active index of the bank/fip that
 *                                    should be booted from as per metadata.
 * \return                            0 on success, non-zero on failure.
 */
int parse_metadata(uint64_t md_offset, uint8_t *boot_index);

#endif /* __METADATA_H__ */
