##################
Build instructions
##################
Please make sure you have all required software installed as explained in the
:doc:`software requirements <tfm_sw_requirement>`.

The external dependencies are briefly listed in the
:ref:`docs/getting_started/tfm_sw_requirement:External dependencies` section.

The configuration-table
:ref:`docs/getting_started/tfm_build_instruction:Configuring the build` section
explains all the supported build parameters:

****************
TF-M build steps
****************
TF-M uses `cmake <https://cmake.org/overview/>`__ to provide an out-of-source
build environment. The instructions are below.

Getting the source-code
=======================
.. code-block:: bash

    cd <base folder>
    git clone https://git.trustedfirmware.org/TF-M/trusted-firmware-m.git

.. Note::

 - For building with Armclang compiler version 6.10.0, please follow the note
   in :ref:`docs/getting_started/tfm_sw_requirement:External dependencies` section.
 - For building with the IAR toolchain, please see the notes in
   :doc:`software requirements <tfm_build_instruction_iar>`

Cmake configuration
===================

Required cmake parameters for building TF-M
-------------------------------------------

+----------------------+-------------------------------------------------------+
| Parameter            | Description                                           |
+======================+=======================================================+
| TFM_PLATFORM         | The target platform as a path from the base directory |
|                      | ``/platform/ext/target``                              |
+----------------------+-------------------------------------------------------+
| CMAKE_TOOLCHAIN_FILE | The path to the toolchain file that corresponds to    |
|                      | the desired compiler.                                 |
+----------------------+-------------------------------------------------------+

By default release configuration builds. Alternate build types can be controlled
by the CMAKE_BUILD_TYPE variable.

Other cmake parameters
----------------------

The full list of default options is in ``config/config_default.cmake``. Several
important options are listed below.


+---------------------+----------------------------------------+---------------+
| Parameter           | Description                            | Default value |
+=====================+========================================+===============+
| BL2                 | Build level 2 secure bootloader.       | ON            |
+---------------------+----------------------------------------+---------------+
| NS                  | Build NS app. Required for test code.  | ON            |
+---------------------+----------------------------------------+---------------+
| TFM_PSA_API         | Use PSA api (IPC mode) instead of      | OFF           |
|                     | secure library mode.                   |               |
+---------------------+----------------------------------------+---------------+
| TFM_ISOLATION_LEVEL | Set TFM isolation level.               | 1             |
+---------------------+----------------------------------------+---------------+
| TFM_PROFILE         | Set TFM profile.                       |               |
+---------------------+----------------------------------------+---------------+
| TEST_S              | Build secure regression tests.         | OFF           |
+---------------------+----------------------------------------+---------------+
| TEST_NS             | Build non-secure regression tests.     | OFF           |
+---------------------+----------------------------------------+---------------+
| TEST_PSA_API        | Build PSA API TESTS for the given      |               |
|                     | suite.                                 |               |
+---------------------+----------------------------------------+---------------+

Migration from legacy buildsystem
---------------------------------

The previous (legacy) cmake buildsystem made use of separate configuration
files, where now build options are controlled by variables. For ease of
transition, a table below is provided that maps the legacy files to the current
variables, in the format of cmake command line parameters.

