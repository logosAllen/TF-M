"""Verify TF-M Configuration Profile Tool.

This tool highlights discrepencies between the TF-M Configuration Profile Summary Table
found in current documentation and the TF-M Profiles found in the project
directories.

"""
from pathlib import Path, PosixPath
from tabulate import tabulate
from typing import NoReturn, Match

import argparse
import json
import re
import sys
# Below are 2 REGEX expressions used to fetch TFM_OPTION and VALUES from index.rst file
# 1. Matches only values that are all Capital case and contain atleast 1 underscore
match_option = re.compile(r"\b[A-Z]+_[A-Z_]*[A-Z]\b")
# 2. Matches string containing numbers and or chars or both or -
match_value = re.compile(r"[A-Za-z0-9]+|-")


class ArgumentParserWithDefaultHelp(argparse.ArgumentParser):
    """Contains method that shows the help message when required arguments are missing."""

    def error(self, message):
        """Displays error when no arguments are passed"""
        sys.stderr.write("error: {}\n".format(message))
        self.print_help()

def get_file_path(file_paths: str, root_dir : str, profile: str, file_type: str) -> PosixPath or WindowsPath:
    """Fetch the full path of specified profile or documentation file"""
    with open(file_paths, "r") as f:
        paths = json.load(f)
        for path in paths:
            if profile in paths[path] and file_type in paths[path]:
                return Path(root_dir) / paths[path]


def get_summary_table_from_documentation( 
    documentation_file: str,
) -> dict[str, list[str]]:
    """Store configuration profile data from table in current documentation into a dictionary."""
    profile_summary = {}
    with open(documentation_file, "r") as docfile:
        parse_file_until_table(docfile)
        for line in docfile:
            #if line is empty then break out of loop (end of table has been reached)
            if line.strip() == '':
                break
            option = get_tfm_option(line)
            if option:
                profile_summary[option] = get_values_for_option_from_documentation_file(option, line)
    return profile_summary


def parse_file_until_table(docfile: str) -> NoReturn:
    """"Parse the file until table is found."""
    match_table = re.compile(r"\+=+")
    for line in docfile:
        try:
            table_found = match_table.search(line)
            return table_found.group()
        except AttributeError:
            continue



def get_tfm_option(line: str) -> Match or None:  
    """Returns TFM Option if its present in line"""
    get_option = match_option.search(line)
    return get_option.group() if get_option else False


def get_values_for_option_from_documentation_file(option: str, line: list[str]) -> list[str]: 
    """Get values for corresponding option from line in documentation file"""
    # line.replace to remove option from line - as Regex match includes TFM option when we only want option-values
    line = line.replace(option, "")
    return match_value.findall(line)
    

def get_configurations_from_project_directory_files(
    file_paths,
    root_dir,
    existing_profile_summary: dict[str, list[str]],
) -> dict[str, list[str]]:
    """Store profile options and values from TFM files into a dictionary."""
    profiles = ["base", "small", "medium", "arotless", "large"]
    return {
        option: get_values_for_option_from_current_project_files(
            file_paths, root_dir, option, profiles
        )
        for option in existing_profile_summary
    }


def get_values_for_option_from_current_project_files( 
    file_paths, root_dir, option: str, profile_names: list[str]
) -> list[str]:
    """Store row of TF-M profile values corresponding to value in order from smallest to largest device."""
    values = []
    for profile in profile_names:
        value = read_cmake(option, get_file_path(file_paths, root_dir, profile, "cmake"))
        # "-" is returned when cmake or .h file doesn't contain TFM option that we are looking for
        if value == "-":
            value = read_header_file(
                option, get_file_path(file_paths, root_dir, profile, "h")
            )
        values.append(value)
    return values


def read_cmake(option: str, file_path: str) -> str:
    """Read Cmake file to locate appropriate config to be stored in profile."""
    configuration_value = "-"
    if option == "ITS_BUF_SIZE":
        return configuration_value
    with open(file_path, "r") as cmake_file:
        for line in cmake_file:
            if cmake_line_contains_option(option, line):
                    words_in_line = line.split()
                    configuration_value = words_in_line[1]
        return configuration_value


