#-------------------------------------------------------------------------------
# Copyright (c) 2024, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

import argparse
import sys
import os

sys.path.append(os.path.join(sys.path[0], 'modules'))
from c_struct import C_array

def add_cm_fields_to_parser(provisioning_config, parser, prefix=""):
    optional_fields = []
    optional_fields += [f.split(".", 1)[1] for f in provisioning_config.cm_layout.get_field_strings()]
    optional_fields = [f for f in optional_fields if "zero_count" not in f and "raw_data" not in f]

    for f in optional_fields:
        f_name = prefix + ":" + f if prefix else f
        if isinstance(provisioning_config.cm_layout.get_field(f), C_array):
            parser.add_argument("--{}_path".format(f_name), help="file to set {} from".format(f_name), metavar="path", required=False)
        else:
            parser.add_argument("--{}".format(f_name), help="value to set {} to".format(f_name), metavar="value", required=False)

if __name__ == "__main__":
    from rse_provisioning_message import create_blob_message_from_elf_and_key_files

    from c_struct import C_array
    from otp_config import OTP_config, parse_otp_config_from_args
    from provisioning_message_config import Provisioning_message_config, parse_provisioning_message_config_from_args
    from provisioning_config import Provisioning_config, parse_provisioning_config_from_args

    parser = argparse.ArgumentParser(allow_abbrev=False)

    otp_config = parse_otp_config_from_args(parser)
    provisioning_message_config = parse_provisioning_message_config_from_args(parser)
    provisioning_config = parse_provisioning_config_from_args(parser)

    add_cm_fields_to_parser(provisioning_config, parser)

    parser.add_argument("--bundle_output_file",    help="bundle output file", required=True)
    parser.add_argument("--tp_mode", help="TP mode to create bundle for", choices=["TCI", "PCI"], required=True)
    parser.add_argument("--provisioning_code_elf_file", help="provisioning code image elf file", required=True)

    parser.add_argument("--authentication_private_key_file", help="authentication ECDSA key file", required=False)
    parser.add_argument("--authentication_symmetric_key_file", help="authentication AES key file", required=False)
    parser.add_argument("--encryption_key_file", help="encryption key file", required=False)

    parser.add_argument("--otp_image_input_file",  help="OTP image input file", required=False)
    parser.add_argument("--otp_image_output_file", help="OTP image output file", required=False)

    args = parser.parse_args()

    if (args.otp_image_input_file):
        with open(args.otp_image_input_file, "rb") as f:
            otp_config.set_value_from_bytes(f.read())

    for f,v in vars(args).items():
        if v is None:
            continue

        try:
            if "_path" in f:
                print(f)
                f = f.replace("_path", "")
                with open(v, 'rb') as input_file:
                    v = input_file.read()

            print(f)
            provisioning_config.cm_layout.get_field(f).set_value(v)
            provisioning_config.cm_layout.get_field(f + "_size").set_value(len(v))
        except KeyError as e:
            print(e)
            continue

    dm_sets_dm_and_dynamic_area_size = hasattr(otp_config.config, "OTP_CONFIG_DM_SETS_DM_AND_DYNAMIC_AREA_SIZE")
    otp_config.set_cm_offsets_automatically(dm_sets_dm_and_dynamic_area_size)
    provisioning_config.set_area_infos_from_otp_config(otp_config, dm_sets_dm_and_dynamic_area_size)

    # if (args.otp_image_output_file):
    #     with open(args.otp_image_output_file, "wb") as f:
    #         f.write(otp_config_to_bytes(otp_config))

    print(provisioning_config.cm_layout)

    if args.tp_mode == "TCI":
        purpose = provisioning_message_config.purposes.RSE_PROVISIONING_MESSAGE_PURPOSE_TCI_CM_PROVISIONING
    else:
        purpose = provisioning_message_config.purposes.RSE_PROVISIONING_MESSAGE_PURPOSE_CM_PROVISIONING

    with open(args.bundle_output_file, "wb") as f:
        message = create_blob_message_from_elf_and_key_files(provisioning_message_config,
                                      purpose,
                                      args.provisioning_code_elf_file,
                                      provisioning_config.cm_layout.to_bytes(),
                                      False, True,
                                      args.authentication_private_key_file,
                                      args.authentication_symmetric_key_file,
                                      args.encryption_key_file)
        f.write(message)
