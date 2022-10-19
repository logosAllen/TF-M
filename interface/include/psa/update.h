/*
 * Copyright (c) 2021-2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/* PSA Firmware Update API v1.0 */

#ifndef PSA_UPDATE_H
#define PSA_UPDATE_H

#include <stddef.h>
#include <stdint.h>

#include "psa/error.h"
#ifdef FWU_CONFIG_FILE
#include FWU_CONFIG_FILE
#else
#include "psa/fwu_config.h"
#endif
#include "tfm_fwu_defs.h"

#ifdef __cplusplus
extern "C" {
#endif


/**
 * @brief Firmware component type identifier.
 */
typedef uint8_t psa_fwu_component_t;

/**
 * @brief The implementation-specific manifest structure.
 */
typedef struct {} tfm_fwu_manifest_t;

/**
 * @brief The implementation-specific data in the component information
 *        structure.
 */
typedef struct {
    /* The digest of second image when store state is CANDIDATE. */
    uint8_t candidate_digest[PSA_FWU_MAX_DIGEST_SIZE];
} psa_fwu_impl_info_t;

/**
 * @brief Version information about a firmware image.
 */
typedef struct psa_fwu_image_version_t {
    /// @brief The major version of an image.
    uint8_t major;
    /// @brief The minor version of an image.
    uint8_t minor;
    /// @brief The revision or patch version of an image.
    uint16_t patch;
    /// @brief The build number of an image.
    uint32_t build;
} psa_fwu_image_version_t;

/**
 * @brief Information about the firmware store for a firmware component.
 */
typedef struct psa_fwu_component_info_t {
    /// @brief State of the component.
    uint8_t state;
    /// @brief Error for second image when store state is REJECTED or FAILED.
    psa_status_t error;
    /// @brief Version of active image.
    psa_fwu_image_version_t version;
    /// @brief Maximum image size in bytes.
    uint32_t max_size;
    /// @brief Flags that describe extra information about the firmware
    ///        component.
    uint32_t flags;
    /// @brief Implementation-defined image location.
    uint32_t location;
    /// @brief Reserved for implementation-specific usage.
    psa_fwu_impl_info_t impl;
} psa_fwu_component_info_t;

/**
 * @brief The major version of this implementation of the Firmware Update API.
 */
#define PSA_FWU_API_VERSION_MAJOR 1

/**
 * @brief The minor version of this implementation of the Firmware Update API.
 */
#define PSA_FWU_API_VERSION_MINOR 0

/**
 * @brief The CANDIDATE state: a new firmware image is ready for installation.
 */
#define PSA_FWU_CANDIDATE 2u

/**
 * @brief The FAILED state: a firmware update has been cancelled or has failed.
 */
#define PSA_FWU_FAILED 4u

/**
 * @brief Flag to indicate whether a firmware component expects encrypted images
 *        during an update.
 */
#define PSA_FWU_FLAG_ENCRYPTION 0x00000002u

/**
 * @brief Flag to indicate whether the image data in the component staging area
 *        is discarded at system reset.
 */
#define PSA_FWU_FLAG_VOLATILE_STAGING 0x00000001u

/**
 * @brief The maximum permitted size for block in psa_fwu_write(), in bytes.
 */
#define PSA_FWU_MAX_WRITE_SIZE TFM_CONFIG_FWU_MAX_WRITE_SIZE

/**
 * @brief The READY state: the component is ready to start another update.
 */
#define PSA_FWU_READY 0u

/**
 * @brief The REJECTED state: a new firmware image has been rejected after
 *        testing.
 */
#define PSA_FWU_REJECTED 6u

/**
 * @brief The STAGED state: a new firmware image is queued for installation.
 */
#define PSA_FWU_STAGED 3u

/**
 * @brief The TRIAL state: a new firmware image requires testing prior to
 *        acceptance of the update.
 */
#define PSA_FWU_TRIAL 5u

/**
 * @brief The UPDATED state: a firmware update has been successful, and the new
 *        image is now active.
 */
#define PSA_FWU_UPDATED 7u

/**
 * @brief The WRITING state: a new firmware image is being written to the
 *        firmware store.
 */
#define PSA_FWU_WRITING 1u

/**
 * @brief The action was completed successfully and requires a system reboot to
 *        complete installation.
 */
#define PSA_SUCCESS_REBOOT ((psa_status_t)+1)

/**
 * @brief The action was completed successfully and requires a restart of the
 *        component to complete installation.
 */
#define PSA_SUCCESS_RESTART ((psa_status_t)+2)

/**
 * @brief Accept a firmware update that is currently in TRIAL state.
 *
 * @return Result status.
 */
psa_status_t psa_fwu_accept(void);

/**
 * @brief Abandon an update that is in WRITING or CANDIDATE state.
 *
 * @param component Identifier of the firmware component to be cancelled.
 *
 * @return Result status.
 */
psa_status_t psa_fwu_cancel(psa_fwu_component_t component);

/**
 * @brief Prepare the component for another update.
 *
 * @param component Identifier of the firmware component to tidy up.
 *
 * @return Result status.
 */
psa_status_t psa_fwu_clean(psa_fwu_component_t component);

/**
 * @brief Mark a firmware image in the staging area as ready for installation.
 *
 * @param component Identifier of the firmware component to install.
 *
 * @return Result status.
 */
psa_status_t psa_fwu_finish(psa_fwu_component_t component);

/**
 * @brief Start the installation of all firmware images that have been prepared
 *        for update.
 *
 * @return Result status.
 */
psa_status_t psa_fwu_install(void);

/**
 * @brief Retrieve the firmware store information for a specific firmware
 *        component.
 *
 * @param component Firmware component for which information is requested.
 * @param info      Output parameter for component information.
 *
 * @return Result status.
 */
psa_status_t psa_fwu_query(psa_fwu_component_t component,
                           psa_fwu_component_info_t *info);

/**
 * @brief Abandon an installation that is in STAGED or TRIAL state.
 *
 * @param error An application-specific error code chosen by the application.
 *
 * @return Result status.
 */
psa_status_t psa_fwu_reject(psa_status_t error);

/**
 * @brief Requests the platform to reboot.
 *
 * @return Result status.
 */
psa_status_t psa_fwu_request_reboot(void);

/**
 * @brief Begin a firmware update operation for a specific firmware component.
 *
 * @param component     Identifier of the firmware component to be updated.
 * @param manifest      A pointer to a buffer containing update metadata
 *                      (optional).
 * @param manifest_size The size of the metadata (optional).
 *
 * @return Result status.
 */
psa_status_t psa_fwu_start(psa_fwu_component_t component,
                           const void *manifest,
                           size_t manifest_size);

/**
 * @brief Write a firmware image, or part of a firmware image, to its staging
 *        area.
 *
 * @param component    Identifier of the firmware component being updated.
 * @param image_offset The offset of the data block in the whole image.
 * @param block        A buffer containing a block of image data.
 * @param block_size   Size of block, in bytes.
 *
 * @return Result status.
 */
psa_status_t psa_fwu_write(psa_fwu_component_t component,
                           size_t image_offset,
                           const void *block,
                           size_t block_size);

#ifdef __cplusplus
}
#endif

#endif // PSA_UPDATE_H
