######################################################
Code sharing between independently linked XIP binaries
######################################################

:Authors: Tamas Ban
:Organization: Arm Limited
:Contact: tamas.ban@arm.com
:Status: Draft

**********
Motivation
**********
Cortex-M devices are usually constrained in terms of flash and RAM. Therefore
it is often challenging to fit to their memory with bigger projects. The PSA
specifications require a device to have a secure boot process in place at device
boot-up time and later in the runtime phase to have a partition in SPE which
provides cryptographic services. These two entities have some overlapping
functionality. Some cryptographic primitives like hash calculation and digital
signature verification is required in both the bootloader and in the partition
runtime environment. In the current TF-M code base both firmware component use
the mbed-crypto library to implement these requirements. During the build
process the mbed-crpyto library is built twice, with different configurations
(the bootloader requires less functionality) and linked to the corresponding
firmware component. As a result of this work-flow the same code is placed twice
to the flash. For example the code for the SHA-256 algorithm is included in
 MCUBoot, but the exact same code is duplicated in the SPE cryptography
partition. In most cases there is no memory isolation between the bootloader
and the SPE, because both are part of the PRoT code and run in the secure
domain. So in theory the code of the common cryptographic algorithms could be
reused among these firmware components. This could result a big reduction in
code footprint, because usually the cryptographic algorithms are flash hungry.
Code size reduction can be a good opportunity for very constrained devices,
which might already need to use TF-M Profile Small anyway.

*******************
Technical challenge
*******************
Code sharing in a regular OS environment is easily achievable with dynamically
linked libraries. However this is not the case in Cortex-M systems where
applications might run bare-metal or on top of on RTOS, which is usually lack
dynamic loading functionality. One major challenge to be solved in the Cortex-M
space is to how to share code between independently linked XIP applications,
which is tied to a certain memory address range to be executable. The XIP
applications contains absolute memory addresses in terms of function and global
data addresses. In this case the code is not relocatable and in most cases
there is no loader functionality in the system, that can perform code
relocation. Also, the lack of MMU makes the address space flat and constant,
which is not reconfigurable at runtime by privileged code.

One other difficulty is that the booloader and runtime use the same RAM area
during execution. Runtime firmware is executed after bootloader in time so they
can reuse the whole secure RAM area as they would be the exclusive user of it.
No attention needs to be paid to where global data is placed by the linker. It
does not need to retain its state, because as soon as the bootloader finishes
the execution flow will never return. Hence, no data access will be
performed to old location. The low level startup of the runtime firmware can
freely overwrite the RAM with its data without corrupting bootloader
functionality. This statement is not true anymore with code sharing between
bootloader and runtime firmware. Global variables used by shared code must
either retain its value or must be reinitialised during runtime firmware low
level startup code execution. The startup code is not allowed to overwrite the
shared global variables with arbitrary data. The following design proposal
provides a solution for these challenges.

**************
Design concept
**************
The bootloader is sometimes implemented as ROM code (BL1) or stored in a region
of the flash which is lockable to prevent tampering of the code. In a secure
system bootloader is immutable code and thus implements a part of the Root of
Trust anchor in the device, which is implicitly trusted. The shared code is
primarily part of the bootloader and in a later stage it is reused by the
runtime SPE firmware. Not all the bootloader code is reused by runtime SPE,
only some cryptographic functions.

Simplified steps to share the code:

  - Complete bootloader build process to have a final image which contains the
    absolute addresses of the shared functions and the global variables used by
    these functions.
  - Extract from the bootloader executable the address of the functions and
    related global variables which are intended to be shared.
  - When building runtime firmware provide the absolute address of the shared
    symbols to the linker which will pick up these instead instantiating the
    same symbol again in the runtime firmware.

The execution flow look like this:

.. code-block:: bash

    SPE        MCUBoot func1()    MCUBoot func2()     MCUBoot func3()
     |
     |     Hash()
     |------------->|
                    |----------------->|
                                       |
                          Return       |
          Return    |<-----------------|
     |<-------------|
     |
     |
     |----------------------------------------------------->|
                                                            |
             Function pointer in shared global data()       |
     <------------------------------------------------------|
     |
     |                       Return
     |----------------------------------------------------->|
                                                            |
                             Return                         |
     |<-----------------------------------------------------|
     |
     |

