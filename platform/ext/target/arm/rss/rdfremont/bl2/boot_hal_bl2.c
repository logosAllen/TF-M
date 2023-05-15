/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "boot_hal.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "boot_measurement.h"
#include "bootutil/bootutil.h"
#include "bootutil/bootutil_log.h"
#include "bootutil/fault_injection_hardening.h"
#include "cmsis.h"
#include "device_definition.h"
#include "flash_map/flash_map.h"
#include "host_base_address.h"
#include "mhu.h"
#include "ni_tower_lib.h"
#include "platform_base_address.h"
#include "platform_regs.h"
#include "psa/crypto.h"
#include "rss_expansion_regs.h"
#include "size_defs.h"
#include "tfm_boot_status.h"
#include "tfm_plat_defs.h"
#include "tfm_plat_otp.h"

#ifdef CRYPTO_HW_ACCELERATOR
#include "crypto_hw.h"
#include "fih.h"
#endif /* CRYPTO_HW_ACCELERATOR */

static uint8_t *lcp_measurement;
static struct boot_measurement_metadata *lcp_measurement_metadata;

static uint32_t chip_id = 0;

/* Read Chip ID and store it in a global variable */
static void read_chip_id()
{
    int err;
    err = tfm_plat_otp_read(PLAT_OTP_ID_RSS_ID,
                        sizeof(chip_id),
                        (uint8_t*)&chip_id);
    if (err != 0)
        return err;

    BOOT_LOG_INF("[BL2] Chip ID: %u", chip_id);
}

static int boot_add_data_to_shared_area(uint8_t        major_type,
                                        uint16_t       minor_type,
                                        size_t         size,
                                        const uint8_t *data)
{
    struct shared_data_tlv_entry tlv_entry = {0};
    struct tfm_boot_data *boot_data;
    uintptr_t tlv_end, offset;

    if (data == NULL) {
        return -1;
    }

    boot_data = (struct tfm_boot_data *)BOOT_TFM_SHARED_DATA_BASE;

    /* Check whether the shared area needs to be initialized. */
    if ((boot_data->header.tlv_magic != SHARED_DATA_TLV_INFO_MAGIC) ||
        (boot_data->header.tlv_tot_len > BOOT_TFM_SHARED_DATA_SIZE)) {

        memset((void *)BOOT_TFM_SHARED_DATA_BASE, 0, BOOT_TFM_SHARED_DATA_SIZE);
        boot_data->header.tlv_magic   = SHARED_DATA_TLV_INFO_MAGIC;
        boot_data->header.tlv_tot_len = SHARED_DATA_HEADER_SIZE;
    }

    /* Get the boundaries of TLV section. */
    tlv_end = BOOT_TFM_SHARED_DATA_BASE + boot_data->header.tlv_tot_len;
    offset  = BOOT_TFM_SHARED_DATA_BASE + SHARED_DATA_HEADER_SIZE;

    /* Check whether TLV entry is already added. Iterates over the TLV section
     * looks for the same entry if found then returns with error.
     */
    while (offset < tlv_end) {
        /* Create local copy to avoid unaligned access */
        memcpy(&tlv_entry, (const void *)offset, SHARED_DATA_ENTRY_HEADER_SIZE);
        if (GET_MAJOR(tlv_entry.tlv_type) == major_type &&
            GET_MINOR(tlv_entry.tlv_type) == minor_type) {

            return -1;
        }

        offset += SHARED_DATA_ENTRY_SIZE(tlv_entry.tlv_len);
    }

    /* Add TLV entry. */
    tlv_entry.tlv_type = SET_TLV_TYPE(major_type, minor_type);
    tlv_entry.tlv_len  = size;

    /* Check integer overflow and overflow of shared data area. */
    if (SHARED_DATA_ENTRY_SIZE(size) >
        (UINT16_MAX - boot_data->header.tlv_tot_len)) {
        return -1;
    } else if ((SHARED_DATA_ENTRY_SIZE(size) + boot_data->header.tlv_tot_len) >
               BOOT_TFM_SHARED_DATA_SIZE) {
        return -1;
    }

    offset = tlv_end;
    memcpy((void *)offset, &tlv_entry, SHARED_DATA_ENTRY_HEADER_SIZE);

    offset += SHARED_DATA_ENTRY_HEADER_SIZE;
    memcpy((void *)offset, data, size);

    boot_data->header.tlv_tot_len += SHARED_DATA_ENTRY_SIZE(size);

    return 0;
}

