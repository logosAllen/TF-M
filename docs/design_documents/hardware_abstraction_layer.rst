##########################
Hardware Abstraction Layer
##########################

:Organization: Arm Limited
:Contact: tf-m@lists.trustedfirmware.org

:API Version: 0.9

************
Introduction
************
:term:`TF-M` :term:`HAL` abstracts the hardware-oriented and platform specific
operations on the :term:`SPE` side and provides a set of APIs to the upper
layers such as :term:`SPM`, :term:`RoT Service`.
The :term:`HAL` aims to cover the platform different aspects whereas common
architecturally defined aspects are done generically within the common
:term:`SPE`.
In some cases, although the operations are defined architecturally,
it may not be possible to generalize implementations because lots of information
is only known to platforms.
It is more efficient to define a :term:`HAL` API for those architectural
operations as well.

.. note::
  :term:`TBSA-M` provides the hardware requirements for security purposes.
  :term:`TF-M` :term:`HAL` tries to reference :term:`TBSA-M` recommendations in
  the interfaces from the software perspective only. Please reference
  :term:`TBSA-M` for your security hardware design.

Design Goals
============
:term:`TF-M` :term:`HAL` is designed to simplify the integration efforts on
different platforms.

:term:`TF-M` :term:`HAL` is designed to make it easy to use the hardware and
develop the :term:`SPM` and :term:`RoT Service` which need to access the
devices.

:term:`TF-M` :term:`HAL` is designed to make the structure clearer and let the
:term:`TF-M` mainly focus on :term:`PSA` implementation.

********
Overview
********
This section provides an overview of the abstraction layer structure.

.. figure:: media/hal_structure.png

Here lists a minimal set of necessary functionalities:

  - **Isolation API**: Provides the necessary isolation functionalities required
    by the :term:`PSA-FF-M` and :term:`TBSA-M`, and provides APIs to :term:`SPM`
    to check the permissions of memory access.
  - **Platform API**: Provides the platform initialization, platform-specific
    memory information, system reset, etc.
  - **Loader API**: Provides the functions to load partitions and services and
    provides the necessary data to :term:`SPM`.
  - **Log dev API**: Provides the log system functions.
  - **Interrupt API**: Provides the interrupt functions.

.. note::
  - There is a non-secure :term:`HAL` that focuses on the mailbox operation API
    for Dual-core topology. For more information about it, please refer to
    :doc:`Mailbox Design in TF-M on Dual-core System
    </docs/design_documents/dual-cpu/mailbox_design_on_dual_core_system>`.
  - The minimal set of :term:`TF-M` :term:`HAL` is sufficient for Secure
    Partitions by using customized peripheral interfaces. To provide easier
    portability for the Secure Partitions, a Secure Partition :term:`HAL` is
    provided in this design too.
  - The debug mechanisms give the external entity the corresponding right to
    access the system assets. :term:`TF-M` ensures that the external entity is
    permitted access to those assets. Currently, :term:`TF-M` only needs the
    debug authentication. The whole debug mechanism and related :term:`HAL` will
    be enhanced in the future. Please refer to the :doc:`Debug authentication
    settings section </platform/readme>` for more detail.

*****************
Design Principles
*****************
As :term:`TF-M` runs on resource-constrained devices, the :term:`HAL` tries to
avoid multiple level abstractions which cost more resources.

Part of the :term:`HAL` interfaces does not focus on exact hardware operations
such as power on/off or PIN manipulation.
Instead, the :term:`HAL` abstracts higher-level interfaces to reserve the
implementation flexibility for the platform vendors.

The :term:`TF-M` :term:`HAL` should be easy to deprecate APIs and provide
compatibilities.
Any API incompatibility should be detected during building.

:term:`TF-M` relies on the :term:`HAL` APIs to be implemented correctly and
trusts the :term:`HAL` APIs.
:term:`TFM` can provide assertions to detect common programming errors but
essentially no further extensive checks will be provided.

************
Source Files
************
This section describes the source file of the :term:`TF-M` :term:`HAL`,
including the header and c files.

tfm_hal_defs.h
==============
This header file contains the definitions of common macros and types used by all
:term:`HAL` APIs. Please refer to `Status Codes`_ for detailed definitions.

tfm_hal_[module].[h/c]
======================
All other headers and c files are classified by the modules, such as isolation,
platform, interrupt, devices, etc.

