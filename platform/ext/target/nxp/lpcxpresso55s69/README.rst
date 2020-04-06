LPCXpresso55S69 TF-M Support
============================

This code is based on TF-M commit
``8f17a71106dfdbdb1923014d4e4c4180371112c9``.

External Depedencies
--------------------

This repo requires the following folder structure and additional
repositories:

::

    ├── CMSIS_5
    ├── mbed-crypto
    └── trusted-firmware-m     <- this repository

The required versions for these additional dependencies are shown below:

.. code:: bash

    git clone https://github.com/ARMmbed/mbed-crypto.git -b mbedcrypto-3.0.1
    git clone https://github.com/ARM-software/CMSIS_5.git -b 5.5.0

Building TF-M
-------------

To build a S and NS application image for the LPCXpresso55S69 run the
following commands:

    **Note**: On OS X change ``readlink`` to ``greadlink``, available by
    running ``brew install coreutils``.

.. code:: bash

    $ mkdir build && cd build
    $ cmake -G"Unix Makefiles" \
            -DPROJ_CONFIG=`readlink -f ../configs/ConfigDefault.cmake` \
            -DTARGET_PLATFORM=LPC55S69 \
            -DCMAKE_BUILD_TYPE=Debug \
            -DBL2=False \
            -DCOMPILER=GNUARM \
            ../
    $ make

Flashing and debugging with Segger J-Link
-----------------------------------------

The LPCXpresso55S69 ships, by default, with DAPLink firmware, which may
not work reliably on Rev A2 hardware outside of the MCUXpresso or other
IDEs.

It is highly recommended to update the LPC-Link 2 debugger on the
development board with the firmware provided by Segger, which makes the
device behave as if there is an on-board J-Link debugger.

Update the LPC-Link 2 to Segger J-Link
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

-  Install a recent version of the `J-Link Software and Documentation
   Pack <https://www.segger.com/downloads/jlink#J-LinkSoftwareAndDocumentationPack>`__.
   Version **6.56d** was used with this guide.

    **Warning**: The **6.60x** J-Link software package seems to have
    problems connecting to the J-Link device, and hangs with
    ``Connecting to J-Link via   USB...``. **6.56d** is recommended
    until this issue is resolved.

-  Update the on-board LPC-Link 2 to use the latest J-Link firmware,
   following the instructions from Segger: `Getting Started with
   LPC-Link
   2 <https://www.segger.com/products/debug-probes/j-link/models/other-j-links/lpc-link-2/>`__.

You can flash the **NXP LPCXpresso On-Board** firmware image with
``lpcscrypt`` from the ``lpcscrypt_2.1.0_842/scripts`` folder as
follows:

.. code:: bash

    $ ./program_JLINK ../probe_firmware/LPCXpressoV2/Firmware_JLink_LPCXpressoV2_20190404.bin

Flash images with ``JLinkExe``
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Generate Intel hex files from the output .axf (elf) files as follows:

.. code:: bash

    $ arm-none-eabi-objcopy -S --gap-fill 0xff -O ihex secure_fw/tfm_s.axf tfm_s.hex
    $ arm-none-eabi-objcopy -S --gap-fill 0xff -O ihex app/tfm_ns.axf tfm_ns.hex

    For ``ConfigRegression`` you will need to change ``secure_fw`` to
    ``unit_test``.

Connect to the board using ``JLinkExe``:

::

    $ jlinkexe -device lpc55s69 -if swd -speed 2000 -autoconnect 1

    SEGGER J-Link Commander V6.56d (Compiled Dec 12 2019 13:03:13)
    DLL version V6.56d, compiled Dec 12 2019 13:03:00

    Connecting to J-Link via USB...O.K.
    Firmware: J-Link LPCXpresso V2 compiled Apr  4 2019 16:54:03
    Hardware version: V1.00
    S/N: 723153991
    VTref=3.300V
    Device "LPC55S69" selected.
    ...
    Cortex-M33 identified.

Flash the secure and non-secure hex files:

::

    J-Link> loadfile tfm_s.hex
    J-Link> loadfile tfm_ns.hex

    **Note**: At present, the ``r`` (reset) command doesn't seem to
    respond, so you can reset the device to start firmware execution via
    the physical reset button.

Complete ``JLinkExe`` Build/Flash Bash Scripts
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The following bash scripts can be saved in the ``build`` folder to
rebuild and flash the TF-M S and NS binaries in one step.

The scripts assumes they is being run inside the ``build`` folder, which
you have previously created at ``trusted-firmware-m/build``.

``build.sh``
''''''''''''

