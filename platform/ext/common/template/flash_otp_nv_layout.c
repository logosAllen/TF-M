/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/* NOTE: For the security of the protected storage system, the bootloader
 * rollback protection, and the protection of cryptographic material  it is
 * CRITICAL to use a internal (in-die) persistent memory for the implementation
 * of the OTP_NV_COUNTERS flash area.
 */

#include "flash_otp_nv_layout.h"

#include "tfm_plat_defs.h"
#include "Driver_Flash.h"
#include "flash_layout.h"

/* Compilation time checks to be sure the defines are well defined */
#ifndef TFM_OTP_NV_COUNTERS_AREA_ADDR
#error "TFM_OTP_NV_COUNTERS_AREA_ADDR must be defined in flash_layout.h"
#endif

#ifndef TFM_OTP_NV_COUNTERS_BACKUP_AREA_ADDR
#error "TFM_OTP_NV_COUNTERS_BACKUP_AREA_ADDR must be defined in flash_layout.h"
#endif

#ifndef TFM_OTP_NV_COUNTERS_AREA_SIZE
#error "TFM_OTP_NV_COUNTERS_AREA_SIZE must be defined in flash_layout.h"
#endif

#ifndef TFM_OTP_NV_COUNTERS_SECTOR_SIZE
#error "TFM_OTP_NV_COUNTERS_SECTOR_SIZE must be defined in flash_layout.h"
#endif
#ifndef OTP_NV_COUNTERS_FLASH_DEV_NAME
    #ifndef TFM_HAL_ITS_FLASH_DRIVER
    #error "OTP_NV_COUNTERS_FLASH_DEV_NAME or TFM_HAL_ITS_FLASH_DRIVER must be defined in flash_layout.h"
    #else
    #define OTP_NV_COUNTERS_FLASH_DEV_NAME TFM_HAL_ITS_FLASH_DRIVER
    #endif
#endif
/* End of compilation time checks to be sure the defines are well defined */

#define OTP_NV_COUNTERS_INITIALIZED 0xC0DE8112U
#define OTP_NV_COUNTERS_IS_VALID    0x3072C0DEU

/* Import the CMSIS flash device driver */
extern ARM_DRIVER_FLASH OTP_NV_COUNTERS_FLASH_DEV_NAME;

enum tfm_plat_err_t read_otp_nv_counters_flash(struct flash_otp_nv_counters_region_t *values)
{
    enum tfm_plat_err_t err = TFM_PLAT_ERR_SUCCESS;

    err = OTP_NV_COUNTERS_FLASH_DEV_NAME.ReadData(TFM_OTP_NV_COUNTERS_AREA_ADDR,
                                      values,
                                      sizeof(struct flash_otp_nv_counters_region_t));
    if (err != ARM_DRIVER_OK) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    return err;
}

static enum tfm_plat_err_t make_backup(void)
{
    enum tfm_plat_err_t err = TFM_PLAT_ERR_SUCCESS;
    struct flash_otp_nv_counters_region_t values;
    size_t idx;

    err = read_otp_nv_counters_flash(&values);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    for (idx = TFM_OTP_NV_COUNTERS_BACKUP_AREA_ADDR;
         idx < TFM_OTP_NV_COUNTERS_BACKUP_AREA_ADDR + TFM_OTP_NV_COUNTERS_AREA_SIZE;
         idx += TFM_OTP_NV_COUNTERS_SECTOR_SIZE) {
        err = OTP_NV_COUNTERS_FLASH_DEV_NAME.EraseSector(idx);
        if (err != ARM_DRIVER_OK) {
            return TFM_PLAT_ERR_SYSTEM_ERR;
        }
    }

    err = OTP_NV_COUNTERS_FLASH_DEV_NAME.ProgramData(TFM_OTP_NV_COUNTERS_BACKUP_AREA_ADDR,
                                                     &values,
                                                     sizeof(struct flash_otp_nv_counters_region_t) -
                                                     sizeof(values.is_valid));
    if (err != ARM_DRIVER_OK) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    err = OTP_NV_COUNTERS_FLASH_DEV_NAME.ProgramData(TFM_OTP_NV_COUNTERS_BACKUP_AREA_ADDR +
                                                     sizeof(struct flash_otp_nv_counters_region_t) -
                                                     sizeof(values.is_valid),
                                                     &values.is_valid,
                                                     sizeof(values.is_valid));
    if (err != ARM_DRIVER_OK) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

}

enum tfm_plat_err_t write_otp_nv_counters_flash(struct flash_otp_nv_counters_region_t *values)
{
    enum tfm_plat_err_t err = TFM_PLAT_ERR_SUCCESS;
    struct flash_otp_nv_counters_region_t curr_values;
    size_t idx;

    err = read_otp_nv_counters_flash(&curr_values);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    for (idx = 0; idx < sizeof(struct flash_otp_nv_counters_region_t); idx++) {
        ((uint8_t*)&curr_values)[idx] |= ((uint8_t*)values)[idx];
    }

