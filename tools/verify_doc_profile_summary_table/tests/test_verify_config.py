from conftest import *
from profile_summary_verification.verify_doc_profile_summary_table import * 



def test_get_profile_summary_from_documentation(
    get_file_paths, get_current_profile_summary
):
    assert (
        get_summary_table_from_documentation(
            get_file_paths["existing_documentation_path"]
        )
        == get_current_profile_summary
    )


def test_get_tfm_option_no_option():
    assert (
        get_tfm_option(
            "Each profile specifies a predefined list of features, targeting typical use cases with specific"
        )
        == False
    )


def test_get_tfm_option_empty_line():
    assert get_tfm_option("") == False


def test_get_tfm_option_from_option_present():
    assert (
        get_tfm_option(
            "| TFM_PARTITION_CRYPTO                   | OFF    | ON     | ON      | ON     | ON     |"
        )
        == "TFM_PARTITION_CRYPTO"
    )


def test_fetch_values_for_option():
    assert get_values_for_option_from_documentation_file(
        "TFM_PARTITION_PLATFORM",
        "| TFM_PARTITION_PLATFORM                 | OFF    | OFF    | ON      | ON     | ON     |",
    ) == ["OFF", "OFF", "ON", "ON", "ON"]


def test_create_current_profile_dict(
    get_file_paths,
    config_file_full_path,
    root_path,
    get_current_profile_summary,
    get_correct_profile_summary,
):
    paths = get_file_paths
    paths.pop("existing_documentation_path")
    assert (
        get_configurations_from_project_directory_files(
            config_file_full_path, root_path, get_current_profile_summary
        )
        == get_correct_profile_summary
    )


def test_get_invalid_option_cmake_file(get_file_paths):
    assert read_cmake("PS_CRYPTO_AED_ALG", get_file_paths["cmake_small_path"]) == "-"


def test_get_invalid_option_h_file(get_file_paths):
    assert (
        read_header_file("PS_CRYPTO_AED_ALG", get_file_paths["header_small_path"])
        == "-"
    )


def test_get_valid_option_cmake_file(get_file_paths):
    assert (
        read_cmake(
            "TFM_PARTITION_INTERNAL_TRUSTED_STORAGE", get_file_paths["cmake_small_path"]
        )
        == "ON"
    )


def test_get_valid_option_h_file(get_file_paths):
    assert read_header_file("ITS_BUF_SIZE", get_file_paths["header_small_path"]) == "32"


def test_verify_presence_of_option():
    test_line = '"set(PSA_FRAMEWORK_HAS_MM_IOVEC             ON    CACHE BOOL      "Enable MM-IOVEC")'
    option = "PSA_FRAMEWORK_HAS_MM_IOVEC"
    assert cmake_line_contains_option(option, test_line) == True


def test_verify_absence_of_option():
    test_line = '"set(PSA_FRAMEWORK_HAS_MM_IOVEC             ON    CACHE BOOL      "Enable MM-IOVEC")'
    option = "TFM_ISOLATION_LEVEL"
    assert cmake_line_contains_option(option, test_line) == False


def test_verify_presence_of_option_hfile():
    test_line = "#define ITS_BUF_SIZE                           32"
    option = "ITS_BUF_SIZE"
    assert hfile_line_contains_option(option, test_line) == True


def test_verify_presence_of_option_hfile():
    test_line = "#define ITS_BUF_SIZE                           32"
    option = "CRYPTO_ASYM_ENCRYPT_MODULE_ENABLED"
    assert hfile_line_contains_option(option, test_line) == False


def test1_generate_list(
    get_file_paths,
    config_file_full_path,
    root_path,
):
    files = get_file_paths
    files.pop("existing_documentation_path")
    profiles = ["base", "small", "medium", "arotless", "large"]
    assert get_values_for_option_from_current_project_files(
        config_file_full_path, root_path, "TFM_ISOLATION_LEVEL", profiles
    ) == [
        "1",
        "1",
        "2",
        "1",
        "3",
    ]


