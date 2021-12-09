######################
Floating-Point Support
######################

TF-M adds several configuration flags to control Floating point (FP) [1]_
support in TF-M Secure Processing Environment (SPE) and Non Secure Processing
Environment (NSPE).

* Support FP in SPE or NSPE.
* Support FP Application Binary Interface (ABI) [2]_ types: software, hardware.
  SPE and NSPE shall use the same FP ABI type.
* Support lazy stacking on/off in SPE or NSPE.
* Support GNU Arm Embedded Toolchain [3]_, ``GNU Arm Embedded Toolchain 10.3-
  2021.10`` and later version shall be used to mitigate VLLDM instruction
  security vulnerability [4]_.
* Support Inter-Process Communication (IPC) [5]_ model in TF-M, and doesn't
  support LIBRARY or SFN model.
* Support Armv8.0-M mainline.
* Support isolation level 1,2,3.
* Does not support use FPU in First-Level Interrupt Handling (FLIH) [6]_ at
  current stage.

Please refer to Arm musca S1 [7]_ platform as a reference implementation when
you enable FP support on your platforms.

============================
FP ABI type for SPE and NSPE
============================
FP design in Armv8.0-M [8]_ architecture requires consistent FP ABI types
between SPE and NSPE. Besides, if FPU are used, both sides have to correctly
(and consistently) handle this by setting up CPACR individually. Otherwise,
No Coprocessor (NOCP) usage fault generates during FP context switching
between security states.

Secure and non-secure libraries are compiled with ``COMPILER_CP_FLAG`` and
linked with ``LINKER_CP_OPTION`` for different FP ABI types. All those
libraries in same security state shall be built with the same FP ABI type.
Otherwise, linking errors may occur due to FP ABI type conflicts.

If FP ABI types mismatch error is generated during build, pleae check whether
the library is compiled with ``COMPILER_CP_FLAG``.
Example:

.. code-block:: cmake

      target_compile_options(lib
          PRIVATE
              ${COMPILER_CP_FLAG}
      )

===================================
CMake configurations for FP support
===================================
The following CMake configurations configure ``COMPILER_CP_FLAG`` in TF-M SPE.

* ``CONFIG_TFM_SPE_FP`` are used to configure FP ABI type for secure side.

  +-------------------+---------------------------+
  | CONFIG_TFM_SPE_FP | FP ABI type [2]_ [3]_     |
  +===================+===========================+
  | soft (default)    | Software                  |
  +-------------------+---------------------------+
  | hard              | Hardware                  |
  +-------------------+---------------------------+

  FP software ABI type is default for secure side in TF-M.

* ``CONFIG_TFM_LAZY_STACKING_SPE`` is used to enable/disable lazy stacking
  feature from secure side. This feature is only valid for FP hardware ABI
  type.

  +------------------------------+---------------------------+
  | CONFIG_TFM_LAZY_STACKING_SPE | Description               |
  +==============================+===========================+
  | 0FF                          | Disable lazy stacking     |
  +------------------------------+---------------------------+
  | ON (default)                 | Enable lazy stacking      |
  +------------------------------+---------------------------+

* ``TEST_CONFIG_NSPE_FP`` are used to configure FP ABI type for non secure
side.

  +------------------------+---------------------------+
  | TEST_CONFIG_NSPE_FP    | FP ABI type [2]_ [3]_     |
  +========================+===========================+
  | soft (default)         | Software                  |
  +------------------------+---------------------------+
  | hard                   | Hardware                  |
  +------------------------+---------------------------+

  FP software ABI type is default for non secure side in TF-M.

* ``TEST_CONFIG_LAZY_STACKING_NSPE`` is used to enable/disable lazy stacking
  feature from non secure side. This feature is only valid for FP hardware
  ABI type.

  +--------------------------------+---------------------------+
  | TEST_CONFIG_LAZY_STACKING_NSPE | Description               |
  +================================+===========================+
  | 0FF                            | Disable lazy stacking     |
  +--------------------------------+---------------------------+
  | ON (default)                   | Enable lazy stacking      |
  +--------------------------------+---------------------------+

* ``CONFIG_TFM_FP_ARCH`` specifies which FP architecture is available on the
  target, valid for FP hardware ABI type.

  FP architecture is processor dependent. For GNUARM compiler, example value
  are: auto, fpv5-d16, fpv5-sp-d16, etc.

  Default value of ``CONFIG_TFM_FP_ARCH`` for GNUARM compiler is fpv5-sp-d16.

  This parameter shall be specified by platform. Please check compiler
  reference manual and processor hardware manual for more details to set
  correct FPU configuration for platform.


*********
Reference
*********
.. [1] `High-Performance Hardware Support for Floating-Point Operations <https://www.arm.com/why-arm/technologies/floating-point>`_

.. [2] `Float Point ABI <https://www.keil.com/support/man/docs/armclang_ref/armclang_ref_chr1417451577871.htm>`_

.. [3] `GNU Arm Embedded Toolchain <https://developer.arm.com/tools-and-software/open-source-software/developer-tools/gnu-toolchain/gnu-rm>`_

.. [4] `VLLDM instruction Security Vulnerability <https://developer.arm.com/support/arm-security-updates/vlldm-instruction-security-vulnerability>`_

.. [5] `Arm® Platform Security Architecture Firmware Framework 1.0 <https://armkeil.blob.core.windows.net/developer/Files/pdf/PlatformSecurityArchitecture/Architect/DEN0063-PSA_Firmware_Framework-1.0.0-2.pdf>`_

.. [6] :doc:`Secure Interrupt Integration Guide </docs/integration_guide/tfm_secure_irq_integration_guide>`

.. [7] `Musca-S1 Test Chip Board <https://developer.arm.com/tools-and-software/development-boards/iot-test-chips-and-boards/musca-s1-test-chip-board>`_

.. [8] `Armv8-M Architecture Reference Manual <https://developer.arm.com/documentation/ddi0553/latest>`_

--------------

*Copyright (c) 2021, Arm Limited. All rights reserved.*