    if (memcmp(values, &curr_values, sizeof(struct flash_otp_nv_counters_region_t))) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    for (idx = TFM_OTP_NV_COUNTERS_AREA_ADDR;
         idx < TFM_OTP_NV_COUNTERS_AREA_ADDR + TFM_OTP_NV_COUNTERS_AREA_SIZE;
         idx += TFM_OTP_NV_COUNTERS_SECTOR_SIZE) {
        err = OTP_NV_COUNTERS_FLASH_DEV_NAME.EraseSector(idx);
        if (err != ARM_DRIVER_OK) {
            return TFM_PLAT_ERR_SYSTEM_ERR;
        }
    }

    err = OTP_NV_COUNTERS_FLASH_DEV_NAME.ProgramData(TFM_OTP_NV_COUNTERS_AREA_ADDR,
                                                     &curr_values,
                                                     sizeof(struct flash_otp_nv_counters_region_t) -
                                                     sizeof(curr_values.is_valid));
    if (err != ARM_DRIVER_OK) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    err = OTP_NV_COUNTERS_FLASH_DEV_NAME.ProgramData(TFM_OTP_NV_COUNTERS_AREA_ADDR +
                                                     sizeof(struct flash_otp_nv_counters_region_t) -
                                                     sizeof(curr_values.is_valid),
                                                     &curr_values.is_valid,
                                                     sizeof(curr_values.is_valid));
    if (err != ARM_DRIVER_OK) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    err = make_backup();
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    return err;
}

static enum tfm_plat_err_t restore_backup(void)
{
    enum tfm_plat_err_t err = TFM_PLAT_ERR_SUCCESS;
    struct flash_otp_nv_counters_region_t values;

    err = OTP_NV_COUNTERS_FLASH_DEV_NAME.ReadData(TFM_OTP_NV_COUNTERS_BACKUP_AREA_ADDR,
                                      &values,
                                      sizeof(struct flash_otp_nv_counters_region_t));
    if (err != ARM_DRIVER_OK) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    err = write_otp_nv_counters_flash(&values);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    return err;
}

enum tfm_plat_err_t init_otp_nv_counters_flash(void)
{
    enum tfm_plat_err_t err = TFM_PLAT_ERR_SUCCESS;
    struct flash_otp_nv_counters_region_t values;
    /* struct flash_otp_nv_counters_region_t backup_values; */
    size_t idx;

    if ((TFM_OTP_NV_COUNTERS_AREA_SIZE) < sizeof(struct flash_otp_nv_counters_region_t)) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    err = OTP_NV_COUNTERS_FLASH_DEV_NAME.Initialize(NULL);
    if (err != ARM_DRIVER_OK) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    err = read_otp_nv_counters_flash(&values);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    if (values.init_value != OTP_NV_COUNTERS_INITIALIZED
     || values.is_valid   != OTP_NV_COUNTERS_IS_VALID) {
        err = OTP_NV_COUNTERS_FLASH_DEV_NAME.ReadData(TFM_OTP_NV_COUNTERS_BACKUP_AREA_ADDR,
                                          &values,
                                          sizeof(struct flash_otp_nv_counters_region_t));
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }

        if (values.init_value == OTP_NV_COUNTERS_INITIALIZED) {
            err = restore_backup();
            if (err != TFM_PLAT_ERR_SUCCESS) {
                return err;
            }
        } else {
            err = read_otp_nv_counters_flash(&values);
            if (err != TFM_PLAT_ERR_SUCCESS) {
                return err;
            }

            memset(&values, 0, sizeof(struct flash_otp_nv_counters_region_t));
            values.init_value = OTP_NV_COUNTERS_INITIALIZED;
            values.is_valid   = OTP_NV_COUNTERS_IS_VALID;

            for (idx = TFM_OTP_NV_COUNTERS_AREA_ADDR;
                 idx < TFM_OTP_NV_COUNTERS_AREA_ADDR + TFM_OTP_NV_COUNTERS_AREA_SIZE;
                 idx += TFM_OTP_NV_COUNTERS_SECTOR_SIZE) {
                err = OTP_NV_COUNTERS_FLASH_DEV_NAME.EraseSector(idx);
                if (err != ARM_DRIVER_OK) {
                    return TFM_PLAT_ERR_SYSTEM_ERR;
                }
            }

            err = OTP_NV_COUNTERS_FLASH_DEV_NAME.ProgramData(TFM_OTP_NV_COUNTERS_AREA_ADDR,
                                                 &values,
                                                 sizeof(struct flash_otp_nv_counters_region_t));
            if (err != ARM_DRIVER_OK) {
                return TFM_PLAT_ERR_SYSTEM_ERR;
            }

            err = make_backup();
            if (err != TFM_PLAT_ERR_SUCCESS) {
                return err;
            }
        }
    }

    return err;
}
