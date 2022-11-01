.. _Kconfig_system:

##################
The Kconfig System
##################
Note::

    This is a temporay design document for review.
    Once the design is settled down.
    It will be converted to user/integration guides.

The Kconfig system is an additional tool for users to change configurations of TF-M.

.. figure:: kconfig_header_file_system.png

It consists of `The Kconfig tool`_ and the `The Kconfig files`_

The Kconfig system generates two config files for building options and component options respectively.
See `The Kconfig tool`_ for details.

****************
The Kconfig tool
****************
The Kconfig tool is a python script that helps to launch the menuconfigs and generate the following
config files:

- CMake config file

  Contains CMake cache variables of building options.
  This file should be passed to the CMake build system via command line option ``TFM_EXTRA_CONFIG_PATH``

- Header file

  Contains configurations in the header file system.
  They are categorized as ``Component Options`` in the config menus.
  Users should pass it to the build system via the command line option ``TFM_CONFIG_FILE``.

- Kconfig config file

  The Kconfig config file which contains all the above configurations.
  It is only used to allow users to make adjustments basing on the previous settings.
  The Kconfig tool will load it if it exists.

It is designed for easy use with very limited arguments.
It takes three arguments at maximum.

- The root Kconfig file
- Which UI to launch (GUIconfig or menuconfig)
- The output directory

The TF-M build system has also integrated the tool.
Users only need to set ``USE_KCONFIG_TOOL`` to ``ON/TRUE/1`` and CMake will launch the GUI menuconfig
for users to adjust configurations and automatically "load" the generated config files.
Note that only GUI menuconfig can be launched by CMake for the time being.

The tool does not take any default configurations, not even from platforms.
The values of configurations not changed by user are common default values.
They could be different with platform default values.
So the generated CMake config file should not override platform configurations.
It should be included after the platform configuration in CMake.

*****************
The Kconfig files
*****************
The Kconfig files are the files written in the Kconfig language to describe config options.
They also uses some Kconfiglib extensions such as ``osource`` and ``rsource`` so they can only work
with the Kconfiglib.

As configurations are split to two parts, the kconfig files os each module are split to two as well.
Both can be optional if there are no corresponding options.
And then the config menu can display the two types of configurations seprately as well.
