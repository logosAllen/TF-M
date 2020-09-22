NuMaker-PFM-M2351
==================

Building TF-M
--------------

Nuvoton supports `free Keil MDK license <https://www2.keil.com/nuvoton/M0-M23>`__ for M0 and M23 products.
Install Keil MDK to support ARMCLANG compiler.

Build TF-M with M2351 by following commands: 

.. code:: bash

    $ mkdir ../build
    $ cd ../build
    $ cmake ../ \ 
            -G"Unix Makefiles" \
            -DPROJ_CONFIG="D:/MCU/TF-M/trusted-firmware-m/configs/ConfigRegression.cmake" \
            -DTARGET_PLATFORM=M2351 \
            -DCOMPILER=ARMCLANG \
            -DBL2=True \
            -DBUILD_DWARF_VERSION=3 \
            -DCMAKE_BUILD_TYPE=Release 

    $ make install

**Note**: The PROJ_CONFIG full path should be modified according to practical path.

Flashing Image with Nuvoton NuLink Tool
----------------------------------------

NuMaker-PFM-M2351 board supports on board ICE called NuLink.
Connect NuLink to PC with USB cable and using `NuLink Command Tool <https://github.com/OpenNuvoton/Nuvoton_Tools>`__
to flashing the image.
    
The commands are as follows:

.. code:: dos

    > NuLink_M2351_M261 -C
    > NuLink_M2351_M261 -E ALL
    > NuLink_M2351_M261 -W APROM ./build/install/outputs/M2351/mcuboot.bin
    > NuLink_M2351_M261 -W APROM ./build/install/outputs/M2351/tfm_sign.bin 1 0x10000
    > NuLink_M2351_M261 -W NSCBA 0x40000

Debug with Keil MDK
----------------------------------------

User could load debug symboles to debug TF-M with UV4 IDE of Keil MDK.

.. code:: UV4 Initialization File

    load "..\\..\\..\\..\\..\\..\\build\\install\\outputs\\M2351\\mcuboot.axf" INCREMENTAL NOCODE
    load "..\\..\\..\\..\\..\\..\\build\\install\\outputs\\M2351\\tfm_s.axf" INCREMENTAL NOCODE
    load "..\\..\\..\\..\\..\\..\\build\\install\\outputs\\M2351\\tfm_ns.axf" INCREMENTAL NOCODE

A example debug Keil project is located at */platform/ext/target/nuvoton/m2351/debug*


--------------

*Copyright (c) 2020, Nuvoton Technology Corp. All rights reserved.*
*SPDX-License-Identifier: BSD-3-Clause*

