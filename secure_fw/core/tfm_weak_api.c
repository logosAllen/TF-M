/*
 * Copyright (c) 2018 Linaro Ltd
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdio.h>
#include "cmsis.h"
#include "tfm_secure_api.h"
#include "tfm_weak_api.h"

__WEAK int32_t custom_get_caller_client_id()
{
    return -1;
}

__WEAK int32_t custom_memory_permission_check(
            void *ptr, uint32_t len, int32_t access)
{
    return TFM_ERROR_GENERIC;
}
