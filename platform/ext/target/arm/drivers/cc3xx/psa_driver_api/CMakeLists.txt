#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

set(CC3XX_PSA_TARGET_NAME ${CC3XX_TARGET_NAME}_psa_driver_api)

# Selecting the PSA driver API variant
if (CC3XX_DRIVER_OPAQUE AND NOT CC3XX_DRIVER_TRANSPARENT)
    set(CC3XX_DRIVER_VAR_DIR opaque)
else()
    set(CC3XX_DRIVER_VAR_DIR transparent)
endif()

add_library(${CC3XX_PSA_TARGET_NAME} STATIC EXCLUDE_FROM_ALL)

target_sources(${CC3XX_PSA_TARGET_NAME}
    PRIVATE
        common/src/cc3xx_misc.c
        common/src/cc3xx_psa_asymmetric_signature.c
        common/src/cc3xx_psa_hash.c
        common/src/cc3xx_psa_init.c
        common/src/cc3xx_psa_key_agreement.c
        common/src/cc3xx_psa_key_generation.c
        common/src/cc3xx_psa_random.c
        common/src/cc3xx_psa_entropy.c
        ${CC3XX_DRIVER_VAR_DIR}/src/cc3xx_psa_mac.c
        ${CC3XX_DRIVER_VAR_DIR}/src/cc3xx_psa_cipher.c
        ${CC3XX_DRIVER_VAR_DIR}/src/cc3xx_psa_aead.c
        ${CC3XX_DRIVER_VAR_DIR}/src/cc3xx_psa_asymmetric_encryption.c
        ${CC3XX_DRIVER_VAR_DIR}/src/cc3xx_internal_cipher.c
        $<$<STREQUAL:${CC3XX_DRIVER_VAR_DIR},opaque>:${CC3XX_DRIVER_VAR_DIR}/src/cc3xx_builtin_keys.c>
)

target_compile_definitions(${CC3XX_PSA_TARGET_NAME}
    PRIVATE
        $<$<STREQUAL:${CC3XX_DRIVER_VAR_DIR},opaque>:-DPSA_DRIVER_OPAQUE>
        $<$<STREQUAL:${CC3XX_DRIVER_VAR_DIR},transparent>:-DPSA_DRIVER_TRANSPARENT>
)

target_include_directories(${CC3XX_PSA_TARGET_NAME}
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        common/include
        ${CC3XX_DRIVER_VAR_DIR}/include
        $<$<STREQUAL:${CC3XX_DRIVER_VAR_DIR},opaque>:${CMAKE_CURRENT_SOURCE_DIR}/../../kmu>
)

target_link_libraries(${CC3XX_PSA_TARGET_NAME}
    PUBLIC
        ${CC3XX_TARGET_NAME}
        ${CC3XX_PLATFORM_INTERFACE}
)

if (CC3XX_DRIVER_OPAQUE)
install(DIRECTORY   ${PLATFORM_DIR}/ext/target/arm/drivers/cc3xx/psa_driver_api/opaque/include/public
        DESTINATION ${INSTALL_PLATFORM_NS_DIR}/ext/target/arm/drivers/cc3xx/psa_driver_api/opaque/include)
endif()
