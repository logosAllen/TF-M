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
from shutil import copy2
from glob import glob
from tfm_cmake_defaults import *
from subprocess import call

# Render Doxygen documentation
render_cmake_file(cmake_overrides, dox_in_file, dox_out_file)
call(["doxygen", dox_out_file])

doc_files = []

# Recursively list all files with extensions and add them
for ext in [".rst", ".md", ".txt", ".png", ".jpg"]:
    doc_files.extend([f for f in glob(os.path.join(tfm_root, "**/*%s" % ext),
                      recursive=True)])

# Do not add files from this folder
doc_files = filter(lambda x: read_the_doc_root not in x, doc_files)

for df in list(doc_files):

    # Set the target filename to be cwd + relative to root path of origin
    target_f = df.replace(tfm_root, "").lstrip("/")
    target_f = os.path.join(os.getcwd(), target_f)
    # Create path for file (nested) without exception if exists
    os.makedirs(os.path.dirname(target_f), exist_ok=True)

    # Copy the file to new location
    print("Copying %s %s -> %s" % (df, " " * (90 - len(df)), target_f))
    copy2(df, target_f)

# Copy the index from docs directory and strip the CMAKE variable references
render_cmake_file(cmake_overrides, index_in_file, index_out_file)

# Render the conf_py file
render_cmake_file(cmake_overrides, conf_in_file, conf_out_file)
