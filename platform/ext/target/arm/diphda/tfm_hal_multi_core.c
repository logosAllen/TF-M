/*
 * Copyright (c) 2018-2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "device_definition.h"
#include "platform_base_address.h"
#include "tfm_hal_multi_core.h"

#include "xilinx_pg153_axi_qspi_controller_drv.h"

#define HOST_SYS_RST_CTRL_OFFSET 0x0
#define HOST_CPU_CORE0_WAKEUP_OFFSET 0x308

void tfm_hal_boot_ns_cpu(uintptr_t start_addr)
{
    /* Switch the flash controller to XiP mode for the host */
    select_xip_mode(&AXI_QSPI_DEV_S);

    volatile uint32_t *bir_base = (uint32_t *)DIPHDA_HOST_BIR_BASE;

    /* Program Boot Instruction Register to jump to BL32 base address
     * at 0x02003000, corresponding assembler instructions are as below.
     * e51f1000     ldr r1, [pc, #-0]
     * e12fff11     bx  r1
     * 02003000     .word   0x02003000
     */
    bir_base[0] = 0xE51F1000;
    bir_base[1] = 0xE12fff11;
    bir_base[2] = 0x02003000;

    volatile uint32_t *reset_ctl_reg = (uint32_t *)(DIPHDA_BASE_SCR_BASE
                                                    + HOST_SYS_RST_CTRL_OFFSET);
    volatile uint32_t *reset_ctl_wakeup_reg =
                        (uint32_t *)(DIPHDA_HOST_BASE_SYSTEM_CONTROL_BASE
                                     + HOST_CPU_CORE0_WAKEUP_OFFSET);

    /* wakeup CORE0 before bringing it out of reset */
    *reset_ctl_wakeup_reg = 0x1;

    /* Clear HOST_SYS_RST_CTRL register to bring host out of RESET */
    *reset_ctl_reg = 0;

    (void) start_addr;
}

void tfm_hal_wait_for_ns_cpu_ready(void)
{
    /* Synchronization between Host and SE is done by OpenAMP */
}

void tfm_hal_get_mem_security_attr(const void *p, size_t s,
                                   struct security_attr_info_t *p_attr)
{
    /* Check static memory layout to get memory attributes */
    tfm_get_mem_region_security_attr(p, s, p_attr);
}

void tfm_hal_get_secure_access_attr(const void *p, size_t s,
                                    struct mem_attr_info_t *p_attr)
{
    /* Check static memory layout to get memory attributes */
    tfm_get_secure_mem_region_attr(p, s, p_attr);
}

void tfm_hal_get_ns_access_attr(const void *p, size_t s,
                                struct mem_attr_info_t *p_attr)
{
    /* Check static memory layout to get memory attributes */
    tfm_get_ns_mem_region_attr(p, s, p_attr);
}
