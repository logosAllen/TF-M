NuMaker-PFM-M2351
==================

Building TF-M
--------------

Build TF-M with M2351 by following commands: 

.. code:: bash

    $ mkdir ../build
    $ cd ../build
    $ cmake ../ \
            -G"Unix Makefiles" \
            -DTFM_PLATFORM=nuvoton/m2351 \
            -DCMAKE_TOOLCHAIN_FILE=../toolchain_GNUARM.cmake \
            -DTEST_NS=ON \
            -DCMAKE_BUILD_TYPE=RelWithDebInfo \
            -DMCUBOOT_IMAGE_NUMBER=1
    $ make install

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

    load "..\\..\\..\\..\\..\\..\\build\\bin\\bl2.axf" INCREMENTAL NOCODE
    load "..\\..\\..\\..\\..\\..\\build\\bin\\tfm_s.axf" INCREMENTAL NOCODE
    load "..\\..\\..\\..\\..\\..\\build\\bin\\tfm_ns.axf" INCREMENTAL NOCODE

A example debug Keil project is located at */platform/ext/target/nuvoton/m2351/debug*


--------------

*Copyright (c) 2020, Nuvoton Technology Corp. All rights reserved.*
*SPDX-License-Identifier: BSD-3-Clause*

