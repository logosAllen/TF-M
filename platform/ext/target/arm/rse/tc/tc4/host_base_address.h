/*
 * Copyright (c) 2022-2024 Arm Limited. All rights reserved.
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

/**
 * \file host_base_address.h
 * \brief This file defines the host memory map addresses accessed by RSE.
 */

#ifndef __HOST_BASE_ADDRESS_H__
#define __HOST_BASE_ADDRESS_H__

#include "../common/host_base_address_common.h"

#define SCP_BOOT_SRAM_BASE  0x1000000000000 /* SCP initial boot SRAM base address */
#define SCP_BOOT_SRAM_SIZE  0x20000U        /* 128KB */

#define SCP_SYSTEM_CONTROL_REGS_PHYS_BASE (0x1000058020000)

#define SCP_SYSTEM_CONTROL_BLOCK_OFFSET (0x1000)

/* System control regs are 4KB */
#define SCP_SYSTEM_CONTROL_REGS_SIZE (ALIGN_UP(0x1000, RSE_ATU_PAGE_SIZE))

#endif  /* __HOST_BASE_ADDRESS_H__ */
