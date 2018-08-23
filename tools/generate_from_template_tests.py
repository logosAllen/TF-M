#-------------------------------------------------------------------------------
# Copyright (c) 2018, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

"""testing generating from template"""

from generate_from_template import Generator
from keyword_substitution import Verbosity
from keyword_substitution import log_print

try:
    import yaml
except ImportError as exc:
    print exc, "To install it, type:"
    print "pip install PyYAML"
    exit(1)

VERBOSITY = Verbosity.warning
log_print(Verbosity.debug, "Setting verbosity to", VERBOSITY, verbosity=VERBOSITY)

def set_test_result(test, tcidx, passed):
    """Print and set test result"""
    if passed:
        print "Test", tcidx, "PASSED"
        test["result"] = "PASSED"
    else:
        print "Test", tcidx, "FAILED"
        test["result"] = "FAILED*"

def evaluate_no_exception_test_run(test, out_lines, tcidx):
    """Evaluate the result of a test if no exception was expected, and no
       exception happened
    """
    passed = True
    expected = test["expected"]

    if len(out_lines) != len(expected):
        print "The result number of lines " + str(len(out_lines)) + \
            " differs from the expected " + str(len(expected))
        passed = False
    else:
        for i in range(0, min(len(out_lines), len(expected))):
            if out_lines[i] != expected[i]:
                print "line " + str(i) + " differs"
                passed = False
                break

    if passed:
        set_test_result(test, tcidx, True)
    else:
        set_test_result(test, tcidx, False)
        print "expected:"
        print expected
        print "got:"
        print out_lines

def runtest(tcidx, test):
    """Run a single test"""
    exception_during_generation = False
    expect_exception = test["expect_exception"]

    print
    try:
        description = test["description"]
        print "Test", tcidx, "-", description
    except KeyError:
        pass

    log_print(Verbosity.debug, "template:", test["template"])
    log_print(Verbosity.debug, "db:", test["db"])

    generator = Generator()
    try:
        generator.process_template(test["template"])
    except Generator.GeneratorException as exc:
        exception_during_generation = True

    if not exception_during_generation:
        out_lines = []
        generator.generate(test["db"], out_lines)
        log_print(Verbosity.debug, out_lines)

    if expect_exception != exception_during_generation:
        set_test_result(test, tcidx, False)
        if expect_exception:
            print "Parse exception was expected"
        else:
            print "No parse exception was expected, got"
            print str(exc)
    else:
        if not expect_exception:
            evaluate_no_exception_test_run(test, out_lines, tcidx)
        else:
            set_test_result(test, tcidx, True)

def testsuite():
    """Run the tests"""
    with open('generate_from_template_test_vectors.yaml', 'r') as test_vectors_file:
        test_yaml = yaml.load(test_vectors_file)
        test_list = test_yaml["test_list"]

    for tcidx, test in enumerate(test_list):
        runtest(tcidx, test)

    print
    print "Test summary:"
    for idx, test in enumerate(test_list):
        print "Test", idx, test["result"]

def main():
    """main function"""
    testsuite()

if __name__ == "__main__":
    main()
