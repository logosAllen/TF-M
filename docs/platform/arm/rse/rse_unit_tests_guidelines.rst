=====================
Unit Tests Guidelines
=====================

Purpose
=======

This document defines the requirements for unit testing within RSE ROM
development process. Running and passing unit tests before merging patches
is essential for maintaining the integrity, reliability, and quality of our
ROM codebase. Additionally, this document includes a user guide for writing
unit tests, which provides detailed instructions on creating, running, and
managing unit tests effectively.

Scope
=====

This policy is applicable to all developers and contributors engaged in the
development, review, and maintenance of RSE ROM.

Policy Statement
================

1. Unit Test Requirement
------------------------

- All new RSE ROM code should be accompanied by relevant unit tests.

2. Updating Unit Tests
----------------------

- When modifying existing functionality, developers must update the
  corresponding unit tests to ensure they accurately test the new behavior.
- Deprecated or obsolete unit tests must be removed or refactored to maintain
  the relevance and efficiency of the unit test suite.

User Guide for Writing Unit Tests
=================================

Introduction
------------

This unit test framework is implemented using `Unity`_ and `CMock`_.
It is recommended to read the documentation available on those links before
you proceed below.
The build system is implemented using CMake, and tests can be run directly
or using CMake's CTest feature.

Required Tools
~~~~~~~~~~~~~~

The following tools are required for writing and running unit tests:

- **Python3**: A high-level programming language used for various scripts
   and utilities.
- **Ruby**: A dynamic, open source programming language with a focus on
   simplicity and productivity. Ruby is required for CMock.
- **LCOV**: A graphical front-end for GCC's coverage testing tool gcov.
   LCOV is used to generate test coverage reports.
- **genhtml**: A tool to convert LCOV output files into HTML reports for
   easy viewing of code coverage.

Terminology
~~~~~~~~~~~

- **Unit Test**: A test that verifies the functionality of a small,
   isolated piece of code.
- **Unit Under Test**: A unit under test (UUT) is the object that is
   being tested.
- **Mock**: A simulated object that mimics the behavior of real objects
   in controlled ways.
- **Assertion**: A statement that checks if a condition is true.

Building all available tests
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code:: sh

       $ cmake -GNinja -S unittests -B <build-dir> \
                       -DTFM_ROOT_DIR=<tfm-root-dir> \
                       -DTFM_UNITTESTS_PATHS=<path1;path2;...>
       $ cmake --build <build-dir>

e.g. ::

        path1 = <absolute-path>/platform/ext/target/arm/rse/common/unittests
        path2 = <absolute-path-to-new-unittests>
        ...

Executing tests
~~~~~~~~~~~~~~~

Every unit covered by tests has at least one test suite with one or more
tests. A test runner is generated for every test suite that executes all
tests in the suite.

Individual test suites can be executed by directly invoking the test
runner executable.

.. code:: sh

       $ ./<build-dir>/test_dummy
       test_dummy.c:19:test_dummy_ALWAYS_OK:PASS

       -----------------------
       1 Tests 0 Failures 0 Ignored
       OK

Or using `CTest`_ for finer control (e.g. categorization using labels, match
name by regex etc)

.. code:: sh

       $ ctest --test-dir <build-dir> -R dummy
       Start 1: dummy
       1/1 Test #1: dummy ......................   Passed    0.00 sec

       100% tests passed, 0 tests failed out of 1

       Total Test time (real) =   0.01 sec

To run a single test from a specific unit

.. code:: sh

       $ ./<build-dir>/test_dummy -f ALWAYS_OK
       # Run all tests with name containing 'ALWAYS_OK'

Creating a new unit test
~~~~~~~~~~~~~~~~~~~~~~~~

The build system checks each subdirectory in TFM_UNITTESTS_PATHS for a “valid”
unit test directory. A “valid” unit test directory must contains:

1. **utcfg.cmake**
2. One or more source/header files

Unit test configuration
^^^^^^^^^^^^^^^^^^^^^^^

The unit test configuration *must set* the following

1. ``UNIT_UNDER_TEST``: File implementing the unit under test.
2. ``UNIT_TEST_SUITE``: File containing tests for the UUT
3. ``UNIT_TEST_DEPS``: List of files that the UUT depend on.
4. ``UNIT_TEST_INCLUDE_DIRS``: List of directories to be included in the build.
5. ``MOCK_HEADERS``: List of headers that contain interfaces to be
   mocked.

