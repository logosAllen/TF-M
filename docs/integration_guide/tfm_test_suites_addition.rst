#################################
Adding TF-M Regression Test Suite
#################################

.. contents:: Table of Contents

**************************
Introduction of TF-M tests
**************************

TF-M regression tests are used to facilitate TF-M testing whether related
functions are supported and features work as expected. This documentation focus
on three parts in TF-M regression tests:

1. ``test suite``: A series of tests of a certain function.
2. ``test case``: A specific test instance in test suites.
3. ``test service``: An extra module works like secure partitions to support
   related test suites.

Source structure
================

TF-M tests source code are located in
`tf-m-tests <https://git.trustedfirmware.org/TF-M/tf-m-tests.git/>`__.

+----------------+-------------------------------------------------------------+
| Folder name    | Description                                                 |
+================+=============================================================+
| test/config    | The CMAKE test configurations files.                        |
+----------------+-------------------------------------------------------------+
| test/framework | Test framework source code where test cases are applicated. |
+----------------+-------------------------------------------------------------+
| test/suites    | Test suites divided into subdirectories.                    |
+----------------+-------------------------------------------------------------+
| test/services  | Test services divided into subdirectories.                  |
+----------------+-------------------------------------------------------------+

Test configuration
==================

The test configuration starts with ``TEST_NS`` or ``TEST_S`` and is mainly used
to control the independent compilation of one or several test suites. The doc
:doc:`TF-M Build Instructions </docs/technical_references/instructions/tfm_build_instruction>`
shows some test configurations which are already supported in current TF-M.
An example usage of test configuration shows below.

.. code-block:: bash

    cmake -S . -B cmake_build -DTFM_PLATFORM=arm/mps2/an521               \
                              -DTFM_TOOLCHAIN_FILE=toolchain_GNUARM.cmake \
                              -DCMAKE_BUILD_TYPE=Release                  \
                              -DTFM_PSA_API=ON                            \
                              -DTEST_NS_ATTESTATION=ON

With this command, only non-secure initial attestation test suite will be built.

***********************
Adding a new test suite
***********************

This section introduces how to add a new test suite and control its compilation
with a test configuration in ``tf-m-tests`` repository.

Source code
===========

The test suite example subdirectory named ``exp`` is located under the path
``tf-m-tests/test/suites``. If the new test suite includes both non-secure and
secure parts, the source code shall be divided shared code and specific code.
The structure shows below.

.. code-block:: bash

    .
    ├── CMakeLists.txt
    ├── exp_tests_common.c
    ├── non_secure
    │   ├── exp_ns_interface_testsuite.c
    │   └── exp_ns_tests.h
    └── secure
        ├── exp_s_interface_testsuite.c
        └── exp_s_tests.h

Creating test configurations
============================

It's necessary to use test configurations to control the compilation of the
example test suite.

Naming test configurations
--------------------------

The test configurations of example test suites are ``TEST_NS_EXP`` in non-secure
and ``TETS_S_EXP`` in secure.

.. Note::
    The test configurations must be named with the specific prefixes like
    ``TEST_S_`` and ``TEST_NS_``, any other format cannot work.

Setting test configurations
---------------------------

When the test configurations have dependences, the default value need to be set.
The changes comes from four parts.

  1. Command line input: The configuration can be open or closed by the command
     ``-DTEST_NS_EXP=ON/OFF -DTEST_S_EXP=ON/OFF``, and the value cannot be
     changed throughout the whole compilation of TF-M tests.

  2. ``tf-m-tests/config/set_config.cmake``: The test configurations shall be
     OFF if its dependences are not supported. The dependences are probably
     from:

   a. TF-M partitions configurations like ``TFM_PARTITION_CRYPTO``,
      ``TFM_PARTITION_INITIAL_ATTESTATION``, etc.
   b. TF-M build mode configuration like ``TFM_PSA_API``.
   c. TF-M other configurations like ``TFM_PARTITION_FIRMWARE_UPDATE``,
      ``FORWARD_PROT_MSG``, etc.

  3. ``tf-m-tests/config/default_ns_test_config.cmake`` or
     ``tf-m-tests/config/default_s_test_config.cmake``: It is required to give
     the default value of the new test configuration in these two files when
     ``TEST_NS`` or ``TEST_S`` is ON. The recommended value is ON unless the
     single test's code or data size is very large.

  4. ``tf-m-tests/config/default_test_config.cmake``: It is required to give the
     default value of the new test configuration in the file when both
     ``TEST_NS`` and ``TEST_S`` are OFF. The default value must be OFF.

.. Note::
   The test configurations must be set as CACHE value in CMAKE files. The CACHE
   set cannot replace the value from command line, see
   `Set Cache Entry <https://cmake.org/cmake/help/latest/command/set.html#set-cache-entry>`__.

Checking test configurations
----------------------------

