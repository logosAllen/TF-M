/*
* Copyright (c) 2023, Arm Limited. All rights reserved.
*
* SPDX-License-Identifier: BSD-3-Clause
*
*/

#include "host_system.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "cmsis.h"

struct _system_status {
    bool mscp_access_ready;
    bool ap_access_ready;
};

static struct _system_status system_status = {
    .mscp_access_ready = false,
    .ap_access_ready = false,
};

volatile bool scp_setup_signal_received = false;

int host_system_prepare_mscp_access(void)
{
    if (system_status.mscp_access_ready == true) {
        return 0;
    }

    system_status.mscp_access_ready = true;
    return 0;
}

int host_system_prepare_ap_access(void)
{
    if(system_status.ap_access_ready == true){
        return 0;
    }

    /*
     * AP cannot be accessed until SCP setup is complete so wait for signal
     * from SCP.
     */
    while (scp_setup_signal_received == false) {
        __WFI();
    }

    system_status.ap_access_ready = true;
    return 0;
}

void host_system_scp_signal_ap_ready( void )
{
    scp_setup_signal_received = true;
}
