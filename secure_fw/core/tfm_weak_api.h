/*
 * Copyright (c) 2018 Linaro Ltd
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef __TFM_WEAK_API_H__
#define __TFM_WEAK_API_H__

/*
 * The weak symbols at here just compile into library as a dummy implementation
 * in TF-M when building to export services by Modules.
 * They should be re-implemented by each specific platform to meet the secure
 * requirements.
 */

/**
 * \brief get the unique identity for the caller.
 */
__WEAK int32_t custom_get_caller_client_id(void);

/**
 * \brief Checks if a secure service's access to a memory location is permitted.
 */
__WEAK int32_t custom_memory_permission_check(
            void *ptr, uint32_t len, int32_t access);

#endif /* __TFM_WEAK_API_H__ */
