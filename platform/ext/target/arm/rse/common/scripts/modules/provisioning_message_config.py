import c_struct
import c_macro
import c_include
import pickle
import sys
from enum import Enum
from arg_pre_parser import pre_parse_args

def parse_provisioning_message_config_from_args(parser):
    provisioning_message_config_file_path = pre_parse_args("--provisioning_message_config_file",
                                                      "Path to provisioning_message config file",
                                                      parser)
    return Provisioning_message_config.from_config_file(provisioning_message_config_file_path)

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

if __name__ == "__main__":
    import argparse
    import c_include

    parser = argparse.ArgumentParser(allow_abbrev=False)
    parser.add_argument("--rse_provisioning_message_h_file", help="path to rse_provisioning_message.h", required=True)
    parser.add_argument("--compile_commands_file", help="path to compile_commands.json", required=True)
    parser.add_argument("--otp_lcm_c_file", help="path to otp_lcm.c", required=True)
    parser.add_argument("--provisioning_message_config_output_file", help="file to output provisioning message config to", required=True)
    args = parser.parse_args()

    includes = c_include.get_includes(args.compile_commands_file, args.otp_lcm_c_file)
    defines = c_include.get_defines(args.compile_commands_file, args.otp_lcm_c_file)

    provisioning_message_config = Provisioning_message_config.from_h_file(args.rse_provisioning_message_h_file,
                                                                includes, defines)

    provisioning_message_config.to_config_file(args.provisioning_message_config_output_file)
