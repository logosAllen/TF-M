#-------------------------------------------------------------------------------
# Copyright (c) 2022, Arm Limited. All rights reserved.
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

import argparse
import logging
import os

from kconfiglib import Kconfig
import menuconfig
import guiconfig

def parse_args():
    parser = argparse.ArgumentParser()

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
        help = 'The output file path'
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
    advanced = False

    for line in open(dot_config_file, "r"):
        # Skip advanced configurations
        if line.find('# ' + header_file_label) >= 0:
            advanced = True
        if line.find('end of ' + header_file_label) >= 0:
            advanced =False
            continue

        if not advanced and len(line) > 1 and line.find('#') != 0:
            prefix = line.split("=")[0].replace("CONFIG_", "set(", 1)
            suffix = line.split("=")[1][:-1]

            if suffix == "y":
                suffix = " {:<15} CACHE BOOL   \"\")".format("ON")
            else:
                suffix = " {:<15} CACHE STRING \"\")".format(suffix)

            fo.write("{:<45}".format(prefix) + suffix + '\n')

    logging.info("Kconfig configs saved to '{}/tfm_config.cmake'".format(path))
    fo.close()

def generate_header_file(dot_config_file, path):
    """
    Generate configurations to header file.
    """
    advanced, menu_start = False, False
    fo = open(os.path.join(path, "config_tfm.h"), "w")

    for line in open(dot_config_file, "r"):

        # Extract advanced configs
        if line.find('# ' + header_file_label) >= 0:
            fo.write("/*\n * {}\n */\n".format(header_file_label))
            advanced = True
            continue
        if line.find('end of ' + header_file_label) >= 0:
            advanced =False

        # Extract menu prompt
        if line == "#\n":
            menu_start = True
            continue
        if advanced and menu_start and len(line) > 1 and \
                line.find("CONFIG_") < 0 and line.find("end of") < 0:
            fo.write("\n/* {} */\n".format(line[2:-1]))
            menu_start = False
            continue

        # Write configs with value
        if advanced and len(line) > 1 and line.find('#') != 0:
            prefix = line.split("=")[0].replace("CONFIG_", "#define ", 1)
            suffix = line.split("=")[1][:-1]

            suffix = "1" if suffix == "y" else suffix
            fo.write("{:<45}".format(prefix) + suffix + '\n')

        # Write unset configs
        if advanced and line.find('is not set') >= 0:
            prefix = line.split(" ")[1].replace("CONFIG_", "#define ", 1)
            fo.write("{:<45}".format(prefix) + "0" + '\n')

    logging.info("{} saved to '{}/config_tfm.h'".format(header_file_label, path))
    fo.close()

if __name__ == '__main__':
    logging.basicConfig(format='[%(filename)s]%(levelname)s: %(message)s', level = logging.INFO)
    global header_file_label

    # NOTE: header_file_label is related with Kconfig menu prompt
    header_file_label = "TF-M component configs"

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
