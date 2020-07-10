#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

include(FetchContent)
set(FETCHCONTENT_QUIET FALSE)

if (${MBEDCRYPTO_PATH} STREQUAL "DOWNLOAD")
    find_package(Patch)

    file(GLOB PATCH_FILES *.patch)
    foreach(FILE ${PATCH_FILES})
        file(READ ${FILE} CONTENTS)
        file(APPEND ${CMAKE_CURRENT_BINARY_DIR}/combined.patch "${CONTENTS}")
    endforeach()

    if (PATCH_FILES)
        FetchContent_Declare(mbedcrypto
            URL https://github.com/ARMmbed/mbed-crypto/archive/mbedcrypto-${MBEDCRYPTO_VERSION}.zip
            PATCH_COMMAND ${Patch_EXECUTABLE} --batch -p1 --input=${CMAKE_CURRENT_BINARY_DIR}/combined.patch
        )
    else()
        FetchContent_Declare(mbedcrypto
            URL https://github.com/ARMmbed/mbed-crypto/archive/mbedcrypto-${MBEDCRYPTO_VERSION}.zip
        )
    endif()

    FetchContent_GetProperties(mbedcrypto)
    if(NOT mbedcrypto_POPULATED)
        FetchContent_Populate(mbedcrypto)
        set(MBEDCRYPTO_PATH ${mbedcrypto_SOURCE_DIR} CACHE PATH "Path to mbed-crypto (or DOWNLOAD to get automatically" FORCE)
    endif()
endif()
