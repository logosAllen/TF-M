/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_PLAT_MULTI_CORE_COMM_H__
#define __TFM_PLAT_MULTI_CORE_COMM_H__

#include "tfm_plat_defs.h"

/**
 * \brief Initialization of the platform specific multi core communication.
 *
 * \return  Returns error code specified in \ref tfm_plat_err_t
 */
enum tfm_plat_err_t  tfm_platform_inter_core_comm_init(void);

#endif /* __TFM_PLAT_MULTI_CORE_COMM_H__ */
