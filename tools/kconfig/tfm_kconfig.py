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
            "TF-M Kconfig tool generates CMake configurations and header file \
             component configurations. Terminal UI and GUI can help quickly \
             configurate TF-M build options.")

    parser.add_argument(
        '-k', '--kconfig-file',
        dest = 'kconfig_file',
        required = True,
        help = 'The Top-level Kconfig file'
    )

    parser.add_argument(
        '-o', '--output_path',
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

def generate_file(dot_config_file, path):
    """
    The .config file is the generated result from Kconfig files. It contains
    the set and un-set configs and their values.

    TF-M split the configs to normal ones and component ones. The former will be
    written into Cmake file. The latter are all under a menu which has the
    prompt contains in_component_label. These configs will be written into
    header file.
    """
    in_component_options, menu_start = False, False
    _regex_set = "CONFIG_(?P<name>[A-Za-z|_|0-9]*)=(?P<val>\S+)"
    _regex_unset = "# CONFIG_(?P<name>[A-Za-z|_|0-9]*) is not set"

    with open(os.path.join(path, "tfm_config.h"), "w") as f_header:
        with open(os.path.join(path, "tfm_kconfig.cmake"), "w") as f_cmake:

            for line in open(dot_config_file, "r"):
                """
                Extract in_component_options flag from start line and end line
                which has the in_component_label.
                """
                if line.startswith('# ' + in_component_label):
                    in_component_options = True
                    continue
                if line.startswith('end of ' + in_component_label):
                    in_component_options =False
                    continue

                """
                Extract the menu prompt. It forms like:
                    ...
                    #
                    # FOO Module
                    #
                    ...
                Here get the text "FOO Module", and write it as comment in
                output files.
                """
                if line == "#\n" and not menu_start:
                    menu_start = True
                    continue
                if line == "#\n" and menu_start:
                    menu_start = False
                    continue
                if menu_start:
                    if not in_component_options:
                        f_cmake.write("\n# {}\n".format(line[2:-1]))
                    else:
                        f_header.write("\n/* {} */\n".format(line[2:-1]))
                    continue

                """
                Parse dot_config text by regular expression and get the config's
                name, value and type. Then write the result into CMake and
                header files.

                CONFIG_FOO=y
                    - CMake:  set(FOO ON CACHE BOOL "")
                    - Header: #define FOO 1
                CONFIG_FOO="foo"
                    - CMake:  set(FOO "foo" CACHE STRING "")
                    - Header: #define FOO "foo"
                # CONFIG_FOO is not set
                    - CMake:  set(FOO OFF CACHE BOOL "")
                    - Header: #define FOO 0
                """
                name, cmake_type, cmake_val, header_val = "", "BOOL", "", ""

                # Search the configs set by Kconfig
                regex = re.compile(_regex_set).search(line)
                if regex:
                    name = regex.groupdict()['name']
                    val = regex.groupdict()['val']
                    if val == 'y':
                        cmake_val = "ON"
                        header_val = "1"
                    else:
                        cmake_type = "STRING"
                        header_val = val

                # Search the not-set configs
                regex = re.compile(_regex_unset).search(line)
                if regex:
                    name = regex.groupdict()['name']
                    cmake_val, header_val = "OFF", "0"

                # Write the result into cmake and header files.
                if name:
                    if not in_component_options:
                        f_cmake.write("set({:<45} {:<15} CACHE {:<6} \"\")\n".
                                      format(name, cmake_val, cmake_type))
                    else:
                        f_header.write("#define {:<45} {}\n".
                                       format(name, header_val))

        f_cmake.close()
        logging.info("Kconfig configs saved to '{}/tfm_kconfig.cmake'".
                     format(path))

    f_header.close()
    logging.info("{} saved to '{}/tfm_config.h'".
                 format(in_component_label, path))

if __name__ == '__main__':
    logging.basicConfig(format='[%(filename)s]%(levelname)s: %(message)s', level = logging.INFO)

    args = parse_args()

    if not os.path.exists(args.output_path):
        os.mkdir(args.output_path)

    dot_config_file = ".config"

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
    generate_file(dot_config_file, args.output_path)
