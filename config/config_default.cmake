#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

set(BL2                                 ON          CACHE BOOL      "Whether to build BL2")
set(NS                                  ON          CACHE BOOL      "Whether to build NS app")

set(TEST_S                              OFF         CACHE BOOL      "Whether to build S regression tests")
set(TEST_NS                             OFF         CACHE BOOL      "Whether to build NS regression tests")

set(TFM_PSA_API                         OFF         CACHE BOOL      "Use PSA api (IPC mode) instead of secure library mode")
set(TFM_ISOLATION_LVL                   1           CACHE STRING    "Isolation level")
set(TFM_PROFILE                         ""          CACHE STRING    "Profile to use")

########################## BL2 #################################################

set(MCUBOOT_IMAGE_NUMBER                2           CACHE STRING    "Whether to combine S and NS into either 1 image, or load each seperately")
set(MCUBOOT_EXECUTION_SLOT              1           CACHE STRING    "Slot from which to execute the image, used for XIP mode")
set(MCUBOOT_LOG_LEVEL                   "INFO"      CACHE STRING    "")
set(MCUBOOT_HW_KEY                      OFF         CACHE BOOL      "")
set(MCUBOOT_UPGRADE_STRATEGY            "OVERWRITE_ONLY" CACHE STRING "")

set(PUBLIC_KEY_FORMAT                   "hash"      CACHE STRING    "")
set(MCUBOOT_SIGNATURE_TYPE              "RSA"       CACHE STRING    "")
set(MCUBOOT_SIGNATURE_KEY_LEN           2048        CACHE STRING    "")
set(IMAGE_VERSION_S                     ${TFM_VERSION} CACHE STRING "Version number of S image")
set(IMAGE_VERSION_NS                    0.0.0       CACHE STRING    "Version number of NS image")
set(SECURITY_COUNTER_S                  "auto"      CACHE STRING    "Security counter for S image. auto sets it to IMAGE_VERSION_S")
set(SECURITY_COUNTER_NS                 "auto"      CACHE STRING    "Security counter for NS image. auto sets it to IMAGE_VERSION_NS")

############################ Platform ##########################################

set(TFM_MULTI_CORE_TOPOLOGY             OFF         CACHE BOOL      "Whether to build for a dual-cpu architecture")
set(DAUTH_CHIP_DEFAULT                  ON          CACHE BOOL      "")

set(CRYPTO_HW_ACCELERATOR               OFF         CACHE BOOL      "Whether to enable the crypto hardware accelerator on supported platforms")

set(PLATFORM_DUMMY_BOOT_HAL             TRUE        CACHE BOOL      "Use dummy boot hal implementation. Should not be used in production.")
set(PLATFORM_DUMMY_ATTEST_HAL           TRUE        CACHE BOOL      "Use dummy boot hal implementation. Should not be used in production.")
set(PLATFORM_DUMMY_NV_COUNTERS          TRUE        CACHE BOOL      "Use dummy nv counter implementation. Should not be used in production.")
set(PLATFORM_DUMMY_CRYPTO_KEYS          TRUE        CACHE BOOL      "Use dummy crypto keys. Should not be used in production.")
set(PLATFORM_DUMMY_ROTPK                TRUE        CACHE BOOL      "Use dummy root of trust public key. Dummy key is the public key for the default keys in bl2. Should not be used in production.")
set(PLATFORM_DUMMY_IAK                  TRUE        CACHE BOOL      "Use dummy initial attestation_key. Should not be used in production.")

############################ Partitions ########################################

set(TFM_PARTITION_PROTECTED_STORAGE     ON          CACHE BOOL      "Enable Protected Storage partition")
set(PS_CREATE_FLASH_LAYOUT              ON          CACHE BOOL      "Create flash fs if it doesn't exist for Protected Storage partition")
set(PS_ENCRYPTION                       ON          CACHE BOOL      "Enable encryption for Protected Storage partition")
set(PS_RAM_FS                           OFF         CACHE BOOL      "Enable emulated RAM FS for platforms that don't have flash for Protected Storage partition")
set(PS_ROLLBACK_PROTECTION              ON          CACHE BOOL      "Enable rollback protection for Protected Storage partition")
set(PS_VALIDATE_METADATA_FROM_FLASH     OFF         CACHE BOOL      "TODO Jamie Fox")

