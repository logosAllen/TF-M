/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __PLATFORM_LOCALITY_H__
#define __PLATFORM_LOCALITY_H__

#include <stdint.h>
#include "host_device_cfg.h"

enum platform_locality_t {
    LOCALITY_DEFAULT = 0,
    LOCALITY_RSE_S = LOCALITY_DEFAULT,
#ifdef CONFIG_TFM_USE_TRUSTZONE
    LOCALITY_RSE_NS,
#endif
#ifdef MHU_AP_MONITOR_TO_RSE
    LOCALITY_AP_S,
#endif /* MHU_AP_MONITOR_TO_RSE */
#ifdef MHU_AP_NS_TO_RSE
    LOCALITY_AP_NS,
#endif /* MHU_AP_NS_TO_RSE */
   /* Note: Further localities can be added for platform with multiple AP worlds,
    * and communicating to RSE via different MHU.
    */
    LOCALITY_TOTAL_COUNT
};

/**
 * \brief Maps the client id range to the platform specific locality.
 *
 * \param[in] client_id_base    Client ID base address
 * \param[in] client_id_limit   Client ID limit address
 * \param[in] locality          Locality to map against
 *
 * \return Returns 0 on success or a negative integer on failure.
 */
int32_t tfm_plat_map_locality(int32_t client_id_base,
                              int32_t client_id_limit,
                              enum platform_locality_t locality);

/**
 * \brief Gets the locality based on input client ID.
 *
 * \param[in] client_id    Input client ID
 *
 * \return Returns values as specified by the \ref platform_locality_t
 */
enum platform_locality_t tfm_plat_get_locality(int32_t client_id);

#endif /* __PLATFORM_LOCALITY_H__ */
