/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_FWU_H__
#define __TFM_FWU_H__

#include <stddef.h>

#include "psa/update.h"
#include "tfm_bootloader_fwu_abstraction.h"

#ifdef __cplusplus
extern "C" {
#endif

psa_status_t tfm_internal_fwu_initialize(psa_image_id_t image_id);

psa_status_t tfm_internal_fwu_write(psa_image_id_t image_id,
                                    size_t block_offset,
                                    const void * block,
                                    size_t block_size);

psa_status_t tfm_internal_fwu_install(psa_image_id_t image_id,
                                      psa_image_id_t * dependency_uuid,
                                      psa_image_version_t *dependency_version);

psa_status_t tfm_internal_fwu_abort(psa_image_id_t image_id);

psa_status_t tfm_internal_fwu_query(psa_image_id_t image_id,
                                    psa_image_info_t *info);

void tfm_internal_fwu_request_reboot(void);

psa_status_t tfm_internal_fwu_accept(void);

#ifdef __cplusplus
}
#endif

#endif /* __TFM_FWU_H__ */
