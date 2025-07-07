/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "fwu_metadata.h"

#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "atu_rse_drv.h"
#include "cmsis_compiler.h"
#include "device_definition.h"
#include "Driver_Flash.h"
#include "fwu_config.h"
#include "gpt.h"
#include "host_base_address.h"
#include "platform_base_address.h"
#include "soft_crc.h"

extern ARM_DRIVER_FLASH FLASH_DEV_NAME;

static int read_from_host_flash(uint64_t offset,
                                uint32_t size,
                                uint8_t *data_buf)
{
    int rc;
    enum atu_error_t atu_err;
    uint32_t log_addr = HOST_FLASH0_TEMP_BASE_S;
    uint64_t physical_address = HOST_FLASH0_BASE + offset;

    ARM_FLASH_CAPABILITIES DriverCapabilities =
        FLASH_DEV_NAME.GetCapabilities();
    uint8_t data_width = data_width_byte[DriverCapabilities.data_width];

    if (size > METADATA_REGION_SIZE) {
        return -1;
    }

    if ((size / data_width) > (UINT32_MAX - offset)) {
        return -1;
    }

    atu_err = atu_initialize_region(&ATU_DEV_S,
                                    RSE_ATU_REGION_TEMP_SLOT,
                                    log_addr,
                                    physical_address,
                                    METADATA_REGION_SIZE);
    if (atu_err != ATU_ERR_NONE) {
        return -1;
    }

    rc = FLASH_DEV_NAME.ReadData(log_addr - FLASH_BASE_ADDRESS, (void *)data_buf,
                                 size / data_width);
    if (rc != (size / data_width)) {
        return -1;
    }

    atu_err = atu_uninitialize_region(&ATU_DEV_S,
                                      RSE_ATU_REGION_TEMP_SLOT);
    if (atu_err != ATU_ERR_NONE) {
        return -1;
    }

    return 0;
}

static int read_fwu_metadadata_header(uint64_t offset,
                                      struct metadata_header_t *md_header)
{
    int rc;

    rc = read_from_host_flash(offset,
                              sizeof(*md_header),
                              md_header);
    if (rc != 0) {
        return rc;
    }

    return 0;
}

int read_fwu_metadadata(uint64_t offset,
                        struct fwu_metadata_t *metadata)
{
    int rc;

    if (metadata == NULL) {
        return -1;
    }

    rc = read_from_host_flash(offset,
                              sizeof(*metadata),
                              metadata);
    if (rc != 0) {
        return rc;
    }

    return 0;
}

int write_fwu_metadadata(uint64_t offset,
                         const struct fwu_metadata_t *metadata)
{

    int rc;
    enum atu_error_t atu_err;
    uint32_t log_addr = HOST_FLASH0_TEMP_BASE_S;
    uint64_t physical_address = HOST_FLASH0_BASE + offset;

    if (metadata == NULL) {
        return -1;
    }

    ARM_FLASH_INFO *DriverInfo = FLASH_DEV_NAME.GetInfo();
    ARM_FLASH_CAPABILITIES DriverCapabilities =
        FLASH_DEV_NAME.GetCapabilities();
    uint8_t data_width = data_width_byte[DriverCapabilities.data_width];

    if (DriverInfo->sector_size < (sizeof(*metadata))) {
        return -1;
    }

    if ((offset + (sizeof(*metadata))) > HOST_FLASH0_SIZE) {
        return -1;
    }

    atu_err = atu_initialize_region(&ATU_DEV_S,
                                    RSE_ATU_REGION_TEMP_SLOT,
                                    log_addr,
                                    physical_address,
                                    METADATA_REGION_SIZE);
    if (atu_err != ATU_ERR_NONE) {
        return -1;
    }

    rc = FLASH_DEV_NAME.EraseSector(log_addr - FLASH_BASE_ADDRESS);
    if (rc != ARM_DRIVER_OK) {
        return -1;
    }

    rc = FLASH_DEV_NAME.ProgramData(log_addr - FLASH_BASE_ADDRESS,
                                    (void *)metadata,
                                    sizeof(*metadata));
    if (rc < 0 || rc != sizeof(*metadata)) {
        return -1;
    }

    atu_err = atu_uninitialize_region(&ATU_DEV_S,
                                      RSE_ATU_REGION_TEMP_SLOT);
    if (atu_err != ATU_ERR_NONE) {
        return -1;
    }

    return 0;
}

int read_fwu_private_metadadata(uint64_t offset,
                                struct fwu_private_metadata_t *private_metadata)
{
    int rc;

    rc = read_from_host_flash(offset,
                              sizeof(*private_metadata),
                              private_metadata);
    if (rc != 0) {
        return rc;
    }

    return 0;
}

