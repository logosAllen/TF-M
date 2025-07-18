/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSE_COMMS_H__
#define __RSE_COMMS_H__

#include <stdint.h>
#include <stdbool.h>
#include "platform_error_codes.h"
#include "config_tfm.h"

#if defined(RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED) || \
    defined(RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS_ENABLED)
#include "rse_comms_atu.h"
#include "psa/client.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if defined(RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED) || \
    defined(RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS_ENABLED)
/**
 * \brief Message definition structure for PSA-based communication protocols.
 *
 * This structure represents a PSA message to be transmitted over the RSE communications layer.
 * It supports both embedded and pointer-based parameter handling, depending on compile-time flags.
 */
struct rse_comms_psa_msg_def_t {
    psa_handle_t handle;                 /**< PSA handle identifying the connection. */
    uint32_t type;                       /**< PSA message type. */
    uint32_t in_len;                     /**< Total input payload length. */
    uint32_t out_len;                    /**< Expected output payload length. */
    psa_invec in_vec[PSA_MAX_IOVEC];     /**< Input vectors for the PSA message. */
    psa_outvec out_vec[PSA_MAX_IOVEC];   /**< Output vectors for the PSA message. */

    union {
#if defined(RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED)
        /**
         * \brief Embedded parameter copy for PSA communication.
         *
         * Used when `RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED` is defined.
         */
        struct {
            uint8_t param_copy_buf
                [RSE_COMMS_PSA_EMBED_PAYLOAD_MAX_SIZE]; /**< Copy of input/output params. */
        } embed;
#endif

#if defined(RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS_ENABLED)
        /**
         * \brief Pointer-based parameter access configuration.
         *
         * Used when `RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS_ENABLED` is defined.
         */
        struct {
            comms_atu_region_set_t atu_regions; /**< ATU regions for secure pointer access. */
        } pointer_access;
#endif
    };
};
#endif

#ifdef RSE_COMMS_PROTOCOL_DOORBELL_ENABLED
/**
 * \brief Message definition for doorbell protocol.
 *
 * Used when `RSE_COMMS_PROTOCOL_DOORBELL_ENABLED` is defined.
 */
struct rse_comms_doorbell_msg_def_t {
    uint32_t doorbell; /**< Doorbell signal value. */
};
#endif

#ifdef RSE_COMMS_PROTOCOL_STRUCTURED_MSG_ENABLED
/**
 * \brief Structured message format for custom payloads.
 *
 * Used when `RSE_COMMS_PROTOCOL_STRUCTURED_MSG_ENABLED` is defined.
 */
struct rse_comms_structured_msg_def_t {
    uint32_t size; /**< Size of the payload in bytes. */
    uint8_t payload[RSE_COMMS_STRUCTURED_PAYLOAD_MAX_SIZE]; /**< Structured payload data. */
};
#endif

/**
 * \brief Enumeration of supported communication protocol versions.
 */
enum rse_comms_protcol_version_t {
    RSE_COMMS_PROTOCOL_PSA_EMBED = 0,           /**< PSA protocol with embedded parameter copy. */
    RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS = 1,  /**< PSA protocol with pointer-based access. */
    RSE_COMMS_PROTOCOL_DOORBELL = 2,            /**< Doorbell signaling protocol. */
    RSE_COMMS_PROTOCOL_STRUCTURED = 3           /**< Structured message format. */
};

/**
 * \brief Enumeration of cryptography modes used in communications.
 */
enum rse_comms_cryptography_version_t {
    RSE_COMMS_CRYPTOGRAPHY_NONE = 0,              /**< No encryption used. */
    RSE_COMMS_CRYPTOGRAPHY_SYMMETRIC_AEAD = 1     /**< Symmetric AEAD-based encryption. */
};

/**
 * \brief Unified message definition for the RSE communications system.
 *
 * This structure encapsulates a complete message, including routing, metadata,
 * protocol type, cryptography mode, and protocol-specific payload.
 */
struct rse_comms_msg_def_t {
    enum rse_comms_protcol_version_t protocol_version;   /**< Communication protocol version. */
    enum rse_comms_cryptography_version_t crypto_version;/**< Cryptography mode used. */
    uint8_t seq_num;                                     /**< Sequence number for tracking. */
    bool is_reply;                                       /**< Indicates if the message is a reply. */
    uint8_t remote_id;                                   /**< Remote node ID. */
    bool uses_client_id;                                 /**< True if a client ID is associated. */
    uint16_t client_id;                                  /**< Optional client ID. */
    int32_t return_val;                                  /**< Return status or result value. */

    union {
#if defined(RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED) || defined(RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS_ENABLED)
        struct rse_comms_psa_msg_def_t psa;              /**< PSA-based message payload. */
#endif
#ifdef RSE_COMMS_PROTOCOL_DOORBELL_ENABLED
        struct rse_comms_doorbell_msg_def_t doorbell;    /**< Doorbell protocol payload. */
#endif
#ifdef RSE_COMMS_PROTOCOL_STRUCTURED_MSG_ENABLED
        struct rse_comms_structured_msg_def_t structured;/**< Structured message payload. */
#endif
    };
};

/**
 * \brief Initializes the RSE communications layer.
 *
 * This function sets up the communication infrastructure used by the RSE communications
 * system, including any underlying hardware or transport mechanisms.
 *
 * \return TFM_PLAT_ERR_SUCCESS on successful initialization, or an appropriate error code.
 */
enum tfm_plat_err_t rse_comms_init(void);

/**
 * \brief Sends a message using the RSE communications layer.
 *
 * This function transmits a message to a remote node as defined in the provided
 * message structure.
 *
 * \param msg Pointer to a message definition structure containing metadata and payload.
 * \return TFM_PLAT_ERR_SUCCESS on success, or an appropriate error code.
 */
enum tfm_plat_err_t rse_comms_send_msg(struct rse_comms_msg_def_t *msg);

/**
 * \brief Waits for a message from a specific remote node.
 *
 * This function blocks until a message is available from the specified remote node ID.
 *
 * \param remote_id The ID of the remote node to wait for a message from.
 * \return TFM_PLAT_ERR_SUCCESS when a message is available, or an appropriate error code.
 */
enum tfm_plat_err_t rse_comms_wait_msg(uint8_t remote_id);

/**
 * \brief Receives a message from a specific remote node.
 *
 * This function retrieves a message sent by the specified remote node and stores it in
 * the provided message structure. This message can be a new message or a response
 * to a previously sent message
 *
 * \param remote_id The ID of the remote node to receive the message from.
 * \param[out] msg  Pointer to a message definition structure to populate with the received data.
 * \return TFM_PLAT_ERR_SUCCESS on successful reception, or an appropriate error code.
 */
enum tfm_plat_err_t rse_comms_receive_msg(uint8_t remote_id, struct rse_comms_msg_def_t *msg);

#ifdef __cplusplus
}
#endif

#endif /* __RSE_COMMS_H__ */
