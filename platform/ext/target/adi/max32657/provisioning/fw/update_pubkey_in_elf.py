#-------------------------------------------------------------------------------
# Portions Copyright (C) 2025 Analog Devices, Inc.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------
import sys
import argparse
import base64
from elftools.elf.elffile import ELFFile


def convert_pem_to_der(cert_pem):
    with open(cert_pem, 'r') as f:
        cert_data = f.read()
    
    start = "-----BEGIN EC PRIVATE KEY-----"
    end = "-----END EC PRIVATE KEY-----"
    
    key_base64 = cert_data.split(start)[1].split(end)[0]
    key_bytes = base64.b64decode(key_base64)
    return key_bytes

def update_section_in_elf(cert, elf_file, section_name):
    with open(elf_file, 'r+b') as f:
        elf = ELFFile(f)

        # Check if the section exists
        section = elf.get_section_by_name(section_name)
        if not section:
            print(f"Section {section_name} not found!")
            return

        #print(' '.join(f'{b:02x}' for b in section.data()))
        if section.header['sh_size'] != 64:
            print('Section size is not correct')
            return

        key_bytes = convert_pem_to_der(cert)
        pub_offset = 57
        pub_key = key_bytes[pub_offset:(pub_offset+64)]

        # Update section
        f.seek(section.header['sh_offset'])
        f.write(pub_key)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description='Parameters need to be passed')

    parser.add_argument("-c", "--cert", dest="cert_file", help="Cerfitifcate FILE", metavar="FILE")
    parser.add_argument("-e", "--elf-file", dest="elf_file", help="ELF FILE", metavar="FILE")

    args = parser.parse_args()

    if (args.elf_file == None) or (args.cert_file == None):
        print("Usage error!")
        print(args)
        sys.exit(1)

    update_section_in_elf(args.cert_file, args.elf_file, '.pubkey')
    print(".pubkey section updated")
