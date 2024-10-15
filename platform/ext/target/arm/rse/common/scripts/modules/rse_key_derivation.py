#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

import struct
from cryptography.hazmat.primitives import cmac
from cryptography.hazmat.primitives.ciphers import algorithms

def struct_pack(objects, pad_to=0):
    defstring = "<"
    for obj in objects:
        defstring += str(len(obj)) + "s"

    size = struct.calcsize(defstring)
    if size < pad_to:
        defstring += str(pad_to - size) + "x"
    assert size < pad_to or pad_to == 0, "Error padding struct of size {} to {}".format(size, pad_to)

    return (bytes(struct.pack(defstring, *objects)))

def derive_symmetric_key(input_key, context, label, length):
    state = struct_pack([label.encode('ascii') + bytes(1) if label else bytes(0),
                         bytes(1),
                         context if context else bytes(0),
                         length.to_bytes(4, byteorder='little')])
    c = cmac.CMAC(algorithms.AES(input_key))
    c.update(state)
    k0 = c.finalize()

    output_key = bytes(0);
    # The KDF outputs 16 bytes per iteration, so we need 2 for an AES-256 key
    for i in range((length // 16) + 1):
        state = struct_pack([(i + 1).to_bytes(4, byteorder='little'),
                             # C keeps the null byte, python removes it, so we add
                             # it back manually.
                             label.encode('ascii') + bytes(1) if label else bytes(0),
                             bytes(1),
                             context if context else bytes(0),
                             length.to_bytes(4, byteorder='little'),
                             k0])
        c = cmac.CMAC(algorithms.AES(input_key))
        c.update(state)
        output_key += c.finalize()
    return output_key[:length]
