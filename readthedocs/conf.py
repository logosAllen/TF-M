# -*- coding: utf-8 -*-
#-------------------------------------------------------------------------------
# Copyright (c) 2019, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------#

# Configuration file override for the Sphinx documentation builder.
#
# This file is used when Sphinx build is  invoked directly at this level.
# It will trigger a copy-files operation, invoke doxygen and render a conf.py
# configuration using detected and default parameters for paths and version.

import os
import sys
sys.path.insert(0, os.path.abspath('./'))
# Trigger the copy operation logic
import tfm_copy_files

# Import the rendered configuration into global scope
from conf_rendered import *
