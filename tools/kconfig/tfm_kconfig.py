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
            "TF-M Kconfig tool generates CMake configurations, header file \
             component configurations and .config. Terminal UI and GUI can \
             help quickly configurate TF-M build options.")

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

        # Extract in_component_options configs
        if '# ' + in_component_label in line:
            in_component_options = True
            continue
        if 'end of ' + in_component_label in line:
            in_component_options = False
            continue

        # Write configs with value
        if not in_component_options:
            name, val, type = "", "", "BOOL"
            p = re.compile("CONFIG_(?P<name>[A-Za-z|_|0-9]*)=(?P<val>\S+)").search(line)
            if p:
                name, val = p.groupdict()['name'], p.groupdict()['val']
                if val == 'y':
                    val = "ON"
                else:
                    type = "STRING"
            p = re.compile("# CONFIG_(?P<name>[A-Za-z|_|0-9]*) is not set").search(line)
            if p:
                name, val = p.groupdict()['name'], "OFF"
            if name:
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

        # Extract in_component_options configs
        if '# ' + in_component_label in line:
            fo.write("/*\n * {}\n */\n".format(in_component_label))
            in_component_options = True
            continue
        if 'end of ' + in_component_label in line:
            in_component_options =False
            continue

        # Extract menu prompt
        if line == "#\n":
            menu_start = True
            continue
        if in_component_options and menu_start and len(line) > 1 and \
                "CONFIG_" not in line and "end of" not in line:
            # Write the information of module into header file.
            fo.write("\n/* {} */\n".format(line[2:-1]))
            menu_start = False
            continue

        # Write configs with value
        if in_component_options:
            name, val = "", ""
            p = re.compile("CONFIG_(?P<name>[A-Za-z|_|0-9]*)=(?P<val>\S+)").search(line)
            if p:
                name, val = p.groupdict()['name'], p.groupdict()['val']
                if val == 'y':
                    val = "1"
            p = re.compile("# CONFIG_(?P<name>[A-Za-z|_|0-9]*) is not set").search(line)
            if p:
                name, val = p.groupdict()['name'], "0"
            if name:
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
