#!/usr/bin/env bash
#
#


cd fw

echo "----------------"
# Set public key in elf file
python update_pubkey_in_elf.py -c ../cert/test_certificate.pem -e max32657_bl1_provision.elf

echo "----------------"
# load provision fw on the device and execute it
JLink -device MAX32657 -if swd -speed 2000 -autoconnect 1 -CommanderScript JLinkScript

cd ../
