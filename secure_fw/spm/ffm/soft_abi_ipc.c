/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include "compiler_ext_defs.h"
#include "current.h"
#include "spm_ipc.h"
#include "tfm_psa_call_param.h"
#include "psa/client.h"
#include "psa/service.h"

__naked uint32_t psa_framework_version_direct(void)
{
    __asm volatile(
        ".syntax unified                                    \n"
        "push   {r0-r3}                                     \n"
        "ldr    r1, =tfm_spm_client_psa_framework_version   \n"
        "push   {r1, lr}                                    \n"
        "mov    r0, sp                                      \n"
        "bl     %0                                          \n"
        "pop    {r1, lr}                                    \n"
        "pop    {r0-r3}                                     \n"
        "bx     lr                                          \n"
        :: "i" (soft_abi_ipc_handler)
    );
}

__naked uint32_t psa_version_direct(uint32_t sid)
{
    __asm volatile(
        ".syntax unified                                    \n"
        "push   {r0-r3}                                     \n"
        "ldr    r1, =tfm_spm_client_psa_version             \n"
        "push   {r1, lr}                                    \n"
        "mov    r0, sp                                      \n"
        "bl     %0                                          \n"
        "pop    {r1, lr}                                    \n"
        "pop    {r0-r3}                                     \n"
        "bx     lr                                          \n"
        :: "i" (soft_abi_ipc_handler)
    );
}

__naked psa_handle_t psa_connect_direct(uint32_t sid, uint32_t version)
{
    __asm volatile(
        ".syntax unified                                    \n"
        "push   {r0-r3}                                     \n"
        "ldr    r1, =tfm_spm_client_psa_connect             \n"
        "push   {r1, lr}                                    \n"
        "mov    r0, sp                                      \n"
        "bl     %0                                          \n"
        "pop    {r1, lr}                                    \n"
        "pop    {r0-r3}                                     \n"
        "bx     lr                                          \n"
        :: "i" (soft_abi_ipc_handler)
    );
}

__naked static psa_status_t psa_call_param_pack_direct(psa_handle_t handle,
                                                       uint32_t ctrl_param,
                                                       const psa_invec *in_vec,
                                                       psa_outvec *out_vec)
{
    __asm volatile(
        ".syntax unified                                    \n"
        "push   {r0-r3}                                     \n"
        "ldr    r1, =tfm_spm_client_psa_call                \n"
        "push   {r1, lr}                                    \n"
        "mov    r0, sp                                      \n"
        "bl     %0                                          \n"
        "pop    {r1, lr}                                    \n"
        "pop    {r0-r3}                                     \n"
        "bx     lr                                          \n"
        :: "i" (soft_abi_ipc_handler)
    );
}

__naked void psa_close_direct(psa_handle_t handle)
{
    __asm volatile(
        ".syntax unified                                    \n"
        "push   {r0-r3}                                     \n"
        "ldr    r1, =tfm_spm_client_psa_close               \n"
        "push   {r1, lr}                                    \n"
        "mov    r0, sp                                      \n"
        "bl     %0                                          \n"
        "pop    {r1, lr}                                    \n"
        "pop    {r0-r3}                                     \n"
        "bx     lr                                          \n"
        :: "i" (soft_abi_ipc_handler)
    );
}

__naked psa_signal_t psa_wait_direct(psa_signal_t signal_mask,
                                     uint32_t timeout)
{
    __asm volatile(
        ".syntax unified                                    \n"
        "push   {r0-r3}                                     \n"
        "ldr    r1, =tfm_spm_partition_psa_wait             \n"
        "push   {r1, lr}                                    \n"
        "mov    r0, sp                                      \n"
        "bl     %0                                          \n"
        "pop    {r1, lr}                                    \n"
        "pop    {r0-r3}                                     \n"
        "bx     lr                                          \n"
        :: "i" (soft_abi_ipc_handler)
    );
}