+------------------------------------------+-----------------------------------+
| File                                     | Cmake command line                |
+==========================================+===================================+
| ConfigDefault.cmake                      | <No options>                      |
+------------------------------------------+-----------------------------------+
| ConfigCoreIPC.cmake                      | -DTFM_PSA_API=ON                  |
+------------------------------------------+-----------------------------------+
| ConfigCoreIPCTfmLevel2.cmake             | -DTFM_PSA_API=ON                  |
|                                          | -DTFM_ISOLATION_LEVEL=2           |
+------------------------------------------+-----------------------------------+
| ConfigDefaultProfileS.cmake              | -DTFM_PROFILE=profile_small       |
+------------------------------------------+-----------------------------------+
| ConfigDefaultProfileM.cmake              | -DTFM_PROFILE=profile_medium      |
+------------------------------------------+-----------------------------------+
| ConfigRegression.cmake                   | -DTEST_NS=ON -DTEST_S=ON          |
+------------------------------------------+-----------------------------------+
| ConfigRegressionIPC.cmake                | -DTEST_NS=ON -DTEST_S=ON          |
|                                          | -DTFM_PSA_API=ON                  |
+------------------------------------------+-----------------------------------+
| ConfigRegressionIPCTfmLevel2.cmake       | -DTEST_NS=ON -DTEST_S=ON          |
|                                          | -DTFM_PSA_API=ON                  |
|                                          | -DTFM_ISOLATION_LEVEL=2           |
+------------------------------------------+-----------------------------------+
| ConfigRegressionProfileS.cmake           | -DTFM_PROFILE=profile_small       |
|                                          | -DTEST_NS=ON -DTEST_S=ON          |
+------------------------------------------+-----------------------------------+
| ConfigRegressionProfileM.cmake           | -DTFM_PROFILE=profile_medium      |
|                                          | -DTEST_NS=ON -DTEST_S=ON          |
+------------------------------------------+-----------------------------------+
| ConfigPsaApiTest.cmake                   | -DTEST_PSA_API=<test_suite>       |
+------------------------------------------+-----------------------------------+
| ConfigPsaApiTestIPC.cmake                | -DTEST_PSA_API=<test_suite>       |
|                                          | -DTFM_PSA_API=ON                  |
+------------------------------------------+-----------------------------------+
| ConfigPsaApiTestIPCTfmLevel2.cmake       | -DTEST_PSA_API=<test_suite>       |
|                                          | -DTFM_PSA_API=ON                  |
|                                          | -DTFM_ISOLATION_LEVEL=2           |
+------------------------------------------+-----------------------------------+
| ConfigDefaultProfileM.cmake              | -DTFM_PROFILE=profile_medium      |
| + profile_m_config_ext_ps_disabled.cmake | -DTFM_PARTITION_PS=OFF            |
+------------------------------------------+-----------------------------------+

Example: building TF-M for AN521 platform using GCC:
====================================================
.. code-block:: bash

    cd <base folder>
    cd trusted-firmware-m
    cmake -S . -B cmake_build -DTFM_PLATFORM=mps2/an521 -DCMAKE_TOOLCHAIN_FILE=toolchain_GNUARM.cmake
    cmake --build cmake_build -- install

Alternately using traditional cmake syntax

.. code-block:: bash

    cd <base folder>
    cd trusted-firmware-m
    mkdir cmake_build
    cd cmake_build
    cmake .. -DTFM_PLATFORM=mps2/an521 -DCMAKE_TOOLCHAIN_FILE=../toolchain_GNUARM.cmake
    make install

.. Note::
   Unix Makefiles is the default generator. Ninja is also supported by setting
   -GNinja

.. Note::

    It is recommended to build each different build configuration in a separate
    build directory.

Regression Tests for the AN521 target platform
==============================================

Regression tests can be build by using the TEST_S and TEST_NS settings. Either
can be used in isolation or both can be used to enable both suites. All tests
for all enabled partitions are run, along with IPC and Multicore tests if those
features are enabled.

.. code-block:: bash

    cd <base folder>
    cd trusted-firmware-m
    cmake -S . -B cmake_build -DTFM_PLATFORM=mps2/an521 -DCMAKE_TOOLCHAIN_FILE=toolchain_GNUARM.cmake -DTEST_S=ON -DTEST_NS=ON
    cmake --build cmake_build -- install

Alternately using traditional cmake syntax

.. code-block:: bash

    cd <base folder>
    cd trusted-firmware-m
    mkdir cmake_build
    cd cmake_build
    cmake .. -DTFM_PLATFORM=mps2/an521 -DCMAKE_TOOLCHAIN_FILE=../toolchain_GNUARM.cmake -DTEST_S=ON -DTEST_NS=ON
    make install

Build for PSA Developer API compliance tests
============================================
The build system provides support for building and integrating the PSA API tests
from https://github.com/ARM-software/psa-arch-tests. PSA API tests are
controlled using the TEST_PSA_API variable. Enabling both regression tests and
PSA API tests simultaneously is **not** supported.

The value of the TEST_PSA_API variable is the suite to be run.