set(TFM_PARTITION_INTERNAL_TRUSTED_STORAGE ON       CACHE BOOL      "Enable Internal Trusted Storage partition")
set(ITS_CREATE_FLASH_LAYOUT             ON          CACHE BOOL      "Create flash fs if it doesn't exist for Interal Trusted Storage partition")
set(ITS_RAM_FS                          OFF         CACHE BOOL      "Enable emulated RAM FS for platforms that don't have flash for Interal Trusted Storage partition")
set(ITS_VALIDATE_METADATA_FROM_FLASH    OFF         CACHE BOOL      "TODO Jamie Fox")
set(ITS_BUF_SIZE                        ""          CACHE STRING    "TODO Jamie Fox")

set(TFM_PARTITION_CRYPTO                ON          CACHE BOOL      "Enable Crypto partition")
set(CRYPTO_ENGINE_BUF_SIZE              0x2000      CACHE STRING    "TODO Soby Matthew")
set(CRYPTO_CONC_OPER_NUM                8           CACHE STRING    "TODO Soby Matthew")
set(CRYPTO_KEY_MODULE_DISABLED          FALSE       CACHE BOOL      "TODO Soby Matthew")
set(CRYPTO_AEAD_MODULE_DISABLED         FALSE       CACHE BOOL      "TODO Soby Matthew")
set(CRYPTO_MAC_MODULE_DISABLED          FALSE       CACHE BOOL      "TODO Soby Matthew")
set(CRYPTO_HASH_MODULE_DISABLED         FALSE       CACHE BOOL      "TODO Soby Matthew")
set(CRYPTO_CIPHER_MODULE_DISABLED       FALSE       CACHE BOOL      "TODO Soby Matthew")
set(CRYPTO_GENERATOR_MODULE_DISABLED    FALSE       CACHE BOOL      "TODO Soby Matthew")
set(CRYPTO_GENERATOR_MODULE_DISABLED    TRUE        CACHE BOOL      "TODO Soby Matthew")
set(CRYPTO_ASYMMETRIC_MODULE_DISABLED   FALSE       CACHE BOOL      "TODO Soby Matthew")
set(CRYPTO_IOVEC_BUFFER_SIZE            5120        CACHE BOOL      "TODO Soby Matthew")
set(TFM_MBEDCRYPTO_CONFIG               default     CACHE STRING    "Config to use for mbedcrypto (inside secure_fw/partitions/crypto/mbedcrypto_config/")

set(TFM_PARTITION_INITIAL_ATTESTATION   ON          CACHE BOOL      "Enable Initial Attestation partition")
set(SYMMETRIC_INITIAL_ATTESTATION       OFF         CACHE BOOL      "Use symmetric crypto for inital attestation")
set(ATTEST_INCLUDE_OPTIONAL_CLAIMS      OFF         CACHE BOOL      "TODO Tamas Ban")
set(ATTEST_INCLUDE_COSE_KEY_ID          OFF         CACHE BOOL      "TODO Tamas Ban")

set(TFM_PARTITION_PLATFORM              ON          CACHE BOOL      "Enable Platform partition")

set(TFM_PARTITION_AUDIT_LOG             ON          CACHE BOOL      "Enable Audit Log partition")

################################## Dependencies ################################

set(MBEDCRYPTO_PATH                     "DOWNLOAD"  CACHE PATH      "Path to mbed-crypto (or DOWNLOAD to fetch automatically")
set(MBEDCRYPTO_VERSION                  "3.0.1"     CACHE STRING    "The version of mbed-crypto to use")
set(MBEDCRYPTO_DEBUG_BUILD_TYPE         "relwithdebinfo" CACHE STRING "When CMAKE_BUILD_TYPE is DEBUG, mbedcrypto will instead be build with this build type. If builds overflow on DEBUG mode, set this to MINSIZEREL (you will lose mbedcrypto debug symbols)")

set(CMSIS_5_PATH                        "DOWNLOAD"  CACHE PATH      "Path to CMSIS_5 (or DOWNLOAD to fetch automatically")

set(TFM_INTERNAL_MCUBOOT                OFF         CACHE BOOL      "Use internal MCUBOOT files instead of upstream repo")
set(MCUBOOT_PATH                        "DOWNLOAD"  CACHE PATH      "Path to mcuboot (or DOWNLOAD to fetch automatically")
set(MCUBOOT_VERSION                     "1.6.0"     CACHE STRING    "The version of mcuboot to use")
