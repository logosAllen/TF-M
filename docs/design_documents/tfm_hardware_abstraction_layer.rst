###############################
TF-M Hardware Abstraction Layer
###############################

:Author: Edison Ai
:Organization: Arm Limited
:Contact: Edison Ai <edison.ai@arm.com>

*******************
About this document
*******************
Release Information
===================

.. table::
  :widths: auto

  ============ ============== =================================================
  Date         Version        Change
  ============ ============== =================================================
  May 2020     0.9            Initial version.
  ============ ============== =================================================

Terms and Abbreviations
=======================
Refer the document :doc:`Glossary </docs/glossary>` for terms and abbreviations.

************
Introduction
************
:term:`TF-M` :term:`HAL` is the interface to abstract hardware-oriented
operations and provides a set of APIs to the upper layers(:term:`SPM`,
:term:`RoT Service`). This design mainly focuses on the :term:`HAL` API in the
:term:`SPE` side used by :term:`TF-M` term:`SPM` and Secure Partitions. The
platform related architecture operations are covered in defined :term:`HAL`
interfaces. Other architecture operations such as context management are
architecture common, not platform-specific. The data types and APIs of
:term:`HAL` are defined in this document.

.. note::
  :term:`TBSA-M` provides the hardware requirements for security purposes.
  :term:`TF-M` :term:`HAL` design tries to reference :term:`TBSA-M`
  recommendations in the interfaces but from the software perspective only.
  Please reference :term:`TBSA-M` for your security hardware design.

Design Goals
============
Abstraction of Hardware
-----------------------
:term:`TF-M` :term:`HAL` is designed to simplify the integration effort on
different platforms. As :term:`TF-M` runs on resource-constrained devices, the
:term:`TF-M` :term:`HAL` avoids a multiple level abstraction design which costs
more resources. Part of the :term:`HAL` interfaces does not focus on exact
hardware component operations such as power on/off or PIN manipulation. Instead,
it proposes higher-level interfaces to reserve the implementation flexibility to
the platform vendors.

:term:`TF-M` :term:`HAL` is designed to make it easy to use the hardware and
make it easy to develop the term:`SPM` and term:`RoT Service` that need to
access the devices.

Portability
-----------
More and more platforms will be supported in :term:`TF-M` in the future, this
design provides direction to the platform porting and lets the platform vendor
easier and quicker to port :term:`TF-M` to their platform.

********
Overview
********
This section provides an overview of the abstraction layer structure.

.. figure:: media/tfm_hal_structure.png

:term:`TF-M` :term:`HAL` defines the data types and API prototypes only. The
actual implementation of these interfaces is provided by the platform related
sources.
Here lists a minimal set of necessary functionalities.:

- **Isolation API**: Provides the necessary isolation functionalities required
  by the :term:`PSA-FF-M` and :term:`TBSA-M`, and provides functions to
  :term:`SPM` to check the validate of memory access.
- **Platform API**: Provides the platform initialization, platform-specific
  memory information getting, system reset, etc.
- **Loader API**: Provides the function to load partition and service and
  provides the necessary data to :term:`SPM`.
- **Log dev API**: Provides the log system functions.
- **Interrupt API**: Provides the interrupt functions.

.. note::
  - There is a non-secure :term:`HAL` that focuses on the mailbox operation API
    for Dual-core topology. For more information please refer to
    :doc:`Mailbox Design in TF-M on Dual-core System
    </docs/design_documents/dual-cpu/mailbox_design_on_dual_core_system>`.
  - The minimal :term:`TF-M` :term:`HAL` is sufficient for Secure Partitions to
    operate using customized peripheral interfaces. To provide easier
    portability for the Secure Partitions, a Secure Partition :term:`HAL` design
    is provided in this design too.
  - The debug mechanisms give the external entity the corresponding right to
    access the system assets. :term:`TF-M` ensures that the external entity is
    permitted access to those assets. Currently, :term:`TF-M` only needs the
    debug authentication. The whole debug mechanism and related :term:`HAL` will
    be enhanced in the future. Please refer to the :doc:`Debug authentication
    settings section </platform/readme>` for more detail.

****************
Design Principle
****************
This section describes the guideline used in the design of :term:`HAL`, include
the function naming, macro, prototype, etc.

Function
========
Name
----
The function naming follows this rule:

  ``tfm_hal_[function]``

- **tfm**: indicates this is belong to :term:`TF-M` project.
- **hal**: indicates this is a :term:`HAL` function.
- **[function]**: indicates the real function name.

Description
-----------
The function description should include these information:

