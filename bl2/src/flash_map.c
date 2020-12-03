/*
 * Copyright (c) 2019-2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdbool.h>
#include "target.h"
#include "flash_map/flash_map.h"
#include "flash_map_backend/flash_map_backend.h"
#include "bootutil/bootutil_log.h"
#include "Driver_Flash.h"
/* When flash_layout does not define FLASH_DRIVER_LIST_CNT */
/* a single flash_list is defined */
#if !defined(FLASH_DRIVER_LIST_CNT)
#define FLASH_DRIVER_LIST_CNT  (1)
/* default config with a single flash driver */
#define FLASH_DEVICE_AREA_0_ID          (FLASH_DEVICE_ID)
#define FLASH_DEVICE_AREA_1_ID          (FLASH_DEVICE_ID)
#define FLASH_DEVICE_AREA_2_ID          (FLASH_DEVICE_ID)
#define FLASH_DEVICE_AREA_3_ID          (FLASH_DEVICE_ID)
#define FLASH_DEVICE_AREA_SCRATCH_ID    (FLASH_DEVICE_ID)
#define FLASH_NUM_AREA_0                (0)
#define FLASH_NUM_AREA_1                (0)
#define FLASH_NUM_AREA_2                (0)
#define FLASH_NUM_AREA_3                (0)
#define FLASH_NUM_AREA_SCRATCH          (0)
/* Flash device name must be specified by target */
extern ARM_DRIVER_FLASH FLASH_DEV_NAME;
/* Default flash_list */
flash_driver_list flash_list[FLASH_DRIVER_LIST_CNT] = {{
    .driver = (void*)&FLASH_DEV_NAME,
    .dev_id = FLASH_DEVICE_ID,
    .dev_base = FLASH_DEVICE_BASE}
};
#else
extern flash_driver_list flash_list[FLASH_DRIVER_LIST_CNT];
#endif
#define ARRAY_SIZE(arr) (sizeof(arr)/sizeof((arr)[0]))

/*  macro to access driver from flash_list */
#define DRIVER_LIST(num) ((ARM_DRIVER_FLASH *)flash_list[num].driver)

static const struct flash_area flash_map[] = {
    {
        .fa_id = FLASH_AREA_0_ID,
        .fa_device_id = FLASH_DEVICE_AREA_0_ID,
        .fa_num = FLASH_NUM_AREA_0,
        .fa_off = FLASH_AREA_0_OFFSET,
        .fa_size = FLASH_AREA_0_SIZE,
    },
    {
        .fa_id = FLASH_AREA_2_ID,
        .fa_device_id = FLASH_DEVICE_AREA_2_ID,
        .fa_num = FLASH_NUM_AREA_2,
        .fa_off = FLASH_AREA_2_OFFSET,
        .fa_size = FLASH_AREA_2_SIZE,
    },
#if (MCUBOOT_IMAGE_NUMBER == 2)
    {
        .fa_id = FLASH_AREA_1_ID,
        .fa_device_id = FLASH_DEVICE_AREA_1_ID,
        .fa_num = FLASH_NUM_AREA_1,
        .fa_off = FLASH_AREA_1_OFFSET,
        .fa_size = FLASH_AREA_1_SIZE,
    },
    {
        .fa_id = FLASH_AREA_3_ID,
        .fa_device_id = FLASH_DEVICE_AREA_3_ID,
        .fa_num = FLASH_NUM_AREA_3,
        .fa_off = FLASH_AREA_3_OFFSET,
        .fa_size = FLASH_AREA_3_SIZE,
    },
#endif
    {
        .fa_id = FLASH_AREA_SCRATCH_ID,
        .fa_device_id = FLASH_DEVICE_AREA_SCRATCH_ID,
        .fa_num = FLASH_NUM_AREA_SCRATCH,
        .fa_off = FLASH_AREA_SCRATCH_OFFSET,
        .fa_size = FLASH_AREA_SCRATCH_SIZE,
    },
};

static const int flash_map_entry_num = ARRAY_SIZE(flash_map);

/*
 * `open` a flash area.  The `area` in this case is not the individual
 * sectors, but describes the particular flash area in question.
 */
int flash_area_open(uint8_t id, const struct flash_area **area)
{
    int i;

    BOOT_LOG_DBG("area %d", id);

    for (i = 0; i < flash_map_entry_num; i++) {
        if (id == flash_map[i].fa_id) {
            break;
        }
    }
    if (i == flash_map_entry_num) {
        return -1;
    }
    /* Check flash_list element */
    if ((flash_map[i].fa_num > FLASH_DRIVER_LIST_CNT) ||
        (flash_list[flash_map[i].fa_num].dev_id !=\
         flash_map[i].fa_device_id)) {
        return -1;
    }
    *area = &flash_map[i];
    return 0;
}

void flash_area_close(const struct flash_area *area)
{
    /* Nothing to do. */
}

int flash_area_read(const struct flash_area *area, uint32_t off, void *dst,
                    uint32_t len)
{
    BOOT_LOG_DBG("read area=%d, off=%#x, len=%#x", area->fa_id, off, len);
    return DRIVER_LIST(area->fa_num)->ReadData(area->fa_off + off, dst, len);;
}

int flash_area_write(const struct flash_area *area, uint32_t off,
                     const void *src, uint32_t len)
{
    BOOT_LOG_DBG("write area=%d, off=%#x, len=%#x", area->fa_id, off, len);
    return DRIVER_LIST(area->fa_num)->ProgramData(area->fa_off + off, src, len);
}

int flash_area_erase(const struct flash_area *area, uint32_t off, uint32_t len)
{
    ARM_FLASH_INFO *flash_info;
    uint32_t deleted_len = 0;
    int32_t rc = 0;

    BOOT_LOG_DBG("erase area=%d, off=%#x, len=%#x", area->fa_id, off, len);
    flash_info = DRIVER_LIST(area->fa_num)->GetInfo();

    if (flash_info->sector_info == NULL) {
        /* Uniform sector layout */
        while (deleted_len < len) {
            rc = DRIVER_LIST(area->fa_num)->EraseSector(area->fa_off + off);
            if (rc != 0) {
                break;
            }
            deleted_len += flash_info->sector_size;
            off         += flash_info->sector_size;
        }
    } else {
        /* Inhomogeneous sector layout, explicitly defined
         * Currently not supported.
         */
    }

    return rc;
}

uint32_t flash_area_align(const struct flash_area *area)
{
    ARM_FLASH_INFO *flash_info;

    flash_info = DRIVER_LIST(area->fa_num)->GetInfo();
    return flash_info->program_unit;
}
