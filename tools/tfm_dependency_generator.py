#!/usr/bin/env python3

""" tfm_dependency_generator.py:

    TF-M dependency generator parses dependency grid
    table in reStructured Text and produces the same
    in JSON format.
    
    Usage:
    from tfm_dependency_generator import get_dependency_info_json
    dep_json = get_dependency_info_json()
     """

from __future__ import print_function

__copyright__ = """
/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
 """

__author__ = "Devaraj Ranganna"
__email__ = "devaraj.ranganna@arm.com"
__project__ = "Trusted Firmware-M"
__status__ = "dev"
__version__ = "0.1"

import argparse
import json
import os
import docutils
from docutils.parsers.rst.tableparser import GridTableParser
from docutils.statemachine import StringList
from itertools import islice

ROOT = os.path.join(os.path.dirname(os.path.realpath(__file__)), os.pardir)
RST_FILE = os.path.join(ROOT, 'docs/user_guides/tfm_build_instruction.rst')
JSON_FILE = os.path.join(ROOT, 'tfm_dependency_info.json')

def _get_dependency_grid_table(rstFile):
    """
    Extract the dependency grid table from tfm_build_instruction.rst
    """
    table = []
    start = stop = 0xFFFFFFFF
    with open(rstFile, 'r') as rstDoc:
        lines = rstDoc.readlines()
        for num, line in enumerate(lines):
            if 'External dependency table' == line.strip('\n'):
                start = num
                continue
            if num > start and '\n' == line:
                stop = num
                break
        table = [x.strip('\n') for x in islice(lines, start+2, stop)]
    return table

def _add_to_dict(dep_list):
    """
    Create a new dictionary and return it
    """
    dependency_dict = {}
    dependency_dict['name'] = dep_list[0]
    dependency_dict['git_link'] = dep_list[1]
    dependency_dict['version'] = dep_list[2]
    return dependency_dict

def get_dependency_info_json():
    """
    Compute and return tf-m dependency details in the
    following format:\n
    [
        {
        'name': 'repository name',
        'git_link': 'link to repository'
        'version': 'branch/tag'
        },
    ]
    """
    dependency_list_of_dict = []
    tmp_list = []
    dep_table = _get_dependency_grid_table(RST_FILE)
    parser = GridTableParser()
    parsed_dep_table = parser.parse(StringList(dep_table))
    for data_list in parsed_dep_table[2]:
        for data in data_list:
            tmp_list.append(data[3][0])
    for i in range(len(tmp_list)//3):
        dependency_list_of_dict.append(_add_to_dict(tmp_list[i*3:i*3+3]))

    return json.dumps(dependency_list_of_dict, indent=4,
                      separators=(',', ': '))

def get_args_parser():
    parser = argparse.ArgumentParser()
    parser.add_argument("-f", "--json-file",
                        default=None,
                        dest="json_file",
                        help="Absolute location of json output file")
    return parser

if __name__ == '__main__':
    args_parser = get_args_parser()
    options = args_parser.parse_args()
    if options.json_file is None:
        options.json_file = JSON_FILE
        print("Location of json output file is missing,", end='')
        print("Assuming %s" % options.json_file)
    
    try:
        with open(options.json_file, 'w') as jsonFile:
            jsonFile.write(get_dependency_info_json())
    except IOError:
        print("Unable to open file %s for writing" % options.json_file)
