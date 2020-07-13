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

  enum tfm_hal_status_t {
      TFM_HAL_ERROR_MEM_FAULT = CHAR_MIN,
      TFM_HAL_ERROR_MAX_VALUE,
      TFM_HAL_ERROR_BAD_STATE,
      TFM_HAL_ERROR_NOT_SUPPORTED,
      TFM_HAL_ERROR_INVALID_INPUT,
      TFM_HAL_ERROR_NOT_INIT,
      TFM_HAL_ERROR_GENERIC,
      TFM_HAL_SUCCESS = 0
  };

Error Codes
===========
Negative values indicate an error. Zero and positive values indicate success.

Here is the general list. The detailed usages for each error code are described
in the API introduction sections.

TFM_HAL_SUCCESS
---------------
Status code to indicate general success.

TFM_HAL_ERROR_GENERIC
---------------------
Status code to indicate an error that does not correspond to any defined failure
cause.

TFM_HAL_ERROR_NOT_INIT
----------------------
Status code to indicate that the module is not initialed.

TFM_HAL_ERROR_INVALID_INPUT
---------------------------
Status code to indicate that the input is invalid.

TFM_HAL_ERROR_NOT_SUPPORTED
---------------------------
Status code to indicate that the requested operation or a parameter is not
supported.

TFM_HAL_ERROR_BAD_STATE
-----------------------
Status code to indicate that the requested action cannot be performed in the
current state.

TFM_HAL_ERROR_MAX_VALUE
-----------------------
Status code to indicate that the current number has got the max value.

TFM_HAL_ERROR_MEM_FAULT
-----------------------
Status code to indicate that the memory check failed.

***************************
API Definition for TF-M SPM
***************************
This section describes the APIs defined for :term:`TF-M` :term:`SPM`.

Isolation API
=============
The :term:`PSA-FF-M` defines three isolation levels and a memory access rule to
provide diverse levels of securitiy. The isolation API provides the functions to
implement these requirements.

The platforms perform the actual protection hardware operations, while
:term:`SPM` provides the indicator and purpose for these operations - the
Isolation API connects these two layers.

Memory Access Attrubites
------------------------
The memory access attributes described in this section are used by
`tfm_hal_memory_has_access()`_ and `tfm_hal_update_memory_access()`_ as input
parameters. The data type is `uint32_t`.

The attributes are encoded as bit fields, you can logic OR them to have a
combination of the atrributes, for example
``TFM_HAL_MEM_ATTR_PRIVILEGED | TFM_HAL_MEM_ATTR_READABLE`` is privileged read only.

TFM_HAL_MEM_ATTR_EXECUTABLE
^^^^^^^^^^^^^^^^^^^^^^^^^^^
The memory is executable.

.. code-block:: c

  #define TFM_HAL_MEM_ATTR_EXECUTABLE (1UL << 0)

TFM_HAL_MEM_ATTR_READABLE
^^^^^^^^^^^^^^^^^^^^^^^^^
The memory is readable.

.. code-block:: c

  #define TFM_HAL_MEM_ATTR_READABLE (1UL << 1)

TFM_HAL_MEM_ATTR_WRITABLE
^^^^^^^^^^^^^^^^^^^^^^^^^
The memory is writable.

.. code-block:: c

  #define TFM_HAL_MEM_ATTR_WRITABLE (1UL << 2)

TFM_HAL_MEM_ATTR_UNPRIVILEGED
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
The memory is unprivileged mode accessable.

.. code-block:: c

  #define TFM_HAL_MEM_ATTR_UNPRIVILEGED (1UL << 3)

TFM_HAL_MEM_ATTR_PRIVILEGED
^^^^^^^^^^^^^^^^^^^^^^^^^^^
The memory is privileged mode accessable.

.. code-block:: c

  #define TFM_HAL_MEM_ATTR_PRIVILEGED (1UL << 4)

TFM_HAL_MEM_ATTR_DEVICE
^^^^^^^^^^^^^^^^^^^^^^^
The memory is a MMIO device.

.. code-block:: c

  #define TFM_HAL_MEM_ATTR_DEVICE (1UL << 5)

TFM_HAL_MEM_ATTR_NS
^^^^^^^^^^^^^^^^^^^
The memory is accessable from :term:`NSPE`

.. code-block:: c

  #define TFM_HAL_MEM_ATTR_NS (1UL << 6)

Types
-----

