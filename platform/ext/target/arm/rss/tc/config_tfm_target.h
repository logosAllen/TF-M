/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CONFIG_TFM_TARGET_H__
#define __CONFIG_TFM_TARGET_H__


/* Use stored NV seed to provide entropy */
#if (CRYPTO_NV_SEED == 1)
#warning "CRYPTO_NV_SEED is redefined to 0."
#undef  CRYPTO_NV_SEED
#endif
#define CRYPTO_NV_SEED                         0

/* Set the initial attestation token profile */
#if (!defined(ATTEST_TOKEN_PROFILE_PSA_IOT_1)) && \
    (!defined(ATTEST_TOKEN_PROFILE_PSA_2_0_0)) && \
    (!defined(ATTEST_TOKEN_PROFILE_ARM_CCA))
#define ATTEST_TOKEN_PROFILE_PSA_IOT_1
#endif

#if defined(ATTEST_TOKEN_PROFILE_PSA_IOT_1)
#warning "ATTEST_TOKEN_PROFILE_PSA_IOT_1 is redefined to ATTEST_TOKEN_PROFILE_ARM_CCA."
#undef ATTEST_TOKEN_PROFILE_PSA_IOT_1
#elif defined(ATTEST_TOKEN_PROFILE_PSA_2_0_0)
#warning "ATTEST_TOKEN_PROFILE_PSA_2_0_0 is redefined to ATTEST_TOKEN_PROFILE_ARM_CCA."
#undef ATTEST_TOKEN_PROFILE_PSA_2_0_0
#endif
#define ATTEST_TOKEN_PROFILE_ARM_CCA


#endif /* __CONFIG_TFM_TARGET_H__ */
