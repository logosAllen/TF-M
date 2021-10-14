/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __PSA_CONFIG_H__
#define __PSA_CONFIG_H__

/*
 * This is an implementation-specific file that is out of the PSA
 * standard files. The reason to put it under the 'psa' folder is
 * to showcase a straight reference configuration. Because both
 * NSPE and SPE clients are using the same definition but link with
 * the different declarations, this file can help to indicate the
 * current building to apply PE-specific or configuration-specific
 * settings.
 */

/* Reference based on CMSIS. */
#if (defined(DOMAIN_NS) && (DOMAIN_NS == 1)) || \
    (defined(__DOMAIN_NS) && (__DOMAIN_NS == 1))

/* Reference here has no NSPE-specific settings. Add if you have. */

#else

/* SPE has specific configurations. */
#include "config_impl.h"

#endif

#endif /* __PSA_CONFIG_H__ */
