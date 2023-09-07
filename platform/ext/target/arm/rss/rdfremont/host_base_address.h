/*
 * Copyright (c) 2023 Arm Limited. All rights reserved.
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
 * \brief This file defines the host memory map addresses accessed by RSS.
 */

#ifndef __HOST_BASE_ADDRESS_H__
#define __HOST_BASE_ADDRESS_H__

#include "platform_base_address.h"
#include "size_defs.h"

#ifndef ALIGN_UP
#define ALIGN_UP(num, align)    (((num) + ((align) - 1)) & ~((align) - 1))
#endif

#ifndef ALIGN_DOWN
#define ALIGN_DOWN(num, align)  ((num) & ~((align) - 1))
#endif

/*
 * Location of AP SRAM.
 */
#define HOST_AP_SHARED_SRAM_PHYS_BASE 0x0
#define HOST_AP_SHARED_SRAM_PHYS_SIZE 0x100000
#define HOST_AP_SHARED_SRAM_PHYS_LIMIT \
    (HOST_AP_SHARED_SRAM_PHYS_BASE + HOST_AP_SHARED_SRAM_PHYS_SIZE-1)

/* Host Addresses for ATU setup */
#define RSS_ATU_BASE_ID 0

enum rss_atu_ids {
    /*
     * ID to use for region mapping to MHU outband msg buffer between AP and
     * RSS.
     */
    RSS_ATU_AP_RSS_MAILBOX_ATU_ID = RSS_ATU_BASE_ID,
};

/* The ATU has a minimum size and all regions are restricted to align with it */
#define RSS_ATU_PAGE_SIZE           0x2000U /* 8KB */

/*
 * ATU region for AP<->RSS MHU outband message buffer
 * HOST_AP_RSS_MAILBOX_BASE_S: Logical address at which the RSS should access
 *                             the AP<->RSS outband msg buffer.
 *
 * HOST_AP_RSS_MAILBOX_PHYS_BASE: Physical address of outband msg buffer
 *                                located in the AP Shared RAM region.
 *
 * HOST_AP_RSS_MAILBOX_ATU_SIZE: Size of outband msg buffer.
 */
#define HOST_AP_RSS_MAILBOX_BASE_S     HOST_ACCESS_BASE_S
#define HOST_AP_RSS_MAILBOX_PHYS_BASE  UINT64_C(0x86000)
#define HOST_AP_RSS_MAILBOX_ATU_SIZE   ALIGN_UP(0x1000, RSS_ATU_PAGE_SIZE)
#define HOST_AP_RSS_MAILBOX_ATU_ID     RSS_ATU_AP_RSS_MAILBOX_ATU_ID

#endif  /* __HOST_BASE_ADDRESS_H__ */
