#-------------------------------------------------------------------------------
# Copyright (c) 2018-2019, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------
import json
import docutils
from docutils.parsers.rst.tableparser import GridTableParser
from docutils.statemachine import StringList
from itertools import islice
import os

ROOT = os.path.join(os.path.dirname(os.path.realpath(__file__)), os.pardir)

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
    dep_list = []
    doc_file = os.path.join(ROOT, 'docs/user_guides/tfm_build_instruction.rst')
    dep_table = _get_dependency_grid_table(doc_file)
    parser = GridTableParser()
    parsed_dep_table = parser.parse(StringList(dep_table))
    for data_list in parsed_dep_table[2]:
        for data in data_list:
            dep_list.append(data[3][0])
    for i in range(len(dep_list)//3):
        dependency_list_of_dict.append(_add_to_dict(dep_list[i*3:i*3+3]))

    return json.dumps(dependency_list_of_dict, indent=4,
                      separators=(',', ': '))

if __name__ == '__main__':
    with open(os.path.join(ROOT, 'tfm_dependency_info.json'), 'w') as jsonFile:
        jsonFile.write(get_dependency_info_json())