static int store_measurement(uint8_t index,
                             const uint8_t *measurement,
                             size_t measurement_size,
                             const struct boot_measurement_metadata *metadata,
                             bool lock_measurement)
{
    uint16_t minor_type;
    uint8_t claim;
    int rc;

    minor_type = SET_MBS_MINOR(index, SW_MEASURE_METADATA);
    rc = boot_add_data_to_shared_area(TLV_MAJOR_MBS,
                                      minor_type,
                                      sizeof(struct boot_measurement_metadata),
                                      (const uint8_t *)metadata);
    if (rc) {
        return rc;
    }

    claim = lock_measurement ? SW_MEASURE_VALUE_NON_EXTENDABLE
                             : SW_MEASURE_VALUE;
    minor_type = SET_MBS_MINOR(index, claim);
    rc = boot_add_data_to_shared_area(TLV_MAJOR_MBS,
                                      minor_type,
                                      measurement_size,
                                      measurement);

    return rc;
}

int boot_store_measurement(uint8_t index,
                           const uint8_t *measurement,
                           size_t measurement_size,
                           const struct boot_measurement_metadata *metadata,
                           bool lock_measurement)
{
    uint8_t *test_zero_measurement;

    if (index >= BOOT_MEASUREMENT_SLOT_MAX) {
        return -1;
    }

    /*
     * LCP image requires multiple loads. If slot index is for LCP, then don't
     * add data to the shared area.
     */
    if(index == BOOT_MEASUREMENT_SLOT_RT_0 + RSS_FIRMWARE_LCP_ID) {
        if (measurement_size > PSA_HASH_LENGTH(MEASURED_BOOT_HASH_ALG)) {
            return -1;
        }

        test_zero_measurement =
            (uint8_t *)calloc(measurement_size, sizeof(uint8_t));

        /*
         * If LCP measurements are not stored, store the input measurements.
         * Else, check if the store measurements matches with the input
         * measurements. If those doesn't match, then return -1.
         */
        if (memcmp(lcp_measurement, test_zero_measurement,
                   measurement_size * sizeof(uint8_t)) == 0) {
            memcpy(lcp_measurement, measurement,
                   measurement_size * sizeof(uint8_t));
            memcpy(lcp_measurement_metadata, metadata,
                   sizeof(struct boot_measurement_metadata));
        } else {
            if ((memcmp(measurement, lcp_measurement,
                        measurement_size * sizeof(uint8_t)) != 0) ||
                (memcmp(metadata, lcp_measurement_metadata,
                        sizeof(struct boot_measurement_metadata)) != 0)) {
                return -1;
            }
        }
        return 0;
    }

    return store_measurement(index,
                             measurement,
                             measurement_size,
                             metadata,
                             lock_measurement);
}

static int32_t ni_tower_sysctrl_init(void)
{
    enum atu_error_t atu_err;
    enum atu_roba_t roba_value;
    uint32_t err;
    atu_err = atu_initialize_region(&ATU_DEV_S,
                                    HOST_SYSCTRL_NI_TOWER_ATU_ID,
                                    HOST_SYSCTRL_NI_TOWER_BASE,
                                    (HOST_REMOTE_CHIP_PERIPH_OFFSET(chip_id) +
                                     HOST_SYSCTRL_NI_TOWER_PHYS_BASE),
                                    HOST_SYSCTRL_NI_TOWER_SIZE);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }

    roba_value = ATU_ROBA_SET_1;
    atu_err = set_axnsc(&ATU_DEV_S, roba_value, HOST_SYSCTRL_NI_TOWER_ATU_ID);
    if (atu_err != ATU_ERR_NONE) {
        BOOT_LOG_ERR("BL2: Unable to modify AxNSE");
        return atu_err;
    }

    roba_value = ATU_ROBA_SET_0;
    atu_err = set_axprot1(&ATU_DEV_S, roba_value, HOST_SYSCTRL_NI_TOWER_ATU_ID);
    if (atu_err != ATU_ERR_NONE) {
        BOOT_LOG_ERR("BL2: Unable to modify AxPROT1");
        return atu_err;
    }

    err = program_sysctrl_ni_tower(HOST_REMOTE_CHIP_PERIPH_OFFSET(chip_id));
    if (err != 0) {
        BOOT_LOG_ERR("BL2: Error programming System Control NI-Tower");
        return 1;
    }

    atu_err = atu_uninitialize_region(&ATU_DEV_S, HOST_SYSCTRL_NI_TOWER_ATU_ID);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }

    return 0;
}