def read_header_file(option: str, file_path: str) -> str:
    """Read .h file to locate appropriate configuration to be stored."""
    configuration_value = "-"
    with open(file_path, "r") as h_file:
        for line in h_file:
            if hfile_line_contains_option(option, line):
                configuration_value = line.split()[2]
        return configuration_value


def cmake_line_contains_option(option: str, line: str) -> bool:
    """Return true if desired option is in specified line."""
    try:
        # The line below gives us `set(OPTION_NAME`
        set_with_option = line.split()[0]
        # Separate `set` and `OPTION_NAME` and get `OPTION_NAME`
        TFM_Option = set_with_option.split("(")[1]
        return option == TFM_Option
    except IndexError:
        return False


def hfile_line_contains_option(option: str, line: str) -> bool:
    """Verify if specified option is within a specific line or not in hfile."""
    try:
        TFM_Option = line.split()[1]
        return option == TFM_Option
    except IndexError:
        return False


def print_inconsistencies(inconsistencies: list[str]) -> NoReturn:
    """Output list of inconsistent values to user."""
    print("\nInconsistencies found for:", *inconsistencies, sep="\n")


def generate_inconsistencies(
    existing_profile_summary: dict[str, list[str]],
    correct_profile_summary: dict[str, list[str]],
) -> list[str]:
    """Produces list containing the TF-M options with values that are inconsistent."""
    return [
        option
        for option in existing_profile_summary
        if existing_profile_summary[option] != correct_profile_summary[option]
    ]


def create_updated_table(profile_data: dict[str, list[str]]) -> str:
    """Creates table using tabulate library."""
    headers = ["Option", "Base", "Small", "Medium", "ARoT-less", "Large"]
    return tabulate(
        [[i] + profile_data[i] for i in profile_data],headers, "grid")


def write_table(table: str) -> NoReturn:
    """Write table into new file or overwrite existing file of same name."""
    with open("updated_configuration_table.txt", "w") as file:
        file.write(table)


def parse_args() -> argparse.Namespace:
    """Parse and return the command line args."""
    parser = ArgumentParserWithDefaultHelp(
        description="Tool that verifies the correctness of current profile summary table found in documentation",
        formatter_class=argparse.ArgumentDefaultsHelpFormatter,
    )

    parser.add_argument(
        "-p",
        "--tfm_file_paths",
        default="config_profile_paths.json",
        type=str,
        help=("Path to json containing file paths..."),
    )

    parser.add_argument(
        "path_to_tfm_root",
        type=str,
        help=("contains path to root directory..."),
    )

    args_namespace = parser.parse_args()
    return args_namespace


def verify_profile_summary_table():
    """Create data structures to store information to be compared"""
    args = parse_args()
    existing_profile_summary = get_summary_table_from_documentation(
        get_file_path(args.tfm_file_paths, args.path_to_tfm_root, "index", "rst")
    )
    correct_profile_summary = get_configurations_from_project_directory_files(
        args.tfm_file_paths, args.path_to_tfm_root, existing_profile_summary
    )
    compare_tables_and_notify_user(existing_profile_summary, correct_profile_summary)


def compare_tables_and_notify_user(
    existing_profile_summary: dict[str, list[str]],
    correct_profile_summary: dict[str, list[str]],
) -> NoReturn:
    """Compare data structures and output result to user"""
    if existing_profile_summary == correct_profile_summary:
        print("Profile summary table in documentation is correct")
    else:
        print_inconsistencies(
            generate_inconsistencies(
                existing_profile_summary, correct_profile_summary
            )
        )
    write_table(create_updated_table(correct_profile_summary))


if __name__ == "__main__":
    """Run verify config."""
    try:
        verify_profile_summary_table()
    except Exception as error:
        print(error)
