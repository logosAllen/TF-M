--------
STM32WBA
--------

TF-M is supported on STM32WBA family without BL2, for this reason there is otp binary contains the area otp provisioning

OTP Structure overview
^^^^^^^^^^^^^^^^^^^^^^
Path to OTP structure :\trusted-firmware-m\platform\ext\common\template\flash_otp_nv_counters_backend.h

OTP structure on STM32WBA (with default config) :

   * `PLATFORM_DEFAULT_OTP=ON`
   * `BL2=OFF`
   * `BL1=OFF`
   * `PLATFORM_NS_NV_COUNTERS=0`
   * `PLATFORM_DEFAULT_NV_COUNTERS=ON`

- ``init_value``:

``#ifdef PLATFORM_DEFAULT_OTP``
- ``huk``       :
- ``iak``       :
- ``iak_len``   :
- ``iak_type``  :
- ``iak_id``    :
- ``boot_seed`` :
- ``lcs``       :
- ``implementation_id``       :
- ``cert_ref``  :
- ``verification_service_url``:
- ``profile_definition``      :
- ``entropy_seed``            :
- ``secure_debug_pk``         :
``#endif /* PLATFORM_DEFAULT_OTP */``

``#ifdef PLATFORM_DEFAULT_NV_COUNTERS``
- ``flash_nv_counters``       :
``#endif /* PLATFORM_DEFAULT_NV_COUNTERS */``

- ``swap_count``: 1


OTP_STM provision overview
^^^^^^^^^^^^^^^^^^^^^^^^^^
Path to otp_stm_provision structure :\trusted-firmware-m\platform\ext\target\stm\common\hal\provision\otp_provision.c

OTP_STM provision on STM32WBA (with default config) :

   * `SYMMETRIC_INITIAL_ATTESTATION=OFF`

- ``init_value``:
- ``huk``       :
- ``iak``       :
- ``iak_len``   :
``#ifdef SYMMETRIC_INITIAL_ATTESTATION``
- ``iak_type``  : ``{ INT2LE(PSA_ALG_HMAC(PSA_ALG_SHA_256))}``
``#else``
- ``iak_type``  : ``{ INT2LE(PSA_ECC_FAMILY_SECP_R1) },``
``#endif``
- ``iak_id``    :
- ``boot_seed`` :
- ``lcs``       :
- ``implementation_id``       :
- ``cert_ref``  :
- ``verification_service_url``:
- ``profile_definition``      :
- ``entropy_seed``            :
- ``secure_debug_pk``         :
- ``flash_nv_counters``       :
- ``swap_count``: 1


binary content
^^^^^^^^^^^^^^
path to otp.bin : \trusted-firmware-m\platform\ext\target\stm\common\stm32wbaxx\scripts\otp_provisioning

This binary contains the structure flash_otp_nv_counters_region_t : 

- ``init_value``: 0xC0DE8112U
- ``huk``       : {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x00, 0x01, 0x02,
                   0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, },
- ``iak``       : {0xA9, 0xB4, 0x54, 0xB2, 0x6D, 0x6F, 0x90, 0xA4, 0xEA, 0x31, 0x19, 0x35, 0x64, 0xCB, 0xA9, 0x1F, 0xEC, 0x6F, 0x9A,
                   0x00, 0x2A, 0x7D, 0xC0, 0x50, 0x4B, 0x92, 0xA1, 0x93, 0x71, 0x34, 0x58, 0x5F, },
- ``iak_len``   : { INT2LE(32) },
- ``iak_type``  : PSA_ECC_FAMILY_SECP_R1
- ``iak_id``    : {'s','t','m','.','e','x','a','m','p','l','e','.','x','c','u','b','e','!'}
- ``boot_seed`` : {0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF, 0xB0, 0xB1, 0xB2,
                   0xB3, 0xB4, 0xB5, 0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF, },
- ``lcs``       : PLAT_OTP_LCS_SECURED
- ``implementation_id``       :{0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0xCC,
                                0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xDD, 0xDD, 0xDD, 0xDD, 0xDD, 0xDD, 0xDD, 0xDD, },
- ``cert_ref``  : { '0','6','0','4','5','6','5','2','7','2','8','2','9','1','0','0','1','0'},
- ``verification_service_url``: "www.trustedfirmware.org",
- ``profile_definition``      : "PSA_IOT_PROFILE_1",
- ``entropy_seed``            : {0x12, 0x13, 0x23, 0x34, 0x0a, 0x05, 0x89, 0x78, 0xa3, 0x66, 0x8c, 0x0d, 0x97, 0x55, 0x53, 0xca, 0xb5,
                                 0x76, 0x18, 0x62, 0x29, 0xc6, 0xb6, 0x79, 0x75, 0xc8, 0x5a, 0x8d, 0x9e, 0x11, 0x8f, 0x85, 0xde, 0xc4,
                                 0x5f, 0x66, 0x21, 0x52, 0xf9, 0x39, 0xd9, 0x77, 0x93, 0x28, 0xb0, 0x5e, 0x02, 0xfa, 0x58, 0xb4, 0x16,
                                 0xc8, 0x0f, 0x38, 0x91, 0xbb, 0x28, 0x17, 0xcd, 0x8a, 0xc9, 0x53, 0x72, 0x66, },
- ``secure_debug_pk``         : {00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00,
                                 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, 00, },
- ``flash_nv_counters``       : { 0x0, 0x0, 0x0 },
- ``swap_count``: 1


Write binary on target
^^^^^^^^^^^^^^^^^^^^^^

  - ``TFM_UPDATE.sh``: Programs TFM secure and non-secure appli, and provisions target

-------------

*Copyright (c) 2024 STMicroelectronics. All rights reserved.*
*SPDX-License-Identifier: BSD-3-Clause*