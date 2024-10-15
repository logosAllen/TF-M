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
parser.add_argument("--kmaster_file", help="KMASTER (input) in raw binary form", required=True)
parser.add_argument("--key_owner", choices=["CM", "DM"], help="Owner of master key to derive", required=True)

parser.add_argument("--soc_id_file", help="SOC ID used in context (input) file", required=False)

parser.add_argument("--kprov_file", help="KPROV (output) file", required=True)

args = parser.parse_args()

with open(args.kmaster_file, "rb") as f:
    kmaster = f.read()

if args.soc_id_file:
    with open(args.soc_id_file, "rb") as f:
        soc_id = f.read()
else:
    soc_id = bytes(0)

context = soc_id

if (args.kprov_file):
    with open(args.kprov_file, "wb") as f:
        kprov = derive_symmetric_key(kmaster, context, "KPROV_" + args.key_owner, 32)
        f.write(kprov)
