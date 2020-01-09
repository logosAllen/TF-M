#############################
TF-M Manifest Tool User Guide
#############################
This document describes what is the TF-M manifest tool, how to use it and how it
is used in the TF-M build system.

The target audiences are mainly platform integrators and Secure Partition
developers.

This document assumes that you have read the PSA Firmware Framework (FF-M) v1.0
[1]_ and the FF-M v1.1 extensions [2]_ thus have knowlege on the terminologies
such as Secure Partitions and manifests.

************
Introduction
************
The TF-M manifest tool is a python script provided along with the TF-M Secure
Partition Manager (SPM) as part of the firmware framework.

It is used to parse Secure Partition manifests and generate source header files
defined by FF-M [1]_ such as ``psa_manifest/pid.h`` and ``psa_manifest/sid.h``.
It also generates TF-M specific files such as linker script for isolation level
3 and the configuration header of SPM.

*********
Arguments
*********
The tool takes 5 arguments at most.

.. code-block:: bash

    tfm_parse_manifest_list.py [-h] -o out_dir
                               -m manifest list [manifest list ...]
                               -f file-list [file-list ...]
                               -c config-files [config-files ...]
                               [-q]

Output Directory
================
``-o out_dir, --outdir out_dir``

Required.

The directory to hold the output files.

Manifest Lists
==============
``-m manifest list [manifest list ...],
--manifest-lists manifest list [manifest list ...]``

Required.

A set of TF-M Secure Partition manifest list(s) which contains descriptions of
Secure Partition manifests in each for the tool to parse.

See `Manifest List`_ for details of manifest lists.

Files to Generate
=================
``-f file-list [file-list ...], --file-list file-list [file-list ...]``

Required.

A set of files that describes the files the tool should generate, including FF-M
defined ones and TF-M specific ones.

The ``tfm_generated_file_list.yaml`` is essential to build TF-M.

There are three files that are generated for each Secure Partition and they are
not in the generated file lists.

- Manifest definitions.
  Check FF-M [1]_ for details.

- ``partition_intermedia``
  TF-M specific, which holds the stacks of Secure Partitions.

- ``partition_load_info``
  TF-M specific, which contains the load information of Secure Partitions.

These files are generated to ``output_path`` specified by each Secure Partition.

Refer to `Generated File List`_ for more details.

Configuration Header Files
==========================
``-c config-files [config-files ...],
--config-files config-files [config-files ...]``

Required.

A set of header files which contain build configurations that are required by
the tool, with the format of

.. code-block::

    #define CONFIG_NAME   VALUE

The configurations can be divided into two categaries.

- Generic configurations:

  - ``PSA_FRAMEWORK_ISOLATION_LEVEL``

    The isolation level. Valid values are ``[1, 2, 3]``.

  - ``CONFIG_TFM_SPM_BACKEND``

    The backend of SPM. Valid values are ``[SFN, IPC]``.

- Secure Partition switch<any better naming?> configurations

  Configurations used to enable or disable Secure Partitions.
  The configuration names must match the values of ``conditional`` attributes in
  `Manifest List`_. Valid values are ``[0, 1]``.

The configurations can be split to multiple files corresponding to the multiple
manifest lists.

Quiet mode
==========
``-q, --quiet``

Optional.

Reduces log messages, only warnings and errors will be printed.

**************
Example Usages
**************

.. code-block:: bash

  python tools/tfm_parse_manifest_list.py -o buld_tfm -m tfm_manifest_list.yaml -f tfm_generated_file_list.yaml -c manifest_configs.h

*************
Manifest List
*************
A manifest list is a YAML [3]_ file that describes a set of Secure Partition
manifests.

It must contain a ``manifest_list`` attribute which collects the descriptions
of Secure Partition manifests.

Each item in the ``manifest_list`` must contain the following attributes.

- ``name``

  Descriptive information for the tool to refer to the Secure Partition, for
  example in logs.

