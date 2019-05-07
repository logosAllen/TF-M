/*
 * Copyright (c) 2018 Arm Limited
 * Copyright (c) 2019, Cypress Semiconductor Corporation. All rights reserved.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <assert.h>
#include <stdio.h> /* for debugging printfs */
#include "cy_prot.h"
#include "device_definition.h"
#include "Driver_MPC.h"
#include "Driver_PPC.h"
#include "pc_config.h"
#include "platform_description.h"
#include "region_defs.h"
#include "target_cfg.h"
#include "RTE_Device.h"

/* Macros to pick linker symbols */
#define REGION(a, b, c) a##b##c
#define REGION_NAME(a, b, c) REGION(a, b, c)
#define REGION_DECLARE(a, b, c) extern uint32_t REGION_NAME(a, b, c)

/* The section names come from the scatter file */
REGION_DECLARE(Load$$LR$$, LR_NS_PARTITION, $$Base);
#ifdef BL2
REGION_DECLARE(Load$$LR$$, LR_SECONDARY_PARTITION, $$Base);
#endif /* BL2 */

const struct memory_region_limits memory_regions = {
    .non_secure_code_start =
        (uint32_t)&REGION_NAME(Load$$LR$$, LR_NS_PARTITION, $$Base) +
        BL2_HEADER_SIZE,

    .non_secure_partition_base =
        (uint32_t)&REGION_NAME(Load$$LR$$, LR_NS_PARTITION, $$Base),

    .non_secure_partition_limit =
        (uint32_t)&REGION_NAME(Load$$LR$$, LR_NS_PARTITION, $$Base) +
        NS_PARTITION_SIZE - 1,
};


#ifdef BL2
REGION_DECLARE(Load$$LR$$, LR_SECONDARY_PARTITION, $$Base);
#endif /* BL2 */

/* SMPU drivers */
extern ARM_DRIVER_MPC Driver_SMPU0_MPC;
extern ARM_DRIVER_MPC Driver_SMPU1_MPC;
extern ARM_DRIVER_MPC Driver_SMPU2_MPC;
extern ARM_DRIVER_MPC Driver_SMPU3_MPC;
extern ARM_DRIVER_MPC Driver_SMPU4_MPC;
extern ARM_DRIVER_MPC Driver_SMPU5_MPC;
extern ARM_DRIVER_MPC Driver_SMPU6_MPC;
extern ARM_DRIVER_MPC Driver_SMPU7_MPC;
extern ARM_DRIVER_MPC Driver_SMPU8_MPC;
extern ARM_DRIVER_MPC Driver_SMPU9_MPC;
extern ARM_DRIVER_MPC Driver_SMPU10_MPC;
extern ARM_DRIVER_MPC Driver_SMPU11_MPC;
extern ARM_DRIVER_MPC Driver_SMPU12_MPC;
extern ARM_DRIVER_MPC Driver_SMPU13_MPC;

