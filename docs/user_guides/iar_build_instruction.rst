######################
TF-M build instruction for IAR Embedded Workbench for ARM
######################
Please make sure you have all required software installed as explained in the
:doc:`software requirements <tfm_sw_requirement>`.

*********************
Configuring the build
*********************
The build configuration for TF-M is provided to the build system using command
line arguments:

.. list-table::
   :widths: 20 80

   * - -DPROJ_CONFIG=<file>
     - Specifies the way the application is built.

       | <file> is the absolute path to configurations file
         named as ``Config<APP_NAME>.cmake``.
       | i.e. On Linux:
         ``-DPROJ_CONFIG=`readlink -f ../configs/ConfigRegression.cmake```

   * - -DTARGET_PLATFORM=<target platform name>
     - Specifies the target platform.
       Supported platforms:

          - Musca-A test chip board (Cortex-M33 SSE-200 subsystem)
            ``-DTARGET_PLATFORM=MUSCA_A``

   * - -DCOMPILER=<compiler name>
     - Specifies the compiler toolchain
       The possible values are:

         - ``IARARM``

   * - -DCMAKE_BUILD_TYPE=<build type>
     - Configures debugging support.
       The possible values are:

         - ``Debug``
         - ``Release``
         - ``Relwithdebinfo``
         - ``Minsizerel``

   * - -DMBEDTLS_DEBUG=<ON|OFF>
     - Enables debug symbols for the Mbed TLS and Mbed Crypto libraries.

*******************
External dependency
*******************
- CMSIS_5 (5.5.1 or later) is used to import RTX for the example non-secure app
- Mbed TLS and Mbed Crypto are used as crypto libraries on the secure side

.. Note::

   Both Mbed TLS and Mbed Crypto are delivered with top level CMakeList.txt
   files that adds "--warnings_are_errors -Ohz" to CMAKE_C_FLAGS for IAR. This
   causes compilation errors as -O is already defined by TF-M. Remove these
   settings.

****************
TF-M build steps
****************
TF-M uses `cmake <https://cmake.org/overview/>`__ to provide an out-of-source
build environment. The instructions are below.

.. Note::

    It is recommended to build each different build configurations in separate
    directories.

Getting the source-code
=======================
.. code-block:: bash

    cd <TF-M base folder>
    git clone https://git.trustedfirmware.org/trusted-firmware-m.git
    git clone https://github.com/ARMmbed/mbedtls.git -b mbedtls-2.7.9
    git clone https://github.com/ARMmbed/mbed-crypto.git -b mbedcrypto-1.0.0
    git clone https://github.com/ARM-software/CMSIS_5.git

Build steps for the Musca A target platform:
============================================
.. code-block:: bash

    cd <TF-M base folder>
    cd trusted-firmware-m
    mkdir cmake_build
    cd cmake_build
    cmake ../ -G"Unix Makefiles" -DTARGET_PLATFORM=MUSCA_A -DCOMPILER=IARARM
    cmake --build ./ -- install

Special instructions:
=====================
As this experimental release does not use BL2 mcuboot the following change
needs to be applied:

.. code-block: C
   diff --git a/platform/ext/target/musca_a/partition/region_defs.h b/platform/ext/target/musca_a/partition/region_defs.h
index 69f7773..e88ad3d 100644
--- a/platform/ext/target/musca_a/partition/region_defs.h
+++ b/platform/ext/target/musca_a/partition/region_defs.h
@@ -60,8 +60,13 @@
  * It is less than the FLASH_PARTITION_SIZE because we reserve space
  * for the image header and trailer introduced by the bootloader.
  */
+#if defined(__ICCARM__)
+#define BL2_HEADER_SIZE      (0x0)
+#define BL2_TRAILER_SIZE     (0x0)
+#else
 #define BL2_HEADER_SIZE      (0x400)
 #define BL2_TRAILER_SIZE     (0x400)
+#endif

Debugging with Embedded Workbench:
==================================
Debugging can be performed by creating an "Externally built executable" project
in Embedded Workbench.

    - Build the binaries using -DCMAKE_BUILD_TYPE=Debug
    - Create a separate directory for the workspace and project
    - Create and save the workspace
    - Create an Externally built executable project
    - Add the tfm_s.axf file to the project.
    - Change the Device type to ARM Musca A1 CPU0
    - Change the Debugger Driver to the type you are using
    - Check "Download extra image" in Debugger -> Images and select the
      tfm_ns.axf image. Set the Offset to 0.
    - Connect the probe to the board and power up the board
    - Press the Download and Debug button (Ctrl+D) to download and start
      the debugger.
    - You may now debug the application at the source level normally.
    - The board needs to be power cycled before each download.
      