The unit test configuration *may also set* the following
1. ``UNIT_TEST_LABELS``: List of labels for the test suite.
2. ``UNIT_TEST_COMPILE_DEFS``: Macros to build the unit test

Debugging unit tests
~~~~~~~~~~~~~~~~~~~~

For each valid unit test directory, the corresponding unit test runners
are available at the root of the ``<build-dir>``.

   **Note:** All unit test runners are built with ``-g3``.

To debug a segfaulting test case in a unit, e.g. \ ``critical_system``

.. code:: sh

       $ gdb <build-dir>/test_critical_system
       (gdb) r
       ... <segfault> ...
       (gdb) bt
       ... <backtrace> ...

..

   **Note:** The most common reason for segfaults in test runners is a
   memory access that isn’t valid on the host system. GDB populates
   ``$_siginfo._sifields._sigfault.si_addr`` with the offending address.

Target: ``unittests``
~~~~~~~~~~~~~~~~~~~~~

``unittests/CMakeLists.txt`` also provides a ``unittests`` target which:

1. Downloads dependencies, mocks interfaces, generates test runners
and builds all available unit tests
2. Executes all available tests with CTest to generate a junit style
report at ``<build-dir>/TestResults.xml``
3. Generates coverage report using LCOV at
``<build-dir>/coverate_report/index.html``

Description
-----------

Components
~~~~~~~~~~

::

     platform/ext/target/arm/rse/common/unittests
     ├── CMakeLists.txt
     ├── framework
     │   ├── cmock
     │   │   ├── <patch-files>
     │   │   ├── cfg.yml
     │   │   └── CMakeLists.txt
     │   ├── cmsis
     │   │   └── CMakeLists.txt
     │   └── unity
     │       ├── <patch-files>
     │       ├── cfg.yml
     │       └── CMakeLists.txt
     ├── <unit-dir1>
     │   ├── <unit1-tests>
     │   │    ├── test_unit1.c
     │   │    └── utcfg.cmake
     │   └── <unit2-tests>
     │        ├── test_unit2.c
     │        └── utcfg.cmake
     ├── <unit-dir2>
     │   └── <unit3-tests>
     │        ├── test_unit3.c
     │        └── utcfg.cmake
     └── user_guide.rst

-  Framework & dependencies are downloaded into the build tree directly.
-  **cmock/cfg.yml**: CMock configuration for mocking interfaces.
-  **unity/cfg.yml**: Unity configuration for the framework features.
-  **include**: Mocked headers common to all unit tests.

Writing Unit Tests
~~~~~~~~~~~~~~~~~~

Documents available at `Unity`_ explains the main concepts.
However as an example, below description explains how a simple test is
implemented for source code.

Simple example below is for testing the ``tfm_plat_provisioning_is_required``
API in ``bl1_provisioning.c`` file, the API provides functionality of checking
if the current state of the SW needs provisioning or not.

::

   static void gpio_set(enum rse_gpio_val_t val)
   {
       volatile uint32_t *gretreg =
           &((struct rse_sysctrl_t *)RSE_SYSCTRL_BASE_S)->gretreg;

       *gretreg &= ~0b1111;
       *gretreg |= val & 0b1111;
   }

   int tfm_plat_provisioning_is_required(void)
   {
       enum lcm_error_t err;
       enum lcm_lcs_t lcs;
       bool provisioning_required;

       err = lcm_get_lcs(&LCM_DEV_S, &lcs);
       if (err != LCM_ERROR_NONE) {
           return err;
       }

       provisioning_required = (lcs == LCM_LCS_CM || lcs == LCM_LCS_DM);
       if (!provisioning_required) {
           if (lcs == LCM_LCS_RMA) {
               gpio_set(RSE_GPIO_STATE_RMA_IDLE);
           } else if (lcs == LCM_LCS_SE) {
               gpio_set(RSE_GPIO_STATE_SE_ROM_BOOT);
           }
       }

       return provisioning_required;
   }

To have a good unit test for the above function, we need to cover all
possible paths that can lead to different output or function. Here we
can see we have 4 different paths:

1. return value of ``lcm_get_lcs`` is not LCM_ERROR_NONE
2. return value of ``lcm_get_lcs`` is LCM_ERROR_NONE with
   provisioning required.