/* PPU drivers */
extern ARM_DRIVER_PPC Driver_PR0_PPC;
extern ARM_DRIVER_PPC Driver_PR1_PPC;
extern ARM_DRIVER_PPC Driver_PR2_PPC;
extern ARM_DRIVER_PPC Driver_PR3_PPC;
extern ARM_DRIVER_PPC Driver_PR4_PPC;
extern ARM_DRIVER_PPC Driver_PR5_PPC;
extern ARM_DRIVER_PPC Driver_PR6_PPC;
extern ARM_DRIVER_PPC Driver_PR7_PPC;
extern ARM_DRIVER_PPC Driver_PR8_PPC;
extern ARM_DRIVER_PPC Driver_PR9_PPC;
extern ARM_DRIVER_PPC Driver_PR10_PPC;
extern ARM_DRIVER_PPC Driver_PR11_PPC;
extern ARM_DRIVER_PPC Driver_PR12_PPC;
extern ARM_DRIVER_PPC Driver_PR13_PPC;
extern ARM_DRIVER_PPC Driver_PR14_PPC;
extern ARM_DRIVER_PPC Driver_PR15_PPC;
extern ARM_DRIVER_PPC Driver_GR0_PPC;
extern ARM_DRIVER_PPC Driver_GR1_PPC;
extern ARM_DRIVER_PPC Driver_GR2_PPC;
extern ARM_DRIVER_PPC Driver_GR3_PPC;
extern ARM_DRIVER_PPC Driver_GR4_PPC;
extern ARM_DRIVER_PPC Driver_GR6_PPC;
extern ARM_DRIVER_PPC Driver_GR9_PPC;
extern ARM_DRIVER_PPC Driver_GR10_PPC;
extern ARM_DRIVER_PPC Driver_GR_MMIO0_PPC;
extern ARM_DRIVER_PPC Driver_GR_MMIO1_PPC;
extern ARM_DRIVER_PPC Driver_GR_MMIO2_PPC;
extern ARM_DRIVER_PPC Driver_GR_MMIO3_PPC;
extern ARM_DRIVER_PPC Driver_GR_MMIO4_PPC;
extern ARM_DRIVER_PPC Driver_GR_MMIO6_PPC;
extern ARM_DRIVER_PPC Driver_GR_MMIO9_PPC;
extern ARM_DRIVER_PPC Driver_GR_MMIO10_PPC;
extern ARM_DRIVER_PPC Driver_SL_PERI_GR1_PPC;
extern ARM_DRIVER_PPC Driver_SL_CRYPTO_PPC;
extern ARM_DRIVER_PPC Driver_SL_PERI_GR2_PPC;
extern ARM_DRIVER_PPC Driver_SL_CPUSS_PPC;
extern ARM_DRIVER_PPC Driver_SL_FAULT_PPC;
extern ARM_DRIVER_PPC Driver_SL_IPC_PPC;
extern ARM_DRIVER_PPC Driver_SL_PROT_PPC;
extern ARM_DRIVER_PPC Driver_SL_FLASHC_PPC;
extern ARM_DRIVER_PPC Driver_SL_SRSS_PPC;
extern ARM_DRIVER_PPC Driver_SL_BACKUP_PPC;
extern ARM_DRIVER_PPC Driver_SL_DW0_PPC;
extern ARM_DRIVER_PPC Driver_SL_DW1_PPC;
extern ARM_DRIVER_PPC Driver_SL_EFUSE_PPC;
extern ARM_DRIVER_PPC Driver_SL_PROFILE_PPC;
extern ARM_DRIVER_PPC Driver_RG_IPC_STRUCT0_PPC;
extern ARM_DRIVER_PPC Driver_RG_IPC_STRUCT1_PPC;
extern ARM_DRIVER_PPC Driver_RG_IPC_STRUCT2_PPC;
extern ARM_DRIVER_PPC Driver_RG_IPC_STRUCT3_PPC;
extern ARM_DRIVER_PPC Driver_RG_IPC_STRUCT4_PPC;
extern ARM_DRIVER_PPC Driver_RG_IPC_STRUCT5_PPC;
extern ARM_DRIVER_PPC Driver_RG_IPC_STRUCT6_PPC;
extern ARM_DRIVER_PPC Driver_RG_IPC_STRUCT7_PPC;
extern ARM_DRIVER_PPC Driver_RG_IPC_INTR_STRUCT0_PPC;
extern ARM_DRIVER_PPC Driver_RG_IPC_INTR_STRUCT1_PPC;
extern ARM_DRIVER_PPC Driver_RG_IPC_INTR_STRUCT2_PPC;
extern ARM_DRIVER_PPC Driver_RG_IPC_INTR_STRUCT3_PPC;
extern ARM_DRIVER_PPC Driver_RG_IPC_INTR_STRUCT4_PPC;
extern ARM_DRIVER_PPC Driver_RG_IPC_INTR_STRUCT5_PPC;
extern ARM_DRIVER_PPC Driver_RG_IPC_INTR_STRUCT6_PPC;
extern ARM_DRIVER_PPC Driver_RG_IPC_INTR_STRUCT7_PPC;
extern ARM_DRIVER_PPC Driver_RG_DW0_DW_CH_STRUCT0_PPC;
extern ARM_DRIVER_PPC Driver_RG_DW0_DW_CH_STRUCT1_PPC;
extern ARM_DRIVER_PPC Driver_RG_DW0_DW_CH_STRUCT2_PPC;
extern ARM_DRIVER_PPC Driver_RG_DW0_DW_CH_STRUCT3_PPC;
extern ARM_DRIVER_PPC Driver_RG_DW1_DW_CH_STRUCT0_PPC;
extern ARM_DRIVER_PPC Driver_RG_DW1_DW_CH_STRUCT1_PPC;
extern ARM_DRIVER_PPC Driver_RG_DW1_DW_CH_STRUCT2_PPC;
extern ARM_DRIVER_PPC Driver_RG_DW1_DW_CH_STRUCT3_PPC;
extern ARM_DRIVER_PPC Driver_RG_SMPU_PPC;
extern ARM_DRIVER_PPC Driver_RG_MPU_CM0P_PPC;
extern ARM_DRIVER_PPC Driver_RG_MPU_CRYPTO_PPC;
extern ARM_DRIVER_PPC Driver_RG_MPU_CM4_PPC;
extern ARM_DRIVER_PPC Driver_RG_MPU_TC_PPC;
extern ARM_DRIVER_PPC Driver_SL_PERI_GR3_PPC;
extern ARM_DRIVER_PPC Driver_SL_HSIOM_PPC;
extern ARM_DRIVER_PPC Driver_SL_GPIO_PPC;
extern ARM_DRIVER_PPC Driver_SL_SMARTIO_PPC;
extern ARM_DRIVER_PPC Driver_SL_UDB_PPC;
extern ARM_DRIVER_PPC Driver_SL_LPCOMP_PPC;
extern ARM_DRIVER_PPC Driver_SL_CSD_PPC;
extern ARM_DRIVER_PPC Driver_SL_TCPWM0_PPC;
extern ARM_DRIVER_PPC Driver_SL_TCPWM1_PPC;
extern ARM_DRIVER_PPC Driver_SL_LCD_PPC;
extern ARM_DRIVER_PPC Driver_SL_BLE_PPC;
extern ARM_DRIVER_PPC Driver_SL_USBFS_PPC;
extern ARM_DRIVER_PPC Driver_SL_PERI_GR4_PPC;
extern ARM_DRIVER_PPC Driver_SL_SMIF_PPC;
extern ARM_DRIVER_PPC Driver_SL_PERI_GR6_PPC;
extern ARM_DRIVER_PPC Driver_SL_SCB0_PPC;
extern ARM_DRIVER_PPC Driver_SL_SCB1_PPC;
extern ARM_DRIVER_PPC Driver_SL_SCB2_PPC;
extern ARM_DRIVER_PPC Driver_SL_SCB3_PPC;
extern ARM_DRIVER_PPC Driver_SL_SCB4_PPC;
extern ARM_DRIVER_PPC Driver_SL_SCB5_PPC;
extern ARM_DRIVER_PPC Driver_SL_SCB6_PPC;
extern ARM_DRIVER_PPC Driver_SL_SCB7_PPC;
extern ARM_DRIVER_PPC Driver_SL_SCB8_PPC;
extern ARM_DRIVER_PPC Driver_SL_PERI_GR9_PPC;
extern ARM_DRIVER_PPC Driver_SL_PASS_PPC;
extern ARM_DRIVER_PPC Driver_SL_PERI_GR10_PPC;
extern ARM_DRIVER_PPC Driver_SL_I2S_PPC;
extern ARM_DRIVER_PPC Driver_SL_PDM_PPC;

