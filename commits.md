+ 6ad9c58f9 [nrf noup] platform: nrf_nordic: Add temp fix for for secure FPU on 9161
+ 7815216da [nrf noup] platform: nordic_nrf: Move startup CMake code into common
+ 603f149f4 [nrf toup] platform: nordic_nrf: Move define to common CMake
+ fe1d34bcb [nrf toup] platform: nordic_nrf: Move STORAGE define to common CMake
+ 85bb10c11 [nrf toup] platform: nordic_nrf: Move ITS defines to common CMake
+ 64f314103 [nrf fromtree] platform: nordic_nrf: rewrite SPU functions
+ 652bcb434 [nrf fromtree] Platform: nordic: unify target configuration
+ 26d6cb4b5 [nrf noup] platform: nordic_nrf: Bugfix in startup file
+ 5fa28632c [nrf noup] platform: nordic_nrf: ifdef out weak fault handlers
+ b2580bebd [nrf noup] platform: nordic_nrf: Use the correct SPU_IRQHandler
+ 49627ca84 [nrf noup] platform: nordic_nrf: Don't hang in IRQs by default
+ 3dcb0c3e5 [nrf noup] platform: nordic_nrf: Use aliased default IRQ handlers
+ cca1de1f4 [nrf noup] platform: nordic_nrf: Unify code between startup files
- c5b393bb0 [nrf noup] secure_fw: Fix compile error with ITS enabled PS disabled
+ ccab64f0b [nrf fromtree] crypto: Fix PSA max hash size without configuration header included
+ 86fdfb9b5 [nrf noup] Include PSA config file in TF-M PSA interface header
- 353e62140 [nrf fromtree] platform: nordic_nrf: Update Nordic HAL to include nrfx 3.0.0
- 2ff3fddf6 [nrf noup] crypto: replace usage of mbedtls_hkdf
- f0bac9349 [nrf fromtree] platform: nordic_nrf: Add nrf9161 DK and nrf9120 SoC support
- 5c1378c3a [nrf fromtree] platform: nordic_nrf: Convert nrf9160 SoC to nrf91 series
- 03429c3f7 [nrf fromtree] platform: nordic_nrf: Set the MDK SoC definition in preload.cmake
- 566d76425 [nrf fromtree] platform: nordic_nrf: Move platform specific files from common
- 008a58e5a [nrf fromtree] platform: nordic_nrf: Fix trivial difference and cleanup
- cc591a19b [nrf fromtree] platform: nordic_nrf: Use MPU DREGION instead of number of region define
- 13a4b367e Revert "[nrf noup] secure_fw: Remove mbedtls_platform_set_printf call"
+ ab8140dd2 [nrf fromlist] platform: nordic_nrf: Add hardware flow control support
+ f16b472ac [nrf fromlist] platform: Add platform default UART control definition
- 4b5eb2570 [nrf fromtree] Crypto: Update to Mbed TLS 3.3.0
!- 7c5172c69 [nrf toup] ITS: Fix build warning when Encrypted ITS is not enabled
!+ ffa268f5a [nrf toup]: ITS: Fix header includes
!+ 86fc963b4 [nrf toup]: ITS: Add support for encrypted ITS
!+ 045a7d086 [nrf toup] ITS: More explicit file into struct
- 0b3e5ce3b Revert "[nrf toup] SPM: Release crypto operation when operation has been aborted"
- fb18cfa42 [nrf toup] SPM: Release crypto operation when operation has been aborted
- ce32690d9 [nrf fromtree] platform: nordic_nrf: Header file for boundary handle macros
- 8401ee04d [nrf fromlist] cmake: remote_library: Fix non-functional force-patch argument
- a8d283858 [nrf fromtree] platform: nordic_nrf: Fix implicit declaration to hw_init_reset_on_boot
- 88598b551 [nrf fromtree] platform: nordic_nrf: Remove nordic linker script files
- 54a0df5f3 [nrf fromtree] platform: lairdconnectivity: Use the common linker files
- afaea1582 [nrf fromtree] platform: nordic_nrf: Use the common linker files
- 329157949 [nrf fromtree] secure_fw: crypto: Fix compilation with NV counter module disabled
- 5dcc7d8b3 [nrf fromtree] platform: common: Update common linker script to support Nordic platform
- 11cf698d5 [nrf fromtree] platform: nordic: Set CONFIG_TFM_FP_ARCH for nordic platform
- 73fb1ecdc [nrf fromtree] platform: common: Move TFM vector out of ifdef for trustzone
- 469e1d764 [nrf fromtree] platform: corstone1000: Add definition for S_CODE_VECTOR_TABLE_SIZE
- 7b40f5bb6 [nrf fromtree] platform: lairdconnectivity: Add missing definition of NS storage
- b87dd7e4a [nrf fromtree] platform: lairdconnectivity: Fix compilation issue in BL5340 target
- a3c675d43 [nrf fromtree] cmake: By default only apply patches when downloading remote libraries
- 1836471fc [nrf fromtree] Fix GCC veneers alignment bug
- c0f63dad9 Revert "cmake: Only apply patches when remote libraries are downloaded"
- 26ac0aef0 Revert "platform: nordic_nrf: Align nordic_nrf_s.ld with tfm_common_s.ld"
- 4a6081634 Revert "platform: lairdconnectivity: Fix compilation issue in BL5340 target"
- 35403fc74 [nrf noup] secure_fw: Remove mbedtls_platform_set_printf call
+ 4be04d60d [nrf noup] platform: crypto: Check if for config instead of setting it
- 15407a71b [nrf toup] nrf: Replace deprecated enum for timer prescaler
+ 97224b077 [nrf toup] platform: nordic_nrf: Add support shared UART and using UART0 instance
+ 54af7a244 [nrf toup] secure_fw: Add option to log output on a shared UART instance.
- 5b15024d5 [nrf toup] platform: nordic_nrf: Replace deprecated API with new one
+ 2bdad6479 [nrf noup] crypto: Have CRYPTO_HW_ACCELERATOR support nrf_security
+ 74667551e [nrf noup] add missing items in TF-M interface headers
