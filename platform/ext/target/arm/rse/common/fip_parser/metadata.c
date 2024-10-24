/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "metadata.h"

#include <stdint.h>
#include "atu_rse_drv.h"
#include "device_definition.h"
#include "Driver_Flash.h"
#include "flash_layout.h"
#include "fwu_config.h"
#include "gpt.h"
#include "host_base_address.h"
#include "platform_base_address.h"
#include "soft_crc.h"

#define RSE_ATU_REGION_TEMP_SLOT           2

extern ARM_DRIVER_FLASH FLASH_DEV_NAME;

/* Valid entries for data item width */
static const uint32_t data_width_byte[] = {
    sizeof(uint8_t),
    sizeof(uint16_t),
    sizeof(uint32_t),
};

static int read_metadadata(struct metadata_header_t *md_header,
                           uint8_t *metadata,
                           uint64_t offset)
{
    int rc;
    enum atu_error_t atu_err;
    uint32_t log_addr = HOST_FLASH0_TEMP_BASE_S;
    uint64_t physical_address = HOST_FLASH0_BASE + offset;

    ARM_FLASH_CAPABILITIES DriverCapabilities =
        FLASH_DEV_NAME.GetCapabilities();
    uint8_t data_width = data_width_byte[DriverCapabilities.data_width];

    if ((sizeof(struct metadata_header_t) / data_width) > (UINT32_MAX - offset)) {
        return -1;
    }

    atu_err = atu_initialize_region(&ATU_DEV_S,
                                    RSE_ATU_REGION_TEMP_SLOT,
                                    log_addr,
                                    physical_address,
                                    0x2000);
    if (atu_err != ATU_ERR_NONE) {
        return -1;
    }

    /* Read metdata header */
    rc = FLASH_DEV_NAME.ReadData(log_addr - FLASH_BASE_ADDRESS, (void *)md_header,
                                 sizeof(struct metadata_header_t) / data_width);
    if (rc != (sizeof(struct metadata_header_t) / data_width)) {
        return -1;
    }

    /* Read metdata */
    rc = FLASH_DEV_NAME.ReadData(log_addr - FLASH_BASE_ADDRESS, (void *)metadata,
                                 FLASH_LBA_SIZE / data_width);
    if (rc != (FLASH_LBA_SIZE / data_width)) {
        return -1;
    }

    atu_err = atu_uninitialize_region(&ATU_DEV_S,
                                      RSE_ATU_REGION_TEMP_SLOT);
    if (atu_err != ATU_ERR_NONE) {
        return -1;
    }

    return 0;
}

int parse_metadata(uint64_t md_offset, uint8_t *boot_index)
{
    int rc;
    struct metadata_header_t metadata_header;
    static uint8_t metadata[METADATA_SIZE];
    uint32_t calc_crc, active_index;

    rc = read_metadadata(&metadata_header,
                         metadata,
                         md_offset);
    if (rc) {
        return -1;
    }

    /* DEN0118 A3.2.4 Metadata Integrity check for version 2 */
    calc_crc = crc32((const uint32_t *)&metadata[sizeof(metadata_header.crc_32)],
                     metadata_header.metadata_size - sizeof(uint32_t));

    if (metadata_header.crc_32 != calc_crc) {
        return -1;
    }

    active_index = metadata_header.active_index;
    if (active_index >= FWU_BANK_COUNT) {
        return -1;
    }

    if ((metadata_header.bank_state[active_index] == BANK_VALID) ||
        (metadata_header.bank_state[active_index] == BANK_ACCEPTED)) {
        /* Images should load from current bank */
        *boot_index = active_index;
        return 0;
    } else {
        //TODO: One or more images corrupted or partially written
    }

    return -1;
}
