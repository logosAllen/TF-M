#-------------------------------------------------------------------------------
# Copyright (c) 2018, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

"""Generate from template

This module parses a template file, does the necessary subsitutions based on a
database, and returns the substituted file content.

The entry point of the file is the

    generate_from_template_file(database, file_list)

See the function's documentation for details.
"""

# All operations assume tf-m repo root as active working directory

from __future__ import unicode_literals
import io
import re
from enum import Enum
from keyword_substitution import keyword_substitute, Verbosity
from keyword_substitution import log_print, REkeychain

__all__ = ["generate_from_template_file"]

VERBOSITY = Verbosity.warning
log_print(Verbosity.debug, "Setting verbosity to",
          VERBOSITY, verbosity=VERBOSITY)


class ControlType(Enum):
    """The control types that can be used in a template"""
    START = 1
    END = 2
    IF = 3
    ELSE = 4
    ENDIF = 5
    DONOTEDIT_WARN = 6
    ITER_COUNT = 7

CONTROL_SYMBOL_PATTERN = "@!.*!@"

CONTROL_SYMBOL_IF = "@!GENERATOR_IF!@"
CONTROL_SYMBOL_LEGACY_IF = "@!GENERATOR_CONDITIONAL_START!@"
CONTROL_SYMBOL_IFEQ = "@!GENERATOR_IFEQ!@"

# map control symbols to generators
CONTROLS = {
    "@!GENERATOR_START!@"             : ControlType.START,
    CONTROL_SYMBOL_IF                 : ControlType.IF,
    CONTROL_SYMBOL_IFEQ               : ControlType.IF,
    "@!GENERATOR_DONOTEDIT_WARNING!@" : ControlType.DONOTEDIT_WARN,
    "@!GENERATOR_ITERATION_COUNTER!@" : ControlType.ITER_COUNT,
    # legacy controls
    "@!GENERATOR_BLOCK_START!@"       : ControlType.START,
    CONTROL_SYMBOL_LEGACY_IF          : ControlType.IF,
    }

BLOCK_CONTROLS = {
    "@!GENERATOR_END!@"               : ControlType.END,
    # legacy controls
    "@!GENERATOR_BLOCK_END!@"         : ControlType.END,
}
CONDITION_CONTROLS = {
    "@!GENERATOR_ELSE!@"              : ControlType.ELSE,
    "@!GENERATOR_ENDIF!@"             : ControlType.ENDIF,
    # legacy controls
    "@!GENERATOR_CONDITIONAL_ELSE!@"  : ControlType.ELSE,
    "@!GENERATOR_CONDITIONAL_END!@"   : ControlType.ENDIF,
}

GENERATORS = {
    ControlType.START          : "BlockGenerator",
    ControlType.IF             : "ConditionGenerator",
    ControlType.DONOTEDIT_WARN : "DonoteditWarningGenerator",
    ControlType.ITER_COUNT     : "IterationCounterGenerator",
}

DONOTEDIT_WARNING = "/*********** " + \
                    "WARNING: This is an auto-generated file. Do not edit!" + \
                    " ***********/\n"


def get_control_type(template, next_line, control_types):
    """Return the type of control in a line

    Keyword arguments:
    template  -- The list of lines in the template file
    next line -- the index of the line to be processed
    control_types -- A dictionary assigning control types to control symbols
    """
    line = template[next_line]
    match_obj = re.search(CONTROL_SYMBOL_PATTERN, line)
    if match_obj:
        match = match_obj.group(0)
        try:
            return control_types[match]
        except KeyError:
            return None
    return None


# Functions
def string_substitute(manifest, line, missing_keys_action):
    """Return the substituted version of the provided line

    Keyword arguments:
    manifest            -- The database to do the substitution with. the
                           database should not be of list type
    line                -- The line to substitute
    missing_keys_action -- The action to take in case of the key is missing from
                           the database
    """
    if re.search(REkeychain, line):
        out_list = keyword_substitute(manifest, line, missing_keys_action)
        out_string = ""
        for outline in out_list:
            out_string += ''.join(outline)
    else:
        out_string = line
    log_print(Verbosity.info, out_string)
    return out_string


