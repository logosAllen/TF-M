# -*- coding: utf-8 -*-
#-------------------------------------------------------------------------------
# Copyright (c) 2019, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#------------------------------------------------------------------------------#

# Interface module for alligning project's Sphinx Compatibility with
# readthedocs service

#
# This file is mimicing the behavior of tf-m/cmake/SphinxCopyDoc.cmake
# which when triggered by CMAKE collects all documents in a intermediate
# location before calling sphinx-build.

# It can be triggered by simply importing the module will should produce a
# an identical output, while retaining standard Sphinx behavior.


import os
import re
from subprocess import check_output

# Set paths for different components of the project
read_the_doc_root = os.path.dirname(os.path.abspath(__file__))
tfm_root = os.path.dirname(read_the_doc_root)

# Documentation base path
doc_root = os.path.join(tfm_root, "docs")

# Doxygen configuration path
dox_root = os.path.join(tfm_root, "doxygen")

# Input files ( Files containing CMAKE variables )
dox_in_file = os.path.join(dox_root, "Doxyfile.in")
conf_in_file = os.path.join(doc_root, "conf.py.in")
index_in_file = os.path.join(doc_root, "index.rst.in")

# Output files ( After CMAKE variables have been evaluated )
dox_out_file = os.path.join(dox_root, "DoxyfileCfg.in")
conf_out_file = os.path.join(read_the_doc_root, "conf_rendered.py")
index_out_file = os.path.join(read_the_doc_root, "index.rst")

# Assume a default plantum location
ubuntu_plantum_loc = "/usr/share/plantuml/plantuml.jar"

# Detect the java interpreter location
try:
    java_binary = check_output(["which", "java"]).decode('UTF-8').strip()
except Exception as E:
    java_binary = ""

# Try retrieving project versions from tag
try:
    tfm_ver_shrt = check_output(["git",
                                 "describe",
                                 "--abbrev=0"]).decode('UTF-8').strip()
    tfm_ver_full = check_output(["git",
                                 "describe",
                                 "--abbrev=3"]).decode('UTF-8').strip()
except Exception as E:
    tfm_ver_shrt = "v1.0.0-Beta"
    tfm_ver_full = "Version 1.0.0-Beta"

cmake_overrides = {"TFM_ROOT_DIR": tfm_root,
                   "DOT_PATH": "",
                   "PLANTUML_JAR_PATH": ubuntu_plantum_loc if
                   os.path.isfile(ubuntu_plantum_loc) else "",
                   "DOXYCFG_OUTPUT_PATH": os.path.join(read_the_doc_root,
                                                       "documents"),
                   "DOXYCFG_ECLIPSE_DOCID": "org.arm.tf-m-refman",
                   "DOXYCFG_TFM_VERSION": tfm_ver_shrt,
                   "ACCEPTED_DD_LIST": "",
                   "DRAFT_DD_LIST": "",
                   "REJECTED_DD_LIST": "",
                   "SPHINXCFG_TFM_VERSION": tfm_ver_shrt,
                   "SPHINXCFG_TFM_VERSION_FULL": tfm_ver_full,
                   "Java_JAVA_EXECUTABLE": java_binary
                   }


def render_cmake_file(config_map, in_file, out_file):
    """ Read an input file containing CMAKE variables and try to
    render them based on a configuration map. Variables not listed
    on the map will be cleared """

    # Read the input file
    with open(in_file, "r") as F:
        _data = F.read()

    # Render all config entires included in the map
    for k, v in config_map.items():
        _data = re.sub(r'@%s@' % k, v, _data)

    # Set all remaining entries to blank
    _data = re.sub(r'@[A-Z\_]+@', "", _data)

    # Create output file
    with open(out_file, "w") as F:
        F.write(_data)