static int32_t ni_tower_periph_init(void) {
    enum atu_error_t atu_err;
    enum atu_roba_t roba_value;
    uint32_t err;

    atu_err = atu_initialize_region(&ATU_DEV_S,
                                    HOST_PERIPH_NI_TOWER_ATU_ID,
                                    HOST_PERIPH_NI_TOWER_BASE,
                                    (HOST_REMOTE_CHIP_PERIPH_OFFSET(chip_id) +
                                     HOST_PERIPH_NI_TOWER_PHYS_BASE),
                                    HOST_PERIPH_NI_TOWER_SIZE);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }

    roba_value = ATU_ROBA_SET_1;
    atu_err = set_axnsc(&ATU_DEV_S, roba_value, HOST_PERIPH_NI_TOWER_ATU_ID);
    if (atu_err != ATU_ERR_NONE) {
        BOOT_LOG_ERR("BL2: Unable to modify AxNSE");
        return atu_err;
    }

    roba_value = ATU_ROBA_SET_0;
    atu_err = set_axprot1(&ATU_DEV_S, roba_value, HOST_PERIPH_NI_TOWER_ATU_ID);
    if (atu_err != ATU_ERR_NONE) {
        BOOT_LOG_ERR("BL2: Unable to modify AxPROT1");
        return atu_err;
    }

    err = program_periph_ni_tower();
    if (err != 0) {
        BOOT_LOG_ERR("BL2: Error programming Periph NI-Tower");
        return 1;
    }

    atu_err = atu_uninitialize_region(&ATU_DEV_S, HOST_PERIPH_NI_TOWER_ATU_ID);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }

    return 0;
}

int32_t boot_platform_post_init(void)
{
    int32_t result;

    read_chip_id();

    result = ni_tower_sysctrl_init();
    if (result != 0){
        return result;
    }

#ifdef CRYPTO_HW_ACCELERATOR
    result = crypto_hw_accelerator_init();
    if (result) {
        return 1;
    }

    (void)fih_delay_init();
#endif /* CRYPTO_HW_ACCELERATOR */

    return 0;
}

/*
 * ================================ Secure ====================================
 */

static int boot_platform_pre_load_secure(void)
{
    return 0;
}

static int boot_platform_post_load_secure(void)
{
    return 0;
}

/*
 * ============================ Non-Secure ====================================
 */

static int boot_platform_pre_load_non_secure(void)
{
    return 0;
}

static int boot_platform_post_load_non_secure(void)
{
    return 0;
}

/*
 * =================================== SCP ====================================
 */

static int initialize_rss_scp_mhu(void)
{
    enum mhu_error_t err;
    enum mhu_v3_x_error_t mhuv3err;
    uint8_t ch;
    uint8_t num_ch;

    /* Initialize the RSS to SCP Sender MHU */
    err = mhu_init_sender(&MHU_V3_RSS_TO_SCP_DEV);
    if (err != MHU_ERR_NONE) {
        BOOT_LOG_ERR("BL2: RSS to SCP MHU driver init failed: %d", err);
        return 1;
    }

    /* Initialize the SCP to RSS Receiver MHU */
    err = mhu_init_receiver(&MHU_V3_SCP_TO_RSS_DEV);
    if (err != MHU_ERR_NONE) {
        BOOT_LOG_ERR("BL2: SCP to RSS MHU driver init failed: %d", err);
        return 1;
    }

    mhuv3err = mhu_v3_x_get_num_channel_implemented(&MHU_V3_SCP_TO_RSS_DEV,
            MHU_V3_X_CHANNEL_TYPE_DBCH, &num_ch);
    if (mhuv3err != MHU_V_3_X_ERR_NONE){
        return 1;
    }

    for (ch=0; ch < num_ch; ch++) {
        mhuv3err = mhu_v3_x_doorbell_mask_clear(&MHU_V3_SCP_TO_RSS_DEV, ch,
                UINT32_MAX);
        if (mhuv3err != MHU_V_3_X_ERR_NONE){
            return 1;
        }
    }

    /* Enable SCP to RSS MHUv3 Interrupt */
    NVIC_ClearPendingIRQ(CMU_MHU4_Receiver_IRQn);
    NVIC_EnableIRQ(CMU_MHU4_Receiver_IRQn);

    BOOT_LOG_INF("BL2: RSS to SCP and SCP to RSS MHUs initialized");
    return 0;
}

