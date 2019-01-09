/*
 * Copyright (c) 2018-2019 Linaro Limited
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef __TFM_WEAK_API_H__
#define __TFM_WEAK_API_H__

/*
 * The weak symbols at here just compile into library as a dummy implementation
 * in TF-M when building to export services for modules.
 * They should be re-implemented by each specific target project to meet the
 * secure requirements. The reference design of SPM functions can be found in
 * tfm_secure_api.c.
 */

/**
 * \brief Get the unique identity for the caller.
 *
 * \param[out]  caller_id  Pointer to store the current client ID.
 *
 * \return TFM_SUCCESS if get the client ID successfully, an error code
 *         according to \ref tfm_status_e in case of error.
 *
 * \note This function have to re-implement in the target project.
 * Reference from TF-M API : tfm_core_get_caller_client_id_handler()
 */
__WEAK int32_t custom_get_caller_client_id(int32_t *caller_id);

/**
 * \brief Checks if a secure service's access to a memory location
 * is permitted.
 *
 * \param[in]  ptr  Memory start address that going to check.
 * \param[in]  len  Length of the memory.
 * \param[in]  access  Access behaviour of the memory \ref tfm_memory_access_e.
 *
 * \return TFM_SUCCESS if the permission check successfully, an error code
 *         according to \ref tfm_status_e in case of error.
 *
 * \note This function have to re-implement in the target project.
 * Reference from TF-M API : tfm_core_memory_permission_check_handler()
 */
__WEAK int32_t custom_memory_permission_check(
            void *ptr, uint32_t len, int32_t access);

/**
 * \brief Called by secure service to check if client is secure.
 *
 * \return TFM_SUCCESS if the secure check is successfully, an error code
 *         according to \ref tfm_status_e in case of error.
 *
 * \note This function have to re-implement in the target project.
 * Reference from TF-M API : tfm_core_validate_secure_caller_handler()
 */
__WEAK int32_t custom_validate_secure_caller(void);

#endif /* __TFM_WEAK_API_H__ */