- **Prototype**: Function prototype.
- **Description**: Description of what this function does.
- **Parameter**: The type of every input and output parameter, and their usages.
- **Return Values**: Return values and descriptions.
- **Note**: Additional information.

Macro
=====
The macro naming is same as function naming, the format is this:

``TFM_HAL_[XXX]``

Types
=====
The type naming is same as function naming, the format is this:

``tfm_hal_[xxx]_t``

Addition to the function naming:

- **t**: indicates it is a type;

************
Source Files
************
This section describes the source file of the :term:`TF-M` :term:`HAL`, includes
the header and c files.

tfm_hal_defs.h
==============
This file contains the common macro and type definitions, please refer to
`Status Codes`_ for the detail definitions.

tfm_hal_[module].[h/c]
======================
Other header and c files are classified by the modules, such as isolation,
platform, interrupt, devices, etc.

.. note::
  There are some shared files in the platform folder include the implemented
  :term:`HAL` APIs. The platform vendor can use them directly but need to
  implement all the sub APIs.

**********
Versioning
**********
This section describes the version policy of the :term:`TF-M` :term:`HAL`,
includes the format, update, check, etc.

Version Format
==============
The version format includes two parts: major version and minor version. And they
are encodes as follow:

- version[15:8] - major version number.
- version[7:0] - miner version number.

An implementation of this version of the design, v0.9, must be 0x0009.

Update Policy
=============
The version number updating follows below policy:

- **Major version**: Incompatible API changes.
- **Minor version**: Adds functionality in a backwards compatible manner.

Implementation Version
======================
This macro indicates the implementation version of the :term:`TF-M` :term:`HAL`
design the platform conforms to.

.. code-block:: c

  #define TFM_HAL_IMPLEMENTATION_VERSION (0x0009U)

A dedicated header file ``tfm_hal_implementation_version.h`` is needed to place
the platform implementation version.

Support Version
===============
This macro indicates the support version of the :term:`TF-M` :term:`HAL` design
the :term:`TF-M` conforms to.

.. code-block:: c

  #define TFM_HAL_VERSION (0x0009U)

Version Checking
================
:term:`TF-M` inquires the platform-implemented :term:`HAL` version and compares
to its implemented version to check the compatibility of the different versions
between :term:`TF-M` and the platforms. The version checking is happened while
code building.

************
Status Codes
************
These are common status and error codes for all :term:`HAL` APIs.

Types
=====
tfm_hal_status_t
----------------
This is a status code to be used as the return type of :term:`HAL` APIs.

.. code-block:: c

  typedef int32_t tfm_hal_status_t

Error Codes
===========
All error codes are negative types. Here is the general list. Detail usage of
each error code would be described in the API introduction section.

TFM_HAL_SUCCESS
---------------
Status code to indicate general success.

.. code-block:: c

  #define TFM_HAL_SUCCESS ((tfm_hal_status_t)0)

TFM_HAL_ERROR_GENERIC_ERROR
---------------------------
Status code to indicate an error that does not correspond to any defined failure
cause.

.. code-block:: c

  #define TFM_HAL_ERROR_GENERIC_ERROR ((tfm_hal_status_t)-1)

TFM_HAL_ERROR_NOT_INIT
----------------------
Status code to indicate that the module is not initialed.

.. code-block:: c

  #define TFM_HAL_ERROR_NOT_INIT ((tfm_hal_status_t)-2)

TFM_HAL_ERROR_INVALID_INPUT
---------------------------
Status code to indicate that the input is invalid.

.. code-block:: c

  #define TFM_HAL_ERROR_INVALID_INPUT ((tfm_hal_status_t)-3)

TFM_HAL_ERROR_NOT_SUPPORTED
---------------------------
Status code to indicate that the requested operation or a parameter is not
supported.

.. code-block:: c

  #define TFM_HAL_ERROR_NOT_SUPPORTED ((tfm_hal_status_t)-4)

TFM_HAL_ERROR_BAD_STATE
-----------------------
Status code to indicate that the requested action cannot be performed in the
current state.

.. code-block:: c

  #define TFM_HAL_ERROR_BAD_STATE ((tfm_hal_status_t)-5)

TFM_HAL_ERROR_MAX_VALUE
-----------------------
Status code to indicate that current number has got the max value.

.. code-block:: c

  #define TFM_HAL_ERROR_MAX_VALUE ((tfm_hal_status_t)-6)

TFM_HAL_ERROR_MEM_CHECK
-----------------------
Status code to indicate that the memory check failed.

.. code-block:: c

  #define TFM_HAL_ERROR_MEM_CHECK ((tfm_hal_status_t)-7)

--------------

*Copyright (c) 2020, Arm Limited. All rights reserved.*