class Generator(object):
    """The base generator class

    This class is the root of a generator hierarchy. It contains the entire
    document that have to be substituted, once it is parsed with
    process_template_lines.
    Once the hierarchy is created, it is possible to create the substituted
    document by calling the generate(...) method
    """
    iterator = 0
    any_block_active = False

    class GeneratorException(Exception):
        """The exception thrown, in case of error"""
        pass

    def __init__(self):
        self.generators = []

    def _get_generator_class(self, template, next_line):
        """create a generator class for the provided line

        Keyword arguments:
        template  -- The list of lines in the template file
        next line -- the index of the line to be processed

        This method returns the type of the generator that can process the
        following line. If the line contains controls, a special generator is
        returned. If not, LineGenerator is returned, which is simply a Generator
        wrapper around a single line.
        """
        line = template[next_line]
        match_obj = re.search(CONTROL_SYMBOL_PATTERN, line)
        if match_obj:
            match = match_obj.group(0)
            try:
                control_type = CONTROLS[match]
                generator_class_name = GENERATORS[control_type]
                class_obj = globals()[generator_class_name]
            except KeyError:
                raise self.GeneratorException(
                    "Unexpected Generator control " + match + \
                    " at line " + str(next_line+1))
            return class_obj
        return LineGenerator

    def process_template_lines(self, template, next_line):
        """Create the generator hierarchy based on the provided template file

        Keyword arguments:
        template  -- The list of lines in the template file
        next_line -- The line to continue the processing with

        This method creates an inner representation of the template document as
        a hierarchy of generators. It returns the next line to be processed.
        This method is overridden in all the child classes of this class.
        """
        self.generators = []

        while next_line < len(template):
            gen = self._get_generator_class(template, next_line)()
            next_line = gen.process_template_lines(template, next_line)
            self.generators.append(gen)
        return next_line

    def process_template(self, template):
        """Create the generator hierarchy based on the provided template file

        Keyword arguments:
        template  -- The list of lines in the template file

        This method creates an inner representation of the template document as
        a hierarchy of generators.
        """
        Generator.any_block_active = False
        self.process_template_lines(template, 0)

    def generate(self, database, outlines):
        """Generate the substituted document

        Keyword arguments:
        database       -- The database to do the substitution with
        outlines -- The lines of the substituted document

        This method is overridden in all the child classes of this class.
        """
        Generator.iterator = 0
        for gen in self.generators:
            gen.generate(database, outlines)


class LineGenerator(Generator):
    """Generator class to wrap a single line"""
    def __init__(self):
        Generator.__init__(self)
        self.line = ""

    def process_template_lines(self, template, next_line):
        self.line = template[next_line]
        return next_line+1

    def generate(self, database, outlines):
        substituted_line = string_substitute(
            database, self.line, 'replace missing_key')
        outlines.append(substituted_line)


class BlockGenerator(Generator):
    """Generator class to wrap a single block

    Contains a list of generators that makes up this block
    """
    def __init__(self):
        Generator.__init__(self)
        self.generators = []

    def process_template_lines(self, template, next_line):
        if Generator.any_block_active:
            raise self.GeneratorException(
                "Embedded blocks are not allowed at line " + \
                str(next_line+1))

        Generator.any_block_active = True

        next_line += 1  # skip the block start line
        while next_line < len(template):
            control_type = get_control_type(template, next_line, BLOCK_CONTROLS)
            if control_type == ControlType.END:
                Generator.any_block_active = False
                return next_line+1

            gen_class = self._get_generator_class(template, next_line)
            gen = gen_class()
            next_line = gen.process_template_lines(template, next_line)
            self.generators.append(gen)
        raise self.GeneratorException(
            "Missing end of block at line " + str(next_line))

    def generate(self, database, outlines):
        Generator.iterator = 0
        if isinstance(database, list):
            # Expand list
            for item in database:
                for gen in self.generators:
                    gen.generate(item, outlines)
                Generator.iterator += 1
        else:
            for gen in self.generators:
                gen.generate(database, outlines)


