#include "sic_boot.h"

#include "device_definition.h"
#include "bl2_image_id.h"
#include "region_defs.h"
#include "bootutil/bootutil.h"
#include "tfm_plat_otp.h"

extern struct boot_rsp rsp;

#define RSS_ATU_S_IMAGE_XIP_REGION  0
#define RSS_ATU_NS_IMAGE_XIP_REGION 1

#define RSS_SIC_S_IMAGE_DECRYPT_REGION  0
#define RSS_SIC_NS_IMAGE_DECRYPT_REGION 1

#define FLASH_SIC_HTR_SIZE 0x800

struct rss_xip_htr_table {
    uint32_t fw_revision;
    uint32_t nonce[2];
    size_t htr_size;
    uint8_t htr[FLASH_SIC_HTR_SIZE];
};


int sic_boot_init(void)
{
    enum sic_error_t sic_err;

    sic_err = sic_auth_init(&SIC_DEV_S, SIC_DIGEST_SIZE_256,
                            SIC_DIGEST_COMPARE_FIRST_QWORD,
                            RSS_RUNTIME_S_XIP_BASE_S, FLASH_S_PARTITION_SIZE);
    if (sic_err != SIC_ERROR_NONE) {
        return 1;
    }

    sic_err = sic_decrypt_init(&SIC_DEV_S, SIC_DECRYPT_KEYSIZE_256, false);
    if (sic_err != SIC_ERROR_NONE) {
        return 1;
    }

    return 0;
}

int sic_boot_pre_load(uint32_t image_id)
{
    return 0;
}

int sic_boot_post_load(uint32_t image_id)
{
    enum sic_error_t sic_err;
    struct rss_xip_htr_table *table;
    enum atu_error_t atu_err;
    uint32_t key[8];
    enum tfm_plat_err_t plat_err;
    size_t sic_page_size;

    sic_page_size = sic_page_size_get(&SIC_DEV_S);

    switch (image_id) {
    case RSS_BL2_IMAGE_NS:
        table = (struct rss_xip_htr_table*)(BL2_XIP_TABLES_START
                                            + FLASH_SIC_TABLE_SIZE
                                            + BL2_HEADER_SIZE);

        if (rsp.br_image_off == FLASH_AREA_11_OFFSET) {
            atu_err = atu_initialize_region(&ATU_DEV_S,
                                        RSS_ATU_NS_IMAGE_XIP_REGION,
                                        RSS_RUNTIME_NS_XIP_BASE_S,
                                        HOST_FLASH0_BASE + FLASH_AREA_3_OFFSET,
                                        FLASH_AREA_3_SIZE);
            if (atu_err != ATU_ERR_NONE) {
                return 1;
            }
        } else if (rsp.br_image_off == FLASH_AREA_13_OFFSET) {
            atu_err = atu_initialize_region(&ATU_DEV_S,
                                        RSS_ATU_NS_IMAGE_XIP_REGION,
                                        RSS_RUNTIME_NS_XIP_BASE_S,
                                        HOST_FLASH0_BASE + FLASH_AREA_5_OFFSET,
                                        FLASH_AREA_5_SIZE);
            if (atu_err != ATU_ERR_NONE) {
                return 1;
            }
        } else {
            return 1;
        }

        sic_err = sic_auth_table_set(&SIC_DEV_S, (uint32_t*)(table->htr),
                                     table->htr_size,
                                     (RSS_RUNTIME_NS_XIP_BASE_S - SIC_HOST_BASE_S) / sic_page_size * 32);
        if (sic_err != SIC_ERROR_NONE) {
            return 1;
        }

        plat_err = tfm_plat_otp_read(PLAT_OTP_ID_KEY_NON_SECURE_ENCRYPTION,
                                     sizeof(key), (uint8_t*)key);
        if (plat_err != TFM_PLAT_ERR_SUCCESS) {
            return 1;
        }

        sic_err = sic_decrypt_region_enable(&SIC_DEV_S,
                                            RSS_SIC_NS_IMAGE_DECRYPT_REGION,
                                            RSS_RUNTIME_NS_XIP_BASE_S,
                                            FLASH_NS_PARTITION_SIZE,
                                            rsp.br_image_off, table->nonce,
                                            key);
        if (sic_err != SIC_ERROR_NONE) {
            memset(key, 0, sizeof(key));
            return 1;
        }

        break;
    case RSS_BL2_IMAGE_S:
        table = (struct rss_xip_htr_table*)(BL2_XIP_TABLES_START + BL2_HEADER_SIZE);

        if (rsp.br_image_off == FLASH_AREA_10_OFFSET) {
            atu_err = atu_initialize_region(&ATU_DEV_S,
                                        RSS_ATU_S_IMAGE_XIP_REGION,
                                        RSS_RUNTIME_S_XIP_BASE_S,
                                        HOST_FLASH0_BASE + FLASH_AREA_2_OFFSET,
                                        FLASH_AREA_2_SIZE);
            if (atu_err != ATU_ERR_NONE) {
                return 1;
            }
        } else if (rsp.br_image_off == FLASH_AREA_12_OFFSET) {
            atu_err = atu_initialize_region(&ATU_DEV_S,
                                        RSS_ATU_S_IMAGE_XIP_REGION,
                                        RSS_RUNTIME_S_XIP_BASE_S,
                                        HOST_FLASH0_BASE + FLASH_AREA_4_OFFSET,
                                        FLASH_AREA_4_SIZE);
            if (atu_err != ATU_ERR_NONE) {
                return 1;
            }
        } else {
            return 1;
        }

        sic_err = sic_auth_table_set(&SIC_DEV_S, (uint32_t*)(table->htr),
                                     table->htr_size,
                                     (RSS_RUNTIME_S_XIP_BASE_S - SIC_HOST_BASE_S) / sic_page_size * 32);
        if (sic_err != SIC_ERROR_NONE) {
            return 1;
        }

        plat_err = tfm_plat_otp_read(PLAT_OTP_ID_KEY_SECURE_ENCRYPTION,
                                     sizeof(key), (uint8_t*)key);
        if (plat_err != TFM_PLAT_ERR_SUCCESS) {
            return 1;
        }

        sic_err = sic_decrypt_region_enable(&SIC_DEV_S,
                                            RSS_SIC_S_IMAGE_DECRYPT_REGION,
                                            RSS_RUNTIME_S_XIP_BASE_S,
                                            FLASH_S_PARTITION_SIZE,
                                            rsp.br_image_off, table->nonce,
                                            key);

        if (sic_err != SIC_ERROR_NONE) {
            memset(key, 0, sizeof(key));
            return 1;
        }

        break;
    }

    memset(key, 0, sizeof(key));

    return 0;
}

int sic_boot_pre_quit(struct boot_arm_vector_table **vt_cpy)
{
    enum sic_error_t sic_err;

    sic_err = sic_auth_enable(&SIC_DEV_S);
    if (sic_err != SIC_ERROR_NONE) {
    }

    sic_err = sic_enable(&SIC_DEV_S);
    if (sic_err != SIC_ERROR_NONE) {
    }

    *vt_cpy = (struct boot_arm_vector_table *)RSS_RUNTIME_S_XIP_BASE_S;

    return 0;
}