__naked psa_status_t psa_get_direct(psa_signal_t signal, psa_msg_t *msg)
{
    __asm volatile(
        ".syntax unified                                    \n"
        "push   {r0-r3}                                     \n"
        "ldr    r1, =tfm_spm_partition_psa_get              \n"
        "push   {r1, lr}                                    \n"
        "mov    r0, sp                                      \n"
        "bl     %0                                          \n"
        "pop    {r1, lr}                                    \n"
        "pop    {r0-r3}                                     \n"
        "bx     lr                                          \n"
        :: "i" (soft_abi_ipc_handler)
    );
}

__naked void psa_set_rhandle_direct(psa_handle_t msg_handle, void *rhandle)
{
    __asm volatile(
        ".syntax unified                                    \n"
        "push   {r0-r3}                                     \n"
        "ldr    r1, =tfm_spm_partition_psa_wait             \n"
        "push   {r1, lr}                                    \n"
        "mov    r0, sp                                      \n"
        "bl     %0                                          \n"
        "pop    {r1, lr}                                    \n"
        "pop    {r0-r3}                                     \n"
        "bx     lr                                          \n"
        :: "i" (soft_abi_ipc_handler)
    );
}

__naked size_t psa_read_direct(psa_handle_t msg_handle, uint32_t invec_idx,
                               void *buffer, size_t num_bytes)
{
    __asm volatile(
        ".syntax unified                                        \n"
        "push   {r0-r3}                                         \n"
        "ldr    r1, =tfm_spm_partition_psa_read                 \n"
        "push   {r1, lr}                                        \n"
        "mov    r0, sp                                          \n"
        "bl     %0                                              \n"
        "pop    {r1, lr}                                        \n"
        "pop    {r0-r3}                                         \n"
        "bx     lr                                              \n"
        :: "i" (soft_abi_ipc_handler)
    );
}

__naked size_t psa_skip_direct(psa_handle_t msg_handle,
                               uint32_t invec_idx, size_t num_bytes)
{
    __asm volatile(
        ".syntax unified                                        \n"
        "push   {r0-r3}                                         \n"
        "ldr    r1, =tfm_spm_partition_psa_skip                 \n"
        "push   {r1, lr}                                        \n"
        "mov    r0, sp                                          \n"
        "bl     %0                                              \n"
        "pop    {r1, lr}                                        \n"
        "pop    {r0-r3}                                         \n"
        "bx     lr                                              \n"
        :: "i" (soft_abi_ipc_handler)
    );
}

__naked void psa_write_direct(psa_handle_t msg_handle, uint32_t outvec_idx,
                              const void *buffer, size_t num_bytes)
{
    __asm volatile(
        ".syntax unified                                        \n"
        "push   {r0-r3}                                         \n"
        "ldr    r1, =tfm_spm_partition_psa_write                \n"
        "push   {r1, lr}                                        \n"
        "mov    r0, sp                                          \n"
        "bl     %0                                              \n"
        "pop    {r1, lr}                                        \n"
        "pop    {r0-r3}                                         \n"
        "bx     lr                                              \n"
        :: "i" (soft_abi_ipc_handler)
    );
}

__naked void psa_reply_direct(psa_handle_t msg_handle, psa_status_t status)
{
    __asm volatile(
        ".syntax unified                                        \n"
        "push   {r0-r3}                                         \n"
        "ldr    r1, =tfm_spm_partition_psa_reply                \n"
        "push   {r1, lr}                                        \n"
        "mov    r0, sp                                          \n"
        "bl     %0                                              \n"
        "pop    {r1, lr}                                        \n"
        "pop    {r0-r3}                                         \n"
        "bx     lr                                              \n"
        :: "i" (soft_abi_ipc_handler)
    );
}

__naked void psa_notify_direct(int32_t partition_id)
{
    __asm volatile(
        ".syntax unified                                        \n"
        "push   {r0-r3}                                         \n"
        "ldr    r1, =tfm_spm_partition_psa_notify               \n"
        "push   {r1, lr}                                        \n"
        "mov    r0, sp                                          \n"
        "bl     %0                                              \n"
        "pop    {r1, lr}                                        \n"
        "pop    {r0-r3}                                         \n"
        "bx     lr                                              \n"
        :: "i" (soft_abi_ipc_handler)
    );
}

