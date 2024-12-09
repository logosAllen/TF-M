#!/usr/bin/python3
#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

import argparse
from enum import Enum
from secrets import token_bytes

import sign_then_encrypt_data

import logging
logger = logging.getLogger("TF-M")

from provisioning_message_config import Provisioning_message_config

def get_blob_details(encrypt_code_and_data : bool,
                     encrypt_secret_values : bool,
                     encrypt_alg : str = None,
                     sign_alg : str = None,
                     sign_and_encrypt_alg : str = None,
                     soc_id : bytes = None,
                     **kwargs
                     ) -> int:
    details_val = 0

    if encrypt_code_and_data:
        details_val |= 0b1 << 0

    if encrypt_secret_values:
        details_val |= 0b1 << 2

    if sign_and_encrypt_alg and sign_and_encrypt_alg == "AES_CCM":
            details_val |= 0b1 << 28
    elif sign_alg and sign_alg == "ECDSA":
            details_val |= 0b1 << 29
    else:
        assert False, "Signature algorithm cannot be represented by blob header"

    if soc_id:
        details_val |= 0b1 << 30

    return details_val

def get_header(provisioning_message_config : Provisioning_message_config):
    message = provisioning_message_config.message
    unsigned_size = message.blob.signature_size.get_size() + message.blob.signature.get_size()
    return message.blob.to_bytes()[unsigned_size:-message.blob.code_and_data_and_secret_values.get_size()]

def get_data_to_encrypt_and_sign(provisioning_message_config : Provisioning_message_config,
                                 purpose,
                                 code : bytes,
                                 encrypt_code_and_data : bool,
                                 encrypt_secret_values : bool,
                                 version : int,
                                 sign_and_encrypt_kwargs : dict,
                                 data : bytes = bytes(0),
                                 secret_values = bytes(0),
                                 soc_id : bytes = None,
                                 **kwargs : dict,
                        ):
    message = provisioning_message_config.message
    message.type.set_value(provisioning_message_config.types.RSE_PROVISIONING_MESSAGE_TYPE_BLOB.get_value())

    assert not (encrypt_code_and_data and not encrypt_secret_values)

    message.blob.purpose.set_value(purpose.get_value())

    if len(code) % 16 != 0:
        code += bytes(16 - (len(code) % 16))

    code_and_data = code
    message.blob.code_size.set_value(len(code))
    code_and_data_and_secret_values_len = len(code)


    if (data):
        if len(data) % 16 != 0:
            data += bytes(16 - (len(data) % 16))

        message.blob.data_size.set_value(len(data))
        code_and_data_and_secret_values_len += len(data)
        code_and_data += data

    if (secret_values):
        if len(secret_values) % 16 != 0:
            secret_values += bytes(16 - (len(secret_values) % 16))

        message.blob.secret_values_size.set_value(len(secret_values))
        code_and_data_and_secret_values_len += len(secret_values)

    data_length = message.get_size() - message.type.get_size() - message.data_length.get_size() + code_and_data_and_secret_values_len
    message.data_length.set_value(data_length)

    if version:
        message.blob.version.set_value(version)
    if soc_id:
        message.blob.soc_id.set_value_from_bytes(soc_id)

    metadata = get_blob_details(encrypt_code_and_data=encrypt_code_and_data,
                                encrypt_secret_values=encrypt_secret_values,
                                soc_id=soc_id, **sign_and_encrypt_kwargs)
    message.blob.metadata.set_value(metadata)

    plaintext = bytes(0)
    aad = get_header(provisioning_message_config)

    if encrypt_code_and_data:
        plaintext += code_and_data
    else:
        aad += code_and_data

    if encrypt_secret_values:
        plaintext += secret_values
    else:
        aad += secret_values
    return plaintext, aad

def create_blob_message(provisioning_message_config : Provisioning_message_config,
                        sign_and_encrypt_kwargs : dict,
                        soc_id : bytes = None,
                        **kwargs : dict,
                        ):
    message = provisioning_message_config.message
    config = provisioning_message_config.config

    iv = token_bytes(12)
    message.blob.iv.set_value_from_bytes(iv)

    plaintext, aad = get_data_to_encrypt_and_sign(provisioning_message_config,
                                                  sign_and_encrypt_kwargs=sign_and_encrypt_kwargs,
                                                  soc_id=soc_id,
                                                  **kwargs)

    #TODO SOC ID derivation

    _, ciphertext, signature = sign_then_encrypt_data.sign_then_encrypt_data(**sign_and_encrypt_kwargs,
                                                                             data = plaintext,
                                                                             aad = aad,
                                                                             iv=iv)

    message.blob.signature_size.set_value(len(signature))
    message.blob.signature.set_value_from_bytes(signature)

    logger.info(message)

    header_len = len(get_header(provisioning_message_config))

    return message.to_bytes()[:-message.blob.code_and_data_and_secret_values.get_size()] + aad[header_len:] + ciphertext

if __name__ == '__main__':
    import argparse

    parser = argparse.ArgumentParser(allow_abbrev=False)
    parser.add_argument("--h_file", help="header file to parse", required=True)
    parser.add_argument("--struct_name", help="struct name to evaluate", required=True)
    parser.add_argument("--compile_commands_file", help="header file to parse", required=True)
    parser.add_argument("--c_file_to_mirror_includes_from", help="name of the c file to take", required=True)
    parser.add_argument("--log_level", help="log level", required=False, default="ERROR", choices=logging._levelToName.values())
    args = parser.parse_args()
