##########################
Hardware Abstraction Layer
##########################

:Author: Edison Ai
:Organization: Arm Limited
:Contact: Edison Ai <edison.ai@arm.com>

:API Version: 0.9

************
Introduction
************
:term:`TF-M` :term:`HAL` is the interface to abstract hardware-oriented
operations and provides a set of APIs to the upper layers(:term:`SPM`,
:term:`RoT Service`). This design mainly focuses on the :term:`HAL` API in the
:term:`SPE` side used by :term:`TF-M` :term:`SPM` and Secure Partitions. The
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
:term:`TF-M` :term:`HAL` avoids a multiple level abstraction designs which cost
more resources. Part of the :term:`HAL` interfaces does not focus on exact
hardware component operations such as power on/off or PIN manipulation. Instead,
it proposes higher-level interfaces to reserve the implementation flexibility to
the platform vendors.

:term:`TF-M` :term:`HAL` is designed to make it easy to use the hardware and
make it easy to develop the :term:`SPM` and :term:`RoT Service` that needs to
access the devices.

This design provides a reference to the platform porting and lets the platform
vendor easier and quicker to port :term:`TF-M` to their platform.

********
Overview
********
This section provides an overview of the abstraction layer structure.

.. figure:: media/hal_structure.png

:term:`TF-M` :term:`HAL` defines the data types and API prototypes only. The
actual implementation of these interfaces is provided by the platform related
sources.
Here lists a minimal set of necessary functionalities:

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
This section describes the guideline used in the design of :term:`HAL`, which
includes the function naming, macro, prototype, etc.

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
The function description should include these pieces of information:

  - **Prototype**: Function prototype.
  - **Description**: Description of what this function does.
  - **Parameter**: The type of every input and output parameter, and their
    usages.
  - **Return Values**: Return values and descriptions.
  - **Note**: Additional information.

Macro
=====
The macro naming is the same as function naming, the format is this:

``TFM_HAL_[XXX]``

Types
=====
The type naming is the same as function naming, the format is this:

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
This section describes the version policy of the :term:`TF-M` :term:`HAL`, which
includes the version format, version update policy, and version checking, etc.

Version Format
==============
The version format includes two parts: the major version and the minor version.
And they are encoded as follows:

  - version[15:8] - major version number.
  - version[7:0] - miner version number.

.. note::
  An implementation of this version of the design, v0.9, must be 0x0009.

Update Policy
=============
The version number updating follows below policy:

  - **Major version**: Each increment contains breaking changes and resets minor
    to ZERO.
  - **Minor version**: Each increment contains backward compatible features.

Implementation Version
======================
This macro indicates the implementation version of the :term:`TF-M` :term:`HAL`
design the platform conforms to.

In current design, the ``TFM_HAL_IMPLEMENTATION_VERSION`` is defined as:

.. code-block:: c

  #define TFM_HAL_IMPLEMENTATION_VERSION (0x0009U)

The platform should provide a dedicated header file
``tfm_hal_implementation_version.h`` to place its implementation version.

Support Version
===============
This macro indicates the support version of the :term:`TF-M` :term:`HAL` design
the :term:`TF-M` conforms to.

In current design, the ``TFM_HAL_VERSION`` is defined as:

.. code-block:: c

  #define TFM_HAL_VERSION (0x0009U)

Version Checking
================
:term:`TF-M` inquires the platform-implemented :term:`HAL` version and compares
it to its implemented version to check the compatibility of the different
versions between :term:`TF-M` and the platforms. The version checking happens
while during building.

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
This design uses the convention that the negative values indicate an error, and
zero and positive values indicate success.
Here is the general list. The detailed usage for each error code would be
described in the API introduction sections.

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

TFM_HAL_ERROR_MEM_FAULT
-----------------------
Status code to indicate that the memory check failed.

.. code-block:: c

  #define TFM_HAL_ERROR_MEM_FAULT ((tfm_hal_status_t)-7)

***************************
API Definition for TF-M SPM
***************************
Platform API
============
The platform API is a higher-level abstraction layer of the platform, other than
a dedicated API set for a special hardware device.

Macros
------
Platform Measurement Flag
^^^^^^^^^^^^^^^^^^^^^^^^^
The measurement flag provides a hint of what the platform initialization has
done.

It provides a way to check the initialization alignment between :term:`TF-M` and
platform. For example, in the TrustZone(TZ) system, :term:`SPM` needs to assign
TrustZone related settings, and it is a problem if the platform does not
implement that. This is also a potential expansion for implementing the measured
boot.

