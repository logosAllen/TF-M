/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_SST_SIGNAL_H__
#define __TFM_SST_SIGNAL_H__

/*
 * FixMe: hardcode it now, will add support to autogenerate these signal
 * definitons later.
 */
#define TFM_SST_SET_SIG         (1 << (0 + 4))
#define TFM_SST_GET_SIG         (1 << (1 + 4))
#define TFM_SST_GET_INFO_SIG    (1 << (2 + 4))
#define TFM_SST_REMOVE_SIG      (1 << (3 + 4))
#define TFM_SST_GET_SUPPORT_SIG (1 << (4 + 4))

#endif /* __TFM_SST_SIGNAL_H__ */