- ``manifest``

  The manifest file of the Secure Partition defined by FF-M.

  Both absolute path and relative path to the manifest list are supported.
  Enviroment variables are supported in the path.

- ``output_path``

  The directory to hold the Secure Partition specific output files mentioned in
  `Files to Generate`_.
  Both absolute path and relative path to the directory specified by
  ``-o/--outdir`` are supported.
  Enviroment variables are supported in the path.

  The directory can used to refer to the generated sources and headers for
  developing the Secure Partition.
  See :doc:`Adding Secure Partition <tfm_secure_partition_addition>`
  for more details.

- ``conditional``

  The configuration to enable or disable this Secure Partition.
  The value must be defined in one of the `Configuration Header Files`_.
  If it is not set, the Secure Partition is always enabled.

- ``pid``

    The Secure Partition ID (PID).
    For non-test purpose Secure Partitions, it is required.
    See :doc:`Adding Secure Partition <tfm_secure_partition_addition>`
    for the PID allocations.

    For test purpose Secure Partitions, this attribute is optional.
    The manifest tool assigns one for the Secure Partition.
    The value is not guaranteed to the same for different builds.

- ``linker_pattern``

  The information for linker to place the symbols of the Secure Partition.
  It is only required if you are using the linker scripts provided by TF-M.
  Each Secure Partition is expected to be built as a library.

  The name of the library must follow the format of
  ``tfm_<type>_partition_<name>``.
  The valid value for ``<type>`` is ``[psa_rot, app_rot]`` depends on the type
  of the Secure Partition.
  The ``<name>`` is any string to distinguish the Secure Partition with others.

  - ``library_list``, must be ``*tfm_*partition_<name>.*``.

  - ``object_list``

    Any object files containing symbols belonging to the Secure Partition but
    are not included in the Secure Partitions library.

*******************
Generated File List
*******************
A generated file list is YAML file that describes the files to be generated by
the manifest tool.

It must contain a ``file_list`` attribute which collects the files to generate.

Each item in the ``file_list`` must contain the following attributes.

- ``template``

  The TF-M manifest tool uses Jinja2 [4]_ template engine for file generations.
  This attribute is a file path of a template.
  It can be a relative path to TF-M root directory or an absolute path.
  Enviroment variables are supported in the path.

- ``output``

  The output file of the ``template``.
  Both absolute path and relative path to the directory specified by
  ``-o/--outdir`` are supported.
  Enviroment variables are supported in the path.

**************************
Usage in TF-M Build System
**************************
In the TF-M build system, the manifest tool is invoked during building
automatically. 
The manifest lists are passed to the manifest tool via the ``TFM_MANIFEST_LIST``
CMake configuration.
The default value is the ``tfm_manifest_list.yaml``.
It can be overridden or appended with other manifest lists.

Corresponding manifest lists of test Secure Partitions are appended if either
TF-M regression or PSA compliance tests are enabled.

The generated file lists are passed via ``GENERATED_FILE_LISTS``.
It can be also overridden or appended with other file lists.

Paths in manifest lists and generated file lists can have CMake varibles.
The lists must be processed by ``configure_file()`` [5]_ before passing to the
manifest tool.
And the paths must be absolute paths.

The configuration header file is generated by the build system automatically.

**********
References
**********

.. [1] `FF-M v1.0 Specification <https://developer.arm.com/-/media/Files/pdf/PlatformSecurityArchitecture/Architect/DEN0063-PSA_Firmware_Framework-1.0.0-2.pdf?revision=2d1429fa-4b5b-461a-a60e-4ef3d8f7f4b4>`__

.. [2] `FF-M v1.1 Extention <https://documentation-service.arm.com/static/600067c09b9c2d1bb22cd1c5?token=>`__

.. [3] `YAML <https://yaml.org/>`__

.. [4] `Jinja2 <https://jinja.palletsprojects.com/en/3.1.x/>`__

.. [5] `configure_file() <https://cmake.org/cmake/help/latest/command/configure_file.html>`__

--------------

*Copyright (c) 2022, Arm Limited. All rights reserved.*
