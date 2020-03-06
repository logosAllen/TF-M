#!/usr/bin/env bash
#
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#

set -e

SUITE_DIR_NAME=tf_fuzz

show_help()
{
    echo "Usage: $0 <template_dir> <suites_dir> "
    echo ""
    echo "Where: "
    echo "    template_dir: The directory containing template files for the"
    echo "                  fuzzing tool"
    echo "    suites_dir:   The directory to generate the test suite to."
}

if [ $# != 2 ]
then
    echo "Invalid number of parameters."
    show_help
    exit 1
fi

INPUT_DIR=$1
SUITES_DIR=$2

# Check that the input directory exists
if [ ! -d "$INPUT_DIR" ]
then
    echo "Template directory '$INPUT_DIR' doesn't exist"
    exit 1
fi

# Check that the input directory contains files
if [ `ls "$INPUT_DIR"| wc -l` == 0 ]
then
    echo "Template directory '$INPUT_DIR' doesn't contain files"
    exit 1
fi

if [ ! -d "$SUITES_DIR" ]
then
    echo "Suites directory '$SUITES_DIR' doesn't exist"
    exit 1
fi

# Check whether a fuzz test suite was generated before
if [ -d "$SUITES_DIR/$SUITE_DIR_NAME" ]
then
    echo "'$SUITE_DIR_NAME' exists."
    echo "A TF fuzz test suite is already generated, please delete it before running this script"
    exit 1
fi

#get absolute path of the suit dir TF_FUZZ
pushd $SUITES_DIR
SUITE_ABSOLUTE_DIR=`pwd`/$SUITE_DIR_NAME
popd

# creating directory for the fuzz tests tool
echo "Creating '$SUITES_DIR/$SUITE_DIR_NAME/non_secure'"
mkdir -p $SUITES_DIR/$SUITE_DIR_NAME/non_secure

# run the tfz tool on the template files
for template in `ls $INPUT_DIR`
do
    ./tfz -z $INPUT_DIR/$template $SUITES_DIR/$SUITE_DIR_NAME/non_secure/$template.c
done

# generate additional files for the suite:
CMAKELIST=$SUITES_DIR/$SUITE_DIR_NAME/CMakeLists.inc
TESTSUITE=$SUITES_DIR/$SUITE_DIR_NAME/non_secure/tf_fuzz_testsuite.c
TESTSUITE_HEADER=$SUITES_DIR/$SUITE_DIR_NAME/non_secure/tf_fuzz_testsuite.h

echo '#-------------------------------------------------------------------------------' > $CMAKELIST
echo '# Copyright (c) 2020, Arm Limited. All rights reserved.' >> $CMAKELIST
echo '#' >> $CMAKELIST
echo '# SPDX-License-Identifier: BSD-3-Clause' >> $CMAKELIST
echo '#' >> $CMAKELIST
echo '#-------------------------------------------------------------------------------' >> $CMAKELIST
echo '' >> $CMAKELIST
echo 'list(APPEND ALL_SRC_C_NS '$SUITE_ABSOLUTE_DIR'/non_secure/tf_fuzz_testsuite.c)' >> $CMAKELIST

echo '/*' > $TESTSUITE
echo ' * Copyright (c) 2020, Arm Limited. All rights reserved.' >> $TESTSUITE
echo ' *' >> $TESTSUITE
echo ' * SPDX-License-Identifier: BSD-3-Clause' >> $TESTSUITE
echo ' *' >> $TESTSUITE
echo ' */' >> $TESTSUITE
echo '' >> $TESTSUITE
echo '#include <stdio.h>' >> $TESTSUITE
echo '#include <string.h>' >> $TESTSUITE
echo '' >> $TESTSUITE
echo '#include "tfm_api.h"' >> $TESTSUITE
echo '#include "tfm_plat_test.h"' >> $TESTSUITE
echo '#include "psa_manifest/sid.h"' >> $TESTSUITE
echo '#include "test/framework/test_framework.h"' >> $TESTSUITE
echo '' >> $TESTSUITE
echo 'static void run_all_the_tf_fuzz_tests(struct test_result_t *ret);' >> $TESTSUITE
echo '' >> $TESTSUITE
echo 'static struct test_t tf_fuzz_tests[] = {{&run_all_the_tf_fuzz_tests, "TF_FUZZ_TEST", "run_tf_fuzz_tests", {0} }}; ' >> $TESTSUITE
echo '' >> $TESTSUITE
echo 'void register_testsuite_tf_fuzz_test(struct test_suite_t *p_test_suite)' >> $TESTSUITE
echo '{' >> $TESTSUITE
echo '    uint32_t list_size;' >> $TESTSUITE
echo '' >> $TESTSUITE
echo '    list_size = (sizeof(tf_fuzz_tests) / sizeof(tf_fuzz_tests[0]));' >> $TESTSUITE
echo '' >> $TESTSUITE
echo '    set_testsuite("TF-M fuzz tests (TF_FUZZ_TEST)",' >> $TESTSUITE
echo '                  tf_fuzz_tests, list_size, p_test_suite);' >> $TESTSUITE
echo '}' >> $TESTSUITE
echo '' >> $TESTSUITE
echo 'static void run_all_the_tf_fuzz_tests(struct test_result_t *ret)' >> $TESTSUITE
echo '{' >> $TESTSUITE

# Iterate on the generated files. Add their content as a testcase to the suite,
# and add the files themselves to the CMakeLists.inc of the new suite.
# Additionally to the above, the C files need to be modified, as all of them
# contains a global function name 'test_thread', and this makes linking multiple
# generated files together. So we rename the name 'test_thread' in each file to
# a name that is generated from the purpose of the testcase.
for f in `ls $INPUT_DIR`
do
    FILE="$SUITES_DIR/$SUITE_DIR_NAME/non_secure/$f.c"
    echo "in File $FILE"

    PURPOSE=`grep -A 1 'Test purpose' $FILE | tail -n 1 | cut -d '*' -f 2`

    FUNC_NAME="$PURPOSE"
    FUNC_NAME=`echo "$FUNC_NAME" | \
               sed 's/^\s*//g; s/\s*$//g; s/\s\s*/_/g'`
    FUNC_NAME=`echo "$FUNC_NAME" | \
               sed 's/\-/_/g; s/"//g; s/\\\//g'`
    FUNC_NAME=`echo "$FUNC_NAME" | \
               sed "s/#//g; s/'//g; s/,//g; s/(//g; s/)//g"`

    echo "    Changing 'test_thread' to $FUNC_NAME"

    sed -i "s/test_thread/$FUNC_NAME/g" $FILE

    echo 'list(APPEND ALL_SRC_C_NS '$SUITE_ABSOLUTE_DIR'/non_secure/'$f')' >> $CMAKELIST

    echo '    /* Declare in place */' >> $TESTSUITE
    echo '    'void $FUNC_NAME'(struct test_result_t *ret);' >> $TESTSUITE
    echo '    '$FUNC_NAME'(ret);' >> $TESTSUITE
    echo '    if (ret->val != TEST_PASSED) {' >> $TESTSUITE
    echo '        return;' >> $TESTSUITE
    echo '    }' >> $TESTSUITE
    echo '' >> $TESTSUITE

done

echo '' >> $CMAKELIST
echo 'embedded_include_directories(PATH ${TFM_ROOT_DIR} ABSOLUTE)' >> $CMAKELIST
echo 'embedded_include_directories(PATH ${TFM_ROOT_DIR}/test/interface/include ABSOLUTE)' >> $CMAKELIST
echo 'embedded_include_directories(PATH ${TFM_ROOT_DIR}/test/suites/crypto ABSOLUTE)' >> $CMAKELIST
echo 'embedded_include_directories(PATH ${TFM_ROOT_DIR}/interface/include ABSOLUTE)' >> $CMAKELIST
echo 'embedded_include_directories(PATH ${TFM_ROOT_DIR}/secure_fw/spm/include ABSOLUTE)' >> $CMAKELIST

echo '}' >> $TESTSUITE

echo '/*' > $TESTSUITE_HEADER
echo ' * Copyright (c) 2020, Arm Limited. All rights reserved.' >> $TESTSUITE_HEADER
echo ' *' >> $TESTSUITE_HEADER
echo ' * SPDX-License-Identifier: BSD-3-Clause' >> $TESTSUITE_HEADER
echo ' *' >> $TESTSUITE_HEADER
echo ' */' >> $TESTSUITE_HEADER
echo '' >> $TESTSUITE_HEADER
echo '#ifndef __PSA_API_FUZZ_TESTSUITE_H__' >> $TESTSUITE_HEADER
echo '#define __PSA_API_FUZZ_TESTSUITE_H__' >> $TESTSUITE_HEADER
echo '' >> $TESTSUITE_HEADER
echo 'void register_testsuite_tf_fuzz_test(struct test_suite_t *p_test_suite);' >> $TESTSUITE_HEADER
echo '' >> $TESTSUITE_HEADER
echo '#endif /* __PSA_API_FUZZ_TESTSUITE_H__ */' >> $TESTSUITE_HEADER
echo ''
echo ''
echo '========================================================================='
echo '= The test suite generation is done. It can be compiled to TF-M by'
echo '= providing the following options to the CMake generate command:'
echo '='
echo '=     -DTFM_FUZZER_TOOL_TESTS=1'
echo '=     -DTFM_FUZZER_TOOL_TESTS_CMAKE_INC_PATH='$SUITE_ABSOLUTE_DIR
echo '========================================================================='