/* To write into AIRCR register, 0x5FA value must be write to the VECTKEY field,
 * otherwise the processor ignores the write.
 */
#define SCB_AIRCR_WRITE_MASK ((0x5FAUL << SCB_AIRCR_VECTKEY_Pos))

struct tfm_spm_partition_platform_data_t tfm_peripheral_std_uart = {
        SCB5_BASE,
        SCB5_BASE + 0xFFF,
        -1,
        -1
};

void enable_fault_handlers(void)
{
    /* Fault handles enable registers are not present in Cortex-M0+ */
}

void system_reset_cfg(void)
{
    uint32_t reg_value = SCB->AIRCR;

    /* Clear SCB_AIRCR_VECTKEY value */
    reg_value &= ~(uint32_t)(SCB_AIRCR_VECTKEY_Msk);

    /* Set Access Key (0x05FA must be written to this field) */
    reg_value |= (uint32_t)(SCB_AIRCR_WRITE_MASK);

    SCB->AIRCR = reg_value;
}

void tfm_spm_hal_init_debug(void)
{
    printf("%s()\n", __func__);
}

void nvic_interrupt_target_state_cfg(void)
{
    printf("%s()\n", __func__);
}

void nvic_interrupt_enable(void)
{
#if 0
    /* MPC interrupt enabling */
    Driver_EFLASH0_MPC.EnableInterrupt();
    Driver_CODE_SRAM_MPC.EnableInterrupt();
    NVIC_EnableIRQ(S_MPC_COMBINED_IRQn);

    /* PPC interrupt enabling */
    /* Clear pending PPC interrupts */
    /* In the PPC configuration function, we have used the Non-Secure
     * Privilege Control Block to grant unprivilged NS access to some
     * peripherals used by NS. That triggers a PPC0 exception as that
     * register is meant for NS privileged access only. Clear it here
     */
    Driver_APB_PPC0.ClearInterrupt();

    /* Enable PPC interrupts for APB PPC */
    Driver_APB_PPC0.EnableInterrupt();
    Driver_APB_PPC1.EnableInterrupt();
    Driver_APB_PPCEXP0.EnableInterrupt();
    Driver_APB_PPCEXP1.EnableInterrupt();
    NVIC_EnableIRQ(S_PPC_COMBINED_IRQn);
#endif
}