.. code:: bash

    #!/bin/bash

    # Exit on error
    set -e

    # Cleanup previous build artifacts
    rm -rf CMakeCache.txt CMakeFiles cmake_install.cmake bl2 secure_fw app unit_test test

    # Set the readlink binary name:
    if [ "$(uname)" == "Darwin" ]; then
        # For OS X this should be be 'greadlink' (brew install coreutils)
        readlink=greadlink
    else
        # For Linux this should be 'readlink'
        readlink=readlink
    fi

    # Set the config file to use
    configfile=ConfigDefault
    # configfile=ConfigCoreIPC
    # configfile=ConfigRegression

    # Generate the S and NS makefiles
    cmake -G"Unix Makefiles" \
            -DPROJ_CONFIG=`$readlink -f ../configs/$configfile.cmake` \
            -DTARGET_PLATFORM=LPC55S69 \
            -DCMAKE_BUILD_TYPE=Debug \
            -DBL2=False \
            -DCOMPILER=GNUARM \
            ../

    # Build the binaries
    make

    # Set the approrpriate folder for the S binary
    if [ "$configfile" = "ConfigRegression" ]; then
        sfolder=unit_test
    else
        sfolder=secure_fw
    fi

    # Convert S and NS binaries to .hex file
    arm-none-eabi-objcopy -S --gap-fill 0xff -O ihex $sfolder/tfm_s.axf tfm_s.hex
    arm-none-eabi-objcopy -S --gap-fill 0xff -O ihex app/tfm_ns.axf tfm_ns.hex

``flash.sh``
''''''''''''

.. code:: bash

    #!/bin/bash

    # Exit on error
    set -e

    # Flash with JLinkExe
    FILE=flash.jlink
    if test -f "$FILE"; then
        rm $FILE
    fi
    echo "loadfile tfm_s.hex
    loadfile tfm_ns.hex
    exit" >> flash.jlink
    jlinkexe -device lpc55s69 -if swd -speed 2000 -autoconnect 1 -commanderscript $FILE

    Both of these scripts are included in the ``build`` folder of this
    repo for convenience sake.

Debugging with Segger Ozone
---------------------------

If you have a commercially licensed Segger J-Link, or if you meet the
license terms for it's use, `Segger's cross-platform Ozone
tool <https://www.segger.com/products/development-tools/ozone-j-link-debugger/>`__
can be used to debug TF-M firmware images.

To debug, flash the S and NS firmware images using the ``flash.sh``
script or command-line options described earlier in this guide, and
configure a new project on Ozone as follows:

-  Device: LPC55S69
-  Target Interface: SWD
-  Target Interface Speed: 2 MHz
-  Host Interface: USB
-  Program File: build/secure\_fw/tfm\_s.axf (etc.)

Once the project has been setup, and the firmware has previously been
flashed to the board, connect to the target via:

-  Debug > Start Debug Session > Attach to a Running Program

At this point, you can set a breakpoint somewhere in the code, such as
in ``startup_LPC55S69_cm33_core0.s`` at the start of the
``Reset_Handler``, or near a line like ``bl    SystemInit``, or at
another appropriate location, and reset the device to debug.

Debugging with GDB
------------------

    **NOTE**: If you are debugging, make sure to set the
    ``-DCMAKE_BUILD_TYPE`` value to ``-DCMAKE_BUILD_TYPE=Debug`` when
    building TF-M so that debug information is available to GDB.

Start the GDB server, pointing to the secure application image:

.. code:: bash

    JLinkGDBServer -device lpc55s69 -if swd -speed 2000

Connecting to the GDB server in ``tui`` mode
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

In a separate terminal, start the GDB client in ``tui`` (text UI) mode:

.. code:: bash

    $ arm-none-eabi-gdb --tui secure_fw/tfm_s.axf

Then from the client connect to the remote GDB server we started
earlier:

With ``JLinkGDBServer`` (default port 2331):

.. code:: bash

    (gdb) target remote:2331
    Remote debugging using :2331

Reset and stop at ``main``
~~~~~~~~~~~~~~~~~~~~~~~~~~

Set a breakpoint at ``main()`` (found in ``tfm_core.c``), reset the
device (``monitor reset``), and continue (``c``) execution.

::

    (gdb) break main
    Breakpoint 1 at 0x10024220: file [path]/secure_fw/core/tfm_core.c, line 189.
    (gdb) monitor reset
    (gdb) c
    Continuing.
    Note: automatically using hardware breakpoints for read-only addresses.

    Breakpoint 1, main ()
        at [path]/secure_fw/core/tfm_core.c:189
    189     tfm_arch_set_msplim((uint32_t)&REGION_NAME(Image$$, ARM_LIB_STACK_MSP,

Commonly used GDB commands
~~~~~~~~~~~~~~~~~~~~~~~~~~

You can start to step through and analyse the code using some of the
following GDB commands:

+-------------------+---------------------------------------------------------+
| GDB Command       | Description                                             |
+===================+=========================================================+
| ``next``          | Execute the next statement in the program               |
+-------------------+---------------------------------------------------------+
| ``step``          | Step until new source line, entering called functions   |
+-------------------+---------------------------------------------------------+
| ``until <n>``     | Run until source line ``n`` in the current file         |
+-------------------+---------------------------------------------------------+
| ``info locals``   | Display the local variables and their current values    |
+-------------------+---------------------------------------------------------+
| ``bt``            | Display a stack backtrace up to the current function    |
+-------------------+---------------------------------------------------------+
| ``print <x>``     | Print the expression (ex. ``print my_var``)             |
+-------------------+---------------------------------------------------------+
| ``x``             | Examine memory (ex. ``x/s *my_string``)                 |
+-------------------+---------------------------------------------------------+

From here, you can should consult a tutorial or book on GDB to know how
to debug common problems.
