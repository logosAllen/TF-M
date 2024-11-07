#!/bin/python3
#-------------------------------------------------------------------------------
# Copyright (c) 2024, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

import argparse
import os
import sys
from enum import Enum
import time

import logging
logger = logging.getLogger("DCSU")

def _chunk_bytes(x, n):
    return [x[i:i+n] for i in range(0, len(x), n)]

def _round_up(x, boundary):
    return ((x + (boundary - 1)) // boundary) * boundary

class dcsu_tx_command(Enum):
    DCSU_TX_COMMAND_GENERATE_SOC_UNIQUE_ID = 0x1
    DCSU_TX_COMMAND_WRITE_SOC_AREA = 0x2
    DCSU_TX_COMMAND_COMPUTE_INTEGRITY_CHECK_SOC_AREA = 0x3
    DCSU_TX_COMMAND_WRITE_DATA = 0x4
    DCSU_TX_COMMAND_COMMIT_WRITE = 0x5

class dcsu_rx_command(Enum):
    DCSU_RX_COMMAND_EXPORT_DATA = 0x1

class dcsu_tx_message_error(Enum):
    DCSU_TX_MSG_ERROR_SUCCESS = 0x1,
    DCSU_TX_MSG_ERROR_OTP_ALREADY_WRITTEN = 0x2,
    DCSU_TX_MSG_ERROR_OTP_WRITE_FAILED = 0x3,
    DCSU_TX_MSG_ERROR_SOC_UID_NOT_GENERATED = 0x4,
    DCSU_TX_MSG_ERROR_INVALID_NUM_WORDS = 0x5,
    DCSU_TX_MSG_ERROR_OFFSET_TOO_LARGE = 0x6,
    DCSU_TX_MSG_ERROR_OFFSET_INVALID = 0x7,

class dcsu_rx_message_error(Enum):
    DCSU_RX_MSG_ERROR_SUCCESS = 0x1,
    DCSU_RX_MSG_ERROR_GENERIC_FAILURE = 0x2,

def setup_backend(backend: str):
    backend_dir = os.path.join(os.path.dirname(os.path.realpath(__file__)), "backends")
    sys.path.append(backend_dir)
    return __import__("dcsu_backend_{}".format(backend))

def pre_parse_backend(backends : [str], parser : argparse.ArgumentParser, prefix : str = ""):
    pre_arg_parser = argparse.ArgumentParser(add_help=False)

    for p in [pre_arg_parser, parser]:
        p.add_argument("--{}backend".format(prefix), help="Backend to use for DCSU communication", choices=backends, required=True)

    parsed, _ = pre_arg_parser.parse_known_args()
    return parsed.backend

def tx_command_send(backend, ctx, command : dcsu_rx_command , data : bytes = None):
    command_word = command.value

    if (data):
        data_words = [int.from_bytes(b, byteorder='big') for b in _chunk_bytes(data, 4)]

        assert (len(data_words) <= 4), "Data too large"
        command_word |= ((len(data_words) - 1) & 0b11) << 8

        for r,w in zip(["KMUKSK0_{}".format(i) for i in range(len(data_words))], data_words):
            backend.write_register(ctx, r, w)

    logger.info("Sending command {}".format(command.name))
    backend.write_register(ctx, "KMUKSK0_0", command_word)


    logger.info("Waiting for response")
    while (response := backend.read_register(ctx, "KMUKSK0_0") << 24) == 0:
        time.sleep(0.1)

    response = dcsu_tx_message_error(response)

    logger.info("Received response {}".format(response))

    return response

def rx_command_receive(backend, ctx, command : dcsu_rx_command) -> bytes:
    logger.info("Waiting for command {}".format(command.name))
    while (recieved_command := backend.read_register(ctx, "KMUKSK0_0") & 0xFF) == 0:
        time.sleep(0.1)

    assert (command.value == recieved_command), "Unexpected command {} received".format(dcsu_rx_command(recieved_command))

    if dcsu_rx_command in [DCSU_RX_COMMAND_EXPORT_DATA]:
        data = bytes(0)
        if command == DCSU_RX_COMMAND_WRITE_DATA:
            data_word_size = backend.read_register((ctx, "KMUKSK0_0", command_word) >> 8) & 0xb11
            for r in ["KMUKSK0_{}".format(i) for i in range(len(data_words))]:
                data += backend.read_register(ctx, r).to_bytes(4, 'little')
    else:
        data = None

    backend.write_register(ctx, "KMUKSK0", DCSU_RX_MSG_ERROR_SUCCESS << 24)
    return data

if __name__ == "__main__":
    backend_dir = os.path.join(os.path.dirname(os.path.realpath(__file__)), "backends")
    backends = os.listdir(backend_dir)
    backends = [b.replace("dcsu_backend_","").replace(".py", "") for b in backends if ".py" in b]

    parser = argparse.ArgumentParser(allow_abbrev=False, formatter_class=argparse.ArgumentDefaultsHelpFormatter)
    parser.add_argument("--log_level", help="log level", required=False, default="ERROR", choices=logging._levelToName.values())

    subparsers = parser.add_subparsers(title="command", help="Command to run", dest='command', required=True)
    parsers = {x : subparsers.add_parser(x) for x in dcsu_tx_command._member_names_ + dcsu_rx_command._member_names_}

    for c in ["DCSU_TX_COMMAND_WRITE_SOC_AREA"]:
        parsers[c].add_argument("--offset", help="Offset to write", required=True, default="0")

    for c in ["DCSU_TX_COMMAND_WRITE_SOC_AREA", "DCSU_TX_COMMAND_WRITE_DATA"]:
        parsers[c].add_argument("--data",   help="Data to write", required=True, default="0x00")

    backend_name = pre_parse_backend(backends, parser)
    backend = setup_backend(backend_name)

    backend.add_args(parser)

    args = parser.parse_args()
    logging.basicConfig(level=args.log_level)

    logger.info("Using {} backend".format(backend_name))

    ctx = backend.setup_ctx(args)

    try:
        print(args.offset.replace("0x", ""))
        offset = int(args.offset, 0)

        data = args.data.replace("0x", "")
        assert (len(data) % 2  == 0), "Data must be a multiple of 2 hex digits"
        data = bytes.fromhex(data)
    except AttributeError:
        offset = 0
        data = bytes(0)

    if "RX" in args.command:
        command = getattr(dcsu_rx_command, args.command)
        print(rx_command_receive(backend, ctx, command))
    else:
        command = getattr(dcsu_tx_command, args.command)
        tx_command_send(backend, ctx, command, data)
