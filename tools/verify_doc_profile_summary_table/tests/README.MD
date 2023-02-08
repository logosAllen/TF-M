# Requirements

* Pytest 
    > Python testing framework. 
    > https://docs.pytest.org/en/7.2.x/

* Python 3.7 
    > Pytest requires atleast Python 3.7


* When running tests you need to ensure that the correct command line arguments are passed. In this case there is 1 compulsory argument which is --path_to_tfm_root, this is the root path unique to your system.

You would therefore enter the argument when running pytest as below 

```
pytest --path_to_tfm_root={ENTER YOUR ROOT PATH HERE} 

```

Just like in the main programme there is a default argument entered for JSON File. 

To enter your own json file enter command line arguments in the format below. Also be aware that the --TFM_repository_file_paths does not include the root path for example it will be something like ```Tests/resources/for_test_profile_paths.json```

```
pytest --path_to_tfm_root={ENTER YOUR ROOT PATH HERE} --TFM_repository_file_paths={Enter JSON file Path}
```

