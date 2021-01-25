#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------
# Allow linking to things 'upwards' in the directory tree (in this case bl2 / tfm_partition_crypto)
#cmake_policy(SET CMP0079 NEW)
# Allow relative paths
#cmake_policy(SET CMP0076 NEW)




################################ BL2 ###########################################
if(BL2)

    target_sources(bl2_crypto_hw
        PUBLIC
            ${STM_PATH}/stm/common/stm32l5xx/accelerator/rsa_alt.c
            ${STM_PATH}/stm/common/stm32l5xx/accelerator/ecdsa_alt.c
            ${STM_PATH}/stm/common/stm32l5xx/accelerator/ecp_alt.c
            ${STM_PATH}/stm/common/stm32l5xx/accelerator/ecp_curves_alt.c
            ${STM_PATH}/stm/common/stm32l5xx/accelerator/md5_alt.c
            ${STM_PATH}/stm/common/stm32l5xx/accelerator/sha1_alt.c      
            ${STM_PATH}/stm/common/stm32l5xx/accelerator/sha256_alt.c
            ${STM_PATH}/stm/common/stm32l5xx/accelerator/stm.c
    )

    target_include_directories(bl2_crypto_hw
        PRIVATE
            ${STM_PATH}/${TFM_PLATFORM}/accelerator/
            ${STM_PATH}/stm/common/stm32l5xx/accelerator/
            ${STM_PATH}/${TFM_PLATFORM}/include/
            ${STM_PATH}/stm/common/stm32l5xx/stm32l5xx_hal/Inc/
            ${STM_PATH}/stm/common/stm32l5xx/Device/Include/
            ${STM_PATH}stm/../../cmsis
    )

    target_link_libraries(bl2_crypto_hw
        PRIVATE
            bl2_mbedcrypto
            platform_bl2
    )

    set(STM_LIB_TARGET bl2_crypto_hw)
    
    target_link_libraries(bl2_mbedcrypto
        PUBLIC
            bl2_crypto_hw
    )
    target_include_directories(bl2_mbedcrypto
    PUBLIC
        ${STM_PATH}/${TFM_PLATFORM}/accelerator/
        ${STM_PATH}/stm/common/stm32l5xx/accelerator/
        ${STM_PATH}/${TFM_PLATFORM}/include/
        ${STM_PATH}/stm/common/stm32l5xx/stm32l5xx_hal/Inc/
        ${STM_PATH}/stm/common/stm32l5xx/Device/Include/
        ${STM_PATH}/stm/../../cmsis
)


endif()
############################ Crypto Service ####################################

target_sources(crypto_service_crypto_hw
    PRIVATE
            ${STM_PATH}/stm/common/stm32l5xx/accelerator/rsa_alt.c
            ${STM_PATH}/stm/common/stm32l5xx/accelerator/ecdsa_alt.c
            ${STM_PATH}/stm/common/stm32l5xx/accelerator/ecp_alt.c
            ${STM_PATH}/stm/common/stm32l5xx/accelerator/ecp_curves_alt.c
            ${STM_PATH}/stm/common/stm32l5xx/accelerator/md5_alt.c
            ${STM_PATH}/stm/common/stm32l5xx/accelerator/sha1_alt.c       
            ${STM_PATH}/stm/common/stm32l5xx/accelerator/sha256_alt.c    
            ${STM_PATH}/stm/common/stm32l5xx/accelerator/stm.c
)


target_include_directories(crypto_service_crypto_hw
    PRIVATE
        ${STM_PATH}/${TFM_PLATFORM}/accelerator/
        ${STM_PATH}/stm/common/stm32l5xx/accelerator/
        ${STM_PATH}/${TFM_PLATFORM}/include/
        ${STM_PATH}/stm/common/stm32l5xx/stm32l5xx_hal/Inc/
        ${STM_PATH}/stm/common/stm32l5xx/Device/Include/
        ${STM_PATH}/stm/../../cmsis
)
target_include_directories(crypto_service_mbedcrypto
    PUBLIC
        ${STM_PATH}/${TFM_PLATFORM}/accelerator/
        ${STM_PATH}/stm/common/stm32l5xx/accelerator/
        ${STM_PATH}/${TFM_PLATFORM}/include/
        ${STM_PATH}/stm/common/stm32l5xx/stm32l5xx_hal/Inc/
        ${STM_PATH}/stm/common/stm32l5xx/Device/Include/
        ${STM_PATH}/stm/../../cmsis
        
)
target_compile_definitions(crypto_service_crypto_hw
        PRIVATE
             ST_HW_CONTEXT_SAVIN
    )
    
target_link_libraries(crypto_service_crypto_hw
    PRIVATE
        crypto_service_mbedcrypto
        platform_s
)

target_link_libraries(platform_s
    PRIVATE
        crypto_service_crypto_hw
)




