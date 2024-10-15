#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

import argparse
from elftools.elf.elffile import ELFFile
from enum import Enum
from secrets import token_bytes

from cryptography.hazmat.primitives import hashes
from cryptography.hazmat.primitives.asymmetric import ec, utils

from cryptography.hazmat.primitives.ciphers.aead import AESCCM

def symmetric_sign(key, header, encrypt_code_and_data, code_and_data,
                   encrypt_secret_values, secret_values, iv):
    plaintext = bytes(0)
    aad = header

    if encrypt_code_and_data:
        plaintext += code_and_data
    else:
        aad += code_and_data

    if encrypt_secret_values:
        plaintext += secret_values
    else:
        aad += secret_values

    output = AESCCM(key).encrypt(iv, plaintext, aad)
    signature = output[-16:]

    # print(aad.hex())
    # print(output.hex())
    output = aad[-len(code_and_data):] + output

    if encrypt_code_and_data and not encrypt_secret_values:
        final_secret_values = output[:len(secret_values)]
        final_code_and_data = output[len(secret_values)][:len(code_and_data)]
    else:
        final_code_and_data = output[:len(code_and_data)]
        final_secret_values = output[len(code_and_data):][:len(secret_values)]

    return signature, final_code_and_data + final_secret_values

def asymmetric_sign(key, encrypt_code_and_data, code_and_data,
                    encrypt_secret_values, secret_values):
    return None, code_and_data + secret_values

def create_blob_message(config, purpose, code, data = None, secret_values = None,
                        encrypt_code_and_data = False,
                        encrypt_secret_values = True,
                        authentication_private_key = None,
                        authentication_symmetric_key = None,
                        encryption_key = None, version = 0,
                        soc_id = None):
    message = config.message
    message.type.set_value(config.types.RSE_PROVISIONING_MESSAGE_TYPE_BLOB.get_value())

    message.blob.purpose.set_value(purpose.get_value())

    code_and_data = code
    message.blob.code_size.set_value(len(code))
    code_and_data_and_secret_values_len = len(code)

    if (data):
        message.blob.data_size.set_value(len(data))
        code_and_data_and_secret_values_len += len(data)
        code_and_data += data

    if (secret_values):
        message.blob.secret_values_size.set_value(len(secret_values))
        code_and_data_and_secret_values_len += len(secret_values)

    data_length = message.get_size() - message.type.get_size() - message.data_length.get_size() + code_and_data_and_secret_values_len
    message.data_length.set_value(data_length)

    assert authentication_symmetric_key != authentication_private_key, "Exactly one type of authentication key must be specified"

    if authentication_symmetric_key:
        assert not encryption_key, "symmetric authentication uses authentication key for encryption"

        sign = symmetric_sign
        key = authentication_symmetric_key
    else:
        sign = asymmetric_sign
        key = authentication_private_key

    if version:
        message.blob.version.set_value(version)
    if soc_id:
        message.blob.soc_id.set_value_from_bytes(soc_id)

    metadata = 0
    message.blob.metadata.set_value(metadata)

    iv = token_bytes(message.blob.iv.get_size())
    message.blob.iv.set_value_from_bytes(iv)

    unsigned_size = message.blob.signature_size.get_size() + message.blob.signature.get_size()
    header = message.blob.to_bytes()[unsigned_size:-message.blob.code_and_data_and_secret_values.get_size()]

    sig, signed_code_data_values = sign(key, header, encrypt_code_and_data, code_and_data,
                                        encrypt_secret_values, secret_values, iv)

    message.blob.signature_size.set_value(len(sig))
    sig = sig + bytes(message.blob.signature.get_size() - len(sig))
    message.blob.signature.set_value_from_bytes(sig)

    print(message)

    return message.to_bytes()[:-message.blob.code_and_data_and_secret_values.get_size()] + signed_code_data_values

def create_blob_message_from_elf(config, purpose, elf, secret_values = None,
                                 encrypt_code_and_data = False,
                                 encrypt_secret_values = True,
                                 authentication_private_key = None,
                                 authentication_symmetric_key = None,
                                 encryption_key = None):

    with ELFFile(open(elf, 'rb')) as elffile:
        data_section = elffile.get_section_by_name("DATA")
        code_section = elffile.get_section_by_name("CODE")

        assert code_section, "Blob format message must contain code"

        code_section = code_section.data()
        if data_section:
            data_section = data_section.data()

    return create_blob_message(config, purpose, code_section, data_section, secret_values,
                               encrypt_code_and_data, encrypt_secret_values,
                               authentication_private_key,
                               authentication_symmetric_key, encryption_key)

def create_blob_message_from_elf_and_key_files(config, purpose, elf, secret_values = None,
                                               encrypt_code_and_data = False,
                                               encrypt_secret_values = True,
                                               authentication_private_key_file = None,
                                               authentication_symmetric_key_file = None,
                                               encryption_key_file = None):
    if authentication_private_key_file:
        with open(authentication_private_key_file, "rb") as f:
            authentication_private_key = f.read()
    else:
        authentication_private_key = None

    if authentication_symmetric_key_file:
        with open(authentication_symmetric_key_file, "rb") as f:
            authentication_symmetric_key = f.read()
    else:
        authentication_symmetric_key = None

    if encryption_key_file:
        with open(encryption_key_file, "rb") as f:
            encryption_key = f.read()
    else:
        encryption_key = None

    return create_blob_message_from_elf(config, purpose, elf, secret_values,
                                        encrypt_code_and_data,
                                        encrypt_secret_values,
                                        authentication_private_key,
                                        authentication_symmetric_key,
                                        encryption_key)

if __name__ == '__main__':
    import argparse

    parser = argparse.ArgumentParser(allow_abbrev=False)
    parser.add_argument("--h_file", help="header file to parse", required=True)
    parser.add_argument("--struct_name", help="struct name to evaluate", required=True)
    parser.add_argument("--compile_commands_file", help="header file to parse", required=True)
    parser.add_argument("--c_file_to_mirror_includes_from", help="name of the c file to take", required=True)
    args = parser.parse_args()
