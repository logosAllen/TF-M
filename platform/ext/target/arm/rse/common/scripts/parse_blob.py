import struct
from enum import Enum

class MessageType(Enum):
    TYPE_BLOB = 0x1111B10B
    TYPE_CERT = 0x2222CE57
    TYPE_PLAIN = 0x3333DA7A

class PurposeBlobType(Enum):
    BLOB_TYPE_SINGLE_LCS_PROVISIONING              = 0x1
    BLOB_TYPE_COMBINED_LCS_PROVISIONING            = 0x2
    BLOB_TYPE_NON_LCS_PROVISIONING                 = 0x3
    BLOB_TYPE_TP_MODE_SETTING                      = 0x4
    BLOB_TYPE_NEXT_BLOB_PUBLIC_KEY_PROVISIONING    = 0x5
    BLOB_TYPE_ENDORSEMENT_CERTIFICATE_PROVISIONING = 0x6
    BLOB_TYPE_DEBUG_ENABLING                       = 0x7
    BLOB_TYPE_VIRTUAL_TCI                          = 0x8
    BLOB_TYPE_TEST                                 = 0x9

class PurposeTPMode(Enum):
    BLOB_REQUIRES_TP_MODE_VIRGIN = 0b00
    BLOB_REQUIRES_TP_MODE_PCI    = 0b01
    BLOB_REQUIRES_TP_MODE_TCI    = 0b10

class PurposeSPMode(Enum):
    BLOB_REQUIRES_SP_MODE_DISABLED = 0b0
    BLOB_REQUIRES_SP_MODE_ENABLED  = 0b1

class PurposeSequencing(Enum):
    BLOB_NON_CHAINED = 0b0
    BLOB_CHAINED      = 0b1

class PurposeLCSmask(Enum):
    BLOB_VALID_IN_CM_LCS  = 0b0001
    BLOB_VALID_IN_DM_LCS  = 0b0010
    BLOB_VALID_IN_SE_LCS  = 0b0100
    BLOB_VALID_IN_RMA_LCS = 0b1000

class MetadataCodeDataDecryption(Enum):
    BLOB_CODE_DATA_DECRYPTION_NONE = 0b00
    BLOB_CODE_DATA_DECRYPTION_AES  = 0b01

class MetadataSecretValueDecryption(Enum):
    BLOB_SECRET_VALUES_DECRYPTION_AES     = 0b01
    BLOB_SECRET_VALUES_DECRYPTION_BY_BLOB = 0b10

class MetadataNonROMpk(Enum):
    BLOB_DETAILS_NON_ROM_PK_TYPE_CM_ROTPK      = 0b0
    BLOB_DETAILS_NON_ROM_PK_TYPE_PREVIOUS_BLOB = 0b1

class MetadataSignature(Enum):
    BLOB_SIGNATURE_NONE             = 0b00
    BLOB_SIGNATURE_KRTL_DERIVATIVE  = 0b01
    BLOB_SIGNATURE_ROTPK_IN_ROM     = 0b10
    BLOB_SIGNATURE_ROTPK_NOT_IN_ROM = 0b11

class MetadataPersonalization(Enum):
    BLOB_TYPE_STATIC        = 0b00
    BLOB_TYPE_PERSONALIZED  = 0b01