__naked void psa_clear_direct(void)
{
    __asm volatile(
        ".syntax unified                                        \n"
        "push   {r0-r3}                                         \n"
        "ldr    r1, =tfm_spm_partition_psa_clear                \n"
        "push   {r1, lr}                                        \n"
        "mov    r0, sp                                          \n"
        "bl     %0                                              \n"
        "pop    {r1, lr}                                        \n"
        "pop    {r0-r3}                                         \n"
        "bx     lr                                              \n"
        :: "i" (soft_abi_ipc_handler)
    );
}

__naked void psa_eoi_direct(psa_signal_t irq_signal)
{
    __asm volatile(
        ".syntax unified                                        \n"
        "push   {r0-r3}                                         \n"
        "ldr    r1, =tfm_spm_partition_psa_eoi                  \n"
        "push   {r1, lr}                                        \n"
        "mov    r0, sp                                          \n"
        "bl     %0                                              \n"
        "pop    {r1, lr}                                        \n"
        "pop    {r0-r3}                                         \n"
        "bx     lr                                              \n"
        :: "i" (soft_abi_ipc_handler)
    );
}

__naked void psa_panic_direct(void)
{
    __asm volatile(
        ".syntax unified                                        \n"
        "push   {r0-r3}                                         \n"
        "ldr    r1, =tfm_spm_partition_psa_panic                \n"
        "push   {r1, lr}                                        \n"
        "mov    r0, sp                                          \n"
        "bl     %0                                              \n"
        "pop    {r1, lr}                                        \n"
        "pop    {r0-r3}                                         \n"
        "bx     lr                                              \n"
        :: "i" (soft_abi_ipc_handler)
    );
}

__naked psa_irq_status_t psa_irq_disable_direct(psa_signal_t irq_signal)
{
    __asm volatile(
        ".syntax unified                                        \n"
        "push   {r0-r3}                                         \n"
        "ldr    r1, =tfm_spm_partition_irq_disable              \n"
        "push   {r1, lr}                                        \n"
        "mov    r0, sp                                          \n"
        "bl     %0                                              \n"
        "pop    {r1, lr}                                        \n"
        "pop    {r0-r3}                                         \n"
        "bx     lr                                              \n"
        :: "i" (soft_abi_ipc_handler)
    );
}

__naked void psa_irq_enable_direct(psa_signal_t irq_signal)
{
    __asm volatile(
        ".syntax unified                                        \n"
        "push   {r0-r3}                                         \n"
        "ldr    r1, =tfm_spm_partition_irq_enable               \n"
        "push   {r1, lr}                                        \n"
        "mov    r0, sp                                          \n"
        "bl     %0                                              \n"
        "pop    {r1, lr}                                        \n"
        "pop    {r0-r3}                                         \n"
        "bx     lr                                              \n"
        :: "i" (soft_abi_ipc_handler)
    );
}

__naked void psa_reset_signal_direct(psa_signal_t irq_signal)
{
    __asm volatile(
        ".syntax unified                                        \n"
        "push   {r0-r3}                                         \n"
        "ldr    r1, =tfm_spm_partition_psa_reset_signal         \n"
        "push   {r1, lr}                                        \n"
        "mov    r0, sp                                          \n"
        "bl     %0                                              \n"
        "pop    {r1, lr}                                        \n"
        "pop    {r0-r3}                                         \n"
        "bx     lr                                              \n"
        :: "i" (soft_abi_ipc_handler)
    );
}


psa_status_t psa_call_direct(psa_handle_t handle,
                             int32_t type,
                             const psa_invec *in_vec,
                             size_t in_len,
                             psa_outvec *out_vec,
                             size_t out_len)
{
    if ((type > INT16_MAX) ||
        (type < INT16_MIN) ||
        (in_len > UINT8_MAX) ||
        (out_len > UINT8_MAX)) {
        return PSA_ERROR_PROGRAMMER_ERROR;
    }

    return psa_call_param_pack_direct(handle,
                                      PARAM_PACK(type, in_len, out_len),
                                      in_vec,
                                      out_vec);
}
