/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_ITS_TEST_SERVICE_API_H__
#define __TFM_ITS_TEST_SERVICE_API_H__

#include "psa/error.h"
#include "psa/storage_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief Calls psa_its_get() from the context of the ITS Test Partition and
 *        returns the resulting status.
 *
 * \param[in] uid  The uid value to attempt to get
 *
 * \return Returns error code as specified in \ref psa_status_t
 */
psa_status_t tfm_its_test_psa_its_get(psa_storage_uid_t uid);

#ifdef __cplusplus
}
#endif

#endif /* __TFM_ITS_TEST_SERVICE_API_H__ */