.. code-block::

    -DTEST_PSA_API=INTERNAL_TRUSTED_STORAGE
    -DTEST_PSA_API=PROTECTED_STORAGE
    -DTEST_PSA_API=STORAGE
    -DTEST_PSA_API=CRYPTO
    -DTEST_PSA_API=INITIAL_ATTESTATION

Respectively for the corresponding service. For example, to enable the PSA API
tests for the Crypto service:

.. code-block:: bash

    cd <base folder>
    cd trusted-firmware-m
    cmake -S . -B cmake_build -DTFM_PLATFORM=mps2/an521 -DCMAKE_TOOLCHAIN_FILE=toolchain_GNUARM.cmake -DTEST_PSA_API=CRYPTO
    cmake --build cmake_build -- install

Alternately using traditional cmake syntax

.. code-block:: bash

    cd <base folder>
    cd trusted-firmware-m
    mkdir cmake_build
    cd cmake_build
    cmake .. -DTFM_PLATFORM=mps2/an521 -DCMAKE_TOOLCHAIN_FILE=../toolchain_GNUARM.cmake -DTEST_PSA_API=CRYPTO
    make install

Build for PSA FF (IPC) compliance tests
=======================================

The build system assumes that the PSA FF compliance test suite is checked out
at the same level of the TF-M root folder and the default name for the build
folder has been used when compiling the PSA FF compliance tests.

Parse the PSA FF compliance tests partition manifests using a tool script named
as ``tfm_parse_manifest_list.py``. This tool updates the TFM partitions data
structure with PSA test suite partitions detail and creates the manifest output
files that are required for the PSA test suite build. Using these manifest
output files, build the PSA FF compliance tests as per the instructions
given in the PSA FF compliance tests README.

.. code-block:: bash

    cd <base folder>
    cd trusted-firmware-m
    python tools/tfm_parse_manifest_list.py -m tools/tfm_psa_ff_test_manifest_list.yaml append

The build system provides support for building and integrating the PSA FF
compliance test, provided the above steps have been done. This support is
controlled by the TEST_PSA_API variable:

.. code-block::

    -DTEST_PSA_API=IPC

.. code-block:: bash

    cd <base folder>
    cd trusted-firmware-m
    cmake -S . -B cmake_build -DTFM_PLATFORM=mps2/an521 -DCMAKE_TOOLCHAIN_FILE=toolchain_GNUARM.cmake -DTEST_PSA_API=IPC
    cmake --build cmake_build -- install

Alternately using traditional cmake syntax

.. code-block:: bash

    cd <base folder>
    cd trusted-firmware-m
    mkdir cmake_build
    cd cmake_build
    cmake .. -DTFM_PLATFORM=mps2/an521 -DCMAKE_TOOLCHAIN_FILE=../toolchain_GNUARM.cmake -DTEST_PSA_API=IPC
    make install

Manual dependency management
============================

TF-M build system will try to fetch all dependencies with appropriate
versions and allocate them inside the build tree. If you have local copies
already, or wish to avoid downloading whenever the build directory is completely
cleaned, then the following paths can be set.

+--------------+--------------------+-----------------------------------------------------+
| Dependency   | Cmake variable     | Git repo URL                                        |
+==============+====================+=====================================================+
| mbedcrypto   | MBEDCRYPTO_PATH    | https://github.com/ARMmbed/mbedtls                  |
+--------------+--------------------+-----------------------------------------------------+
| tf-m-tests   | TFM_TEST_REPO_PATH | https://git.trustedfirmware.org/TF-M/tf-m-tests.git |
+--------------+--------------------+-----------------------------------------------------+
| mcuboot      | MCUBOOT_PATH       | https://github.com/JuulLabs-OSS/mcuboot             |
+--------------+--------------------+-----------------------------------------------------+

For required versions of the dependencies, refer to ``config/config_default.cmake``.

.. Note::
 - Some patches are required to the mbedtls repo to allow building it as part of
   TF-M. While these patches are being upstreamed they are stored in
   lib/ext/mbedcrypo. In order to use a local copy of mbedcrypto it is required
   to apply all patch files in this directory.

.. Note::
 - CMSIS 5 is provided by the TF-M tests repo. If you wish to use a different
   source for CMSIS 5, it can be configured using CMSIS_5_PATH.