static cy_en_prot_status_t set_bus_master_attr(void)
{
    cy_en_prot_status_t ret;

    printf("%s()\n", __func__);

    /* Cortex-M4 - Unprivileged (ignored?), Non-secure, PC=6 */
    ret = Cy_Prot_ConfigBusMaster(CPUSS_MS_ID_CM4, true, false, HOST_PCS_MASK);
    if (ret != CY_PROT_SUCCESS) {
        return ret;
    }
    ret = Cy_Prot_SetActivePC(CPUSS_MS_ID_CM4, CY_PROT_PC6);
    if (ret != CY_PROT_SUCCESS) {
        return ret;
    }

    /* Test Controller - Unprivileged, Non-secure, PC=7 */
    ret = Cy_Prot_ConfigBusMaster(CPUSS_MS_ID_TC, false, false, TC_PC_MASK);
    if (ret != CY_PROT_SUCCESS) {
        return ret;
    }
    ret = Cy_Prot_SetActivePC(CPUSS_MS_ID_TC, CY_PROT_PC7);
    if (ret != CY_PROT_SUCCESS) {
        return ret;
    }

    /* Crypto - Privileged, Secure, PC=1 */
    ret = Cy_Prot_ConfigBusMaster(CPUSS_MS_ID_CRYPTO, true, true, SECURE_PCS_MASK);
    if (ret != CY_PROT_SUCCESS) {
        return ret;
    }
    ret = Cy_Prot_SetActivePC(CPUSS_MS_ID_CRYPTO, CY_PROT_PC1);
    if (ret != CY_PROT_SUCCESS) {
        return ret;
    }

    /* Cortex-M0+ - Privileged (ignored?), Secure, PC=1 */
    ret = Cy_Prot_ConfigBusMaster(CPUSS_MS_ID_CM0, true, true, SECURE_PCS_MASK);
    if (ret != CY_PROT_SUCCESS) {
        return ret;
    }
    ret = Cy_Prot_SetActivePC(CPUSS_MS_ID_CM0, CY_PROT_PC1);
    if (ret != CY_PROT_SUCCESS) {
        return ret;
    }

    return CY_PROT_SUCCESS;
}

void bus_masters_cfg(void)
{
    cy_en_prot_status_t ret = set_bus_master_attr();
    if (ret) printf("set_bus_master_attr() returned %d\n", ret);
    assert(ret == CY_PROT_SUCCESS);
}

void sau_and_idau_cfg(void)
{
    /* No SAU or IDAU on Cortex-M0+ */
}

/* Only allow privileged secure PC=1 bus masters to change unconfigured SMPUs */
static cy_en_prot_status_t protect_unconfigured_smpus(void)
{
    /* TODO This matches COMMON_SMPU_MASTER_CONFIG - try to de-duplicate */
    const cy_stc_smpu_cfg_t smpu_config = {
        .userPermission = CY_PROT_PERM_R,
        .privPermission = CY_PROT_PERM_RW,
        .secure = true,
        .pcMatch = false,
        .pcMask = ONLY_BL2_SPM_MASK,
    };
    cy_en_prot_status_t ret;
    int i;
    uint32_t att0, att1;

    for (i = 0; i < CPUSS_PROT_SMPU_STRUCT_NR; i++)
    {
        att0 = PROT->SMPU.SMPU_STRUCT[i].ATT0;
        att1 = PROT->SMPU.SMPU_STRUCT[i].ATT1;

        if ((_FLD2VAL(PROT_SMPU_SMPU_STRUCT_ATT0_ENABLED, att0) == 0)
            && (_FLD2VAL(PROT_SMPU_SMPU_STRUCT_ATT1_ENABLED, att1) == 0))
        {
            printf("%s() - protecting unconfigured SMPU %d\n", __func__, i);
            ret = Cy_Prot_ConfigSmpuMasterStruct(&PROT->SMPU.SMPU_STRUCT[i], &smpu_config);
            if (ret != CY_PROT_SUCCESS)
            {
                break;
            }
            ret = Cy_Prot_EnableSmpuMasterStruct(&PROT->SMPU.SMPU_STRUCT[i]);
            if (ret != CY_PROT_SUCCESS)
            {
                break;
            }
        }
    }

    return ret;
}

