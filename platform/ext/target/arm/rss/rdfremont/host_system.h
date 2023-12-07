/*
* Copyright (c) 2023, Arm Limited. All rights reserved.
*
* SPDX-License-Identifier: BSD-3-Clause
*
*/

#ifndef __HOST_SYSTEM_H__
#define __HOST_SYSTEM_H__

int host_system_prepare_mscp_access(void);
int host_system_prepare_ap_access(void);

void host_system_scp_signal_ap_ready( void );

#endif /* __HOST_SYSTEM_H__ */