/* Fuction called before scp firmware is loaded. */
static int boot_platform_pre_load_scp(void)
{
    enum atu_error_t atu_err;
    int32_t mhu_err;
    struct rss_integ_t *integ_layer =
            (struct rss_integ_t *)RSS_INTEG_LAYER_BASE_S;

    BOOT_LOG_INF("BL2: SCP pre load start");

    /* Configure ATUs for loading to areas not directly addressable by RSS. */

    /*
     * Configure RSS ATU to access header region for SCP. The Header part of
     * the region is loaded to a different location to the rest of the image so
     * the start of the code aligns with the start of the memory.
     */
    atu_err = atu_initialize_region(&ATU_DEV_S,
                                    HOST_SCP_IMG_HDR_ATU_ID,
                                    HOST_SCP_HDR_ATU_BASE_S,
                                    HOST_SCP_HDR_PHYS_BASE,
                                    RSS_IMG_HDR_ATU_SIZE);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }
    /* Configure RSS ATU to access SCP SRAM code region */
    atu_err = atu_initialize_region(&ATU_DEV_S,
                                    HOST_SCP_IMG_CODE_ATU_ID,
                                    HOST_SCP_CODE_BASE_S,
                                    HOST_SCP_PHYS_BASE,
                                    HOST_SCP_ATU_SIZE);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }
    /* Configure RSS ATU to access SCP INIT_CTRL region */
    atu_err = atu_initialize_region(&ATU_DEV_S,
                                    HOST_SCP_INIT_CTRL_ATU_ID,
                                    HOST_SCP_INIT_CTRL_BASE_S,
                                    HOST_SCP_INIT_CTRL_PHYS_BASE,
                                    HOST_SCP_INIT_CTRL_SIZE);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }

    /* Enable SCP's ATU Access Permission (ATU AP) */
    integ_layer->atu_ap |= RSS_INTEG_ATU_AP_SCP_ATU;

    /* Initialize RSS to SCP and SCP to RSS MHUs */
    mhu_err = initialize_rss_scp_mhu();
    if (mhu_err) {
        return mhu_err;
    }

    BOOT_LOG_INF("BL2: SCP pre load complete");

    return 0;
}

/* Fuction called after scp firmware is loaded. */
static int boot_platform_post_load_scp(void)
{
    enum atu_error_t atu_err;
    enum mscp_error_t mscp_err;

    BOOT_LOG_INF("BL2: SCP post load start");

    /*
     * Clear the header from the header region. Don't clear the entire ATU
     * region.
     */
    memset(HOST_SCP_IMG_BASE_S, 0, BL2_HEADER_SIZE);

    mscp_err = mscp_driver_release_cpu(&HOST_SCP_DEV);
    if (mscp_err != MSCP_ERR_NONE) {
        BOOT_LOG_ERR("BL2: SCP release failed");
        return 1;
    }
    BOOT_LOG_INF("BL2: SCP is released out of reset");

    /* Close RSS ATU region configured to access RSS header region for SCP */
    atu_err = atu_uninitialize_region(&ATU_DEV_S, HOST_SCP_IMG_HDR_ATU_ID);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }
    /* Close RSS ATU region configured to access SCP SRAM code region */
    atu_err = atu_uninitialize_region(&ATU_DEV_S, HOST_SCP_IMG_CODE_ATU_ID);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }
    /* Close RSS ATU region configured to access SCP INIT_CTRL region */
    atu_err = atu_uninitialize_region(&ATU_DEV_S, HOST_SCP_INIT_CTRL_ATU_ID);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }

    BOOT_LOG_INF("BL2: SCP post load complete");

    return 0;
}

