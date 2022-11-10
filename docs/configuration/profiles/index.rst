.. _tf-m_profiles:

#############
TF-M Profiles
#############

The profiles are predefined sets of configurtion options selected for typical
use cases and applied on tops of the base configuration.
Please check the table below to compare differences. The dedicated document
below explains rationale and the cases implemented.

.. toctree::
    :maxdepth: 1
    :glob:

     Small <tfm_profile_small>
     Medium <tfm_profile_medium>
     Large <tfm_profile_large>

+----------------------------------------+--------+--------+--------+--------+
| Option                                 | Base   | Small  | Medium | Large  |
+========================================+========+========+========+========+
| TFM_ISOLATION_LEVEL                    |   1    |   1    |   2    |   3    |
+----------------------------------------+--------+--------+--------+--------+
| CONFIG_TFM_SPM_BACKEND                 | SFN    | SFN    | IPC    | IPC    |
+----------------------------------------+--------+--------+--------+--------+
| TFM_PARTITION_CRYPTO                   | OFF    | ON     | ON     | ON     |
+----------------------------------------+--------+--------+--------+--------+
| TFM_PARTITION_INTERNAL_TRUSTED_STORAGE | OFF    | ON     | ON     | ON     |
+----------------------------------------+--------+--------+--------+--------+
| TFM_PARTITION_PLATFORM                 | OFF    | OFF    | ON     | ON     |
+----------------------------------------+--------+--------+--------+--------+
| TFM_PARTITION_PROTECTED_STORAGE        | OFF    | OFF    | ON     | ON     |
+----------------------------------------+--------+--------+--------+--------+
| TFM_PARTITION_INITIAL_ATTESTATION      | OFF    | ON     | ON     | ON     |
+----------------------------------------+--------+--------+--------+--------+
| SYMMETRIC_INITIAL_ATTESTATION          | OFF    | ON     | ON     | ON     |
+----------------------------------------+--------+--------+--------+--------+
| TFM_PARTITION_FIRMWARE_UPDATE          | OFF    | OFF    | OFF    | OFF    |
+----------------------------------------+--------+--------+--------+--------+
| Advanced options, defined in the corresponded header (.h) file             |
+----------------------------------------+--------+--------+--------+--------+
| CRYPTO_ENGINE_BUF_SIZE                 | 0x2080 | 0x400  | 0x2080 | 0x2080 |
+----------------------------------------+--------+--------+--------+--------+
| CRYPTO_ASYM_SIGN_MODULE_DISABLED       | OFF    | ON     | OFF    | OFF    |
+----------------------------------------+--------+--------+--------+--------+
| PS_CRYPTO_AEAD_ALG                     | GCM    | GCM    | CCM    | GCM    |
+----------------------------------------+--------+--------+--------+--------+
| CRYPTO_ASYM_ENCRYPT_MODULE_DISABLED    | OFF    | ON     | ON     | OFF    |
+----------------------------------------+--------+--------+--------+--------+
| CRYPTO_SINGLE_PART_FUNCS_DISABLED      | OFF    | ON     | OFF    | OFF    |
+----------------------------------------+--------+--------+--------+--------+
| CRYPTO_CONC_OPER_NUM                   | 8      | 4      | 8      | 8      |
+----------------------------------------+--------+--------+--------+--------+
| PSA_FRAMEWORK_HAS_MM_IOVEC             | OFF    | ON     | OFF    | OFF    |
+----------------------------------------+--------+--------+--------+--------+
| CONFIG_TFM_CONN_HANDLE_MAX_NUM         | 8      | 3      | 8      | 8      |
+----------------------------------------+--------+--------+--------+--------+
| ITS_BUF_SIZE                           |        | 32     |        |        |
+----------------------------------------+--------+--------+--------+--------+
| MCUBOOT_IMAGE_NUMBER                   |        | 1      |        |        |
+----------------------------------------+--------+--------+--------+--------+

Each profile has predefined configuration for cryptographic library, located in
``/lib/ext/mbedcrypto/mbedcrypto_config/``

--------------

*Copyright (c) 2020, Arm Limited. All rights reserved.*