.. note::
  There are common files in the platform folder include the implemented
  :term:`HAL` APIs. The platform vendors can use them directly but need to
  implement all the sub APIs.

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
Negative values indicate an error. Zero and positive values indicate success.

Here is the general list. The detailed usages for each error code are described
in the API introduction sections.

TFM_HAL_SUCCESS
---------------
Status code to indicate general success.

.. code-block:: c

  #define TFM_HAL_SUCCESS ((tfm_hal_status_t)0)

TFM_HAL_ERROR_GENERIC
---------------------
Status code to indicate an error that does not correspond to any defined failure
cause.

.. code-block:: c

  #define TFM_HAL_ERROR_GENERIC ((tfm_hal_status_t)-1)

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
Status code to indicate that the current number has got the max value.

.. code-block:: c

  #define TFM_HAL_ERROR_MAX_VALUE ((tfm_hal_status_t)-6)

TFM_HAL_ERROR_ACCESS_DENIED
---------------------------
Status code to indicate that the memory access check failed.

.. code-block:: c

  #define TFM_HAL_ERROR_ACCESS_DENIED ((tfm_hal_status_t)-7)

***************************
API Definition for TF-M SPM
***************************
Platform API
============
The platform API is a higher-level abstraction layer of the platform, other than
a dedicated API set for the special hardware devices.

APIs
----
tfm_hal_post_init()
^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_post_init(void)

**Description**

This API performs the platform-specific initialization.

This API is called after architecture and platform common initialization has
finished during system early startup.

**Parameter**

- ``void`` - None.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Init success.
- ``TFM_HAL_ERROR_GENERIC`` - Generic errors.

tfm_hal_system_reset()
^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  void tfm_hal_system_reset(void)

**Description**

This API performs a system reset.

The platform can uninitialize some resources before reset.

**Parameter**

- ``void`` - None

**Return Values**

- ``void`` - None

**Note**

This API should not return.

Isolation API
=============
The :term:`PSA-FF-M` defines three isolation levels and a memory access rule to
provide security. The isolation API provides the functions to implement these
requirements.

The platforms perform the actual protection hardware operations, while
:term:`SPM` provides the indicator and purpose for these operations - the
Isolation API connects these two layers.

Macros
------
TFM_HAL_ACCESS_MODE_READ
^^^^^^^^^^^^^^^^^^^^^^^^
This value is used by `tfm_hal_has_access_to_region()`_ to indicate a read
access mode.

.. code-block:: c

  #define TFM_HAL_ACCESS_MODE_READ 1U

TFM_HAL_ACCESS_MODE_READWRITE
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
This value is used by `tfm_hal_has_access_to_region()`_ to indicate a read-write
access mode.

.. code-block:: c

  #define TFM_HAL_ACCESS_MODE_READWRITE 2U

APIs
----
tfm_hal_create_isolation_region()
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_create_isolation_region(struct partition_t *partition)

**Description**

This API creates an isolation region and associates it with given
partition-specific platform data:

  - There is a "mmio_regions" in :term:`PSA-FF-M` which is a list of MMIO region
    objects the Secure Partition accesses to. The MMIO can be either peripheral
    or memory.The platform needs to configure all related MMIO regions with
    corresponding permission attributes before the Secure Partition accesses
    them.

**Parameter**

- ``partition`` - Partition structure for which the isolation will be created

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_GENERIC`` - Generic error.
- ``TFM_HAL_ERROR_NOT_INIT`` - The isolation is not initialized.
- ``TFM_HAL_ERROR_MAX_VALUE`` - The supported region has got the limitation.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid input parameter.

**Note**

- This function will be called before the jump to the Secure Partition.
- The "mmio_regions" could be a "number_region" or "named_region". For
  "number_region" which consists of address and size, it needs a tool to parse
  numbered elements and replace it to a pointer. For "named_region",
  :term:`TF-M` needs to know the detailed information about region address and
  size to catch the error that the MMIO regions overlap.
- There are some permission attributes in :term:`PSA-FF-M`, a tool needed to
  convert it to the real configuration value to the different platforms and put
  them in the data structure.

tfm_hal_destroy_isolation_region()
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t
    tfm_hal_destroy_isolation_region(struct partition_t *partition)

**Description**

This API destroys an isolation region and disassociates it from given
partition-specific platform data.

**Parameter**