/*
 * =================================== MCP ====================================
 */

/* Fuction called before mcp firmware is loaded. */
static int boot_platform_pre_load_mcp(void)
{
    enum atu_error_t atu_err;

    BOOT_LOG_INF("BL2: MCP pre load start");


    /* Configure ATUs for loading to areas not directly addressable by RSS. */

    /*
     * Configure RSS ATU to access header region for MCP. The Header part of
     * the region is loaded to a different location to the rest of the image so
     * the start of the code aligns with the start of the memory.
     */
    atu_err = atu_initialize_region(&ATU_DEV_S,
                                    HOST_MCP_IMG_HDR_ATU_ID,
                                    HOST_MCP_HDR_ATU_BASE_S,
                                    HOST_MCP_HDR_PHYS_BASE,
                                    RSS_IMG_HDR_ATU_SIZE);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }
    /* Configure RSS ATU to access MCP SRAM code region */
    atu_err = atu_initialize_region(&ATU_DEV_S,
                                    HOST_MCP_IMG_CODE_ATU_ID,
                                    HOST_MCP_CODE_BASE_S,
                                    HOST_MCP_PHYS_BASE,
                                    HOST_MCP_ATU_SIZE);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }
    /* Configure RSS ATU to access MCP INIT_CTRL region */
    atu_err = atu_initialize_region(&ATU_DEV_S,
                                    HOST_MCP_INIT_CTRL_ATU_ID,
                                    HOST_MCP_INIT_CTRL_BASE_S,
                                    HOST_MCP_INIT_CTRL_PHYS_BASE,
                                    HOST_MCP_INIT_CTRL_SIZE);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }

    BOOT_LOG_INF("BL2: MCP pre load complete");

    return 0;
}

/* Fuction called after mcp firmware is loaded. */
static int boot_platform_post_load_mcp(void)
{
    enum atu_error_t atu_err;
    enum mscp_error_t mscp_err;

    BOOT_LOG_INF("BL2: MCP post load start");

    /*
     * Clear the header from the header region. Don't clear the entire ATU
     * region.
     */
    memset(HOST_MCP_IMG_BASE_S, 0, BL2_HEADER_SIZE);

    mscp_err = mscp_driver_release_cpu(&HOST_MCP_DEV);
    if (mscp_err != MSCP_ERR_NONE) {
        BOOT_LOG_ERR("BL2: MCP release failed");
        return 1;
    }
    BOOT_LOG_INF("BL2: MCP is released out of reset");

    /* Close RSS ATU region configured to access RSS header region for MCP */
    atu_err = atu_uninitialize_region(&ATU_DEV_S, HOST_MCP_IMG_HDR_ATU_ID);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }
    /* Close RSS ATU region configured to access MCP SRAM code region */
    atu_err = atu_uninitialize_region(&ATU_DEV_S, HOST_MCP_IMG_CODE_ATU_ID);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }
    /* Close RSS ATU region configured to access MCP INIT_CTRL region */
    atu_err = atu_uninitialize_region(&ATU_DEV_S, HOST_MCP_INIT_CTRL_ATU_ID);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }

    BOOT_LOG_INF("BL2: MCP post load complete");

    return 0;
}

/*
 * =================================== LCP ====================================
 */