The execution flow usually returns back to the SPE from a shared function with
ordinary function return. Thus usually in the call path once a shared function
is called then all the further functions in the call chain must be shared as
well. However this is not always the case it is possible that a shared function
can call a non-shared function in SPE code through a global function pointer.

For shared global variables a dedicated data section must be allocated in the
linker configuration file. This area must be placed to the same memory address
in both linker configuration file (MCUBoot and SPE) to ensure the integrity
of the variables. For simplicity this section is placed to the very beginning
of the RAM area. Also the RAM wiping functionality at the end of the secure
boot flow (to remove accidentally forgotten secrets from the RAM) must not
clear this area. Furthermore it must be ensured that shared globals are placed
by the linker to this data section. There are two way to achieve this:

 - Put a filter pattern in the section body which matches the shared global
   variables.
 - Mark the global variables in the source code with special attribute
   __attribute__((section(<NAME_OF_SHARED_SYMBOL_SECTION>)))

RAM memory layout in MCUBoot with enabled code sharing:

.. code-block:: bash

    +------------------+
    |  Shared symbols  |
    +------------------+
    | Shared boot data |
    +------------------+
    |      Data        |
    +------------------+
    |    Stack (MSP)   |
    +------------------+
    |      Heap        |
    +------------------+

RAM memory layout in SPE with enabled code sharing:

.. code-block:: bash

    +-------------------+
    |  Shared symbols   |
    +-------------------+
    | Shared boot data  |
    +-------------------+
    |    Stack (MSP)    |
    +-------------------+
    |    Stack (PSP)    |
    +-------------------+
    | Partition X Data  |
    +-------------------+
    | Partition X Stack |
    +-------------------+
              .
              .
              .
    +-------------------+
    | Partition Z Data  |
    +-------------------+
    | Partition Z Stack |
    +-------------------+
    |     PRoT Data     |
    +-------------------+
    |       Heap        |
    +-------------------+

Patching mbed-crypto
===================
In order to share some global function pointers within mbed-crypto, which are
related to dynamic memory allocation, their scope must be extended from private
to global. This is needed because some compiler toolchain only extract the
addresses of the public functions and global variables. Extraction of addresses
is a requirement to share them among binaries. Therefore a short patch was
created to the mbed-crypto library, which "globalises" these function pointers:

`bl2/src/mbed_share.patch`

The patch is automatically applied by the build system on the mbed-crypto
library if code sharing is enabled. The patch has no effect on the functional
behaviour of the cryptographic library, it only extending the scope of some
variable.

*************
Tools support
*************
All the currently supported compilers provide a way to achieve the above
objects. But there is no standard way so they are implementation defined
features, which requires that the code sharing functionality must be implemented
in the build system per compiler. The following steps must be implemented:

 - Extracting addresses of all global symbol.
 - Filtering the address only of the shared symbols. The goal to not need to
   list all the shared symbols by name, only a simple pattern must be provided
   which which matches the beginning of the symbol's name. Matching ones will be
   shared. Example is in : `bl2/src/shared_symbol_template.txt`
 - Providing the address of shared symbols to the linker during SPE build
   process.
 - Resolve symbol collisions at SPE linking. Because mbed-crypto is linked to
   both firmware components as a static library, therefore the external shared
   symbols are conflicting with the same symbol in the mbed-crypto library.
   In order to priorities external symbols, the symbol with the same
   name in mbed-crypto must be marked as weak in the symbol table of the static
   library.

The above functionality is implemented in two main compiler dependent functions
in `cmake/Common` folder in the following files:

 - `CompilerArmClangCommon.cmake`
 - `CompilerGNUARMCommon.cmake`

The two functions are:

 - `compiler_create_shared_code()`: Extract and filter shared symbol address
   from MCUBoot.
 - `compiler_link_shared_code()`: Link shared code to SPE and resolve
   conflicting symbol issue.

ARMCLANG
========
The toolchain specific steps are:

 - Extract all symbols from MCUBoot: add to compiler command line `-symdefs`
 - Filter shared symbols: CMake script: `FilterSharedSymbols.cmake`
 - Weaken duplicated (shared) symbols in mbed-crypto static library which is
   linked to SPE: `arm-none-eabi-objcopy`
 - Link shared code to SPE: Add the filtered output of `-symdefs` to SPE source
   file list.

