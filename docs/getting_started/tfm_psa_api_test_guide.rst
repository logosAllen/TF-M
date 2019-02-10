How to run the PSA API tests against TF-M
=========================================

The following is a quick start guide for getting the PSA API tests running
against TF-M. Full details of the tests can be found in the Platform Security
Architecture (PSA) Test Suite repository
`here <https://github.com/ARM-software/psa-arch-tests>`__. The PSA API tests are
in the ``api-tests`` directory.

Build the PSA API tests
-----------------------
1. Clone the PSA Test Suite repo to the same level as the TF-M base directory
   and navigate to the PSA API tests::

    git clone https://github.com/ARM-software/psa-arch-tests.git
    cd psa-arch-tests/api-tests

2. Checkout the tag of the psa-arch-tests that corresponds to the version of
   TF-M being tested. See the :doc:`Readme </docs/introduction/readme.rst>` for
   the correct tag. When developing on the master branch of TF-M, the master
   branch of psa-arch-tests can be used, but note that the two repos may not
   always be in perfect sync between releases.

   ``git checkout <tag>``

3. Build the PSA API tests::

    mkdir BUILD
    cd BUILD

    cmake -DTARGET=<target> -DCPU_ARCH=armv8m_ml
          -DTOOLCHAIN=ARMCLANG -DSUITE=<suite> \
          -DPSA_INCLUDE_PATHS=<tf-m_dir>/interface/include ..
    cmake --build .

The ``<target>`` option selects the platform to build the tests for. The targets
currently supported by TF-M are:

- ``tgt_dev_apis_tfm_an521``
- ``tgt_dev_apis_tfm_an524``
- ``tgt_dev_apis_tfm_an539``
- ``tgt_dev_apis_tfm_musca_a``
- ``tgt_dev_apis_tfm_musca_b1``
- ``tgt_dev_apis_tfm_musca_s1``
- ``tgt_dev_apis_tfm_psoc64``

The ``<suite>`` option selects which PSA API test suite to build, each
corresponding to one of the PSA Functional APIs. The suites currently supported
by TF-M are:

- ``CRYPTO``
- ``INITIAL_ATTESTATION``
- ``STORAGE``

Build TF-M
----------
To build TF-M with the PSA API tests linked and enabled, follow the instructions
in the :doc:`Build instructions
</docs/getting_started/tfm_build_instruction.rst>` under the *Build for PSA API
compliance tests* heading :ref:`ref_build_psa_api_tests`.

In the CMake configure command for TF-M, the ``-DTARGET_PLATFORM`` and
``-DPSA_API_TEST_<service>=ON`` parameters must correspond with the ``<target>``
and ``<suite>`` parameters selected when building the PSA API tests above. For
example, if the PSA API tests were built for the ``tgt_dev_apis_tfm_musca_b1``
target and ``crypto`` suite, then TF-M should be configured with
``-DTARGET_PLATFORM=MUSCA_B1`` and ``-DPSA_API_TEST_CRYPTO=ON``.

.. note::
    If the PSA Test Suite repo was cloned to a different location to the TF-M
    base directory, or a custom name was used for the PSA API tests build
    directory, then the full path to the tests build directory must be provided
    to TF-M by passing the following parameter to the CMake configure command:
    ``-DPSA_API_TEST_BUILD_PATH=<path>``

    The default path is
    ``<tf-m_dir>/../psa-arch-tests/api-tests/BUILD``. It is not necessary to
    pass this parameter when the tests build directory is in this location.

Run the tests
-------------
Follow the usual instructions in the :doc:`User guide
</docs/getting_started/tfm_user_guide.rst>` to run the compiled TF-M binaries on
the FVP, MPS2 or Musca boards. The PSA API tests are linked into the TF-M
binaries and will automatically run. A log similar to the following should be
visible on the UART; it is normal for some tests to be skipped but there should
be no failed tests::

    [INF] Starting bootloader
    [INF] Swap type: none
    [INF] Bootloader chainload address offset: 0x80000
    [INF] Jumping to the first image slot
    [Sec Thread] Secure image initializing!

    ***** PSA Architecture Test Suite - Version 0.9 *****

    Running.. Protected Storage Suite
    ******************************************

    TEST: 401 | DESCRIPTION: UID not found check
    [Info] Executing tests from non-secure
    [Check 1] Call get API for UID 6 which is not set
    [Check 2] Call get_info API for UID 6 which is not set
    [Check 3] Call remove API for UID 6 which is not set
    [Check 4] Call get API for UID 6 which is removed
    [Check 5] Call get_info API for UID 6 which is removed
    [Check 6] Call remove API for UID 6 which is removed
    [Check 7] Call get API for different UID 6
    [Check 8] Call get_info API for different UID 6
    [Check 9] Call remove API for different UID 6
    TEST RESULT: PASSED

    ******************************************

    <further tests removed from log for brevity>

    ************ Protected Storage Suite Report **********
    TOTAL TESTS     : 15
    TOTAL PASSED    : 11
    TOTAL SIM ERROR : 0
    TOTAL FAILED    : 0
    TOTAL SKIPPED   : 4
    ******************************************

.. note::
    The Protected Storage and Internal Trusted Storage flash areas must be wiped
    before running the Storage test suite.

    Many IDEs for embedded development (such as Keil µVision) offer a function
    to erase a device's flash. Refer to your IDE's documentation for
    instructions.

    Another way this can be achieved is by using ``srec_cat`` with the ``-fill``
    parameter to fill the corresponding area in the binary with the erase value
    of the flash (``0xFF``).

    For example, for Musca-A the command for concatenating the ``mcuboot`` and
    ``tfm_sign`` binaries would become::

        srec_cat bl2/ext/mcuboot/mcuboot.bin -Binary -offset 0x200000 \
                 tfm_sign.bin -Binary -offset 0x220000 \
                 -fill 0xFF 0x420000 0x425000 -o tfm.hex -Intel

    Refer to the platform flash layout for appropriate addresses to erase on
    other platforms.

    This step is not required on targets that emulate flash storage in RAM, as
    it will be erased each time the device is reset. Note, however, that a warm
    reset may not clear SRAM contents, so it may be necessary to power the
    device off and on again between test runs.

--------------

*Copyright (c) 2019-2020, Arm Limited. All rights reserved.*