def test2_generate_list(
    get_file_paths,
    config_file_full_path,
    root_path,
):
    files = get_file_paths
    files.pop("existing_documentation_path")
    profiles = ["base", "small", "medium", "arotless", "large"]
    assert get_values_for_option_from_current_project_files(
        config_file_full_path, root_path, "TFM_PARTITION_FIRMWARE_UPDATE", profiles
    ) == [
        "-",
        "OFF",
        "OFF",
        "ON",
        "OFF",
    ]


def test_list_inconsistencies_between_profiles(
    get_correct_profile_summary, get_current_profile_summary
):
    assert generate_inconsistencies(
        get_current_profile_summary, get_correct_profile_summary
    ) == [
        "TFM_ISOLATION_LEVEL",
        "CONFIG_TFM_SPM_BACKEND",
        "TFM_PARTITION_PROTECTED_STORAGE",
        "SYMMETRIC_INITIAL_ATTESTATION",
        "TFM_PARTITION_FIRMWARE_UPDATE",
        "CRYPTO_ASYM_SIGN_MODULE_ENABLED",
        "PS_CRYPTO_AEAD_ALG",
        "CRYPTO_ASYM_ENCRYPT_MODULE_ENABLED",
        "CRYPTO_SINGLE_PART_FUNCS_DISABLED",
        "PSA_FRAMEWORK_HAS_MM_IOVEC",
        "ITS_BUF_SIZE",
    ]


def test_generate_correct_table(get_correct_profile_summary):
    assert (
        create_updated_table(get_correct_profile_summary)
        == """+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+
| Option                                 | Base               | Small   | Medium      | ARoT-less   | Large              |
+========================================+====================+=========+=============+=============+====================+
| TFM_ISOLATION_LEVEL                    | 1                  | 1       | 2           | 1           | 3                  |
+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+
| CONFIG_TFM_SPM_BACKEND                 | "SFN"              | "SFN"   | "IPC"       | "SFN"       | "IPC"              |
+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+
| TFM_PARTITION_CRYPTO                   | OFF                | ON      | ON          | ON          | ON                 |
+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+
| TFM_PARTITION_INTERNAL_TRUSTED_STORAGE | OFF                | ON      | ON          | ON          | ON                 |
+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+
| TFM_PARTITION_PLATFORM                 | OFF                | OFF     | ON          | ON          | ON                 |
+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+
| TFM_PARTITION_PROTECTED_STORAGE        | OFF                | OFF     | ON          | OFF         | ON                 |
+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+
| TFM_PARTITION_INITIAL_ATTESTATION      | OFF                | ON      | ON          | ON          | ON                 |
+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+
| SYMMETRIC_INITIAL_ATTESTATION          | OFF                | ON      | OFF         | -           | OFF                |
+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+
| TFM_PARTITION_FIRMWARE_UPDATE          | -                  | OFF     | OFF         | ON          | OFF                |
+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+
| CRYPTO_ENGINE_BUF_SIZE                 | 0x2080             | 0x400   | 0x2080      | 0x2080      | 0x2080             |
+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+
| CRYPTO_ASYM_SIGN_MODULE_ENABLED        | 1                  | 0       | 1           | 1           | 1                  |
+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+
| PS_CRYPTO_AEAD_ALG                     | PSA_ALG_GCM        | -       | PSA_ALG_CCM | PSA_ALG_CCM | PSA_ALG_CCM        |
+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+
| CRYPTO_ASYM_ENCRYPT_MODULE_ENABLED     | 1                  | 0       | 0           | 0           | 1                  |
+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+
| CRYPTO_SINGLE_PART_FUNCS_DISABLED      | 0                  | 1       | 0           | 0           | 0                  |
+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+
| CRYPTO_CONC_OPER_NUM                   | 8                  | 4       | 8           | 8           | 8                  |
+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+
| PSA_FRAMEWORK_HAS_MM_IOVEC             | OFF                | ON      | -           | -           | -                  |
+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+
| CONFIG_TFM_CONN_HANDLE_MAX_NUM         | 8                  | 3       | 8           | 8           | 8                  |
+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+
| ITS_BUF_SIZE                           | ITS_MAX_ASSET_SIZE | 32      | 32          | 32          | ITS_MAX_ASSET_SIZE |
+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+
| MCUBOOT_IMAGE_NUMBER                   | -                  | 1       | -           | -           | -                  |
+----------------------------------------+--------------------+---------+-------------+-------------+--------------------+"""
)
