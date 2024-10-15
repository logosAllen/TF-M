import c_struct
import c_macro
import c_include
import pickle
import sys
from arg_pre_parser import pre_parse_args

def parse_provisioning_config_from_args(parser):
    provisioning_config_file_path = pre_parse_args("--provisioning_config_file",
                                                   "Path to provisioning config file",
                                                   parser)
    return Provisioning_config.from_config_file(provisioning_config_file_path)

class Provisioning_config:
    def __init__(self, cm, dm, config):
        self.cm_layout = cm
        self.dm_layout = dm
        self.config = config
        self.config._definitions = {k:v for k,v in self.config._definitions.items() if not callable(v)}
        self.config.__dict__ = {k:v for k,v in self.config.__dict__.items() if not callable(v)}

    @staticmethod
    def from_h_file(h_file_path, includes, defines):
        region_names = ['cm', 'dm']

        make_region = lambda x: c_struct.C_struct.from_h_file(h_file_path,
                                                              "rse_{}_provisioning_values_t".format(x),
                                                              includes, defines)
        regions = [make_region(x) for x in region_names]
        config = c_macro.C_macro.from_h_file(h_file_path, includes, defines)

        return Provisioning_config(*regions, config)

    @staticmethod
    def from_config_file(file_path):
        with open(file_path, "rb") as f:
            return pickle.load(f)

    def to_config_file(self, file_path):
        with open(file_path, "wb") as f:
            pickle.dump(self, f)

    def set_area_infos_from_otp_config(self, otp_config, dm_sets_dm_and_dynamic_area_size):
        if otp_config.header.cm_area_info.offset.get_value() != 0:
            self.cm_layout.cm_area_info.set_value_from_bytes(otp_config.header.cm_area_info.to_bytes())

        if otp_config.header.bl1_2_area_info.offset.get_value() != 0:
            self.cm_layout.bl1_2_area_info.set_value_from_bytes(otp_config.header.bl1_2_area_info.to_bytes())

        if otp_config.header.dm_area_info.offset.get_value() != 0:
            if not dm_sets_dm_and_dynamic_area_size:
                self.cm_layout.dm_area_info.set_value_from_bytes(otp_config.header.dm_area_info.to_bytes())
            if dm_sets_dm_and_dynamic_area_size:
                self.dm_layout.dm_area_info.set_value_from_bytes(otp_config.header.dm_area_info.to_bytes())

        if otp_config.header.dynamic_area_info.offset.get_value() != 0:
            if not dm_sets_dm_and_dynamic_area_size:
                self.cm_layout.dynamic_area_info.set_value_from_bytes(otp_config.header.dynamic_area_info.to_bytes())
            if dm_sets_dm_and_dynamic_area_size:
                self.dm_layout.dynamic_area_info.set_value_from_bytes(otp_config.header.dynamic_area_info.to_bytes())


if __name__ == "__main__":
    import argparse
    import c_include

    parser = argparse.ArgumentParser(allow_abbrev=False)
    parser.add_argument("--rse_provisioning_layout_h_file", help="path to rse_provisioning_layout.h", required=True)
    parser.add_argument("--compile_commands_file", help="path to compile_commands.json", required=True)
    parser.add_argument("--otp_lcm_c_file", help="path to otp_lcm.c", required=True)
    parser.add_argument("--provisioning_config_output_file", help="file to output provisioning config to", required=True)
    args = parser.parse_args()

    includes = c_include.get_includes(args.compile_commands_file, args.otp_lcm_c_file)
    defines = c_include.get_defines(args.compile_commands_file, args.otp_lcm_c_file)

    provisioning_config = Provisioning_config.from_h_file(args.rse_provisioning_layout_h_file, includes, defines)

    provisioning_config.to_config_file(args.provisioning_config_output_file)