int write_fwu_private_metadadata(uint64_t offset,
                                 const struct fwu_private_metadata_t *private_metadata)
{

    int rc;
    enum atu_error_t atu_err;
    uint32_t log_addr = HOST_FLASH0_TEMP_BASE_S;
    uint64_t physical_address = HOST_FLASH0_BASE + offset;

    ARM_FLASH_CAPABILITIES DriverCapabilities =
        FLASH_DEV_NAME.GetCapabilities();
    ARM_FLASH_INFO *DriverInfo = FLASH_DEV_NAME.GetInfo();
    uint8_t data_width = data_width_byte[DriverCapabilities.data_width];

    if (DriverInfo->sector_size < (sizeof(*private_metadata))) {
        return -1;
    }

    if ((offset + (sizeof(*private_metadata))) > HOST_FLASH0_SIZE) {
        return -1;
    }

    atu_err = atu_initialize_region(&ATU_DEV_S,
                                    RSE_ATU_REGION_TEMP_SLOT,
                                    log_addr,
                                    physical_address,
                                    METADATA_REGION_SIZE);
    if (atu_err != ATU_ERR_NONE) {
        return -1;
    }

    rc = FLASH_DEV_NAME.EraseSector(log_addr - FLASH_BASE_ADDRESS);
    if (rc != ARM_DRIVER_OK) {
        return -1;
    }

    /* Write private metadata */
    rc = FLASH_DEV_NAME.ProgramData(log_addr - FLASH_BASE_ADDRESS,
                                    (void *)private_metadata,
                                    sizeof(*private_metadata));
    if (rc < 0 || rc != sizeof(*private_metadata)) {
        return -1;
    }

    atu_err = atu_uninitialize_region(&ATU_DEV_S,
                                      RSE_ATU_REGION_TEMP_SLOT);
    if (atu_err != ATU_ERR_NONE) {
        return -1;
    }

    return 0;
}

int parse_fwu_metadata(uint64_t md_offset,
                       uint64_t private_md_offset,
                       bool increment_failed_boot,
                       uint8_t *boot_index)
{
    int rc;
    struct metadata_header_t metadata_header;
    struct fwu_private_metadata_t private_md;
    uint32_t calc_crc, active_index, previous_active_index;

    rc = read_fwu_metadadata_header(md_offset,
                                    &metadata_header);
    if (rc != 0) {
        return -1;
    }

    /* DEN0118 A3.2.4 Metadata Integrity check for version 2 */
    calc_crc = crc32((const uint32_t *)(&metadata_header + sizeof(metadata_header.crc_32)),
                     metadata_header.metadata_size - sizeof(metadata_header.crc_32));

    if (metadata_header.crc_32 != calc_crc) {
        return -1;
    }

    active_index = metadata_header.active_index;
    if (active_index >= FWU_BANK_COUNT) {
        return -1;
    }

    previous_active_index = metadata_header.previous_active_index;
    if (previous_active_index >= FWU_BANK_COUNT) {
        return -1;
    }

    /* Read private metadata */
    rc = read_fwu_private_metadadata(private_md_offset,
                                     &private_md);
    if (rc != 0) {
        return -1;
    }

    if (increment_failed_boot) {
        /* Increment and update failed boot count in private metadata */
        private_md.failed_boot_count++;
        rc = write_fwu_private_metadadata(private_md_offset, &private_md);
        if (rc != 0) {
            return -1;
        }
    }

    if ((private_md.failed_boot_count < FWU_MAX_FAILED_BOOT) &&
        ((metadata_header.bank_state[active_index] == BANK_VALID) ||
         (metadata_header.bank_state[active_index] == BANK_ACCEPTED))) {
        /* Images should load from current bank */
        *boot_index = active_index;

    } else if ((active_index != previous_active_index) &&
               ((metadata_header.bank_state[previous_active_index] == BANK_VALID) ||
                (metadata_header.bank_state[previous_active_index] == BANK_ACCEPTED))) {
        /* Boot from previous active bank */
        *boot_index = previous_active_index;

    } else {
        //TODO: One or more images corrupted or partially written
        return -1;
    }

    return 0;
}

int get_active_image_uuid_by_type_uuid(uint64_t md_offset,
                                       uuid_t type_uuid,
                                       uuid_t *image_uuid) {
    struct fwu_metadata_t metadata;
    int rc = 0;
    int idx = 0;

    if (image_uuid == NULL) {
        return -1;
    }

    rc = read_fwu_metadadata(md_offset,
                             &metadata);
    if (rc != 0) {
        return -1;
    }

    rc = -1;
    /* Parse entries */
    for (idx = 0; idx < metadata.fw_desc.num_images; idx++) {
        /* Check type uuid */
        if(memcmp(&type_uuid, &metadata.fw_desc.img_entry[idx].img_type_uuid,
                  sizeof(uuid_t)) == 0) {
            memcpy(image_uuid,
                   &metadata.fw_desc.img_entry[idx].img_bank_info[metadata.header.active_index].img_uuid,
                   sizeof(uuid_t));
            rc = 0;
            break;
        }
    }

    return rc;
}
