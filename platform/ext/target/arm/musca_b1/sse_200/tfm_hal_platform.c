/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>

#include "cmsis.h"
#include "compiler_ext_defs.h"
#include "target_cfg.h"
#include "tfm_hal_platform.h"
#include "tfm_plat_defs.h"
#include "tfm_spm_log.h"
#include "uart_stdout.h"

enum tfm_hal_status_t tfm_hal_platform_init(void)
{
    enum tfm_plat_err_t plat_err = TFM_PLAT_ERR_SYSTEM_ERR;

    plat_err = enable_fault_handlers();
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return TFM_HAL_ERROR_GENERIC;
    }

    plat_err = system_reset_cfg();
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return TFM_HAL_ERROR_GENERIC;
    }

    plat_err = init_debug();
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return TFM_HAL_ERROR_GENERIC;
    }

    __enable_irq();
    stdio_init();

    plat_err = nvic_interrupt_target_state_cfg();
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return TFM_HAL_ERROR_GENERIC;
    }

    plat_err = nvic_interrupt_enable();
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return TFM_HAL_ERROR_GENERIC;
    }

    return TFM_HAL_SUCCESS;
}

__used __naked uint32_t _stack_pointer(void)
{
    __asm(
        "mov    r0, sp \n"
        "bx lr \n"
    );
}

__used __naked uint32_t _psp_stack_pointer(void)
{
    __asm(
        ".syntax unified \n"
        "mrs  r0, psp \n"
        "bx lr \n"
    );
}

extern struct thread_t *p_curr_thrd;
int stdio_output_string(const unsigned char *str, uint32_t len);

#define MAX_DIGIT_BITS 12  /* 8 char for number, 2 for '0x' and 2 for '\r\n' */
const static char HEX_TABLE[] = {'0', '1', '2', '3', '4', '5', '6', '7',
                                 '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};
static void to_hex(uint32_t value, char msg[])
{
    int i = MAX_DIGIT_BITS - 1;

    msg[i--] = '\n';
    msg[i--] = '\r';
    for (; i > 1; i--, value >>= 4) {
        msg[i] = HEX_TABLE[value & 0xF];
    }
    msg[i--] = 'x';
    msg[i--] = '0';
}

void tfm_hal_system_reset(void)
{
    uint32_t *pstk, i;
    char msg[MAX_DIGIT_BITS + 2] = {0};

    __disable_irq();

    pstk = (uint32_t *)_stack_pointer();
    for(i = 0; i < 32; i++)
    {
        to_hex(pstk[i], msg);
        stdio_output_string((const unsigned char *)msg, sizeof(msg));
    }
    to_hex((uint32_t)pstk, msg);
    stdio_output_string((const unsigned char *)msg, sizeof(msg));

    pstk = (uint32_t *)_psp_stack_pointer();
    for(i = 0; i < 64; i++)
    {
        to_hex(pstk[i], msg);
        stdio_output_string((const unsigned char *)msg, sizeof(msg));
    }
    to_hex((uint32_t)pstk, msg);
    stdio_output_string((const unsigned char *)msg, sizeof(msg));

    to_hex((uint32_t)p_curr_thrd, msg);
    stdio_output_string((const unsigned char *)msg, sizeof(msg));

    while(1);

    mpc_revert_non_secure_to_secure_cfg();

    NVIC->ICPR[0] = UINT32_MAX;         /* Clear all pending interrupts */
    NVIC->ICPR[1] = UINT32_MAX;         /* Clear all pending interrupts */
    NVIC->ICPR[2] = UINT32_MAX;         /* Clear all pending interrupts */
    NVIC->ICPR[3] = UINT32_MAX;         /* Clear all pending interrupts */
    NVIC->ICPR[4] = UINT32_MAX;         /* Clear all pending interrupts */
    NVIC->ICPR[5] = UINT32_MAX;         /* Clear all pending interrupts */
    NVIC->ICPR[6] = UINT32_MAX;         /* Clear all pending interrupts */
    NVIC->ICPR[7] = UINT32_MAX;         /* Clear all pending interrupts */

    NVIC_SystemReset();
}