static int gpc_smmu_init()
{
    enum atu_roba_t roba_value;
    enum atu_error_t atu_err;

    atu_err = atu_initialize_region(&ATU_DEV_S,
                                    HOST_GPC_SMMU_ATU_ID,
                                     HOST_GPC_SMMU_BASE,
                                    (HOST_REMOTE_CHIP_PERIPH_OFFSET(chip_id) +
                                     HOST_GPC_SMMU_PHYS_BASE),
                                    HOST_GPC_SMMU_SIZE);
    if (atu_err != ATU_ERR_NONE) {
        return atu_err;
    }

    roba_value = ATU_ROBA_SET_1;
    atu_err = set_axnsc(&ATU_DEV_S, roba_value, HOST_GPC_SMMU_ATU_ID);
    if (atu_err != ATU_ERR_NONE) {
        BOOT_LOG_INF("BL2: Unable to modify AxNSE");
        return atu_err;
    }

    roba_value = ATU_ROBA_SET_0;
    atu_err = set_axprot1(&ATU_DEV_S, roba_value, HOST_GPC_SMMU_ATU_ID);
    if (atu_err != ATU_ERR_NONE) {
        BOOT_LOG_INF("BL2: Unable to modify AxPROT1");
        return atu_err;
    }

    /* Disable GPC */
    *(uint32_t *)(HOST_GPC_SMMU_BASE + SMMU_ROOT_CR0) &= ~SMMU_ROOT_CR0_GPCEN;
    /* Allow Access via GPC SMMU */
    *(uint32_t *)(HOST_GPC_SMMU_BASE + SMMU_ROOT_CR0) |= SMMU_ROOT_CR0_ACCESSEN;

    return 0;
}

/* Fuction called before lcp firmware is loaded. */
static int boot_platform_pre_load_lcp(void)
{
    enum atu_error_t atu_err;
    int32_t err;

    BOOT_LOG_INF("BL2: LCP pre load start");

    BOOT_LOG_INF("BL2: Wait for doorbell from SCP before starting LCP...");

    /*
     * Ensure everything is ready for access to the AP system where LCP is
     * located.
     */
    if (host_system_prepare_ap_access() != 0) {
        BOOT_LOG_ERR("BL2: Could not setup access to AP systems.");
        return 1;
    }

    BOOT_LOG_INF("BL2: Doorbell received from SCP!");

    /* Initialize the GPC SMMU for boot time */
    gpc_smmu_init();

    /* Perform Periph NI-Tower programming */
    err = ni_tower_periph_init();
    if (err != 0) {
        return 1;
    }

    /* Intialize LCP boot measurements */
    lcp_measurement = calloc(PSA_HASH_LENGTH(MEASURED_BOOT_HASH_ALG),
                            sizeof(uint8_t));
    lcp_measurement_metadata =
            calloc(1, sizeof(struct boot_measurement_metadata));

    /* Configure ATUs for loading to areas not directly addressable by RSS. */

    /*
     * Configure RSS ATU to access header region for LCP0. The Header part of
     * the region is loaded to a different location to the rest of the image so
     * the start of the code aligns with the start of the memory.
     */
    atu_err = atu_initialize_region(&ATU_DEV_S,
                                    HOST_LCP_IMG_HDR_ATU_ID,
                                    HOST_LCP_HDR_ATU_BASE_S,
                                    (HOST_REMOTE_CHIP_PERIPH_OFFSET(chip_id) +
                                     HOST_LCP_0_PHYS_HDR_BASE),
                                    RSS_IMG_HDR_ATU_SIZE);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }
    /*
     * Configure RSS ATU region to access the Cluster utility space.
     */
    atu_err = atu_initialize_region(&ATU_DEV_S,
                                    HOST_LCP_IMG_CODE_ATU_ID,
                                    HOST_LCP_CODE_BASE_S,
                                    (HOST_REMOTE_CHIP_PERIPH_OFFSET(chip_id) +
                                     HOST_LCP_0_PHYS_BASE),
                                    HOST_LCP_ATU_SIZE);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }

    BOOT_LOG_INF("BL2: LCP pre load complete");

    return 0;
}

