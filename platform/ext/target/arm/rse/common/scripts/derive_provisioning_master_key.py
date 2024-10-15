#!/usr/bin/env python3
#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

import argparse

import os
import sys
sys.path.append(os.path.join(sys.path[0], 'modules'))

from key_derivation import derive_symmetric_key

parser = argparse.ArgumentParser(allow_abbrev=False)
parser.add_argument("--krtl_file", help="KRTL (input) in raw binary form", required=True)
parser.add_argument("--key_owner", choices=["CM", "DM"], help="Owner of master key to derive", required=True)

parser.add_argument("--root_ca_hash_file", help="Root CA hash used in context (input) file", required=True)
parser.add_argument("--batch_id", type=int, help="hardware batch ID used in context", required=False)

parser.add_argument("--kmaster_file", help="KMASTER (output) file", required=True)

args = parser.parse_args()

with open(args.krtl_file, "rb") as f:
    krtl = f.read()

with open(args.root_ca_hash_file, "rb") as f:
    root_ca_hash = f.read()

if args.batch_id:
    batch_id = args.batch_id
else:
    batch_id = 0

batch_id = batch_id.to_bytes(4, 'little')

context = root_ca_hash + batch_id
context = bytes(0)

if (args.kmaster_file):
    with open(args.kmaster_file, "wb") as f:
        kmaster = derive_symmetric_key(krtl, context, "KMASTER_" + args.key_owner, 32)
        f.write(kmaster)
