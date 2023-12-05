/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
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

#include "sam_drv.h"

#define ARRAY_LEN(x) (sizeof(x) / sizeof((x)[0]))

/* Index in the sames, samecl, samem or samim register arrays for event_id */
#define SAMEx_IDX(event_id) ((event_id) >> 0x5UL)

/* Mask for event_id in the sames, samecl, samem or samim register */
#define SAMEx_MASK(event_id) (0x1UL << ((event_id) & 0x1FUL))

/* Index in the samrrls register array of response for event_id */
#define SAMRRLS_IDX(event_id) ((event_id) >> 0x3UL)

/* Offset within the samrrls register of response for event_id */
#define SAMRRLS_OFF(event_id) (((event_id) & 0x7UL) << 0x2UL)

/* Mask for response in the samrrls register for event_id */
#define SAMRRLS_MASK(event_id) (0xFUL << SAMRRLS_OFF(event_id))

/* Default SAM config that enables all events and sets all response actions to
 * reset (except watchdog).
 */
static const uint32_t default_sam_config[] = {
    0xFFFFFFFF, 0x0000001F,
    0xF99FFFFF, 0x0000001F,
    0x88888828, 0x88888888,
    0x80000088, 0x88888008,
    0x00088888, 0x00000000,
    0x00000000, 0x00000000,
    0x00000000, 0x00000000,
    0x00000000, 0x00000000,
    0x00000000, 0x00000000,
    0x00000000, 0x00000000,
    0x00000000, 0x00000000,
    0x00000000,

    /* This is the integrity check value, it must equal the zero count of
     * the rest of the SAM config.
     */
    0x0000027C,
};

/**
 * \brief SAM register map.
 */
struct sam_reg_map_t {
    const volatile uint32_t sambc;
        /**< (R/ ) SAM Build Configuration register */
    const volatile uint32_t sames[2];
        /**< (R/ ) SAM Event Status registers */
    volatile uint32_t samecl[2];
        /**< ( /W) SAM Event Clear registers */
    volatile uint32_t samem[2];
        /**< (R/W) SAM Export Mask registers */
    volatile uint32_t samim[2];
        /**< (R/W) SAM Input Mask registers */
    volatile uint32_t samrrls[8];
        /**< (R/W) SAM Response Routing Logic Setup registers */
    volatile uint32_t samec[8];
        /**< (R/W) SAM Event Counter registers */
    volatile uint32_t samectiv;
        /**< (R/W) SAM Event Counters Timer Initial Value register */
    volatile uint32_t samwdciv;
        /**< (R/W) SAM Watchdog Counter Initial Value register */
    volatile uint32_t samrl;
        /**< (R/W) SAM Registers Lock register */
    volatile uint32_t samicv;
        /**< (R/W) SAM Integrity Check Value register */
    volatile uint32_t samcdres;
        /**< (R/W) SAM Processor DCLS Reported Errors Status registers */
    volatile uint32_t samrres[3];
        /**< (R/W) SAM Processor RAS Reported Errors Status registers */
    volatile uint32_t vmpwca[4];
        /**< (R/W) VM<n> Partial Write Captured Address registers */
    volatile uint32_t vmsceeca[4];
        /**< (R/W) VM<n> Single Corrected ECC Error Captured Address registers */
    volatile uint32_t vmdueeca[4];
        /**< (R/W) VM<n> Double Uncorrected ECC Error Captured Address registers */
    volatile uint32_t tramsceeca;
        /**< (R/W) TRAM Single Corrected ECC Error Captured Address register */
    volatile uint32_t tramdueeca;
        /**< (R/W) TRAM Double Uncorrected ECC Error Captured Address register */
    const volatile uint32_t _reserved0[0x3C5];
        /**< (RAZ/WI) Reserved */
    const volatile uint32_t pidr4;
        /**< (R/ ) Peripheral ID 4 register */
    const volatile uint32_t _reserved1[0x3];
        /**< (RAZ/WI) Reserved */
    const volatile uint32_t pidr[4];
        /**< (R/ ) Peripheral ID 0-3 registers */
    const volatile uint32_t cidr[4];
        /**< (R/ ) Component ID 0-3 registers */
};

static uint32_t zero_count(uint32_t val)
{
    uint32_t res = 32;

    while (val != 0) {
        val &= val - 1;
        res--;
    }

    return res;
}

enum sam_error_t sam_init(const struct sam_dev_t *dev)
{
    volatile uint32_t *sam_cfg_base =
        (volatile uint32_t *)(dev->base + offsetof(struct sam_reg_map_t, samem));

    /* Write the default config */
    for (size_t i = 0; i < ARRAY_LEN(default_sam_config); i++) {
        sam_cfg_base[i] = default_sam_config[i];
    }

    return SAM_ERROR_NONE;
}

enum sam_error_t sam_enable_event(const struct sam_dev_t *dev,
                                  uint32_t event_id)
{
    struct sam_reg_map_t *regs = (struct sam_reg_map_t *)dev->base;

    if (event_id > SAM_MAX_EVENT_ID) {
        return SAM_ERROR_INVALID_ARGUMENT;
    }

    if (!(regs->samim[SAMEx_IDX(event_id)] & SAMEx_MASK(event_id))) {
        regs->samim[SAMEx_IDX(event_id)] |= SAMEx_MASK(event_id);
        /* Update integrity check value, one lower zero count */
        regs->samicv--;
    }

    return SAM_ERROR_NONE;
}