The new test configurations must be checked by function ``tfm_invalid_config()``
if they have any dependence. The value comes from command line may be wrong when
the dependences are conflicting. In addition to the dependences quoted in
``tf-m-tests/config/set_config.cmake``, some other test configurations may be
necessary.

Applicating test configurations
===============================

The mission of test configurations is to control the compilation. They are
applicated in ``test/suites/exp/CMakeLists.txt`` like the format below.

.. code-block:: cmake

    cmake_policy(SET CMP0079 NEW)

    if (NOT TEST_NS_EXP AND NOT TEST_S_EXP)
        return()
    endif()

    ####################### Non Secure #########################################

    if (TEST_NS_EXP)

        # add source and library for target

        target_compile_definitions(tfm_test_suite_exp_ns
            INTERFACE
                TEST_NS_EXP
        )
    endif()

    ####################### Secure #############################################

    if (TEST_S_EXP)

        # add source and library for target

        target_compile_definitions(tfm_test_suite_exp_s
            INTERFACE
                TEST_S_EXP
        )
    endif()

The function ``target_compile_definitions`` will export the macros
``TEST_NS_EXP`` or ``TEST_S_EXP`` into source code. and in the file
``tf-m-tests/framework/non_secure_suites.c`` or
``tests/framework/secure_suites.c``, the definitions of these macros will be
checked, and then the head file will be included and test cases will be
registered if the macro is defined.

.. code-block:: c

    #ifdef TEST_NS_EXP
    #include "exp_ns_tests.h"
    #endif

    static struct test_suite_t test_suites[] = {
    #ifdef TEST_NS_EXP
        /* Non-secure example test cases */
        {&register_testsuite_ns_exp_interface, 0, 0, 0},
    #endif
    };

.. code-block:: c

    #ifdef TEST_S_EXP
    #include "exp_s_tests.h"
    #endif

    static struct test_suite_t test_suites[] = {
    #ifdef TEST_S_EXP
        /* Secure example test cases */
        {&register_testsuite_s_exp_interface, 0, 0, 0},
    #endif
    };

.. Note::
    Secure tests need secure CPU to run so don't forget to add the library in
    the file ``tf-m-tests/test/test_services/CMakeLists.txt``.

.. code-block:: cmake

    if (TEST_FRAMEWORK_S)
        # ...
        if (TEST_S_EXP)
            add_library(tfm_test_suite_exp_s STATIC EXCLUDE_FROM_ALL)
        endif()
    endif()


************************************
Adding a new test case in test suite
************************************

The test cases usually express as a function in source code, they will be added
into an array with structure type called ``test_t`` defined in
``tf-m-tests/test/framework/test_framework.h``.

.. code-block:: c

    struct test_t {
        TEST_FUN * const test;         /*!< Test function to call */
        const char *name;              /*!< Test name */
        const char *desc;              /*!< Test description */
        struct test_result_t ret;      /*!< Test result */
    };

For example, a new test case called ``TFM_NS_EXP_TEST_1001`` is created and the
function ``tfm_exp_test_1001`` needs to be defined in file
``exp_ns_interface_testsuite.c``. Then the function shall be appended into the
array which will be quoted in function ``register_testsuite_ns_exp_interface``.
See the reference code below.

.. code-block:: c

    /* List of test cases */
    static void tfm_exp_test_1001(struct test_result_t *ret);

    /* Append test cases */
    static struct test_t exp_tests[] = {
        {&tfm_exp_test_1001, "TFM_NS_EXP_TEST_1001",
        "Example test case", {TEST_PASSED}},
    };

    /* Register test case into test suites */
    void register_testsuite_ns_exp_interface(struct test_suite_t *p_test_suite)
    {
        uint32_t list_size;

        list_size = (sizeof(exp_tests) / sizeof(exp_tests[0]));

        set_testsuite("EXP non-secure interface test (TFM_NS_EXP_TEST_1XXX)",
                        exp_tests, list_size, p_test_suite);
    }

    static void tfm_exp_test_1001(struct test_result_t *ret)
    {
       /* test case code */
    }

********************
Adding test services
********************

Some test group may need specific test services to guarantee their runtime
lifestyle. These test services may support one or more groups thus the scope
judgement is important.

Steps
=====

Adding a test service is same as adding a secure partition, generally the
process can be referenced from the document
:doc:`Adding Secure Partition </docs/integration_guide/services/tfm_secure_partition_addition>`

.. Note::
    Each test service must have resource requirements declared in a manifest
    file, the contents of test services are the same as secure partitions,but
    the their locations are different. The file where test services manifests
    are set is ``tf-m-tests/test/test_services/tfm_test_manifest_list.yaml``.

Configuration
=============

If the new test service names ``tfm_exp_test_service`` only supports for the
example test, the configuration in
``tf-m-tests/test/test_services/CMakeLists.txt`` forms like below.

.. code-block:: cmake

    if (TEST_S_EXP OR TEST_NS_EXP)
        add_subdirectory(tfm_exp_test_service)
    endif()

--------------

*Copyright (c) 2021, Arm Limited. All rights reserved.*
