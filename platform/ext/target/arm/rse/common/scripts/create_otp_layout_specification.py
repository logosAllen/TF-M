import argparse
import sys
import os
import re


sys.path.append(os.path.join(sys.path[0], 'modules'))

from otp_config import OTP_config, parse_otp_config_from_args

parser = argparse.ArgumentParser(allow_abbrev=False)
otp_config = parse_otp_config_from_args(parser)

otp_config.set_cm_offsets_automatically(False);
otp_config.set_dm_offsets_automatically();

offset_counter = 0
for f in otp_config.header.get_field_strings():
    if "raw_data" in f:
        continue
    name = f.replace("header.", "")
    size = otp_config.header.get_field(name).get_size()
    print("{}, {}, {},".format(f, hex(offset_counter), hex(size)))
    offset_counter += size;

region_names = ['cm', 'bl1_2', 'dm', 'dynamic', 'soc']

for r in region_names:
    region = vars(otp_config)[r]
    offset_counter = otp_config.header.get_field(r + "_area_info.offset").get_value()
    for f in region.get_field_strings():
        # Remove anything which is a prefix (array slices usually)
        if [_ for _ in region.get_field_strings() if f in _ and f != _]:
            continue
        name = f.replace(r + ".", "")
        size = region.get_field(name).get_size()
        print("{}, {}, {},".format(f, hex(offset_counter), hex(size)))
        offset_counter += size;
