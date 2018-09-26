/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <string.h>

#include "tfm_nspm_svc_handler.h"
#include "cmsis_os2.h"
#include "rtx_os.h"
#include "tfm_api.h"
#include "tfm_ns_svc.h"

/* FIXME: The public osThreadGetName cannot be called in exception context, so
 * this function uses the internal structures of RTX2 instead of relying on
 * public interface. Should be eliminated as soon as TF-M NS App starts to use
 * CMSIS 5.4.0 or higher, and NS callers are identified by their TZ module ID.
 */
static const char *os_rtx_thread_get_curr_name(void)
{
    return osRtxInfo.thread.run.curr->name;
}

/* Translation table pair between OS threads and SST client IDs */
struct thread_sst_clientid_pair {
    const char* t_name;     /*!< Task/Thread name */
    int32_t     client_id;  /*!< Client ID used in assets definition */
};

static struct thread_sst_clientid_pair sst_ns_policy_table[] =
{
    {"Thread_A", -1},
    {"Thread_B", -2},
    {"Thread_C", -3},
    {"Thread_D", -4},
    {"seq_task", -5},
    {"mid_task", -6},
    {"pri_task", -7},
};

static const char* get_active_task_name(void)
{
    const char* thread_name;

    thread_name = os_rtx_thread_get_curr_name();

    return thread_name;
}

/* SVC function implementations */
uint32_t tfm_nspm_svc_register_client_id()
{
    int32_t client_id_ns;
    uint32_t i;
    static uint32_t sst_table_size = (sizeof(sst_ns_policy_table) /
                                      sizeof(sst_ns_policy_table[0]));
    const char* p_thread_name;

    p_thread_name = get_active_task_name();

    for (i = 0; i < sst_table_size; i++) {
        if (strcmp(sst_ns_policy_table[i].t_name, p_thread_name) == 0) {
            client_id_ns = sst_ns_policy_table[i].client_id;
            if (tfm_register_client_id(client_id_ns) == TFM_SUCCESS) {
                return 1;
            } else {
                return 0;
            }
        }
    }
    return 0;
}