isolation_region_t
^^^^^^^^^^^^^^^^^^
A container for isolation information.

.. code-block:: c

  struct isolation_region_t {
      const uintptr_t start;
      const uintptr_t end;
      uint32_t attr;
  };

- `start` - start address of the isolation region
- `end` - end address of the isolation region
- `attr` - `Memory Access Attrubites`_ of the isolation region

APIs
----
tfm_hal_set_spe_boundary()
^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_set_up_spe_boundary(void)

**Description**

This API sets up the isolation boundary between the :term:`SPE` and the
:term:`NSPE`.
The setup should only include the isolations on what memories and what
peripherals the :term:`NSPE` can access.
:term:`NSPE` configurations such as what NS memories should be read-only and what NS
peripherals should be privileged access only are not in the scope of this API.
Correspondingly, neither are the :term:`SPE` configurations.

Take Arm Musca-B1 board as an exmaple, the typical implementations of this API
should be configurations of SAU, IDAU, PPC and MPC.

**Return Values**

- ``TFM_HAL_SUCCESS`` - the isolation boundary is set up.
- ``TFM_HAL_ERROR_GENERIC`` - the isolation boundary setup failed.

**Note**

This API should be called only once before the first time execution jumps to
the :term:`NSPE`.

tfm_hal_isolation_init(void)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_isolation_init(void)

**Description**

This API initializes the isolation hardwares of :term:`SPE`.
It should also clean all the isolations regions if any.
It is called by :term:`SPM` before setting up any isolations.

tfm_hal_update_memory_access()
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  enum tfm_hal_status_t tfm_hal_update_memory_access(
                                       const struct isolation_region_t *regions,
                                       uint32_t cnt,
                                       uint32_t idx_start,
                                       uint32_t idx_end);

**Description**

This API updates the memory access permissions to set up isolation boundaries
inside the :term:`SPE` such as :term:`PSA RoT` isolation boundary and Partition
isolation boundary.

**Parameter**

- ``regions`` - The list of the isolation regions to be set up.
- ``cnt`` - The count of the ``regions`` list.
- ``idx_start`` - The start index of regions to update.
- ``idx_end`` - The end index of regions to update.

Region index is the position of one isolation region in the whole isolation
region list in :term:`SPE`. The platforms define the isolation region list.
The index starts from zero.
It is used as the identification of the isolation regions for :term:`SPM`.
It can be used by isolation hardwares such as :term:`MPU` to identify regions as
well.

**Return Value**

- ``TFM_HAL_SUCCESS`` - The memory access has been updated.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid inputs.
- ``TFM_HAL_ERROR_MAX_VALUE`` - The ``idx_start`` exceeds the supported number
  of memories regions
- ``TFM_HAL_ERROR_GENERIC`` - Any other errors occurred.

**Note**

Depends on the values of ``cnt``, ``idx_start`` and ``idx_end``, this API could
enable or disable isolation regions or do them both in one call:

- ``cnt == (idx_end - idx_start + 1)``

  * Enables ``cnt`` of ``regions`` from ``idx_start`` to ``idx_end``

- ``cnt == 0``

  * Disables isolation regions from ``idx_start`` to ``idx_end``

    In this case, the ``regions`` will be ``NULL``.

- ``cnt > 0 && cnt < (idx_end - idx_start + 1)``

  * Enables ``cnt`` of ``regions`` from ``idx_start`` to (``idx_start`` + ``cnt``
    - 1)
  * Disables isolation regions from (``idx_start`` + ``cnt``) to ``idx_end``

tfm_hal_memory_has_access()
^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_memory_has_access(const uintptr_t base,
                                             size_t size,
                                             uint32_t attr)

**Description**

This API checks if the memory region defined by ``base`` and ``size`` has the
given atrributes - ``attr``.
The attrubites can include :term:`NSPE` access, privileged mode, and read-write
permissions.

**Parameter**

- ``base`` - The base address of the region.
- ``size`` - The size of the region.
- ``attr`` - The `Memory Access Attrubites`_.

**Return Values**

- ``TFM_HAL_SUCCESS`` - The memory region has the access permissions.
- ``TFM_HAL_ERROR_MEM_FAULT`` - The memory region does not have the access
  permissions.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid inputs.
- ``TFM_HAL_ERROR_GENERIC`` - An error occurred.

--------------

*Copyright (c) 2020, Arm Limited. All rights reserved.*