3. return value of ``lcm_get_lcs`` is LCM_ERROR_NONE with
   provisioning not required amd lcs = LCM_LCS_CM.
4. return value of ``lcm_get_lcs`` is LCM_ERROR_NONE with
   provisioning not required amd lcs = LCM_LCS_DM.

Each path will have return value and gretreg value.

Before writing the test code, we need to check the external interfaces for our
UUT (unit under test). Our UUT is the ``tfm_plat_provisioning_is_required``.
External interfaces are all APIs and variables out of the C file. In our case
``lcm_get_lcs`` is external interface from ``lcm_drv.c``. Handling the external
interfaces is done with `CMock`_, which generates a mocked version of the
function which UUT is dependant on.

Generation of the mock files is done with the gm.rb script which uses CMock.
For our example: ``${RSE_UNIT_TEST_DIR}/gm.rb -m
${RSE_ROOT}/unittests/bl1_provisioning/mocks/ -f lcm_drv.h`` Above command
will generate in ``${RSE_ROOT}/unittests/bl1_provisioning/mocks/`` the mock of
the lcm_drv driver.

::

   #include "unity.h"

   #include "device_definition.h"
   #include "bl1_provisioning.c"
   #include "Mocklcm_drv.h"

   static struct rse_sysctrl_t XXXX;
   volatile struct rse_sysctrl_t * RSE_SYSCTRL_BASE_S = &XXXX;

   void test_bl1_provisionig_IsRequired_FalseRMA(void)
   {
       int ret;
       enum lcm_lcs_t expected_lcs = LCM_LCS_RMA;

       /* Prepare */

       /* Mocked function return 0 (LCM_ERROR_NONE) */
       lcm_get_lcs_ExpectAnyArgsAndReturn(0);

       /* Mocked function return through the argument
        * pointer the value LCM_LCS_CM
        */
       lcm_get_lcs_ReturnThruPtr_lcs(&expected_lcs);

       /* Act */
       ret = tfm_plat_provisioning_is_required();

       /* Assert */
       TEST_ASSERT_TRUE(ret == 0);
       TEST_ASSERT_TRUE((RSE_SYSCTRL_BASE_S.gretreg & 0x000F) == RSE_GPIO_STATE_RMA_IDLE);
   }

Above is the unit test example for our UUT. The test code now covers one of
the four possible paths, and we can add test cases for the other paths in the
same way as we did for the first.

The usage of the mocked driver and setting the expectations from the external
interface is mandatory for writing a good test case. Please refer to the
documents in the CMock repo.

Registers and memory base address
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

When testing a low-level driver that writes to and reads from registers or
memory, a hardware mock is mandatory to avoid ``segmentation fault``.

In the example above, we noticed that the UUT writes some values to the
``gretreg`` register. This register needs to be mocked in UT because we
execute the test on the host. The memory address defined in the software
for the target would cause a segmentation fault on the host.

The hardware address mocking is done in ``platform_base_address.h``. The
``RSE_SYSCTRL_BASE_S`` register base address in target should be defined
with 0x58021000 as below:
``#define RSE_SYSCTRL_BASE_S  0x58021000``
For UT, this should be changed to:
``extern volatile struct rse_sysctrl_t * RSE_SYSCTRL_BASE_S;``

And in the unit test file, we're assigning the value of the pointer by
this way:

::

   static struct rse_sysctrl_t XXXX;
   volatile struct rse_sysctrl_t * RSE_SYSCTRL_BASE_S = &XXXX;

This method will use the address of the static variable XXXX which assigned
at the build as the base address of the SYSCTRL registers.

Unit testing style guidelines
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

For additions and changes in unit tests, it is preferable to follow the
guidelines outlined below:

#. The format for the test names is ``test_`` followed by the function being
   tested and a pass or fail expectation, for example:
   ``test_function_being_tested_init_success``.
#. Each test case should cover one scenario. For example, if testing one case
   for a function, have a test function for that case only.
#. Name the test functions according to the test being performed.
#. When a module is updated or newly added without previous unit tests, it is
   recommended to include unit tests for the functions affected by these
   changes.

--------------

*Copyright (c) 2024, Arm Limited. All rights reserved.*

.. _Unity: http://www.throwtheswitch.org/unity
.. _CMock: http://www.throwtheswitch.org/cmock
.. _CTest: https://cmake.org/cmake/help/latest/manual/ctest.1.html
