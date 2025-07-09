/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSE_COMMS_GET_MHU_H__
#define __RSE_COMMS_GET_MHU_H__

#include "rse_comms_link_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief Get the MHU send device for a given communication link.
 *
 * This function returns a pointer to the MHU (Message Handling Unit) send device
 * associated with the specified communication link identifier.
 *
 * \param link_id The communication link identifier.
 *
 * \return A pointer to the MHU send device associated with the given link ID.
 */
const void *rse_comms_get_mhu_send(link_id_t link_id);

/**
 * \brief Get the MHU receive device for a given communication link.
 *
 * This function returns a pointer to the MHU (Message Handling Unit) receive device
 * associated with the specified communication link identifier.
 *
 * \param link_id The communication link identifier.
 *
 * \return A pointer to the MHU receive device associated with the given link ID.
 */
const void *rse_comms_get_mhu_receive(link_id_t link_id);

#ifdef __cplusplus
}
#endif

#endif /* __RSE_COMMS_GET_MHU_H__ */
