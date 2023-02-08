import pytest
import json
from pathlib import Path


def pytest_addoption(parser):
    parser.addoption(
        "--TFM_repository_file_paths",
        action="store",
        default="tools/verify_doc_profile_summary_table/tests/resources/for_test_profile_paths.json",
        help="path to tfm files for test",
    )
    parser.addoption(
        "--path_to_tfm_root", action="store", help="Root path of system running tests"
    )


@pytest.fixture
def config_file(request):
    return request.config.getoption("--TFM_repository_file_paths")


@pytest.fixture
def root_path(request):
    return request.config.getoption("--path_to_tfm_root")


@pytest.fixture
def config_file_full_path(root_path, config_file):
    full_path = Path(root_path) / config_file
    return full_path


@pytest.fixture
def get_file_paths(root_path, config_file_full_path):
    f = open(config_file_full_path)
    paths = json.load(f)
    f.close()
    for path in paths:
        paths[path] = Path(root_path) / paths[path]
    return paths


@pytest.fixture
def get_correct_profile_summary():
    return {
        "TFM_ISOLATION_LEVEL": ["1", "1", "2", "1", "3"],
        "CONFIG_TFM_SPM_BACKEND": ['"SFN"', '"SFN"', '"IPC"', '"SFN"', '"IPC"'],
        "TFM_PARTITION_CRYPTO": ["OFF", "ON", "ON", "ON", "ON"],
        "TFM_PARTITION_INTERNAL_TRUSTED_STORAGE": ["OFF", "ON", "ON", "ON", "ON"],
        "TFM_PARTITION_PLATFORM": ["OFF", "OFF", "ON", "ON", "ON"],
        "TFM_PARTITION_PROTECTED_STORAGE": ["OFF", "OFF", "ON", "OFF", "ON"],
        "TFM_PARTITION_INITIAL_ATTESTATION": ["OFF", "ON", "ON", "ON", "ON"],
        "SYMMETRIC_INITIAL_ATTESTATION": ["OFF", "ON", "OFF", "-", "OFF"],
        "TFM_PARTITION_FIRMWARE_UPDATE": ["-", "OFF", "OFF", "ON", "OFF"],
        "CRYPTO_ENGINE_BUF_SIZE": ["0x2080", "0x400", "0x2080", "0x2080", "0x2080"],
        "CRYPTO_ASYM_SIGN_MODULE_ENABLED": ["1", "0", "1", "1", "1"],
        "PS_CRYPTO_AEAD_ALG": [
            "PSA_ALG_GCM",
            "-",
            "PSA_ALG_CCM",
            "PSA_ALG_CCM",
            "PSA_ALG_CCM",
        ],
        "CRYPTO_ASYM_ENCRYPT_MODULE_ENABLED": ["1", "0", "0", "0", "1"],
        "CRYPTO_SINGLE_PART_FUNCS_DISABLED": ["0", "1", "0", "0", "0"],
        "CRYPTO_CONC_OPER_NUM": ["8", "4", "8", "8", "8"],
        "PSA_FRAMEWORK_HAS_MM_IOVEC": ["OFF", "ON", "-", "-", "-"],
        "CONFIG_TFM_CONN_HANDLE_MAX_NUM": ["8", "3", "8", "8", "8"],
        "ITS_BUF_SIZE": [
            "ITS_MAX_ASSET_SIZE",
            "32",
            "32",
            "32",
            "ITS_MAX_ASSET_SIZE",
        ],
        "MCUBOOT_IMAGE_NUMBER": ["-", "1", "-", "-", "-"],
    }


@pytest.fixture
def get_current_profile_summary():
    return {
        "TFM_ISOLATION_LEVEL": ["1", "1", "1", "2", "3"],
        "CONFIG_TFM_SPM_BACKEND": ["SFN", "SFN", "SFN", "IPC", "IPC"],
        "TFM_PARTITION_CRYPTO": ["OFF", "ON", "ON", "ON", "ON"],
        "TFM_PARTITION_INTERNAL_TRUSTED_STORAGE": ["OFF", "ON", "ON", "ON", "ON"],
        "TFM_PARTITION_PLATFORM": ["OFF", "OFF", "ON", "ON", "ON"],
        "TFM_PARTITION_PROTECTED_STORAGE": ["OFF", "OFF", "OFF", "ON", "ON"],
        "TFM_PARTITION_INITIAL_ATTESTATION": ["OFF", "ON", "ON", "ON", "ON"],
        "SYMMETRIC_INITIAL_ATTESTATION": ["OFF", "ON", "OFF", "ON", "ON"],
        "TFM_PARTITION_FIRMWARE_UPDATE": ["OFF", "OFF", "ON", "OFF", "OFF"],
        "CRYPTO_ENGINE_BUF_SIZE": ["0x2080", "0x400", "0x2080", "0x2080", "0x2080"],
        "CRYPTO_ASYM_SIGN_MODULE_ENABLED": ["ON", "OFF", "ON", "ON", "ON"],
        "PS_CRYPTO_AEAD_ALG": ["GCM", "GCM", "CCM", "CCM", "GCM"],
        "CRYPTO_ASYM_ENCRYPT_MODULE_ENABLED": ["ON", "OFF", "OFF", "OFF", "ON"],
        "CRYPTO_SINGLE_PART_FUNCS_DISABLED": ["OFF", "ON", "OFF", "OFF", "OFF"],
        "CRYPTO_CONC_OPER_NUM": ["8", "4", "8", "8", "8"],
        "PSA_FRAMEWORK_HAS_MM_IOVEC": ["OFF", "ON", "OFF", "OFF", "OFF"],
        "CONFIG_TFM_CONN_HANDLE_MAX_NUM": ["8", "3", "8", "8", "8"],
        "ITS_BUF_SIZE": ["-", "32", "32", "-", "-"],
        "MCUBOOT_IMAGE_NUMBER": ["-", "1", "-", "-", "-"],
    }