The platform needs to set the related flag rightly after each operation and
return the operated flags to :term:`TF-M`.

TFM_HAL_MEASUREMENT_ISOLATION
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
This value indicates an isolation measurement.

Properties: Required.

.. code-block:: c

  #define TFM_HAL_MEASUREMENT_ISOLATION 0x0001U

TFM_HAL_MEASUREMENT_INTERRUPT
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
This value indicates an interrupt measurement.

Properties: Required if interrupt function is enable.

.. code-block:: c

  #define TFM_HAL_MEASUREMENT_INTERRUPT 0x0002U

TFM_HAL_MEASUREMENT_RESET
~~~~~~~~~~~~~~~~~~~~~~~~~
This value indicates a system reset measurement.

Properties: Required.

.. code-block:: c

  #define TFM_HAL_MEASUREMENT_RESET 0x0004U

TFM_HAL_MEASUREMENT_SPM_LOG
~~~~~~~~~~~~~~~~~~~~~~~~~~~
This value indicates a :term:`SPM` log measurement.

Properties: Required if :term:`SPM` log function is enable.

.. code-block:: c

  #define TFM_HAL_MEASUREMENT_SPM_LOG 0x0008U

TFM_HAL_MEASUREMENT_PARTITION_LOG
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
This value indicates a partition log measurement.

Properties: Required if the partition log function is enable.

.. code-block:: c

  #define TFM_HAL_MEASUREMENT_PARTITION_LOG 0x0010U

Types
-----
Memory Information Type
^^^^^^^^^^^^^^^^^^^^^^^
This enum is used by `tfm_hal_get_meminfo()`_ to indicate which memory type it
wants to retrieve. Its definition is this:

.. code-block:: c

  enum tfm_hal_meminfo_t {
    TFM_HAL_MEMINFO_NS_ENTRY_AREA = 1,
    TFM_HAL_MEMINFO_NS_LAUNCH_ADDR,
    TFM_HAL_MEMINFO_PARTITION_META_POINTER
  };

Each attribute is described in detail below:

  - ``TFM_HAL_MEMINFO_NS_ENTRY_AREA``: Indicates a non_secure entry area.
  - ``TFM_HAL_MEMINFO_PARTITION_META_POINTER``: Indicates a partition metadata
    pointer. For more information about metadata please refer to
    :doc:`Secure Partition Runtime Library
    </docs/design_documents/tfm_secure_partition_runtime_library>`.
  - ``TFM_HAL_MEMINFO_NS_LAUNCH_ADDR``: Indicates the launch address of the
    non-secure image.

Functions
---------
tfm_hal_init_platform()
^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_init_platforperformsm(void)

**Description**

This function performs the platform-specific initialization.

The detailed operations are list as follows:

  - **Isolation Initialization**

    The corresponding measurement is `TFM_HAL_MEASUREMENT_ISOLATION`_.

    The isolation initialization is done here if it is not done yet and shrink
    the accessible region into the :term:`TF-M` :term:`SPM` region only if
    possible.

    The isolation initialization initializes the hardware used for isolation and
    sets the default configuration for them. These items need to be done:

      - Separates the secure world from the non-secure world, including all
        memory and peripherals.
      - Configures the secure memory access rules according to the below memory
        access table:

        .. table:: Memory access table
          :widths: auto

          ================== ============== ================== ================
          **Type**            **Readable**  **Writable**       **Executable**
          ================== ============== ================== ================
          Code                Yes           No                 Yes
          Constant data       Yes           No                 No
          Private data        Yes           Yes                No
          ================== ============== ================== ================

      - The platform can decide if the default configuration is enabled to
        manage the memory and peripherals. And these default configurations
        could be re-configured when the partition initialing by
        `tfm_hal_create_isolation_region()`_.
      - In isolation level 2, separates the :term:`Application RoT` from
        :term:`PSA RoT`.

  - **Interrupt Initialization**

    The corresponding measurement is `TFM_HAL_MEASUREMENT_INTERRUPT`_.

    Configures the interrupt resource, like target state.

  - **System Reset Configuration**

    The corresponding measurement is `TFM_HAL_MEASUREMENT_RESET`_.

    Configures the system reset request properties.

  - **SPM LOG Configuration**

    The corresponding measurement is `TFM_HAL_MEASUREMENT_SPM_LOG`_.

    Configures the log device used by the :term:`TF-M` :term:`SPM`.

  - **Partition LOG Configuration**

    The corresponding measurement is `TFM_HAL_MEASUREMENT_PARTITION_LOG`_.

    Configures the log device used by the Secure Partition.

