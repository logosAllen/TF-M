#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
#
# SPDX-License-Identifier: BSD-3-Clause
#-------------------------------------------------------------------------------

fetch_remote_library(
    LIB_NAME                libEventLog
    LIB_SOURCE_PATH_VAR     LIB_EVENTLOG_PATH
    LIB_BASE_DIR            ${CMAKE_BINARY_DIR}/lib/ext
    FETCH_CONTENT_ARGS
        GIT_REPOSITORY      https://review.trustedfirmware.org/shared/libEventLog
        GIT_TAG             ${LIB_EVENTLOG_VERSION}
        GIT_SHALLOW         FALSE
        GIT_PROGRESS        TRUE
)

if(NOT EXISTS "${LIB_EVENTLOG_PATH}/src/event_log.c")
    message(FATAL_ERROR "event_log.c not found in ${LIB_EVENTLOG_PATH}/src")
endif()

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/src/tfm_event_print.c
    ${LIB_EVENTLOG_PATH}/src/tfm_event_print.c
    COPYONLY
)

add_library(eventlog STATIC
    ${LIB_EVENTLOG_PATH}/src/event_log.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/tfm_event_print.c
)

target_include_directories(eventlog
    PUBLIC
    ${LIB_EVENTLOG_PATH}/include
)

if(EVENTLOG_HASH_ALGORITHM STREQUAL "SHA512")
    add_compile_definitions(TPM_ALG_ID=TPM_ALG_SHA512)
    add_compile_definitions(TCG_DIGEST_SIZE=64U)
elseif(EVENTLOG_HASH_ALGORITHM STREQUAL "SHA384")
    add_compile_definitions(TPM_ALG_ID=TPM_ALG_SHA384)
    add_compile_definitions(TCG_DIGEST_SIZE=48U)
else()
    add_compile_definitions(TPM_ALG_ID=TPM_ALG_SHA256)
    add_compile_definitions(TCG_DIGEST_SIZE=32U)
endif()

target_link_libraries(eventlog
    PRIVATE
        tfm_log_headers
)

add_compile_definitions(LOG_LEVEL=${TFM_SPM_LOG_LEVEL})