Location of build artifacts
===========================

All build artifacts are provided in the ``<build_dir>/bin`` directory. It is
**not** required to run ``make install`` to generate artifacts in this location.


For the purposes of maintaining compatibility with the legacy cmake build
system, they are also provided in
``<build_dir>/install/outputs/<target_platform>/``. In order to generate the
artifacts in this location ``make install`` must be run.

Building the documentation
==========================
Please ensure the dependencies for building the documentation are installed
as explained in the :doc:`software requirements <tfm_sw_requirement>`. The
requirements to build the firmware, are only required when using the CMAKE
method

There are currently two ways of building the documentation:
- Using the CMake build system as custom targets
- Manually using the appropriate tools (`sphinx-build`_/ `Doxygen`_)

Using the CMake build-system
----------------------------

Building PDF output can be requested by invoking `tfm_docs_userguide_pdf/
tfm_docs_userguide_pdf`

.. Note::
   For building the documentation all tools needed to build the firmware must
   be available.

Building the Reference Manual
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
.. code-block:: bash

    cd <TF-M base folder>
    mkdir cmake_doc
    cmake -S . -B cmake_doc -DTFM_PLATFORM=mps2/an521 -DCMAKE_TOOLCHAIN_FILE=toolchain_GNUARM.cmake
    cmake --build cmake_build -- tfm_docs_refman_html tfm_docs_refman_pdf

The documentation files will be available under the directory::

    cmake_doc/docs/reference_manual

Building the User Guide
^^^^^^^^^^^^^^^^^^^^^^^
.. code-block:: bash

    cd <TF-M base folder>
    mkdir cmake_doc
    cmake -S . -B cmake_doc -DTFM_PLATFORM=mps2/an521 -DCMAKE_TOOLCHAIN_FILE=toolchain_GNUARM.cmake
    cmake --build cmake_build -- tfm_docs_userguide_html tfm_docs_userguide_pdf

The documentation files will be available under the directory::

    cmake_doc/docs/user_guide

Manually using documentation generation tools
---------------------------------------------

Invoking Sphinx-build will build both user_guide and reference_manual
targets.

.. code-block:: bash

    # Build the documentation from build_docs directory
    cd <TF-M base folder>/ build_docs/
    sphinx-build ./ user_guide

    # Build the documentation from a custom location
    # setting the build_docs as input

    # Note that using this method will still generate the reference manual
    # to the  <TF-M base folder>/build_docs/reference_manual
    cd <TF-M base folder>/OTHER_DIR/OTHER_DIR2
    sphinx-build  <TF-M base folder>/build_docs/ DESIRED_OUTPUT_DIR

*********************
Configuring the build
*********************
All configuration options are provided by cmake variables, and their default
values, with docstrings, can be found in ``config/config_default.cmake``.

Configuration is provided in multiple stages, with multiple priorities.

   1. ``config/config_default.cmake`` is loaded.
   2. Command-line variable settings are applied, overriding all previous settings.
   3. If it exists, CMAKE_BUILD_TYPE specific config is applied from ``config/build_type/<build_type>.cmake``, overriding all previous settings.
   4. If it exists, TFM profile specific config is applied from ``config/profile/<tfm_profile>.cmake``, overriding all previous settings.
   5. Target specific config from ``platform/ext/target/<target_platform>/config.cmake`` is applied, overriding all previous settings.
   6. If the ``TFM_EXTRA_CONFIG_PATH`` variable has been set, that file is loaded and overrides all previous settings.

.. Warning::
    This means that command-line settings are not applied when they conflict
    with required platform settings. If it is required to override platform
    settings (this is not usually a good idea) then TFM_EXTRA_CONFIG_PATH should be
    used.

.. Note::
    Follow :doc:`secure boot <./tfm_secure_boot>` to build the binaries with or
    without BL2 bootloader.

**************
Configurations
**************
Configurations files under ``configs/legacy`` are provided for compatibility
with the legacy cmake build system.

.. _sphinx-build: https://www.sphinx-doc.org/en/master/man/sphinx-build.html
.. _Doxygen: https://www.doxygen.nl

--------------

*Copyright (c) 2017-2020, Arm Limited. All rights reserved.*
