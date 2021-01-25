#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------
# Allow linking to things 'upwards' in the directory tree (in this case bl2 / tfm_partition_crypto)
cmake_policy(SET CMP0079 NEW)
# Allow relative paths
cmake_policy(SET CMP0076 NEW)

if(NOT DEFINED STM_PATH)
    set(STM_PATH ../../target CACHE PATH "Path to stm target")
endif()

target_compile_definitions(platform_bl2
    PRIVATE
#        $<$<BOOL:${CRYPTO_HW_ACCELERATOR_OTP_STATE}>:CRYPTO_HW_ACCELERATOR_OTP_${CRYPTO_HW_ACCELERATOR_OTP_STATE}>
        CRYPTO_HW_ACCELERATOR
)
################################ BL2 ###########################################
if(BL2)

    set(STM_LIB_TARGET bl2_crypto_hw)
    set(SAVED_BUILD_TYPE ${CMAKE_BUILD_TYPE})
    set(CMAKE_BUILD_TYPE ${MBEDCRYPTO_BUILD_TYPE})
    set(CMAKE_BUILD_TYPE ${SAVED_BUILD_TYPE} CACHE STRING "Build type: [Debug, Release, RelWithDebInfo, MinSizeRel]" FORCE)

    target_compile_definitions(bl2_mbedcrypto
        PUBLIC
            CRYPTO_HW_ACCELERATOR
    )

    target_compile_options(bl2_mbedcrypto
        PRIVATE
            -Wno-unused-parameter
    )
endif()
include(${STM_PATH}/${TFM_PLATFORM}/accelerator/CMakeLists.txt)




set(STM_LIB_TARGET crypto_service_crypto_hw)
set(SAVED_BUILD_TYPE ${CMAKE_BUILD_TYPE})
set(CMAKE_BUILD_TYPE ${MBEDCRYPTO_BUILD_TYPE})
set(CMAKE_BUILD_TYPE ${SAVED_BUILD_TYPE} CACHE STRING "Build type: [Debug, Release, RelWithDebInfo, MinSizeRel]" FORCE)


target_link_libraries(crypto_service_mbedcrypto
    PUBLIC
        crypto_service_crypto_hw
)

target_compile_definitions(crypto_service_mbedcrypto
    PUBLIC
        CRYPTO_HW_ACCELERATOR

)
target_include_directories(crypto_service_mbedcrypto
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${STM_PATH}/stm32l562e_dk/include/
        ${STM_PATH}/common/stm32l5xx/stm32l5xx_hal/Inc/
        ${STM_PATH}/common/stm32l5xx/Device/Include/
        ${STM_PATH}/../../cmsis
        
)

target_compile_options(crypto_service_mbedcrypto
    PRIVATE
        -Wno-unused-parameter
)


