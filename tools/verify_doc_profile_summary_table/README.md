# Verify TF-M Configuration Profile Tool

This tool highlights discrepencies between the TF-M Configuration Profile Summary Table
found in current documentation and the TF-M Profiles found in the project
directory.


## Requirements 
    * Python 3.7

> This code makes use of the Tabulate library
> https://pypi.org/project/tabulate/
> introduced in Python 3.7
> The other libraries used in this programme are part of the standard library for Python 3.7 and thus do not need to be installed. 

    * TrustedFirmware-M Directory

> User is required to have TF-M Repo downloaded onto their system
> https://git.trustedfirmware.org/TF-M/trusted-firmware-m.git/

    * Argparse library 
## Usage 

After downloading this programmes directories onto your system. 
Enter this projects directory via your command line.
To run the script you must enter the following arguments 

```
python verify_doc_profile_summary_table.py json.file tfm_root
```

tfm_root is required for the tool to work. tfm_root is the root directory that is unique to your system.

json.file contains the paths of the tf_m directory. json.file is not mandatory as the project will use
the json file that it comes with. The optionality of this argument has been added in case of any changes
to the TF-M profiles e.g. a new profile being added (and thus the json file will need to contain 2 extra paths).

## Sample Execution & Output

If run without command line arguments, using 

```
python verify_doc_profile_summary_table.py 
```

the following error and usage message will be displayed.

```
error: the following arguments are required: path_to_tfm_root

usage: verify_config.py [-h] [-c CONFIG_FILE] path_to_tfm_root

Configuration Tool

positional arguments:
    path_to_tfm_root     contains path to root directory...

options:
    -h, --help
    -c CONFIG_FILE, --config_file CONFIG_FILE
                        contains paths to files... (default: configuration_profile_paths.json)
```

If run with valid command line arguments, using 

```
python verify_config.py json.file tfm_root

        or

python verify_config.py tfm_root
```

the following output will be displayed in the event that the documentation table is correct

```
"Profile summary table in documentation is correct"
```

If the documentation table is outdated then expect to see output in the form of

```
Inconsistencies found for:
TF-M OPTION
TF-M OPTION
...
```

The programme will also output a .txt file to the project directory containing the correct table.