This function is called during system early startup after architecture
initialization and platform common initialization finish.

The platform needs to set the related measurement bit after each operation and
return the final status to :term:`TF-M`. Then :term:`TF-M` checks the final
measurement status to confirm the alignment with the platform.

**Parameter**

- ``void`` - None.

**Return Values**

- ``>= 0`` - Success, measurement status.
- ``TFM_HAL_ERROR_GENERIC`` - Fail.

**Note**

- For the security of the system, there is no uninitialized function for the
  isolation.
- Vendor can double-check the security related hardware setting again here to
  ensure they are set correctly.
- Overriding architecture initialization and platform common initialization are
  possible.

tfm_hal_reset_platform()
^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  void tfm_hal_reset_platform(void)

**Description**

Resets the system.

The platform can uninitialize some resources before reset.

**Parameter**

- ``void`` - None

**Return Values**

- ``void`` - None

**Note**

This function should not return.

tfm_hal_get_meminfo()
^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_get_meminfo(enum tfm_hal_meminfo_t type,
                                       uintptr_t *base,
                                       size_t *len)

**Description**

This function is used by :term:`SPM` to retrieve below necessary platform
information:

- The base address and length of the veneer region.
- The base address and length of the Secure Partition metadata.
- The NS entry point. It is only required when TrustZone support.

**Parameter**

- ``type`` - Which target want to retrieve. Refer to `Memory Information Type`_
  for more detail.
- ``base`` - Output. The base address of the target.
- ``len`` - Output. The length of the target.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid input parameter.
- ``TFM_HAL_ERROR_GENERIC`` - Fail.

**Note**

Platform must provide the necessary data according to the
`Memory Information Type`_.

Loader API
==========
The Loader API loads the Secure Partition and secure services and provides
the necessary data to :term:`SPM`.

  - The platform needs to provide the entire partition information to
    :term:`SPM`, including the platform data space used by platform and runtime
    data space used by :term:`SPM`.
  - All platform data is provided by the platform, including memory information,
    device resources, interrupts, etc.
  - The runtime data is only used and managed by the :term:`SPM`.
  - The platform can decide how to place and configure data memory. But the
    runtime data must be writable.

.. note::
  Some data structures used in the loader API are defined and declared by the
  :term:`SPM`.

Types
-----
Partition Information
^^^^^^^^^^^^^^^^^^^^^
This structure describes the necessary information about the Secure Partition.

.. code-block:: c

  struct partition_t {
      const struct partition_static_t *p_static;
      void                            *p_platform;
      struct tfm_hal_interrupt_t      *p_interrupts;
      void                            *p_metadata;
      struct thread_t                 sp_thread;
      struct event_t                  event;
      struct list_node_t              msg_list;
      uint32_t                        signals_assigned;
      uint32_t                        signals_waited;
      uint32_t                        signals_asserted;
  };

Each attribute is described in detail below:

- **p_static**

  The static data are constant data for the partition. The structure
  ``partition_static_t`` is defined below:

  .. code-block:: c

    struct partition_static_t {
        uint32_t        psa_ff_ver;
        uint32_t        pid;
        uint32_t        flags;
        uint32_t        priority;
        sp_entry_point  entry;
        uintptr_t       stack_base_addr;
        size_t          stack_size;
        uintptr_t       heap_base_addr;
        size_t          heap_size;
        uint32_t        ndeps;
        uint32_t        deps[];
    };

  The description for each attribute is:

    - **psa_ff_ver**: The version value of the :term:`PSA-FF-M` exported from
      the manifest file.
    - **pid**: The Partition ID created by tools.
    - **flags**: The flags of the partition:

      - 0x01 - APPLICATION-ROT
      - 0x02 - PSA-ROT
      - 0x04 - IPC module

    - **priority**: The priority value of the partition thread according to
      the "priority" of the manifest file:

      - 0xFF - Low
      - 0x7F - Normal
      - 0x00 - High

    - **entry**: The entry point of the partition exported from the manifest
      file. The signature of sp_entry_point is:

      .. code-block:: c

        void sp_entry_point(void);

    - **stack_base_addr**: The stack base of the partition.
    - **stack_size**: The stack size of the partition.
    - **heap_base_addr**: The heap base of the partition.
    - **heap_size**: The heap size of the partition.
    - **ndeps**: The actually dependencies number of the partition.
    - **deps**: Dependencies array exported from the manifest file.

  .. note::

    There is a :term:`TF-M` tool to help to create and fill this static data
    structure from the manifest file.

