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


sys.path.append(os.path.join(sys.path[0],'..'))
from rse_provisioning_message import create_blob_message_from_elf_and_key_files, message_purpose

from otp_config import OTP_config, parse_otp_config_from_args
from control_message_config import Control_message_config, parse_control_message_config_from_args
from provisioning_config import Provisioning_config, parse_provisioning_config_from_args

def add_otp_fields_to_argparse(provisioning_config, parser):

    optional_fields = []
    optional_fields += [f.split(".", 1)[1] for f in provisioning_config.cm_layout.get_field_strings()]
    optional_fields = [f for f in optional_fields if "zero_count" not in f]

    for f in optional_fields:
        if re.search(r"_[0-9]+$", f):
            parser.add_argument("--{}_path".format(f), help="file to set {} from".format(f), metavar="path", required=False)
        else:
            parser.add_argument("--{}".format(f), help="value to set {} to".format(f), metavar="value", required=False)

def calculate_region_offsets(otp_config, cm_layout, dm_sets_dm_and_dynamic_area_size):
    offset_counter = 0

    offset_counter += otp_config.header.get_size()

    otp_config.header.cm_area_info.offset.set_value(offset_counter)
    otp_config.header.cm_area_info.size.set_value(otp_config.cm.get_size())

    offset_counter += otp_config.cm.get_size()
    otp_config.header.bl1_2_area_info.offset.set_value(offset_counter)
    otp_config.header.bl1_2_area_info.size.set_value(otp_config.bl1_2.get_size())

    cm_layout.cm.set_value_from_bytes(otp_config.cm.to_bytes())

    cm_layout.cm_area_info.set_value_from_bytes(otp_config.header.cm_area_info.to_bytes())
    cm_layout.bl1_2_area_info.set_value_from_bytes(otp_config.header.bl1_2_area_info.to_bytes())

    if dm_sets_dm_and_dynamic_area_size:
        otp_config.dm_area_info.set_value_from_bytes(otp_config.header.dm_area_info.to_bytes())
        otp_config.dynamic_area_info.set_value_from_bytes(otp_config.header.dynamic_area_info.to_bytes())

parser = argparse.ArgumentParser(allow_abbrev=False)

otp_config = parse_otp_config_from_args(parser)
control_message_config = parse_control_message_config_from_args(parser)
provisioning_config = parse_provisioning_config_from_args(parser)

parser.add_argument("--bundle_signing_key",    help="key to sign bundle with", required=True)
parser.add_argument("--bundle_output_file",    help="bundle output file", required=True)

parser.add_argument("--otp_image_input_file",  help="OTP image input file", required=False)
parser.add_argument("--otp_image_output_file", help="OTP image output file", required=False)

parser.add_argument("--provisioning_code_elf_file", help="provisioning code image elf file", required=True)

parser.add_argument("--authentication_private_key_file", help="authentication ECDSA key file", required=False)
parser.add_argument("--authentication_symmetric_key_file", help="authentication AES key file", required=False)
parser.add_argument("--encryption_key_file", help="encryption key file", required=True)

add_otp_fields_to_argparse(provisioning_config, parser)

args = parser.parse_args()

if (args.otp_image_input_file):
    with open(args.otp_image_input_file, "rb") as f:
        otp_config.set_value_from_bytes(f.read())

for f,v in vars(args).items():
    try:
        if not v:
            continue
        struct_name, field_name = f.split(".", 1)

        if "_path" in f:
            field_name = field_name.replace("_path", "")
            with open(v, 'rb') as input_file:
                v = input_file.read()

        getattr(otp_config, struct_name).get_field(field_name).set_value(v)
    except ValueError:
        continue

dm_sets_dm_and_dynamic_area_size = hasattr(otp_config.config, "OTP_CONFIG_DM_SETS_DM_AND_DYNAMIC_AREA_SIZE")
calculate_region_offsets(otp_config, provisioning_config.cm_layout, dm_sets_dm_and_dynamic_area_size)

if (args.otp_image_output_file):
    with open(args.otp_image_output_file, "wb") as f:
        f.write(otp_config_to_bytes(otp_config))


print(provisioning_config.cm_layout)

with open(args.bundle_output_file, "wb") as f:
    message = create_blob_message_from_elf_and_key_files(
                                  message_purpose.RSE_PROVISIONING_MESSAGE_PURPOSE_CM_PROVISIONING,
                                  args.provisioning_code_elf_file,
                                  provisioning_config.cm_layout.to_bytes(),
                                  args.authentication_private_key_file,
                                  args.authentication_symmetric_key_file,
                                  args.encryption_key_file)
    f.write(message)