/* Fuction called after lcp firmware is loaded. */
static int boot_platform_post_load_lcp(void)
{
    enum atu_error_t atu_err;
    struct boot_rsp rsp;
    int lcp_idx, rc;
    fih_ret fih_rc = FIH_FAILURE;

    BOOT_LOG_INF("BL2: LCP post load start");

    /*
     * Clear the header from the header region, do not clear the entire atu
     * region as could overlap with other data.
     */
    memset(HOST_LCP_IMG_BASE_S, 0, BL2_HEADER_SIZE);

    /* Close RSS ATU region configured to access LCP SRAM code region */
    atu_err = atu_uninitialize_region(&ATU_DEV_S, HOST_LCP_IMG_CODE_ATU_ID);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }

    /* Copy the ITCM contents from LCP0 to other LCPs */
    for (int lcp_idx = 1; lcp_idx < PLAT_LCP_COUNT; lcp_idx++) {
        /*
         * Configure RSS ATU region to access the Cluster utility space and map
         * to the i-th LCP's ITCM
         */
        atu_err = atu_initialize_region(&ATU_DEV_S,
                                        HOST_LCP_IMG_CODE_ATU_ID,
                                        HOST_LCP_CODE_BASE_S,
                                        (HOST_REMOTE_CHIP_PERIPH_OFFSET(chip_id) +
                                         HOST_LCP_N_PHYS_BASE(lcp_idx)),
                                        HOST_LCP_ATU_SIZE);
        if (atu_err != ATU_ERR_NONE) {
            return 1;
        }

        /*
         * Cleaning 'rsp' to avoid accidentally loading
         * the NS image in case of a fault injection attack.
         */
        memset(&rsp, 0, sizeof(struct boot_rsp));

        FIH_CALL(boot_go_for_image_id, fih_rc, &rsp, RSS_FIRMWARE_LCP_ID);
        if (FIH_NOT_EQ(fih_rc, FIH_SUCCESS)) {
            BOOT_LOG_ERR("BL2: Unable to find bootable LCP image");
            FIH_PANIC;
        }

        /*
         * Clear the header from the header region, do not clear the entire atu
         * region as could overlap with other data.
         */
        memset(HOST_LCP_IMG_BASE_S, 0, BL2_HEADER_SIZE);

        /* Close RSS ATU region configured to access LCP SRAM code region */
        atu_err = atu_uninitialize_region(&ATU_DEV_S, HOST_LCP_IMG_CODE_ATU_ID);
        if (atu_err != ATU_ERR_NONE) {
            return 1;
        }
    }

    /*
     * Save the boot measurement after LCP images are loaded.
     */
    rc = store_measurement(
        (uint8_t)BOOT_MEASUREMENT_SLOT_RT_0 + RSS_FIRMWARE_LCP_ID,
        lcp_measurement,
        PSA_HASH_LENGTH(MEASURED_BOOT_HASH_ALG) * sizeof(uint8_t),
        lcp_measurement_metadata, false);
    if (rc) {
        return -1;
    }

    /* Close RSS ATU region configured to access RSS header region for LCP */
    atu_err = atu_uninitialize_region(&ATU_DEV_S, HOST_LCP_IMG_HDR_ATU_ID);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }

    BOOT_LOG_INF("BL2: LCP post load complete");

    return 0;
}

/*
 * ================================== AP BL1 ==================================
 */

/* Fuction called before ap bl1 firmware is loaded. */
static int boot_platform_pre_load_ap_bl1(void)
{
    enum atu_error_t atu_err;

    BOOT_LOG_INF("BL2: AP BL1 pre load start");

    /* Configure RSS ATU to access RSS header region for AP BL1 */
    atu_err = atu_initialize_region(&ATU_DEV_S,
                                    HOST_AP_BL1_IMG_HDR_ATU_ID,
                                    HOST_AP_BL1_HDR_ATU_BASE_S,
                                    (HOST_REMOTE_CHIP_PERIPH_OFFSET(chip_id) +
                                     HOST_AP_BL1_HDR_PHYS_BASE),
                                    RSS_IMG_HDR_ATU_SIZE);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }
    /* Configure RSS ATU to access AP BL1 SRAM code region */
    atu_err = atu_initialize_region(&ATU_DEV_S,
                                    HOST_AP_BL1_IMG_CODE_ATU_ID,
                                    HOST_AP_BL1_CODE_BASE_S,
                                    (HOST_REMOTE_CHIP_PERIPH_OFFSET(chip_id) +
                                     HOST_AP_BL1_PHYS_BASE),
                                    HOST_AP_BL1_ATU_SIZE);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }

    BOOT_LOG_INF("BL2: AP BL1 pre load complete");

    return 0;
}