- ``partition`` - Partition structure for which the isolation will be destroyed.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_GENERIC`` - Generic error.
- ``TFM_HAL_ERROR_NOT_INIT`` - The isolation is not initialized.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid input parameter.

**Note**

The platform should decide what detailed action needs to do. But the platform
should think about more about not to leak any security data. For example, keep
the attribute of peripheral in the secure state to prevent exposing it to the
non-secure world.

tfm_hal_switch_isolation_regions()
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t
    tfm_hal_switch_isolation_regions(struct partition_t *p_activate,
                                     struct partition_t *p_deactivate)

**Description**

This API switches the active isolation region by deactivating the region for
``p_deactivate`` and activating the ``p_activate``.

**Parameter**

- ``p_activate`` - The partition to be activated.
- ``p_deactivate`` - The partition to be deactivated.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_GENERIC`` - Generic error.
- ``TFM_HAL_ERROR_NOT_INIT`` - The isolation is not initialized.

**Note**

The parameters can be NULL to skip region-setting for absent partitions.

tfm_hal_config_isolation_region()
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_config_isolation_region(const void *base,
                                                   size_t size,
                                                   uint32_t mode,
                                                   bool privileged)

**Description**

This API configurates an isolation region with the given attributes.
The region is usually not associated with any paritions, for example the Secure
Partition metadata region.

**Parameter**

- ``base`` -  The start address of the isolation region.
- ``size`` -  The size of the isolation region.
- ``mode`` - Access mode:

  - `TFM_HAL_ACCESS_MODE_READ`_
  - `TFM_HAL_ACCESS_MODE_READWRITE`_

- `privileged` - Privileged execution or unprivileged execution:

  - ``true`` for privileged execution.
  - ``false`` for unprivileged execution.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_GENERIC`` - Generic error.
- ``TFM_HAL_ERROR_NOT_INIT`` - The isolation is not initialized.

**Note**

None.

tfm_hal_has_access_to_region()
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_has_access_to_region(const void *base,
                                                size_t size,
                                                uint32_t mode,
                                                bool is_non_secure,
                                                bool privileged)

**Description**

This API checks that, with the current isolation configurations whether the
region specified by ``base`` and ``size`` can be accessed with ``mode`` by
certain accesser with attrubtes ``is_non_secure`` and ``privileged`` mode.

:term:`SPM` needs to check if the caller of the PSA API is permitted to access
a memory range. The caller could come from secure or non-secure with privileged
execution or unprivileged execution.

**Parameter**

- ``base`` -  The start address of the region.
- ``size`` -  The size of the range.
- ``mode`` - Access mode:

  - `TFM_HAL_ACCESS_MODE_READ`_.
  - `TFM_HAL_ACCESS_MODE_READWRITE`_.

- ``is_non_secure`` - The security state:

  - ``true`` for non-secure.
  - ``false`` for secure.

- `privileged` - Privileged execution or unprivileged execution:

  - ``true`` for privileged execution.
  - ``false`` for unprivileged execution.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_ACCESS_DENIED`` - Access denied.

**Note**

None.

Log API
=======
The log API is used by the :term:`TF-M` :doc:`log system <tfm_log_system_design_document>`.
The log device could be uart, memory, usb, etc.

APIs
----
tfm_hal_output_partition_log()
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  int32_t tfm_hal_output_partition_log(const unsigned char *str, uint32_t len)

**Description**

This API is called by Secure Partition to output logs.

**Parameter**

- ``str`` - The pointer to the output string.
- ``len`` - String length in bytes.

**Return Values**

- Positive values - How many bytes are outputed through this function.
- ``TFM_HAL_ERROR_NOT_INIT`` - The log device is not initialed.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid inputs when ``str`` is ``NULL`` or
  ``len`` is zero.

**Note**

None.

tfm_hal_output_spm_log()
^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  int32_t tfm_hal_output_spm_log(const unsigned char *str, uint32_t len)

**Description**

This API is called by :term:`SPM` to output logs.

**Parameter**

- ``str`` - The pointer to the output string.
- ``len`` - String length in bytes.

**Return Values**

- Positive numbers - How many bytes are output through this function.
- ``TFM_HAL_ERROR_NOT_INIT`` - The log device is not initialed.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid inputs when ``pval`` == ``NULL``
  or ``len`` == 0.

**Note**

Please check :doc:`TF-M log system <tfm_log_system_design_document>` for more
information.

--------------

*Copyright (c) 2020, Arm Limited. All rights reserved.*
