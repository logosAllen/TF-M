#-------------------------------------------------------------------------------
# Copyright (c) 2022, Arm Limited. All rights reserved.
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

import argparse
import logging
import os
import re

from kconfiglib import Kconfig
import menuconfig
import guiconfig

# NOTE: in_component_label is related with Kconfig menu prompt
in_component_label = "TF-M component configs"

def parse_args():
    parser = argparse.ArgumentParser(description=\
            "TF-M Kconfig tool. Using command \
            `python tfm_kconfig.py -k Kconfig -d config`.\
            These generated files are under output directory.")

    parser.add_argument(
        '-k', '--kconfig-file',
        dest = 'kconfig_file',
        required = True,
        help = 'The Top-level Kconfig file'
    )

    parser.add_argument(
        '-d', '--output_path',
        dest = 'output_path',
        required = True,
        help = 'The output file folder'
    )

    parser.add_argument(
        '-u', '--ui',
        dest = 'ui',
        required = False,
        default = None,
        choices = ['gui', 'tui'],
        help = 'Which config UI to display'
    )

    args = parser.parse_args()

    return args

def generate_cmake_file(dot_config_file, path):
    """
    Generate CMAKE configuration file.
    """
    fo = open(os.path.join(path, "tfm_config.cmake"), "w")
    in_component_options = False

    for line in open(dot_config_file, "r"):
        p = re.compile("CONFIG_([A-Za-z|_|0-9]*)").search(line)

        # Extract in_component_options configs
        if line.find('# ' + in_component_label) >= 0:
            in_component_options = True
            continue
        if line.find('end of ' + in_component_label) >= 0:
            in_component_options = False
            continue

        # Write configs with value
        if not in_component_options and p:
            name = p.group()
            pos = p.span()[0]
            type = "BOOL"

            if pos == 0:
                val = line.split("=")[1][:-1]
                if val == 'y':
                    val = "ON"
                else:
                    type = "STRING"
            else:
                val = "OFF"
            fo.write("set({:<45} {:<15} CACHE {:<6} \"\")\n".format(name, val, type))

    logging.info("Kconfig configs saved to '{}/tfm_config.cmake'".format(path))
    fo.close()

def generate_header_file(dot_config_file, path):
    """
    Generate configurations to header file.
    """
    in_component_options, menu_start = False, False
    fo = open(os.path.join(path, "config_tfm.h"), "w")

    for line in open(dot_config_file, "r"):
        p = re.compile("CONFIG_([A-Za-z|_|0-9]*)").search(line)

        # Extract in_component_options configs
        if line.find('# ' + in_component_label) >= 0:
            fo.write("/*\n * {}\n */\n".format(in_component_label))
            in_component_options = True
            continue
        if line.find('end of ' + in_component_label) >= 0:
            in_component_options =False
            continue

        # Extract menu prompt
        if line == "#\n":
            menu_start = True
            continue
        if in_component_options and menu_start and not p and line != "\n" and line.find("end of") < 0:
            # Write the infomation of module into header file.
            fo.write("\n/* {} */\n".format(line[2:-1]))
            menu_start = False
            continue

        # Write configs with value
        if in_component_options and p:
            name = p.group()
            pos = p.span()[0]

            if pos == 0:
                val = line.split("=")[1][:-1]
                if val == 'y':
                    val = "1"
            else:
                val = "0"
            fo.write("#define {:<45} {}\n".format(name, val))

    logging.info("{} saved to '{}/config_tfm.h'".format(in_component_label, path))
    fo.close()

if __name__ == '__main__':
    logging.basicConfig(format='[%(filename)s]%(levelname)s: %(message)s', level = logging.INFO)

    args = parse_args()

    if not os.path.exists(args.output_path):
        os.mkdir(args.output_path)

    dot_config_file = os.path.join(args.output_path, ".config")

    # Load Kconfig files
    tfm_kconfig = Kconfig(args.kconfig_file)

    # Load .config which contains the previous configurations
    if os.path.exists(dot_config_file):
        tfm_kconfig.load_config(dot_config_file)

    # Ui options
    if args.ui == 'tui':
        menuconfig.menuconfig(tfm_kconfig)
    elif args.ui == 'gui':
        guiconfig.guiconfig(tfm_kconfig)

    # Generate out put files
    tfm_kconfig.write_config(dot_config_file)
    generate_cmake_file(dot_config_file, args.output_path)
    generate_header_file(dot_config_file, args.output_path)
