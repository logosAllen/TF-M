# CryptoCell Software Implementation Analysis

This document outlines the code locations that need to be modified to replace the hardware-based CryptoCell with a software-based implementation.

## Boot Flow Analysis

The following table maps each step of the boot flow to the corresponding code in the repository.

| Boot Flow Step | File | Function(s) | Description |
| --- | --- | --- | --- |
| 1. Secure Enclave starts executing from ROM. | `platform/ext/target/cypress/psoc64/Device/Source/iar/startup_psoc64_s.s` | `Reset_Handler` | This is the reset handler for the secure core. It performs the initial setup of the CPU. This code is hardware-specific and does not use CryptoCell. |
| 2. Secure Enclave initializes its own system. | `platform/ext/target/cypress/psoc64/Device/Source/system_psoc6_cm0plus.c` | `SystemInit`, `SystemCoreClockUpdate` | These functions initialize the system clocks and timers. This code is hardware-specific and does not use CryptoCell. |
| 3. Secure Enclave initializes the Host System firewall. | `platform/ext/target/arm/corstone1000/bl1/boot_hal_bl1_1.c` | `setup_host_firewall` | This function configures the host firewall. This code is hardware-specific and does not use CryptoCell. |
| 4. Secure Enclave initializes the NVM controller. | `lib/ext/cryptocell-312-runtime/host/src/cc_mng/mbedtls_cc_mng_int.c` | `mbedtls_mng_lcsGet` | This function waits for the NVM to become idle before reading the LCS register. This function will need to be replaced with a software implementation that does not rely on the CryptoCell hardware. |
| 5. Secure Enclave loads and authenticates its own firmware. | `bl2/ext/mcuboot/bl2_main.c`, `lib/ext/t_cose/crypto_adapters/t_cose_psa_crypto.c` | `boot_go_for_image_id`, `t_cose_crypto_pub_key_verify` | The `boot_go_for_image_id` function (from MCUboot) calls `t_cose_crypto_pub_key_verify`, which in turn calls `psa_verify_hash` to verify the signature of the firmware. `psa_verify_hash` is a PSA Crypto API that is implemented using the CryptoCell hardware. This function will need to be replaced with a software implementation of the signature verification algorithm. |
| 5. Secure Enclave decrypts its own firmware. | `bl1/bl1_2/main.c` | `copy_and_decrypt_image` | This function calls `bl1_aes_256_ctr_decrypt` to decrypt the firmware. `bl1_aes_256_ctr_decrypt` is a wrapper around the PSA Crypto API, which is implemented using the CryptoCell hardware. This function will need to be replaced with a software implementation of AES-256-CTR. |
| 6. Secure Enclave executes from the loaded image. | `bl2/ext/mcuboot/bl2_main.c` | `do_boot` | This function jumps to the loaded image. This code is hardware-specific and does not use CryptoCell. |
| 7. Secure Enclave loads and authenticates the Host CPU Secure firmware. | `bl2/ext/mcuboot/bl2_main.c`, `lib/ext/t_cose/crypto_adapters/t_cose_psa_crypto.c` | `boot_go_for_image_id`, `t_cose_crypto_pub_key_verify` | This is the same process as for the Secure Enclave firmware. The `boot_go_for_image_id` function is called again to load and authenticate the Host CPU Secure firmware. This will need to be replaced with a software implementation. |
| 8. Secure Enclave writes the Boot Register. | `platform/ext/target/cypress/psoc64/Device/Source/system_psoc6_cm0plus.c` | `Cy_SysEnableCM4` | This function enables the Cortex-M4 core and sets its vector table. The boot register is not explicitly written, but the vector table is set, which has the same effect. This code is hardware-specific and does not use CryptoCell. |
| 9. Secure Enclave clears the `CPUWAIT` bit. | `platform/ext/target/cypress/psoc64/Device/Source/system_psoc6_cm0plus.c` | `Cy_SysEnableCM4` | This function enables the Cortex-M4 core, which implicitly clears the `CPUWAIT` bit. This code is hardware-specific and does not use CryptoCell. |
| 10. Secure Enclave wakes one of the Host CPU cores. | `platform/ext/target/cypress/psoc64/Device/Source/system_psoc6_cm0plus.c` | `Cy_SysEnableCM4` | This function enables the Cortex-M4 core, which wakes it up. This code is hardware-specific and does not use CryptoCell. |
| 11. Host CPU executes from the Boot Register. | N/A | N/A | This is a hardware-level action and is not implemented in software. |
| 12. Host CPU Secure firmware performs initialization. | N/A | N/A | This is part of the Host CPU Secure firmware, which is outside the scope of this analysis. |
| 13. Host CPU Secure firmware updates the firewall. | N/A | N/A | This is part of the Host CPU Secure firmware, which is outside the scope of this analysis. |
| 14. Host CPU Secure firmware loads and authenticates the Rich OS. | N/A | N/A | This is part of the Host CPU Secure firmware, which is outside the scope of this analysis. |
| 15. Host CPU Secure firmware passes control to the Rich OS. | N/A | N/A | This is part of the Host CPU Secure firmware, which is outside the scope of this analysis. |
| 16. Rich OS loads and authenticates the firmware for the External System. | N/A | N/A | This is part of the Rich OS, which is outside the scope of this analysis. |
| 17. Rich OS starts the External System. | N/A | N/A | This is part of the Rich OS, which is outside the scope of this analysis. |

## CryptoCell Usage

The following table lists the code locations that use the CryptoCell hardware.

| File | Function(s) | Description |
| --- | --- | --- |
| `lib/ext/cryptocell-312-runtime/host/src/cc_mng/mbedtls_cc_mng_int.c` | `mbedtls_mng_lcsGet` | This function waits for the NVM to become idle before reading the LCS register. This function will need to be replaced with a software implementation that does not rely on the CryptoCell hardware. |
| `lib/ext/t_cose/crypto_adapters/t_cose_psa_crypto.c` | `t_cose_crypto_pub_key_verify` | This function calls `psa_verify_hash` to verify the signature of the firmware. `psa_verify_hash` is a PSA Crypto API that is implemented using the CryptoCell hardware. This function will need to be replaced with a software implementation of the signature verification algorithm. |
| `bl1/bl1_2/main.c` | `copy_and_decrypt_image` | This function calls `bl1_aes_256_ctr_decrypt` to decrypt the firmware. `bl1_aes_256_ctr_decrypt` is a wrapper around the PSA Crypto API, which is implemented using the CryptoCell hardware. This function will need to be replaced with a software implementation of AES-256-CTR. |

## Summary

The main components that need to be modified are:

*   **NVM Initialization:** The code that waits for the NVM to become idle needs to be replaced with a software-only implementation.
*   **Firmware Authentication:** The signature verification code, which uses the PSA Crypto API, needs to be replaced with a software-only implementation. This will likely involve replacing the calls to `psa_verify_hash` with calls to a software-based cryptography library.
*   **Firmware Decryption:** The firmware decryption code, which uses the PSA Crypto API, needs to be replaced with a software-only implementation. This will likely involve replacing the calls to `bl1_aes_256_ctr_decrypt` with calls to a software-based cryptography library.

The rest of the boot flow is mostly hardware-specific and does not use the CryptoCell. The Host CPU Secure firmware and the Rich OS are outside the scope of this analysis.