class ConditionGenerator(Generator):
    """Generator class to wrap a single condition

    Contains a string with the condition line to be evaluated in generation
    phase, and two lists of generators, one for the 'true' branch, and one for
    the 'else' branch.
    """
    def __init__(self):
        Generator.__init__(self)
        self.condition_line = ""
        self.condition_line_number = 0
        self.then_generators = []
        self.else_generators = []

    def process_template_lines(self, template, next_line):
        else_active = False
        self.condition_line = template[next_line]
        self.condition_line_number = next_line
        next_line += 1
        while next_line < len(template):
            control_type = get_control_type(template, next_line,
                                            CONDITION_CONTROLS)

            if control_type == ControlType.ELSE:
                if else_active:
                    raise self.GeneratorException(
                        "Second else block is not allowed in line " +
                        str(next_line+1))
                else_active = True
                next_line += 1
                continue

            if control_type == ControlType.ENDIF:
                return next_line+1

            gen = self._get_generator_class(template, next_line)()
            next_line = gen.process_template_lines(template, next_line)
            if not else_active:
                self.then_generators.append(gen)
            else:
                self.else_generators.append(gen)
        raise self.GeneratorException(
            "Missing end of condition at line " + str(next_line))

    @staticmethod
    def __tokenise_condition_line(condition_line):
        result = []
        raw_tokens = re.split(r'[^\w@!]+', condition_line)

        for raw_token in raw_tokens:
            token = raw_token.rstrip()
            if token:
                result.append(token)
        return result

    def __evaluate_condition(self, condition_line):
        tokens = ConditionGenerator.__tokenise_condition_line(condition_line)

        if len(tokens) < 2:
            raise self.GeneratorException(
                "Missing condition at line " + \
                str(self.condition_line_number))

        condition_is_true = True

        if tokens[0] == CONTROL_SYMBOL_IF or \
           tokens[0] == CONTROL_SYMBOL_LEGACY_IF:
            if len(tokens) < 2:
                raise self.GeneratorException(
                    "Not enough parameters for condition at line " + \
                    str(self.condition_line_number))
            if 'False' in tokens[1]:
                condition_is_true = False
        elif tokens[0] == CONTROL_SYMBOL_IFEQ:
            if len(tokens) < 3:
                raise self.GeneratorException(
                    "Not enough parameters for condition at line " + \
                    str(self.condition_line_number))
            if tokens[1] != tokens[2]:
                condition_is_true = False
        else:
            raise self.GeneratorException(
                "Invalid Control symbol '" + str(tokens[0]) + "' at line " + \
                str(self.condition_line_number))
        return condition_is_true

    @staticmethod
    def __stringify_list(lst):
        result = ''
        if isinstance(lst, type([])):
            for item in lst:
                result += " "
                result += ConditionGenerator.__stringify_list(item)
        else:
            result = lst
        return result

    def generate(self, database, outlines):
        if re.search(REkeychain, self.condition_line):
            out_lines = keyword_substitute(
                database, self.condition_line, 'replace False')
        else:
            out_lines = [re.split(r'\W+', self.condition_line)]

        out_line = ConditionGenerator.__stringify_list(out_lines)

        # use the first tokens as condition
        condition_is_true = self.__evaluate_condition(out_line)

        if condition_is_true:
            for gen in self.then_generators:
                gen.generate(database, outlines)
        else:
            for gen in self.else_generators:
                gen.generate(database, outlines)


class DonoteditWarningGenerator(Generator):
    """Generator class for the 'do not edit' warning"""
    def __init__(self):
        Generator.__init__(self)

    def process_template_lines(self, template, next_line):
        return next_line+1

    def generate(self, database, outlines):
        outlines.append(DONOTEDIT_WARNING)


class IterationCounterGenerator(Generator):
    """Generator class for the iteration count"""
    def __init__(self):
        Generator.__init__(self)
        self.line = ""

    def process_template_lines(self, template, next_line):
        self.line = template[next_line]
        return next_line+1

    def generate(self, database, outlines):
        # do substitution
        outline = string_substitute(database, self.line, 'replace missing_key')
        # line contains an iteration counter request, replace with value
        match = re.search(CONTROL_SYMBOL_PATTERN, outline)
        outline = outline.replace(match.group(0), str(Generator.iterator))
        outlines.append(outline)


def generate_from_template_file(database, file_list):
    """substitute a list of files with the provided database.

    Keyword arguments:
    database  -- The database to do the substitution with
    file_list -- The list of files to be substituted.

    This method is the entry point for this module.
    """
    for template_file_name in file_list:
        outfile_name = template_file_name["output"]
        print "Generating", outfile_name
        outfile = io.open(outfile_name, "w", newline='\n')
        with io.open(outfile_name + '.template', "r") as template_file:
            template = template_file.readlines()

        generator = Generator()
        generator.process_template(template)
        out_lines = []
        generator.generate(database, out_lines)
        for line in out_lines:
            outfile.write(line)
        outfile.close()
# def generate_from_template_file()
