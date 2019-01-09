/*
 * Copyright (c) 2018-2019 Linaro Limited
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>
#include "cmsis.h"
#include "tfm_secure_api.h"
#include "tfm_weak_api.h"

__WEAK int32_t custom_get_caller_client_id(int32_t *caller_id)
{
    return TFM_ERROR_INVALID_PARAMETER;
}

__WEAK int32_t custom_memory_permission_check(
            void *ptr, uint32_t len, int32_t access)
{
    return TFM_ERROR_INVALID_PARAMETER;
}

__WEAK int32_t custom_validate_secure_caller()
{
    return TFM_ERROR_GENERIC;
}
