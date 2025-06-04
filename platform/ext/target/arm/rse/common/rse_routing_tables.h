/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
*/

#ifndef __RSE_ROUTING_TABLES_H__
#define __RSE_ROUTING_TABLES_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Initially only RSE<->RSE comms but this can
 * be extended to support comms with other components */
#define NUM_NODES (RSE_AMOUNT)

struct rse_single_node_routing_tables_t {
    uint32_t send[NUM_NODES];
    uint32_t receive[NUM_NODES];
};

struct rse_whole_system_routing_tables_t {
    struct rse_single_node_routing_tables_t routing_table[RSE_AMOUNT];
};

#ifdef __cplusplus
}
#endif

#endif /* __RSE_ROUTING_TABLES_H__ */