/* Fuction called after ap bl1 firmware is loaded. */
static int boot_platform_post_load_ap_bl1(void)
{
    enum atu_error_t atu_err;
    enum mhu_v3_x_error_t mhu_error;

    BOOT_LOG_INF("BL2: AP BL1 post load start");

    /* Clear the header from the header region but avoid removing anything that
     * the region may be incidentally overlapping.
     */
    memset(HOST_AP_BL1_IMG_BASE_S, 0, BL2_HEADER_SIZE);

    /* Close RSS ATU region configured to access RSS header region for AP BL1 */
    atu_err = atu_uninitialize_region(&ATU_DEV_S, HOST_AP_BL1_IMG_HDR_ATU_ID);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }
    /* Close RSS ATU region configured to access AP BL1 SRAM code region */
    atu_err = atu_uninitialize_region(&ATU_DEV_S, HOST_AP_BL1_IMG_CODE_ATU_ID);
    if (atu_err != ATU_ERR_NONE) {
        return 1;
    }

    BOOT_LOG_INF("BL2: AP BL1 post load complete");

    return 0;
}

/*
 * ================================= VECTORS ==================================
 */

/*
 * Array of function pointers to call before each image is loaded indexed by
 * image id
 */
static int (*boot_platform_pre_load_vector[RSS_FIRMWARE_COUNT]) (void) = {
    [RSS_FIRMWARE_SECURE_ID]        = boot_platform_pre_load_secure,
#ifndef RSS_LOAD_NS_IMAGE
    [RSS_FIRMWARE_NON_SECURE_ID]    = boot_platform_pre_load_non_secure,
#endif /* RSS_LOAD_NS_IMAGE */
    [RSS_FIRMWARE_SCP_ID]           = boot_platform_pre_load_scp,
    [RSS_FIRMWARE_MCP_ID]           = boot_platform_pre_load_mcp,
    [RSS_FIRMWARE_LCP_ID]           = boot_platform_pre_load_lcp,
    [RSS_FIRMWARE_AP_BL1_ID]        = boot_platform_pre_load_ap_bl1,
};

/*
 * Array of function pointers to call after each image is loaded indexed by
 * image id
 */
static int (*boot_platform_post_load_vector[RSS_FIRMWARE_COUNT]) (void) = {
    [RSS_FIRMWARE_SECURE_ID]        = boot_platform_post_load_secure,
#ifndef RSS_LOAD_NS_IMAGE
    [RSS_FIRMWARE_NON_SECURE_ID]    = boot_platform_post_load_non_secure,
#endif /* RSS_LOAD_NS_IMAGE */
    [RSS_FIRMWARE_SCP_ID]           = boot_platform_post_load_scp,
    [RSS_FIRMWARE_MCP_ID]           = boot_platform_post_load_mcp,
    [RSS_FIRMWARE_LCP_ID]           = boot_platform_post_load_lcp,
    [RSS_FIRMWARE_AP_BL1_ID]        = boot_platform_post_load_ap_bl1,
};

/*
 * ============================== LOAD FUNCTIONS ==============================
 */

int boot_platform_pre_load(uint32_t image_id)
{
    if (image_id >= RSS_FIRMWARE_COUNT) {
        BOOT_LOG_WRN("BL2: no pre load for image %d", image_id);
        return 0;
    }

    return boot_platform_pre_load_vector[image_id]();
}

int boot_platform_post_load(uint32_t image_id)
{
    if (image_id >= RSS_FIRMWARE_COUNT) {
        BOOT_LOG_WRN("BL2: no post load for image %d", image_id);
        return 0;
    }

    return boot_platform_post_load_vector[image_id]();
}

bool boot_platform_should_load_image(uint32_t image_id)
{
#ifndef RSS_LOAD_NS_IMAGE
    if (image_id == RSS_FIRMWARE_NON_SECURE_ID) {
        return false;
    }
#endif /* RSS_LOAD_NS_IMAGE */

    if (image_id >= RSS_FIRMWARE_COUNT) {
        BOOT_LOG_WRN("BL2: Image %d beyond expected Firmware count: %d",
                image_id, RSS_FIRMWARE_COUNT);
        return false;
    }

    return true;
}
