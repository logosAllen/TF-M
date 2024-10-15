#-------------------------------------------------------------------------------
# Copyright (c) 2024, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

import argparse
import sys
import os
import re


sys.path.append(os.path.join(sys.path[0], 'modules'))
from rse_provisioning_message import create_blob_message_from_elf_and_key_files

from create_cm_provisioning_bundle import add_cm_fields_to_parser
from create_dm_provisioning_bundle import add_dm_fields_to_parser

from c_struct import C_array
from otp_config import OTP_config, parse_otp_config_from_args
from provisioning_message_config import Provisioning_message_config, parse_provisioning_message_config_from_args
from provisioning_config import Provisioning_config, parse_provisioning_config_from_args

parser = argparse.ArgumentParser(allow_abbrev=False)

otp_config = parse_otp_config_from_args(parser)
provisioning_message_config = parse_provisioning_message_config_from_args(parser)
provisioning_config = parse_provisioning_config_from_args(parser)

add_cm_fields_to_parser(provisioning_config, parser, "cm")
add_dm_fields_to_parser(provisioning_config, parser, "dm")

parser.add_argument("--bundle_output_file", help="bundle output file", required=True)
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
        if not v:
            continue

        if ":" not in f:
            continue

        struct_name, f = f.split(":", 1)

        try:
            if "_path" in f:
                f = f.replace("_path", "")
                with open(v, 'rb') as input_file:
                    v = input_file.read()

            getattr(provisioning_config, "{}_layout".format(struct_name)).get_field(f).set_value(v)
            getattr(provisioning_config, "{}_layout".format(struct_name)).get_field(f + "_size").set_value(len(v))
        except KeyError:
            continue

dm_sets_dm_and_dynamic_area_size = hasattr(otp_config.config, "OTP_CONFIG_DM_SETS_DM_AND_DYNAMIC_AREA_SIZE")
otp_config.set_cm_offsets_automatically(dm_sets_dm_and_dynamic_area_size)
otp_config.set_dm_offsets_automatically()
provisioning_config.set_area_infos_from_otp_config(otp_config, dm_sets_dm_and_dynamic_area_size)

if (args.otp_image_output_file):
    with open(args.otp_image_output_file, "wb") as f:
        f.write(otp_config_to_bytes(otp_config))

print(provisioning_config.cm_layout)
print(provisioning_config.dm_layout)

if args.tp_mode == "TCI":
    purpose = provisioning_message_config.purposes.RSE_PROVISIONING_MESSAGE_PURPOSE_TCI_COMBINED_PROVISIONING
else:
    purpose = provisioning_message_config.purposes.RSE_PROVISIONING_MESSAGE_PURPOSE_COMBINED_PROVISIONING

with open(args.bundle_output_file, "wb") as f:
    message = create_blob_message_from_elf_and_key_files(provisioning_message_config,
                                  purpose,
                                  args.provisioning_code_elf_file,
                                  provisioning_config.cm_layout.to_bytes() + provisioning_config.dm_layout.to_bytes(),
                                  False, True,
                                  args.authentication_private_key_file,
                                  args.authentication_symmetric_key_file,
                                  args.encryption_key_file)
    f.write(message)
