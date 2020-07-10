#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.11)



#	message(FATAL_ERROR "Incomplete build configuration: ATTEST_INCLUDE_TEST_CODE is undefined. ")
# endif()

add_library(tfm_t_cose   STATIC
	src/t_cose_sign1_sign.c
	src/t_cose_mac0_sign.c
	src/t_cose_util.c
	src/t_cose_parameters.c
	crypto_adapters/t_cose_psa_crypto.c
	src/t_cose_sign1_verify.c
	src/t_cose_mac0_verify.c
)

add_library(tfm_t_cose_test STATIC EXCLUDE_FROM_ALL
	test/run_tests.c
	# test/t_cose_make_psa_test_key.c
	test/t_cose_make_test_messages.c
	test/t_cose_sign_verify_test.c
	test/t_cose_test.c
)

# Linking targets 
target_include_directories(tfm_t_cose
	PUBLIC 
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/inc>
#	PRIVATE avk: do not like this dependecies
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
)

target_include_directories(tfm_t_cose_test   
	PUBLIC 
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/inc>
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/test>
)



target_link_libraries(tfm_t_cose
    PUBLIC
		tfm_qcbor
		psa_interface
)

target_link_libraries(tfm_t_cose_test 
	PRIVATE 
		tfm_t_cose
)


# Setting targets' specific defines
add_compile_definitions(
	T_COSE_COMPILE_TIME_CONFIG
	T_COSE_USE_PSA_CRYPTO
	T_COSE_DISABLE_ES384
	T_COSE_DISABLE_ES512
	T_COSE_DISABLE_CONTENT_TYPE
	T_COSE_DISABLE_SIGN_VERIFY_TESTS
)

# if (NOT SYMMETRIC_INITIAL_ATTESTATION)
# 	list(APPEND T_COSE_COMPILE_TIME_CONFIG
# 		"T_COSE_DISABLE_ES384"
# 		"T_COSE_DISABLE_ES512"
# 		"T_COSE_DISABLE_SIGN_VERIFY_TESTS"
# 		)
# endif()