- **p_platform**

  It provides the platform-specific information of a Secure Partition. It is
  just a ``void`` pointer in the :term:`HAL` header file and the actual
  definition is decided by the platform. It may have a different definition for
  each platform.

  The platform information must include these two parts:

    - All the properties of memory regions for the :term:`HAL` API functions
      that are prototyped in this document and are responsible for configuring
      the isolation of the Secure Partition. Such as code region, data region,
      zero-initialized region, stack region, and heap region(if exists).
    - All the properties of MMIO regions of the partition that are prototyped in
      this document and are responsible for configuring the isolation of the
      peripherals.

- **p_interrupts**

  The interrupt information of the partition. Please refer to `Interrupt
  Information`_ for more detail.

- **p_metadata**

  It provides the information of the partition metadata. For more information
  about metadata please refer to :doc:`Secure Partition Runtime Library
  </docs/design_documents/tfm_secure_partition_runtime_library>`.

The below attributes are just used by :term:`SPM` to manage the Secure
Partition.

- **sp_thread**

  The Secure Partition thread object, please refer TF-M source code for the
  detail definition of ``struct thread_t``.

- **event**

  The event object, please refer TF-M source code for the detail definition of
  ``struct event_t``.

- **msg_queue**

  The message queue, please refer TF-M source code for the detail definition of
  ``struct msg_queue_t``.

- **signals_assigned**: The assigned signals exported from the manifest.
- **signals_waited**: The waited signals passed by ``psa_wait()``.
- **signals_asserted**: The asserted signals have been triggered.

Service Information
^^^^^^^^^^^^^^^^^^^
This structure describes the necessary information about the secure service.

.. code-block:: c

  struct service_t {
      const struct service_static_t *p_static;
      struct partition_t            *p_owner;
      struct service_t              *p_next;
  };

Each attribute is described in detail below:

- **p_static**

  The static data are constant data for the service. The structure
  ``service_static_t`` is defined below:

  .. code-block:: c

    struct service_static_t {
        uint32_t signal;
        uint32_t sid;
        uint32_t non_secure_client;
        uint32_t version;
        uint32_t version_policy;
    };

  The description for each attribute is:

    - **signal**: Service signal.
    - **sid**: Service identifier.
    - **non_secure_client**: Whether callable by non-secure client.

      - 1: Non secure client can access.
      - 0: Non secure client cannot access.

    - **version**: Service version.
    - **version_policy**: Service version policy.

- **p_owner**: Which Secure Partition it belongs to.
- **p_next**: Pointer to the next service object.

Functions
---------
tfm_hal_load_partition()
^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_load_partition(uint32_t *load_data,
                                          struct partition_t **p_partition)

**Description**

Loads a Secure Partition and returns the partition description pointer.

**Parameter**

- ``load_data`` - in/out. Load data pointer. It is used by platform to save the
  necessary to find the related partition.

  - In the first call, the ``load_data`` pointer will not be ``NULL``, and the
    value of ``*load_data`` will be zero to indicate that no partition has been
    loaded. The platform needs to assign a new value to it for the following
    calling.
  - For others, it inputs the former output value.

- ``p_partition`` - in/out. Its possible values are:

  - ``NULL`` - Load finish, end of the load list.
  - Not ``NULL`` - Success, the pointer to the loaded partition information.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid input parameter.
- ``TFM_HAL_ERROR_GENERIC`` - Fail.

**Note**

The platform should provide all the memory resources related to the
``partition_t`` structure.

tfm_hal_load_service()
^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_load_service(uint32_t *load_data,
                                        struct service_t **p_service)

**Description**

Loads a secure service and returns the service description pointer.

**Parameter**

- ``load_data`` - in/out. Load data pointer. It is used by platform to save the
  necessary to find the related service.

  - In the first call, the ``load_data`` pointer will not be ``NULL``, and the
    value of ``*load_data`` will be zero to indicate that no partition has been
    loaded. The platform needs to assign a new value to it for the following
    calling.
  - For others, it inputs the former output value.

- ``p_service`` - in/out. Its possible values are:

  - ``NULL`` - Load finish, end of the load list.
  - Not ``NULL`` - Success, the pointer to the loaded service information.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid input parameter.
- ``TFM_HAL_ERROR_GENERIC`` - Fail.

**Note**

The platform should provide all the memory resources related to the
``service_t`` structure.

--------------

*Copyright (c) 2020, Arm Limited. All rights reserved.*