enum sam_error_t sam_disable_event(const struct sam_dev_t *dev,
                                   uint32_t event_id)
{
    struct sam_reg_map_t *regs = (struct sam_reg_map_t *)dev->base;

    if (event_id > SAM_MAX_EVENT_ID) {
        return SAM_ERROR_INVALID_ARGUMENT;
    }

    if (regs->samim[SAMEx_IDX(event_id)] & SAMEx_MASK(event_id)) {
        regs->samim[SAMEx_IDX(event_id)] &= ~SAMEx_MASK(event_id);
        /* Update integrity check value, one higher zero count */
        regs->samicv++;
    }

    return SAM_ERROR_NONE;
}

enum sam_error_t sam_set_event_response(const struct sam_dev_t *dev,
                                        uint32_t event_id, uint32_t response)
{
    struct sam_reg_map_t *regs = (struct sam_reg_map_t *)dev->base;
    uint32_t old_reg_val;
    uint32_t new_reg_val;

    if (event_id > SAM_MAX_EVENT_ID) {
        return SAM_ERROR_INVALID_ARGUMENT;
    }

    old_reg_val = regs->samrrls[SAMRRLS_IDX(event_id)];
    new_reg_val = (old_reg_val & ~SAMRRLS_MASK(event_id)) |
                  ((response << SAMRRLS_OFF(event_id)) & SAMRRLS_MASK(event_id));

    regs->samrrls[SAMRRLS_IDX(event_id)] = new_reg_val;

    /* Update integrity check value with the difference in zero count */
    regs->samicv += zero_count(new_reg_val) - zero_count(old_reg_val);

    return SAM_ERROR_NONE;
}

void sam_set_watchdog_counter_initial_value(const struct sam_dev_t *dev,
                                            uint32_t count_value,
                                            uint32_t response_actions)
{
    struct sam_reg_map_t *regs = (struct sam_reg_map_t *)dev->base;
    uint32_t prev_zero_count = zero_count(regs->samwdciv);

    uint32_t val = (count_value & 0x3FFFFFFUL) |
                   ((response_actions & 0x3FUL) << 26UL);

    regs->samwdciv = val;

    /* Update integrity check value with the difference in zero count */
    regs->samicv += zero_count(val) - prev_zero_count;
}

void sam_handle_event(const struct sam_dev_t *dev)
{
    struct sam_reg_map_t *regs = (struct sam_reg_map_t *)dev->base;

    /* TODO: handle events */

    /* Clear events, other than ECC events which are handled separately */
    regs->samecl[0] = ~(SAMEx_MASK(SAM_EVENT_SRAM_PARTIAL_WRITE) |
                        SAMEx_MASK(SAM_EVENT_VM0_SINGLE_ECC_ERROR) |
                        SAMEx_MASK(SAM_EVENT_VM1_SINGLE_ECC_ERROR) |
                        SAMEx_MASK(SAM_EVENT_VM2_SINGLE_ECC_ERROR) |
                        SAMEx_MASK(SAM_EVENT_VM3_SINGLE_ECC_ERROR));
    regs->samecl[1] = UINT32_MAX;
}

void sam_handle_partial_write(const struct sam_dev_t *dev)
{
    struct sam_reg_map_t *regs = (struct sam_reg_map_t *)dev->base;
    volatile uint64_t *vm_ptr;
    size_t i;

    /* Handle any partial writes by reading & writing-back the affected memory
     * address.
     */
    for (i = 0; i < ARRAY_LEN(regs->vmpwca); i++) {
        vm_ptr = (volatile uint64_t *)regs->vmpwca[i];
        if (vm_ptr) {
            *vm_ptr = *vm_ptr;
            regs->vmpwca[i] = 0;
        }
    }

    /* Clear partial write error event */
    regs->samecl[0] = SAMEx_MASK(SAM_EVENT_SRAM_PARTIAL_WRITE);
}

void sam_handle_single_ecc_error(const struct sam_dev_t *dev)
{
    struct sam_reg_map_t *regs = (struct sam_reg_map_t *)dev->base;
    volatile uint64_t *vm_ptr;
    size_t i;

    /* Handle any single ECC error events by reading & writing-back the affected
     * memory address.
     */
    for (i = 0; i < ARRAY_LEN(regs->vmsceeca); i++) {
        if (regs->sames[0] & SAMEx_MASK(SAM_EVENT_VM0_SINGLE_ECC_ERROR + i)) {
            vm_ptr = (volatile uint64_t *)regs->vmsceeca[i];
            if (vm_ptr) {
                *vm_ptr = *vm_ptr;
                regs->vmsceeca[i] = 0;
            }
        }
    }

    /* Clear single ECC error events */
    regs->samecl[0] = SAMEx_MASK(SAM_EVENT_VM0_SINGLE_ECC_ERROR) |
                      SAMEx_MASK(SAM_EVENT_VM1_SINGLE_ECC_ERROR) |
                      SAMEx_MASK(SAM_EVENT_VM2_SINGLE_ECC_ERROR) |
                      SAMEx_MASK(SAM_EVENT_VM3_SINGLE_ECC_ERROR);
}