STRUCT_MAP = {
    MessageType.TYPE_BLOB: {
        "format": "<III96BIII8B12BIIIII96B",
        "fields": ["blob_type", "length", "signature_size", "signature", "metadata", "purpose", "version", "iv", "soc_uid", "batch_id", "dm_number", "code_size", "data_size", "secret_value_size", "public_key"],
        "array_fields": {
            "signature": 96,
            "iv": 8,
            "soc_uid": 12,
            "public_key": 96
        },
        "flags": {
            "blob_type": {
                "blob_type":  {'pos': 0, 'mask': 0xFFFFFFFF, 'enum': MessageType}
            },
            "purpose": {
                "blob_type":  {"pos": 0,  "mask": 0b11111111, "enum": PurposeBlobType},
                "tp_mode":    {"pos": 9,  "mask": 0b11,       "enum": PurposeTPMode},
                "sp_mode":    {"pos": 11, "mask": 0b1,        "enum": PurposeSPMode},
                "sequencing": {"pos": 27, "mask": 0b1,        "enum": PurposeSequencing},
                "lcs_mask":   {"pos": 28, "mask": 0b1111,     "enum": PurposeLCSmask, "is_mask": True},
            },
            "metadata": {
                "code_data_decryption":    {"pos": 0,  "mask": 0b11,        "enum": MetadataCodeDataDecryption},
                "secret_value_decryption": {"pos": 2,  "mask": 0b11,        "enum": MetadataSecretValueDecryption},
                "cm_rotpk_number":         {"pos": 8,  "mask": 0b111111111, "enum": ""},
                "non_rom_pk":              {"pos": 26, "mask": 0b11,        "enum": MetadataNonROMpk},
                "signature":               {"pos": 28, "mask": 0b11,        "enum": MetadataSignature},
                "personalization":         {"pos": 30, "mask": 0b11,        "enum": MetadataPersonalization},
            },

        }
    },
    MessageType.TYPE_CERT: {
        "format": "<III",
        "fields": ["blob_type", "length", "metadata"],
    },
    MessageType.TYPE_PLAIN: {
        "format": "<III",
        "fields": ["blob_type", "length", "metadata"],
    }
}

def parse_flags(flag_definitions, name, raw_value):
    flag_def = flag_definitions[name]
    parsed = {}
    if raw_value is None:
        return ''
    for field_name, flags in flag_def.items():
        value = (raw_value >> flags["pos"]) & flags["mask"]
        enum_class = flags.get("enum")
        if flags.get("is_mask"):
            value = " | ".join(str(msk) for msk in enum_class if msk.value & value)
        else:
            try:
                value = enum_class(value).name if enum_class else value
            except ValueError:
                value = f"Invalid({value})"
        parsed[field_name] = value
    return parsed

def parse_binary_file(filename):
    def read_from_file(size):
        file.seek(0)
        data = file.read(size)
        if len(data) < size:
            print("Error: No data found.")
            sys.exit(1)
        return data

    with open(filename, "rb") as file:
        blob_type_data = read_from_file(4)
        blob_type = struct.unpack("<I", blob_type_data)[0]
        struct_def = STRUCT_MAP.get(MessageType(blob_type))
        if not struct_def:
            print(f"Error: Invalid blob_type {blob_type}")
            sys.exit(1)

        blob_data = read_from_file(struct.Struct(struct_def["format"]).size)
        blob = struct.unpack(struct_def["format"], blob_data)
        record = {}
        idx = 0
        for name in struct_def["fields"]:
            if "array_fields" in struct_def and name in struct_def["array_fields"]:
                size = struct_def["array_fields"][name]
                record[name] = {'value': blob[idx:idx+size]}
                idx += size
            else:
                record[name] = {'value': blob[idx], 'flags': []}
                idx += 1
                if "flags" in struct_def and name in struct_def["flags"]:
                    record[name]['flags'] = parse_flags(struct_def["flags"], name, record[name]['value'])
        return record

    return {}

if __name__ == "__main__":
    import sys, os

    if len(sys.argv) < 2:
        print("Usage: python parse_blob.py <filename>")
        sys.exit(1)
    file = sys.argv[1]
    parsed = parse_binary_file(file)

    print(f"Blob: {os.path.basename(file)}")
    for k, v in parsed.items():
        val = v['value']
        if isinstance(val, tuple):
            print(f"  {k}: Array [")
            for i in range(0, len(val), 16):
                chunk = val[i:i + 16]
                line = ", ".join(f"0x{value:02x}" for value in chunk)
                print(f"    {line}")
            print(f"  ]")
        else:
            print(f"  {k}: Value = {hex(val)}", end="")
            if v['flags']:
                print(', Meaning = [')
                for f, f_val in v['flags'].items():
                    print(f"    {f}: {f_val}")
                print(f"  ]")
            print()