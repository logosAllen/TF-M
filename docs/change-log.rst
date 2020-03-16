##########################
Change Log & Release Notes
##########################

This document contains a summary of the new features, changes, fixes and known
issues in each release of Trusted Firmware-M.

***********
Version 1.0
***********

New Features
============
-  First major release.
-  A Secure FW with support for PSA Level 1 and 2 isolation on ARMv8-M
   using TrustZone extensions and Dual-core config on ARMv7-M.
-  The PSA FF/Dev API interfaces exposed by the Secure FW to NS side.
-  A secure FW model with NS application example.
-  Secure services running within this SPE:
    -  Secure Storage Service (PSA Protected Storage API - 1.0.0)
    -  Attestation (PSA Attestation API 1.0.0)
    -  Crypto Service (PSA API 1.0-beta-3)
    -  TF-M Audit Log
    -  Platform Service
    -  Internal Trusted Storage (PSA API 1.0.0)
-  PSA IPC support
-  Support for ARMv8-M mainline and baseline and Dual-core ARMv7-M.
-  Testcases running baremetal and with RTX to test the functionality.
-  BL2 bootloader for image authentication based on SHA256 and RSA-3072
   digital signature.
-  Build system based on cmake, supporting ARMCLANG and GNU Arm.
-  Support for integrated CryptoCell-312 cryptographic hardware accelerator
   on Musca-B1 platform.
-  Meets requirements for Updatable RoT for PSA Level 2 Certification

Platforms supported
===================
Current release has been tested on:

    - Cortex M33 based SSE-200 system:

        - `FPGA image loaded on MPS2 board.
          <https://developer.arm.com/products/system-design/development-boards/cortex-m-prototyping-systems/mps2>`__
        - `Fast model FVP_MPS2_AEMv8M.
          <https://developer.arm.com/products/system-design/fixed-virtual-platforms>`__
        - `Musca-A test chip board.
          <https://developer.arm.com/products/system-design/development-boards/iot-test-chips-and-boards/musca-a-test-chip-board>`__
        - `Musca-B1 test chip board.
          <https://developer.arm.com/products/system-design/development-boards/iot-test-chips-and-boards/musca-b-test-chip-board>`__
        - `Musca-S1 test chip board.`
        - `FPGA image loaded on MPS3 board.
          <https://developer.arm.com/tools-and-software/development-boards/fpga-prototyping-boards/mps3>`__
        - `Arm DesignStart FPGA on AWS Cloud.
          <https://developer.arm.com/docs/101965/0102/arm-designstart-fpga-on-cloud-arm-ds-getting-started>`___

    - Cortex M23 based IoT Kit system:

       - `FPGA image loaded on MPS2 board.
         <https://developer.arm.com/products/system-design/development-boards/cortex-m-prototyping-systems/mps2>`__

Other supported platforms:

    - Dual Core ARMv7-M system:

        - `Cypress PSoc64.
          <https://www.cypress.com/documentation/product-brochures/cypress-psoc-64-secure-microcontrollers>`__

Known issues
============
Some open issues are exist and will not be fixed in this release.

.. list-table::

   * - AN521 FVP soft reset via AIRCR does not reset MPC / PPC / MPU
     - This is an known issue for AN521 FVP. This will cause the system to
       not boot after a warm reset during PSA Arch FF testing.

  *  - PSA Arch Crypto test does not build for Musca-A board.
     - The build fails due to low memory.

  *  - TF-M Regression ITS test case 2002 and 1002 fail on Musca-B1 when ITS_RAM_FS is OFF
     - Flash issues on Musca-B1 means that the flash needs to be erased before every
       regression test around.

--------------

*Copyright (c) 2020, Arm Limited. All rights reserved.*
