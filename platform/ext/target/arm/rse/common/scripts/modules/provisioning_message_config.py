#!/usr/bin/env python3
#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

import c_struct
import c_macro
import c_include
import pickle
import sys
from enum import Enum
import arg_utils

import sign_then_encrypt_data
import argparse

import logging
logger = logging.getLogger("TF-M")

def add_arguments(parser : argparse.ArgumentParser,
                  prefix : str = "",
                  required : bool = True,
                  ) -> None:
    provisioning_message_config = arg_utils.pre_parse_args(parser, "provisioning_message_config",
                                                                    help="Path to provisioning message_config file",
                                                                    type=Provisioning_message_config.from_config_file)
    arg_utils.add_prefixed_argument(parser, "soc_id", prefix,
                                            help="ID of SOC to use for personalization",
                                            type=arg_utils.arg_type_bytes, required=False)

    arg_utils.add_prefixed_argument(parser, "version", prefix,
                                            help="Version of provisioning blob",
                                            type=int, required=required)

    arg_utils.add_prefixed_argument(parser, "encrypt_code_and_data", prefix,
                                            help="Whether to encrypt blob code and data",
                                            type=arg_utils.arg_type_bool, required=False, default = False)

    arg_utils.add_prefixed_argument(parser, "encrypt_secret_values", prefix,
                                            help="Whether to encrypt blob secret values",
                                            type=arg_utils.arg_type_bool, required=False, default = True)

    sign_then_encrypt_data.add_arguments(parser, prefix)

    return provisioning_message_config

def parse_args(args : argparse.Namespace,
               prefix : str = "",
               ) -> dict:
    out = {}

    if "provisioning_message_config" not in out.keys():
        out = arg_utils.parse_args_automatically(args, ["provisioning_message_config"], prefix)

    out |= arg_utils.parse_args_automatically(args, ["soc_id", "version",
                                                     "encrypt_code_and_data",
                                                     "encrypt_secret_values"], prefix)

    out |= {
        "sign_and_encrypt_kwargs" : sign_then_encrypt_data.parse_args(args, prefix),
    }

    return out

class Provisioning_message_config:
    def __init__(self, message, purposes, types, config):
        self.message = message
        self.purposes = purposes
        self.types = types
        self.config = config
        self.config._definitions = {k:v for k,v in self.config._definitions.items() if not callable(v)}
        self.config.__dict__ = {k:v for k,v in self.config.__dict__.items() if not callable(v)}

    @staticmethod
    def from_h_file(h_file_path, includes, defines):
        message = c_struct.C_struct.from_h_file(h_file_path,
                                                'rse_provisioning_message_t',
                                                includes, defines)

        purposes = c_struct.C_enum.from_h_file(h_file_path,
                                               'rse_provisioning_blob_purpose_t',
                                               includes, defines)

        types = c_struct.C_enum.from_h_file(h_file_path,
                                            'rse_provisioning_message_type_t',
                                            includes, defines)

        config = c_macro.C_macro.from_h_file(h_file_path, includes, defines)

        return Provisioning_message_config(message, purposes, types, config)

    @staticmethod
    def from_config_file(file_path):
        with open(file_path, "rb") as f:
            return pickle.load(f)

    def to_config_file(self, file_path):
        with open(file_path, "wb") as f:
            pickle.dump(self, f)

script_description = """
This script takes an instance of rse_provisioning_message.h, and a set of
definitions (extracted from compile_commands.json), and creates a config file
which corresponds to the layout of the RSE provisioning blob, cert, and plain
data messages, which can then be used to create binary provisioning messages, or
to allow other scripts to access the provisioning message configuration options.
"""
if __name__ == "__main__":
    import argparse
    import c_include

    parser = argparse.ArgumentParser(allow_abbrev=False)
    parser.add_argument("--rse_provisioning_message_h_file", help="path to rse_provisioning_message.h", required=True)
    parser.add_argument("--compile_commands_file", help="path to compile_commands.json", required=True)
    parser.add_argument("--provisioning_message_config_output_file", help="file to output provisioning message config to", required=True)
    parser.add_argument("--log_level", help="log level", required=False, default="ERROR", choices=logging._levelToName.values())

    args = parser.parse_args()
    logger.setLevel(args.log_level)

    includes = c_include.get_includes(args.compile_commands_file, "otp_lcm.c")
    defines = c_include.get_defines(args.compile_commands_file, "otp_lcm.c")

    provisioning_message_config = Provisioning_message_config.from_h_file(args.rse_provisioning_message_h_file,
                                                                includes, defines)

    provisioning_message_config.to_config_file(args.provisioning_message_config_output_file)