GNUARM
======
The toolchain specific steps are:

 - Extract all symbols from MCUBoot: `arm-none-eabi-nm`
 - Filter shared symbols: CMake script: `FilterSharedSymbols.cmake`
 - Strip unshared code from MCUBoot:  `arm-none-eabi-strip`
 - Weaken duplicated (shared) symbols in mbed-crypto static library which is
   linked to SPE: `arm-none-eabi-objcopy`
 - Link shared code to SPE: Add to compiler command line
   -Wl -R <SHARED_STRIPPED_CODE.axf>

IAR
===
Functionality currently not implemented. But toolchain supports to do it.

**************************
Memory footprint reduction
**************************
Build type: MINSIZEREL

+------------------+-------------------+-------------------+-------------------+
|                  |   ConfigDefault   |      ConfigIPC    |  ConfigProfile-S  |
+------------------+----------+--------+----------+--------+----------+--------+
|                  | ARMCLANG | GNUARM | ARMCLANG | GNUARM | ARMCLANG | GNUARM |
+------------------+----------+--------+----------+--------+----------+--------+
| CODE_SHARING=ON  |   111664 | 113868 |   111704 | 113884 |    37836 |  37864 |
+------------------+----------+--------+----------+--------+----------+--------+
| CODE_SHARING=OFF |   120536 | 122864 |   120564 | 122848 |    39280 |  39172 |
+------------------+----------+--------+----------+--------+----------+--------+
| Difference       |     8872 |   8996 |    8860  |   8964 |     1444 |   1308 |
+------------------+----------+--------+----------+--------+----------+--------+

*************************
Useability considerations
*************************
Those functions which only use local variables can be easily shared. Other
functions, which relies on global variables are a bit tricky. They still can be
shared but it must be ensured that all global variables are placed in a shared
symbol section to prevent overwriting of them and retain their values.

It's possible that some global variables must be reinitialised to their original
value by runtime firmware as well, because they have been used by bootloader,
but might need to have their original value when runtime firmware will have
starting to use them. Then the reinitialising functionality must be implemented
explicitly because the low level startup code in SPE does not initialise the
shared variables. They just retain their value after MCUBoot executes.

If a bug is discovered in the shared code then it cannot be fixed with a
firmware upgrade if the bootloader code is immutable. If this is the case then
might the disabling of code sharing can be a solution. The new runtime firmware
could contain the fixed code instead of relying on the unfixed shared code. But
this cause increase in code footprint.

To minimise the risk of incompatibility use the same compiler flags to build
both firmware components.

The artifacts of the shared code extraction steps must be preserved in order to
be available if new SPE firmware is built and released which relies on shared
code. Those files are necessary when linking SPE to know the address of shared
symbols.

************************
How to use code sharing?
************************
Considering the above, code sharing is an optional feature, which is disabled
by default. It can be enabled from the command line with a compile time switch:

 - `CODE_SHARING`: Set to `ON` to enable code sharing feature.

With the default settings only the common part of mbed-crypto library is shared
between MCUBoot and SPE. However, there might be other device specific code like
device drivers that could also be shared. The shared cryptography code is the
SHA-256 algorithm, the `bignum` library and some RSA related function. If image
encryption support is enabled in MCUBoot then AES algorithm also can be shared.

If not MCUBoot used as a bootloader along with TF-M then still it is possible to
share code between SPE and an external project. For example a custom bootloader
(not MCUBoot) can be also built in a way to create necessary artifacts to
share some of its code with SPE. The same artifacts must be created like in case
of MCUBoot:

 - `shared_symbols_name.txt`: Contains only the name of the shared symbols, used
   by the script which prevent symbol collision.
 - `shared_symbols_address.txt`: Contains the type, address and name of shared
   symbols. Used by the linker when linking runtime SPE.
 - `shared_code.axf`: Only GNUARM specific. It is the stripped version of
   the original firmware component, which contains the shared code. In this file
   the unshared symbols are removed and only the shared ones are kept. It is
   used by the linker when linking the SPE.

..Note::

   The artifacts of the shared code extraction steps must be preserved to be
   able to link them to any further SPE version.

When an external project is sharing code with SPE then `SHARED_CODE_PATH`
compile time switch must be set to store the path of the above mentioned
artifacts.

********************
Further improvements
********************
This design only focuses on sharing the cryptography code, but other code also
could be shared in order to further reduce memory footprint. Some possibilities:

- Flash driver
- Serial driver
- Image metadata parsing code
- etc.

--------------

*Copyright (c) 2020, Arm Limited. All rights reserved.*