void mpc_init_cfg(void)
{
    uint32_t ret;
    cy_en_prot_status_t cy_ret;

    printf("%s()\n", __func__);

    printf("memory_regions.non_secure_code_start = %#x\n", memory_regions.non_secure_code_start);
    printf("memory_regions.non_secure_partition_base = %#x\n", memory_regions.non_secure_partition_base);
    printf("memory_regions.non_secure_partition_limit = %#x\n", memory_regions.non_secure_partition_limit);

#if RTE_SMPU13
    ret = Driver_SMPU13_MPC.Initialize();
    if (ret) printf("Driver_SMPU13_MPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_SMPU12
    ret = Driver_SMPU12_MPC.Initialize();
    if (ret) printf("Driver_SMPU12_MPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_SMPU11
    ret = Driver_SMPU11_MPC.Initialize();
    if (ret) printf("Driver_SMPU11_MPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_SMPU10
    ret = Driver_SMPU10_MPC.Initialize();
    if (ret) printf("Driver_SMPU10_MPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_SMPU9
    ret = Driver_SMPU9_MPC.Initialize();
    if (ret) printf("Driver_SMPU9_MPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_SMPU8
    ret = Driver_SMPU8_MPC.Initialize();
    if (ret) printf("Driver_SMPU8_MPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_SMPU7
    ret = Driver_SMPU7_MPC.Initialize();
    if (ret) printf("Driver_SMPU7_MPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_SMPU6
    ret = Driver_SMPU6_MPC.Initialize();
    if (ret) printf("Driver_SMPU6_MPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_SMPU5
    ret = Driver_SMPU5_MPC.Initialize();
    if (ret) printf("Driver_SMPU5_MPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_SMPU4
    ret = Driver_SMPU4_MPC.Initialize();
    if (ret) printf("Driver_SMPU4_MPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_SMPU3
    ret = Driver_SMPU3_MPC.Initialize();
    if (ret) printf("Driver_SMPU3_MPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_SMPU2
    ret = Driver_SMPU2_MPC.Initialize();
    if (ret) printf("Driver_SMPU2_MPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_SMPU1
    ret = Driver_SMPU1_MPC.Initialize();
    if (ret) printf("Driver_SMPU1_MPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_SMPU0
    ret = Driver_SMPU0_MPC.Initialize();
    if (ret) printf("Driver_SMPU0_MPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif

    /* Now protect all unconfigured SMPUs */
    cy_ret = protect_unconfigured_smpus();
    if (ret) printf("protect_unconfigured_smpus() returned %d\n", cy_ret);
    assert(cy_ret == CY_PROT_SUCCESS);

    __DSB();
    __ISB();
}

void mpc_revert_non_secure_to_secure_cfg(void)
{
    printf("%s()\n", __func__);
}

void ppc_init_cfg(void)
{
    uint32_t ret;

    printf("%s()\n", __func__);

#if RTE_PPU_PR0
    ret = Driver_PR0_PPC.Initialize();
    if (ret) printf("Driver_PR0_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_PR1
    ret = Driver_PR1_PPC.Initialize();
    if (ret) printf("Driver_PR1_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_PR2
    ret = Driver_PR2_PPC.Initialize();
    if (ret) printf("Driver_PR2_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_PR3
    ret = Driver_PR3_PPC.Initialize();
    if (ret) printf("Driver_PR3_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_PR4
    ret = Driver_PR4_PPC.Initialize();
    if (ret) printf("Driver_PR4_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_PR5
    ret = Driver_PR5_PPC.Initialize();
    if (ret) printf("Driver_PR5_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_PR6
    ret = Driver_PR6_PPC.Initialize();
    if (ret) printf("Driver_PR6_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_PR7
    ret = Driver_PR7_PPC.Initialize();
    if (ret) printf("Driver_PR7_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_PR8
    ret = Driver_PR8_PPC.Initialize();
    if (ret) printf("Driver_PR8_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_PR9
    ret = Driver_PR9_PPC.Initialize();
    if (ret) printf("Driver_PR9_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_PR10
    ret = Driver_PR10_PPC.Initialize();
    if (ret) printf("Driver_PR10_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_PR11
    ret = Driver_PR11_PPC.Initialize();
    if (ret) printf("Driver_PR11_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_PR12
    ret = Driver_PR12_PPC.Initialize();
    if (ret) printf("Driver_PR12_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_PR13
    ret = Driver_PR13_PPC.Initialize();
    if (ret) printf("Driver_PR13_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_PR14
    ret = Driver_PR14_PPC.Initialize();
    if (ret) printf("Driver_PR14_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_PR15
    ret = Driver_PR15_PPC.Initialize();
    if (ret) printf("Driver_PR15_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_GR0
    ret = Driver_GR0_PPC.Initialize();
    if (ret) printf("Driver_GR0_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_GR1
    ret = Driver_GR1_PPC.Initialize();
    if (ret) printf("Driver_GR1_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_GR2
    ret = Driver_GR2_PPC.Initialize();
    if (ret) printf("Driver_GR2_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_GR3
    ret = Driver_GR3_PPC.Initialize();
    if (ret) printf("Driver_GR3_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_GR4
    ret = Driver_GR4_PPC.Initialize();
    if (ret) printf("Driver_GR4_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_GR6
    ret = Driver_GR6_PPC.Initialize();
    if (ret) printf("Driver_GR6_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_GR9
    ret = Driver_GR9_PPC.Initialize();
    if (ret) printf("Driver_GR9_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_GR10
    ret = Driver_GR10_PPC.Initialize();
    if (ret) printf("Driver_GR10_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_GR_MMIO0
    ret = Driver_GR_MMIO0_PPC.Initialize();
    if (ret) printf("Driver_GR_MMIO0_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_GR_MMIO1
    ret = Driver_GR_MMIO1_PPC.Initialize();
    if (ret) printf("Driver_GR_MMIO1_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_GR_MMIO2
    ret = Driver_GR_MMIO2_PPC.Initialize();
    if (ret) printf("Driver_GR_MMIO2_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_GR_MMIO3
    ret = Driver_GR_MMIO3_PPC.Initialize();
    if (ret) printf("Driver_GR_MMIO3_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_GR_MMIO4
    ret = Driver_GR_MMIO4_PPC.Initialize();
    if (ret) printf("Driver_GR_MMIO4_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_GR_MMIO6
    ret = Driver_GR_MMIO6_PPC.Initialize();
    if (ret) printf("Driver_GR_MMIO6_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_GR_MMIO9
    ret = Driver_GR_MMIO9_PPC.Initialize();
    if (ret) printf("Driver_GR_MMIO9_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_GR_MMIO10
    ret = Driver_GR_MMIO10_PPC.Initialize();
    if (ret) printf("Driver_GR_MMIO10_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_PPU_GR_MMIO0
    ret = Driver_SL_PERI_GR1_PPC.Initialize();
    if (ret) printf("Driver_SL_PERI_GR1_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_CRYPTO
    ret = Driver_SL_CRYPTO_PPC.Initialize();
    if (ret) printf("Driver_SL_CRYPTO_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_PERI_GR2
    ret = Driver_SL_PERI_GR2_PPC.Initialize();
    if (ret) printf("Driver_SL_PERI_GR2_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_CPUSS
    ret = Driver_SL_CPUSS_PPC.Initialize();
    if (ret) printf("Driver_SL_CPUSS_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_FAULT
    ret = Driver_SL_FAULT_PPC.Initialize();
    if (ret) printf("Driver_SL_FAULT_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_IPC
    ret = Driver_SL_IPC_PPC.Initialize();
    if (ret) printf("Driver_SL_IPC_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_PROT
    ret = Driver_SL_PROT_PPC.Initialize();
    if (ret) printf("Driver_SL_PROT_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_FLASHC
    ret = Driver_SL_FLASHC_PPC.Initialize();
    if (ret) printf("Driver_SL_FLASHC_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_SRSS
    ret = Driver_SL_SRSS_PPC.Initialize();
    if (ret) printf("Driver_SL_SRSS_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_BACKUP
    ret = Driver_SL_BACKUP_PPC.Initialize();
    if (ret) printf("Driver_SL_BACKUP_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_DW0
    ret = Driver_SL_DW0_PPC.Initialize();
    if (ret) printf("Driver_SL_DW0_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_DW1
    ret = Driver_SL_DW1_PPC.Initialize();
    if (ret) printf("Driver_SL_DW1_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_EFUSE
    ret = Driver_SL_EFUSE_PPC.Initialize();
    if (ret) printf("Driver_SL_EFUSE_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_PROFILE
    ret = Driver_SL_PROFILE_PPC.Initialize();
    if (ret) printf("Driver_SL_PROFILE_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_IPC_STRUCT0
    ret = Driver_RG_IPC_STRUCT0_PPC.Initialize();
    if (ret) printf("Driver_RG_IPC_STRUCT0_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_IPC_STRUCT1
    ret = Driver_RG_IPC_STRUCT1_PPC.Initialize();
    if (ret) printf("Driver_RG_IPC_STRUCT1_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_IPC_STRUCT2
    ret = Driver_RG_IPC_STRUCT2_PPC.Initialize();
    if (ret) printf("Driver_RG_IPC_STRUCT2_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_IPC_STRUCT3
    ret = Driver_RG_IPC_STRUCT3_PPC.Initialize();
    if (ret) printf("Driver_RG_IPC_STRUCT3_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_IPC_STRUCT4
    ret = Driver_RG_IPC_STRUCT4_PPC.Initialize();
    if (ret) printf("Driver_RG_IPC_STRUCT4_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_IPC_STRUCT5
    ret = Driver_RG_IPC_STRUCT5_PPC.Initialize();
    if (ret) printf("Driver_RG_IPC_STRUCT5_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_IPC_STRUCT6
    ret = Driver_RG_IPC_STRUCT6_PPC.Initialize();
    if (ret) printf("Driver_RG_IPC_STRUCT6_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_IPC_STRUCT7
    ret = Driver_RG_IPC_STRUCT7_PPC.Initialize();
    if (ret) printf("Driver_RG_IPC_STRUCT7_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_IPC_INTR_STRUCT0
    ret = Driver_RG_IPC_INTR_STRUCT0_PPC.Initialize();
    if (ret) printf("Driver_RG_IPC_INTR_STRUCT0_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_IPC_INTR_STRUCT1
    ret = Driver_RG_IPC_INTR_STRUCT1_PPC.Initialize();
    if (ret) printf("Driver_RG_IPC_INTR_STRUCT1_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_IPC_INTR_STRUCT2
    ret = Driver_RG_IPC_INTR_STRUCT2_PPC.Initialize();
    if (ret) printf("Driver_RG_IPC_INTR_STRUCT2_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_IPC_INTR_STRUCT3
    ret = Driver_RG_IPC_INTR_STRUCT3_PPC.Initialize();
    if (ret) printf("Driver_RG_IPC_INTR_STRUCT3_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_IPC_INTR_STRUCT4
    ret = Driver_RG_IPC_INTR_STRUCT4_PPC.Initialize();
    if (ret) printf("Driver_RG_IPC_INTR_STRUCT4_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_IPC_INTR_STRUCT5
    ret = Driver_RG_IPC_INTR_STRUCT5_PPC.Initialize();
    if (ret) printf("Driver_RG_IPC_INTR_STRUCT5_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_IPC_INTR_STRUCT6
    ret = Driver_RG_IPC_INTR_STRUCT6_PPC.Initialize();
    if (ret) printf("Driver_RG_IPC_INTR_STRUCT6_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_IPC_INTR_STRUCT7
    ret = Driver_RG_IPC_INTR_STRUCT7_PPC.Initialize();
    if (ret) printf("Driver_RG_IPC_INTR_STRUCT7_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_DW0_DW_CH_STRUCT0
    ret = Driver_RG_DW0_DW_CH_STRUCT0_PPC.Initialize();
    if (ret) printf("Driver_RG_DW0_DW_CH_STRUCT0_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_DW0_DW_CH_STRUCT1
    ret = Driver_RG_DW0_DW_CH_STRUCT1_PPC.Initialize();
    if (ret) printf("Driver_RG_DW0_DW_CH_STRUCT1_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_DW0_DW_CH_STRUCT2
    ret = Driver_RG_DW0_DW_CH_STRUCT2_PPC.Initialize();
    if (ret) printf("Driver_RG_DW0_DW_CH_STRUCT2_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_DW0_DW_CH_STRUCT3
    ret = Driver_RG_DW0_DW_CH_STRUCT3_PPC.Initialize();
    if (ret) printf("Driver_RG_DW0_DW_CH_STRUCT3_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_DW1_DW_CH_STRUCT0
    ret = Driver_RG_DW1_DW_CH_STRUCT0_PPC.Initialize();
    if (ret) printf("Driver_RG_DW1_DW_CH_STRUCT0_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_DW1_DW_CH_STRUCT1
    ret = Driver_RG_DW1_DW_CH_STRUCT1_PPC.Initialize();
    if (ret) printf("Driver_RG_DW1_DW_CH_STRUCT1_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_DW1_DW_CH_STRUCT2
    ret = Driver_RG_DW1_DW_CH_STRUCT2_PPC.Initialize();
    if (ret) printf("Driver_RG_DW1_DW_CH_STRUCT2_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_DW1_DW_CH_STRUCT3
    ret = Driver_RG_DW1_DW_CH_STRUCT3_PPC.Initialize();
    if (ret) printf("Driver_RG_DW1_DW_CH_STRUCT3_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_SMPU
    ret = Driver_RG_SMPU_PPC.Initialize();
    if (ret) printf("Driver_RG_SMPU_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_MPU_CM0P
    ret = Driver_RG_MPU_CM0P_PPC.Initialize();
    if (ret) printf("Driver_RG_MPU_CM0P_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_MPU_CRYPTO
    ret = Driver_RG_MPU_CRYPTO_PPC.Initialize();
    if (ret) printf("Driver_RG_MPU_CRYPTO_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_MPU_CM4
    ret = Driver_RG_MPU_CM4_PPC.Initialize();
    if (ret) printf("Driver_RG_MPU_CM4_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_RG_MPU_TC
    ret = Driver_RG_MPU_TC_PPC.Initialize();
    if (ret) printf("Driver_RG_MPU_TC_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_PERI_GR3
    ret = Driver_SL_PERI_GR3_PPC.Initialize();
    if (ret) printf("Driver_SL_PERI_GR3_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_HSIOM
    ret = Driver_SL_HSIOM_PPC.Initialize();
    if (ret) printf("Driver_SL_HSIOM_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_GPIO
    ret = Driver_SL_GPIO_PPC.Initialize();
    if (ret) printf("Driver_SL_GPIO_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_SMARTIO
    ret = Driver_SL_SMARTIO_PPC.Initialize();
    if (ret) printf("Driver_SL_SMARTIO_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_UDB
    ret = Driver_SL_UDB_PPC.Initialize();
    if (ret) printf("Driver_SL_UDB_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_LPCOMP
    ret = Driver_SL_LPCOMP_PPC.Initialize();
    if (ret) printf("Driver_SL_LPCOMP_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_CSD
    ret = Driver_SL_CSD_PPC.Initialize();
    if (ret) printf("Driver_SL_CSD_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_TCPWM0
    ret = Driver_SL_TCPWM0_PPC.Initialize();
    if (ret) printf("Driver_SL_TCPWM0_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_TCPWM1
    ret = Driver_SL_TCPWM1_PPC.Initialize();
    if (ret) printf("Driver_SL_TCPWM1_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_LCD
    ret = Driver_SL_LCD_PPC.Initialize();
    if (ret) printf("Driver_SL_LCD_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_BLE
    ret = Driver_SL_BLE_PPC.Initialize();
    if (ret) printf("Driver_SL_BLE_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_USBFS
    ret = Driver_SL_USBFS_PPC.Initialize();
    if (ret) printf("Driver_SL_USBFS_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_PERI_GR4
    ret = Driver_SL_PERI_GR4_PPC.Initialize();
    if (ret) printf("Driver_SL_PERI_GR4_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_SMIF
    ret = Driver_SL_SMIF_PPC.Initialize();
    if (ret) printf("Driver_SL_SMIF_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_PERI_GR6
    ret = Driver_SL_PERI_GR6_PPC.Initialize();
    if (ret) printf("Driver_SL_PERI_GR6_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_SCB0
    ret = Driver_SL_SCB0_PPC.Initialize();
    if (ret) printf("Driver_SL_SCB0_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_SCB1
    ret = Driver_SL_SCB1_PPC.Initialize();
    if (ret) printf("Driver_SL_SCB1_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_SCB2
    ret = Driver_SL_SCB2_PPC.Initialize();
    if (ret) printf("Driver_SL_SCB2_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_SCB3
    ret = Driver_SL_SCB3_PPC.Initialize();
    if (ret) printf("Driver_SL_SCB3_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_SCB4
    ret = Driver_SL_SCB4_PPC.Initialize();
    if (ret) printf("Driver_SL_SCB4_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_SCB5
    ret = Driver_SL_SCB5_PPC.Initialize();
    if (ret) printf("Driver_SL_SCB5_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_SCB6
    ret = Driver_SL_SCB6_PPC.Initialize();
    if (ret) printf("Driver_SL_SCB6_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_SCB7
    ret = Driver_SL_SCB7_PPC.Initialize();
    if (ret) printf("Driver_SL_SCB7_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_SCB8
    ret = Driver_SL_SCB8_PPC.Initialize();
    if (ret) printf("Driver_SL_SCB8_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_PERI_GR9
    ret = Driver_SL_PERI_GR9_PPC.Initialize();
    if (ret) printf("Driver_SL_PERI_GR9_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_PASS
    ret = Driver_SL_PASS_PPC.Initialize();
    if (ret) printf("Driver_SL_PASS_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_PERI_GB10
    ret = Driver_SL_PERI_GR10_PPC.Initialize();
    if (ret) printf("Driver_SL_PERI_GR10_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_I2S
    ret = Driver_SL_I2S_PPC.Initialize();
    if (ret) printf("Driver_SL_I2S_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif
#if RTE_GR_PPU_SL_PDM
    ret = Driver_SL_PDM_PPC.Initialize();
    if (ret) printf("Driver_SL_PDM_PPC.Initialize() returned %d\n", ret);
    assert(ret == ARM_DRIVER_OK);
#endif

    __DSB();
    __ISB();
}
#if 0
void ppc_configure_to_non_secure(enum ppc_bank_e bank, uint16_t pos)
{
    printf("%s()\n", __func__);
}

void ppc_configure_to_secure(enum ppc_bank_e bank, uint16_t pos)
{
    printf("%s()\n", __func__);
}

void ppc_en_secure_unpriv(enum ppc_bank_e bank, uint16_t pos)
{
    printf("%s()\n", __func__);
}

void ppc_clr_secure_unpriv(enum ppc_bank_e bank, uint16_t pos)
{
    printf("%s()\n", __func__);
}
#endif
void ppc_clear_irq(void)
{
    printf("%s()\n", __func__);
}
