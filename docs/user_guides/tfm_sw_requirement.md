# TF-M Software requirements

## Supported build environments
For "DevOps" tasks the bandwidth of the team is limited and thus we officially
support a limited set of build environments. Official support means: our
developer team uses these environments, and we shall be able to help
you to re-create the builds and to setup debugging when using one of these. In
general, we expect all contributors to be proficient with managing one's
development environment (such as configure the OS, install and configure
applications, etc..).

Our instructions are limited to TF-M related configuration only.

The following environments are supported:
- Windows 10 x64 + Cygwin x64 (example configuration is provided for this
  Windows setup only).
- Windows 10 x64 + msys2 x64.
- Windows 10 x65 + git-bash (MinGW) + gnumake from DS-5 or msys2.
- Ubuntu 16.04 x64
- Ubuntu 18.04 x64

## Supported C compilers
To compile TF-M code, at least one of the supported compiler toolchains have to
be available in the build environment.
The currently supported compiler versions are:
- Arm Compiler v6.7.1
- Arm Compiler v6.9
- Arm Compiler v6.10
- Arm Compiler v6.11
- GNU Arm compiler v6.3.1
- GNU Arm compiler v7.3

**Notes:**

  - The Arm compilers above are provided via Keil uVision v5.24.1 or greater,
     DS-5 v5.27.1 or greater, and Development Studio 2018.0, or they can be
     downloaded as standalone packages from [here](https://developer.arm.com/products/software-development-tools/compilers/arm-compiler/downloads/version-6).

  - Arm compiler specific environment variable may need updating based
    on specific products and licenses as explained in
    [product-and-toolkit-configuration](https://developer.arm.com/products/software-development-tools/license-management/resources/product-and-toolkit-configuration).


  - The GNU Arm compiler can be downloaded from [here](https://developer.arm.com/open-source/gnu-toolchain/gnu-rm/downloads).
     On the page select *GNU Arm Embedded Toolchain: 6-2017-q1-update* or
     *GNU Arm Embedded Toolchain: 7-2018-q2-update*


## Supported CMake versions
The build-system is CMake based and supports the following versions:
- 3.7
- 3.10
- 3.11
- 3.12
- 3.13
- 3.14

Please use the latest build version available (i.e. 3.7.2 instead of 3.7.0).
While it is preferable to use the newest version this is not required and any
version from the above list should work.

Recent versions of CMake can be downloaded from https://cmake.org/download/, and
older releases are available from https://cmake.org/files.

## Supported GNU umake versions
The TF-M team builds using the "Unix Makefiles" generator of CMake and thus
GNU make is needed for the build. On Linux please use the version
available from the official repository of your distribution.

On Windows the following binaries are supported:
- GNU make v4.2.1 executable from Cygwin
- GNU make v4.2.1 executable from msys2
- GNU make v4.2 executable from DS5 v5.29.1 (see <DS-5_PATH>/bin)

CMake is quiet tolerant to gnumake versions and basically any "reasonably
recent" gnumake version shall work.

CMake generators other than "Unix Makefiles" may work, but are not officially
supported.

# Example setups
This section lists dependencies and some exact and tested steps to set-up a
TF-M-m build environment under various OS:s.

## Ubuntu
- DS-5 v5.27.1.
- Git tools v2.10.0
- CMake (see the "Supported CMake versions" chapter)
- GNU Make (see the "Supported make versions" chapter)
- Python3, with the following libraries:
  - pycrypto
  - pyasn1
  - yaml
  - sudo apt-get install python3-crypto python3-pyasn1 python3-yaml
- SRecord v1.58 (for Musca test chip boards)

### Setup a shell to enable compiler toolchain and CMake after installation.

To import Arm Compiler v6.7.1 in your bash shell console:
~~~
export PATH=<DS-5_PATH>/sw/ARMCompiler6.7.1/bin:$PATH
export ARM_TOOL_VARIANT="ult"
export ARM_PRODUCT_PATH="<DS-5_PATH>/sw/mappings"
export ARMLMD_LICENSE_FILE="<LICENSE_FILE_PATH>"
~~~
To import CMake in your bash shell console:
~~~
export PATH=<CMAKE_PATH>/bin:$PATH
~~~
To import GNU Arm in your bash shell console:
~~~
export PATH=<GNU_ARM_PATH>/bin:$PATH
~~~

## On Windows
- uVision v5.24.1 or DS-5 v5.27.1 (DS-5 Ultimate Edition) which provides the
  Arm Compiler v6.7.1 compiler or GNU Arm compiler v6.3.1.
- Git client latest version (https://git-scm.com/download/win)
- CMake (see the "Supported CMake versions" chapter)
- [Cygwin]( https://www.cygwin.com/ ). Tests done with version 2.877 (64 bits)
- GNU make should be installed by selecting appropriate package during cygwin
  installation.
- Python3 [(native Windows version)](https://www.python.org/downloads/), with the following libraries:
  - pycryptodome (pip3 install --user pycryptodome)
  - pyasn1 (pip3 install --user pyasn1)
  - pyyaml (pip3 install --user pyyaml)
- Python3 pip
- [SRecord v1.63](https://sourceforge.net/projects/srecord/) (for Musca-A1 test chip board)

### Setup Cygwin to enable a compiler toolchain and CMake after installation.

If applicable, import Arm Compiler v6.7.1 in your shell console. To make this
change permanent, add the command line into ~/.bashrc

**DS5**

**Notes:**

  - Arm compiler specific environment variable may need updating based
     on specific products and licenses as explained in
     [product-and-toolkit-configuration](https://developer.arm.com/products/software-development-tools/license-management/resources/product-and-toolkit-configuration).

  - Arm licensing related environment variables must use windows paths,
    and not the cygwin specific one relative to */cygrive*.

~~~
export PATH="/cygdrive/c/<DS-5_PATH>/sw/ARMCompiler6.7.1/bin":$PATH
export ARM_PRODUCT_PATH="c:/<DS-5_PATH>/sw/mappings"
export ARM_TOOL_VARIANT="ult"
export ARMLMD_LICENSE_FILE="<LICENSE_FILE_PATH>"
~~~

**Keil MDK Arm**

**Notes:**
- Arm compiler specific environment variable may need updating based
  on specific products and licenses as explained in
  [product-and-toolkit-configuration](https://developer.arm.com/products/software-development-tools/license-management/resources/product-and-toolkit-configuration).

~~~
export PATH="/cygdrive/c/<uVision path>/ARM/ARMCLANG/bin":$PATH
~~~

If applicable, import GNU Arm compiler v6.3.1 in your shell console. To make
this change permanent, add the command line into ~/.bashrc

**GNU Arm**
~~~
export PATH=<GNU_ARM_PATH>/bin:$PATH
~~~

To import CMake in your bash shell console:

**CMake**

~~~
export PATH=/cygdrive/c/<CMAKE_PATH>/bin:$PATH
~~~
--------------

*Copyright (c) 2017-2019, Arm Limited. All rights reserved.*
