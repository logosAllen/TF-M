RP2350
======

Introduction
------------

RP2350 features a dual-core Arm Cortex-M33 processor with 520 kiB on-chip SRAM,
support for up to 16MB of off-chip flash and a wide range of flexible I/O option
including I2C, SPI, and - uniquely - Programmable I/O (PIO). With its security
features RP2350 offers significant enhancements over RP2040.

This platform port supports TF-M regression tests (Secure and Non-secure)
with Isolation Level 1 and 2.

.. note::

   Only GNU toolchain is supported.

.. note::

   Current platform port only utilizes Core0. Access to TF-M secure services is
   not supported from Core1.

Not implemented TF-M functionalities
------------------------------------
* OTP usage: NV counters need to be relocated from flash to OTP.
* External Trusted Secure Storage: ETSS needs to be used instead of ITS.
* Hybrid platform support: Enabling Core1 to request TF-M services.
* Core1 secure configuration: Adding SAU configuration to protect flash.
* psa-arch-test support

Building TF-M
-------------

Follow the instructions in :doc:`Building instructions </building/tfm_build_instruction>`.
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Build instructions with platform name: rpi/pico2
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
``-DTFM_PLATFORM=rpi/pico2``

.. note::

   This platform port relies on `Raspberry Pi Pico SDK <https://github.com/raspberrypi/pico-sdk>`__
   Make sure it is either cloned locally or available to download during build.
   SDK version used for testing: beda5b7

-------------

*Copyright (c) 2024, Arm Limited. All rights reserved.*
