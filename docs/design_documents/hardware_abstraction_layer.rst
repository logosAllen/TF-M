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
:term:`TF-M` :term:`HAL` abstracts the hardware-oriented operations on the
:term:`SPE` side and provides a set of APIs to the upper layers(:term:`SPM`,
:term:`RoT Service`). This document mainly covers the platform-difference part,
while not include the platform-common part. This document also defines the data
type and API of the :term:`HAL`.

.. note::
  :term:`TBSA-M` provides the hardware requirements for security purposes.
  :term:`TF-M` :term:`HAL` tries to reference :term:`TBSA-M` recommendations in
  the interfaces but from the software perspective only. Please reference
  :term:`TBSA-M` for your security hardware design.

Design Goals
============
:term:`TF-M` :term:`HAL` is designed to simplify the integration effort on
different platforms. As :term:`TF-M` runs on resource-constrained devices, the
:term:`TF-M` :term:`HAL` avoids a multiple level abstraction designs which cost
more resources. Part of the :term:`HAL` interfaces does not focus on exact
hardware component operations such as power on/off or PIN manipulation. Instead,
it proposes higher-level interfaces to reserve the implementation flexibility to
the platform vendors.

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

****************
Design Principle
****************
This section describes the design guideline of the :term:`TF-M` :term:`HAL`,
including the function naming, macro, prototype, etc.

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

- **t**: indicates it is a type.

************
Source Files
************
This section describes the source file of the :term:`TF-M` :term:`HAL`,
including the header and c files.

tfm_hal_defs.h
==============
This header file contains the definition of common macro and type used by all
:term:`HAL` APIs. Please refer to `Status Codes`_ for these detailed
definitions.

tfm_hal_[module].[h/c]
======================
All other headers and c files classify by the modules, such as isolation,
platform, interrupt, devices, etc.

.. note::
  There are common files in the platform folder include the implemented
  :term:`HAL` APIs. The platform vendors can use them directly but need to
  implement all the sub APIs.

**********
Versioning
**********
This section describes the version policy of the :term:`TF-M` :term:`HAL`,
including the version format, version update policy, and version checking, etc.

Version Format
==============
The version value is a 16-bit integer, and its format includes two parts: the
major version and the minor version. It is encoded as follows:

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
This value indicates the implementation version of the :term:`TF-M` :term:`HAL`
design the platform conforms to.

In current design, the ``TFM_HAL_IMPLEMENTATION_VERSION`` is defined as:

.. code-block:: c

  #define TFM_HAL_IMPLEMENTATION_VERSION (0x0009U)

The platform should provide a dedicated header file
``tfm_hal_implementation_version.h`` to place its implementation version.

Support Version
===============
This value indicates the support version of the :term:`TF-M` :term:`HAL` design
the :term:`TF-M` conforms to.

In current design, the ``TFM_HAL_VERSION`` is defined as:

.. code-block:: c

  #define TFM_HAL_VERSION (0x0009U)

Version Checking
================
:term:`TF-M` inquires the platform-implemented :term:`HAL` version and compares
it to its implemented version to check the compatibility of the different
versions between :term:`TF-M` and the platforms. The version checking happens
during the building.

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

TFM_HAL_ERROR_STORAGE_FAILURE
-----------------------------
Status code to indicate a storage failed.

.. code-block:: c

  #define TFM_HAL_ERROR_STORAGE_FAILURE ((tfm_hal_status_t)-8)

TFM_HAL_ERROR_BUFFER_TOO_SMALL
------------------------------
Status code to indicate an output buffer parameter is too small.

.. code-block:: c

  #define TFM_HAL_ERROR_BUFFER_TOO_SMALL ((tfm_hal_status_t)-9)

*****************
Sequence Diagrams
*****************
The following diagrams are to help to make the border between the platform and
:term:`SPM` stand out, and make it more easy to understand the :term:`HAL` API.

Initialization Sequence
=======================

.. uml::

  @startuml

  title Initialization Sequence

  participant pendSV
  participant SPM
  participant platform

  rnote over SPM
  Architecture and platform common initialization
  endrnote
  SPM -> platform: tfm_hal_init_platform()
  platform -> platform: init_isolation()
  platform -> platform: init_log()
  platform -> platform: init_interrupt()
  platform -> platform: init_reset()
  platform --> SPM: return

  loop for all Memory information Type
  SPM -> platform: tfm_hal_get_meminfo()
  return return
  end loop

  loop For all partitions
    SPM -> platform: tfm_hal_load_partition()
    return return
    SPM -> platform: tfm_hal_create_isolation_region()
    return return
    rnote over SPM
    Run time context initialization
    endrnote
    loop For all services in partition
      SPM -> platform: tfm_hal_load_service()
      return return
      rnote over SPM
      Initialize service related source
      Insert service to partition list
      endrnote
    end ' services
    loop For all interrupts in partition
      SPM -> platform: tfm_hal_config_irq()
      rnote over platform
      IRQ target state and priority setting
      endrnote
      return return
      SPM -> platform: tfm_hal_enable_irq()
      return return
    end ' interrupts
  end ' partitions
  SPM -> pendSV: start scheduler

  ... TF-M is in operational state ...

  @enduml

Partition Scheduling and operation
==================================

.. uml::

  @startuml

  title Partition scheduling and operation

  skinparam ParticipantPadding 30

  participant "Secure Partition" as SP
  participant SPM
  participant platform

  ... TF-M is in operational state ...

  rnote over SPM
  Select partition to be scheduled next.
  The selected partition is **not** the currently
  active partition
  end rnote

  rnote over SPM
  Check access right of caller partition to the
  parameters in the iovecs
  end rnote

  loop For all in_vecs
      SPM -> platform: tfm_hal_access_to_region()\nmode=TFM_HAL_ACCESS_MODE_READ
      return return
  end

  loop For all out_vecs
      SPM -> platform: tfm_hal_access_to_region()\nmode=TFM_HAL_ACCESS_MODE_READWRITE
      return return
  end

  SPM -> platform: tfm_hal_switch_isolation_regions()
  rnote over platform
  Deactivate the current *isolation region*
  and activate *the new one*
  end rnote
  return return
  SPM -> platform: tfm_hal_config_isolation_region()
  return return
  rnote over SPM
  Update metadata pointer to new partition
  end rnote

  SPM --> SP: schedule

  opt on print operations
      SP -> platform: tfm_hal_output_partition_log()
      return return
  end opt

  SP -> SPM: psa_*()

  ... TF-M is in operational state ...

  @enduml

Partition Interrupt handling
----------------------------

.. uml::

  @startuml

  title Interrupt handling

  participant "Secure Partition" as SP
  participant SPM
  participant platform

  ... TF-M is in operational state ...

  [-> SPM: interrupt

  SPM -> SPM: __disable_irq()

  SPM -> platform: tfm_hal_disable_irq()
  rnote over platform
  Disable the single interrupt that is being handled
  end rnote
  return return

  SPM -> SPM: __enable_irq()

  SPM --> SP: schedule

  rnote over SP
  handle interrupt signal
  end rnote

  SP -> SPM: psa_eoi()

  SPM -> platform: tfm_hal_clear_pending_irq()
  rnote over platform
  Clear pending IRQs of the single interrupt
  has been handled
  end rnote
  return return

  SPM -> platform: tfm_hal_enable_irq()
  rnote over platform
  Enable the single interrupt that has been handled
  end rnote
  return return

  SPM -->[: return

  ... TF-M is in operational state ...

  @enduml

Partition closing
-----------------

.. uml::

  @startuml

  title Partition closing

  ... TF-M is in operational state ...

  participant SPM
  participant platform

  rnote over SPM
  Close partition (make it unavailable for Secure and
  Non-Secure callers)
  end rnote

  SPM -> platform: tfm_hal_destroy_isolation_region()
  return return

  ... TF-M is in operational state with one less partition ...

  @enduml

System reset
------------

.. uml::

  @startuml

  title System reset

  participant SPM
  participant platform

  ... TF-M is in operational state ...

  rnote over SPM
  SPM decides to reset the hardware
  end rnote

  SPM -> platform: tfm_hal_reset_platform()

  rnote over platform
  This function executes system reset.

  **This function never returns**
  end rnote

  ... Restart ...

  @enduml

***************************
API Definition for TF-M SPM
***************************
Platform API
============
The platform API is a higher-level abstraction layer of the platform, other than
a dedicated API set for the special hardware devices.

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

  tfm_hal_status_t tfm_hal_init_platform(void)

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
This value is used by `tfm_hal_access_to_region()`_ to indicate a read access
mode.

.. code-block:: c

  #define TFM_HAL_ACCESS_MODE_READ 1U

TFM_HAL_ACCESS_MODE_READWRITE
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
This value is used by `tfm_hal_access_to_region()`_ to indicate a read-write
access mode.

.. code-block:: c

  #define TFM_HAL_ACCESS_MODE_READWRITE 2U

Functions
---------
tfm_hal_create_isolation_region()
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_create_isolation_region(struct partition_t *partition)

**Description**

Creates an isolation region and associates it with given partition-specific
platform data:

  - There is a "mmio_regions" in :term:`PSA-FF-M` which is a list of MMIO region
    objects the Secure Partition accesses to. The MMIO can be either peripheral
    or memory. In isolation levels 1, 2, and 3.The platform needs to configure
    all related MMIO regions with corresponding permission attributes before the
    Secure Partition accesses them.

**Parameter**

- ``partition`` - Partition information pointer, returns by
  `tfm_hal_load_partition()`_.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_GENERIC`` - Fail.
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

Destroys an isolation region and disassociates it from given partition-specific
platform data.

**Parameter**

- ``partition`` - Partition information pointer, return by
  `tfm_hal_load_partition()`_.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_GENERIC`` - Fail.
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

Switches the active isolation region by deactivating the region for
``p_deactivate`` and activating the ``p_activate``.

**Parameter**

- ``p_activate`` - The activated partition information pointer.
- ``p_deactivate`` - The deactivated partition information pointer.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_GENERIC`` - Fail.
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

Configures an isolation region to the dedicated access mode.

In isolation levels 2 and 3, the :term:`SPM` and Secure Partition are isolated
from each other, and some regions are read-only to the :term:`SPM` or Secure
Partition.

The :term:`SPM` needs to access some isolation regions in some situations, for
example, updating Secure Partition metadata. While :term:`SPM` maybe does not
have writable permission to these isolation regions by default. For example, to
provide the read-only function, the :term:`MPU` only can be configured as below:

  - Read-only by privileged code only or
  - Read-only by any privilege level

We have to choose "Read-only by any privilege level" to protect the Secure
Partition from write to it. Then the :term:`SPM` cannot write to this region by
default. We have to configure this region as "Read/write by privileged code
only" to let :term:`SPM` write it, and re-configure it to"Read-only by any
privilege level" before the jump to the Secure Partition.

This function is used to solve this problem to configure the isolation region
between the :term:`SPM` and Secure Partition.

**Parameter**

- ``base`` -  The start address of the range to check.
- ``size`` -  The size of the range to check.
- ``mode`` - Access mode:

  - `TFM_HAL_ACCESS_MODE_READ`_ for read.
  - `TFM_HAL_ACCESS_MODE_READWRITE`_ for write.

- `privileged` - Privileged execution or unprivileged execution:

  - ``true`` for privileged execution.
  - ``false`` for unprivileged execution.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_GENERIC`` - Fail.
- ``TFM_HAL_ERROR_NOT_INIT`` - The isolation is not initialized.

**Note**

None.

tfm_hal_access_to_region()
^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_access_to_region(const void *base,
                                            size_t size,
                                            uint32_t mode,
                                            bool ns_caller,
                                            bool privileged)

**Description**

Checks whether the current partition has access to a memory range.

:term:`SPM` needs to check if the caller of the PSA API is permitted to access
a memory range. The caller could come from secure or non-secure with privileged
execution or unprivileged execution.

**Parameter**

- ``base`` -  The start address of the range to check.
- ``size`` -  The size of the range to check.
- ``mode`` - Access mode:

  - `TFM_HAL_ACCESS_MODE_READ`_ for read.
  - `TFM_HAL_ACCESS_MODE_READWRITE`_ for write.

- ``ns_caller`` - Whether the current partition is non-secure:

  - ``true`` for non-secure.
  - ``false`` for secure.

- `privileged` - Privileged execution or unprivileged execution:

  - ``true`` for privileged execution.
  - ``false`` for unprivileged execution.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_MEM_FAULT`` - Fail.

**Note**

None.

Log API
=======
The :term:`TF-M` log :term:`HAL` API is used by the :term:`TF-M` log system. The
log device could be uart, memory, usb, etc.

Functions
---------
tfm_hal_output_partition_log()
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  int32_t tfm_hal_output_partition_log(const unsigned char *str, uint32_t len)

**Description**

Outputs the partition log.

**Parameter**

- ``str`` - The pointer to the output string.
- ``len`` - String length in bytes.

**Return Values**

- ``number`` - How many characters are output through this function.
- ``TFM_HAL_ERROR_NOT_INIT`` - The log device is not initialed.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - This ``str`` is ``NULL`` or the ``len`` is
  zero.

**Note**

None.

tfm_hal_output_spm_log()
^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  int32_t tfm_hal_output_spm_log(void *pval, size_t size)

**Description**

Outputs the :term:`SPM` log.

**Parameter**

- ``pval`` - The pointer to the output buffer.
- ``size`` - Buffer size in bytes.

**Return Values**

- ``number`` - How many characters are output through this function.
- ``TFM_HAL_ERROR_NOT_INIT`` - The log device is not initialed.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - ``pval`` == ``NULL`` or ``len`` == 0.

**Note**

None.

Interrupt API
=============
The interrupt API is only a system-level interrupt operation to control the NVIC
configuration. The device interrupt is managed by its device module. The
architecture interrupt is managed by the architecture module.

Types
-----
IRQ Function Pointer
^^^^^^^^^^^^^^^^^^^^
This attribute indicates the pointer of the IRQ hander function.

.. code-block:: c

  void (*tfm_hal_interrupt_isr_t)(struct partition_t *partition,
                                  psa_signal_t signal);

Interrupt information
^^^^^^^^^^^^^^^^^^^^^
The interrupt information of the partition. The definition of its structure is
this:

.. code-block:: c

  struct tfm_hal_interrupt_t {
      size_t count;
      struct partition_t *p_partition;
      tfm_hal_interrupt_isr_t isr;
      struct tfm_hal_irq_data_t irqs[];
  };

The description for each attribute is:

  - **count**: The number of IRQ's assigned to this partition (effectively the
    length of the 'irqs' array).
  - **p_partition**: The owner Secure Partition pointer.
  - **isr**: The ISR function pointer.
  - **irqs**: The array of the IRQ information, refer to `IRQ information`_.

IRQ information
^^^^^^^^^^^^^^^
The information of the IRQ. The definition of its structure is this:

.. code-block:: c

  struct tfm_hal_irq_data_t {
      int32_t line;
      psa_signal_t signal;
      uint32_t priority;
      bool secure_state;
  };

The description for each attribute is:

  - **line**: The IRQ line number.
  - **signal**: The signal value created by tools.
  - **priority**: The priority of the IRQ.
  - **secure_state**:

    - 'true' for secure.
    - 'false' for non-secure.

Functions
---------
tfm_hal_config_irq()
^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_config_irq(struct tfm_hal_interrupt_t *intr)

**Description**

Configures an interrupt, such as the priority, target state.

The precision of the priority value might be adjusted to match the available
priority bits in the underlying target platform.

**Parameter**

- ``intr`` - Interrupt information pointer.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_GENERIC`` - Fail.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid input parameter.

**Note**

The function will overwrite the default target state.

tfm_hal_enable_irq()
^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  void tfm_hal_enable_irq(int32_t irq_line)

**Description**

Enables an IRQ.

**Parameter**

- ``irq_line`` - The IRQ line to be enabled.

**Return Values**

- ``void`` - None.

**Note**

None.

tfm_hal_disable_irq()
^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  void tfm_hal_disable_irq(int32_t irq_line)

**Description**

Disables an IRQ.

**Parameter**

- ``irq_line`` - The IRQ line to be disabled.

**Return Values**

- ``void`` - None.

**Note**

None

tfm_hal_clear_pending_irq()
^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  void tfm_hal_clear_pending_irq(int32_t irq_line)

**Description**

Clears a pending IRQ.

**Parameter**

- ``irq_line`` - The IRQ to clear pending for.

**Return Values**

- ``void`` - None.

**Note**

None.

***********************************
API Definition for Secure Partition
***********************************
The Secure Partition(SP) :term:`HAL` mainly focuses on two parts:

  - Peripheral devices. The peripherals accessed by the :term:`TF-M` default
    Secure Partition.
  - Secure Partition abstraction support. The Secure Partition data need to be
    supported by the platform.

The Secure Partition abstraction support will be introduced in the peripheral
API definition.

Flash API
=========

There are two kinds of flash:

  - Internal flash. Accessed by the PSA internal Trusted Storage(ITS) module.
  - External flash. Accessed by the PSA Protected storage(PS) module.

.. note::
  It is not required that all the flashes are used as :term:`ITS` or :term:`PS`.
  So the flash API will cover two parts: common flash interfaces and :term:`ITS`
  and :term:`PS` extensions.

Macros
------
ITS extension
^^^^^^^^^^^^^
TFM_HAL_ITS_FLASH
~~~~~~~~~~~~~~~~~
This value specifies the internal flash variable used by ITS.

TFM_HAL_ITS_FLASH_AREA_ADDR
~~~~~~~~~~~~~~~~~~~~~~~~~~~
Defines the flash address where the internal trusted storage area starts.

TFM_HAL_ITS_FLASH_AREA_SIZE
~~~~~~~~~~~~~~~~~~~~~~~~~~~
Defines the size of the dedicated flash area for internal trusted storage in
bytes.

TFM_HAL_ITS_SECTORS_PER_BLOCK
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Defines the number of contiguous flash sectors to form a logical block in the
filesystem.

TFM_HAL_ITS_MAX_ASSET_SIZE
~~~~~~~~~~~~~~~~~~~~~~~~~~
Defines the maximum asset size to be stored in the ITS area. This size is used
to define the temporary buffers used by ITS to read/write the asset content
from/to flash. The memory used by the temporary buffers is allocated statically
as ITS does not use dynamic memory allocation.

TFM_HAL_ITS_NUM_ASSETS
~~~~~~~~~~~~~~~~~~~~~~
Defines the maximum number of assets to be stored in the ITS area. This number
is used to dimension statically the filesystem metadata tables in RAM (fast
access) and flash (persistent storage). The memory used by the filesystem
metadata tables is allocated statically as ITS does not use dynamic memory
allocation.

PS extension
^^^^^^^^^^^^
TFM_HAL_PS_FLASH
~~~~~~~~~~~~~~~~
This value specifies the external flash variable used by PS.

TFM_HAL_PS_FLASH_AREA_ADDR
~~~~~~~~~~~~~~~~~~~~~~~~~~
Defines the flash address where the secure storage area starts.

TFM_HAL_PS_FLSH_AREA_SIZE
~~~~~~~~~~~~~~~~~~~~~~~~~
Defines the size of the dedicated flash area for external trusted storage in
bytes.

TFM_HAL_PS_MAX_ASSET_SIZE
~~~~~~~~~~~~~~~~~~~~~~~~~
Defines the maximum asset size to be stored in the PS area. This size is used to
define the temporary buffers used by PS to read/write the asset content from/to
flash. The memory used by the temporary buffers is allocated statically as PS
does not use dynamic memory allocation.

TFM_HAL_PS_SECTORS_PER_BLOCK
~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Defines the number of contiguous flash sectors to form a logical block in the
filesystem.

TFM_HAL_PS_NUM_ASSETS
~~~~~~~~~~~~~~~~~~~~~
Defines the maximum number of assets to be stored in the PS area. This number is
used to dimension statically the filesystem metadata tables in RAM (fast access)
and flash (persistent storage). The memory used by the filesystem metadata
tables is allocated statically as PS does not use dynamic memory allocation.

Types
-----
tfm_hal_flash_t
^^^^^^^^^^^^^^^
This structure is a common part.

.. code-block:: c

  struct tfm_hal_flash_t {
      tfm_hal_status_t (*init)(void);
      tfm_hal_status_t (*read)(uint32_t addr, void *buffer, size_t size);
      tfm_hal_status_t (*write)(uint32_t addr, void *buffer, size_t size);
      tfm_hal_status_t (*erase_sector)(uint32_t addr);
      uint32_t sector_size;
      uint32_t sector_count;
      uint32_t program_unit;
      uint8_t erase_val;
  };

Each attribute is described in detail below:

  - ``init()``: See `init()`_.
  - ``read()``: See `read()`_.
  - ``write()``: See `write()`_.
  - ``erase_sector()``: `erase_sector()`_.
  - ``sector_size``: Size of the flash device's physical erase unit.
  - ``sector_count``: Number of sectors.
  - ``program_unit``: Minimum size of a program operation.
  - ``erase_val``: Value of a byte after erase (usually 0xFF).

Functions
---------
init()
^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t (*init)(void);

**Description**

Initializes the flash device.

**Parameter**

- void - None

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_STORAGE_FAILURE`` - Fail.

**Note**

None.

read()
^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t (*read)(uint32_t addr, void *buffer, size_t size);

**Description**

Reads data from the position specified by the address.

**Parameter**

- ``addr`` - Data address.
- ``buffer`` - Buffer pointer to store the data read.
- ``size`` - Number of bytes to read.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_STORAGE_FAILURE`` - Fail.

**Note**

This function assumes all input values are valid. That is, the range, based on
address and size, is a valid range in flash.

write()
^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t (*write)(uint32_t addr, void *buffer, size_t size);

**Description**

Writes data to the position specified by the address.

**Parameter**

- ``addr`` - Data address.
- ``buffer`` - Buffer pointer to the write data.
- ``size`` - Number of bytes to write.

**Return values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_STORAGE_FAILURE`` - Fail.

**Note**

This function assumes all input values are valid. That is, the range, based on
address and size, is a valid range in flash.

erase_sector()
^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t (*erase_sector)(uint32_t addr);

**Description**

Erase a flash sector according to the position specified by the address.

**Parameter**

- ``addr`` - Sector address.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_STORAGE_FAILURE`` - Fail.

**Note**

This function assumes the input value is valid.

Non-Volatile (NV) Counters
==========================
As :term:`TBSA-M` says: "A compliant TBSA-M system must implement a core set of
Trusted non-volatile counters, which are required for version control of
firmware and Trusted data held in external storage."

The interface must be implemented in a fail-safe way that is resistant to
asynchronous power failures or it can use hardware counters that have this
capability if supported by the platform. When a counter incrementation was
interrupted it must be able to continue the incrementation process or cover the
previous consistent status of the counters. If the counters have reached a
stable status (every counter incrementation operation has finished), from that
point their value cannot decrease due to any kind of power failure.

Macros
------
Counter ID
^^^^^^^^^^
TFM_HAL_NV_COUNTER_ID_0
~~~~~~~~~~~~~~~~~~~~~~~
This value indicates this is the first NV counter ID.

.. code-block:: c

  #define TFM_HAL_NV_COUNTER_ID_0   (0)

TFM_HAL_NV_COUNTER_ID_1
~~~~~~~~~~~~~~~~~~~~~~~
This value indicates this is the second NV counter ID.

.. code-block:: c

  #define TFM_HAL_NV_COUNTER_ID_1   (1)

TFM_HAL_NV_COUNTER_ID_2
~~~~~~~~~~~~~~~~~~~~~~~
This value indicates this is the third NV counter ID.

.. code-block:: c

  #define TFM_HAL_NV_COUNTER_ID_2   (2)

TFM_HAL_NV_COUNTER_ID_MAX
~~~~~~~~~~~~~~~~~~~~~~~~~
This value indicates this is the max value of NV counter ID.

.. code-block:: c

  #define TFM_HAL_NV_COUNTER_ID_MAX (3)

Functions
---------
tfm_hal_init_nv_counter()
^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_init_nv_counter(void)

**Description**

Initializes all non-volatile (NV) counters.

**Parameter**

- ``void`` - None.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_GENERIC`` - Fail.

**Note**

None.

tfm_hal_read_nv_counter()
^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_read_nv_counter(uint32_t counter_id,
                                           uint32_t size,
                                           uint8_t *val)

**Description**

Reads the given non-volatile (NV) counter.

**Parameter**

- ``counter_id`` - NV counter ID.
- ``size`` - Size of the buffer to store NV counter value in bytes.
- ``val`` - Pointer to store the current NV counter value.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_GENERIC`` - Fail.

**Note**

None.

tfm_hal_increment_nv_counter()
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_increment_nv_counter(uint32_t counter_id)

**Description**

Increments the given non-volatile (NV) counter.

**Parameter**

- ``counter_id`` - NV counter ID.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_MAX_VALUE`` - Indicates the value cannot be incremented, it
  reaches its maximum value.

**Note**

 None.

tfm_hal_set_nv_counter()
^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

tfm_hal_status_t tfm_hal_set_nv_counter(uint32_t counter_id, uint32_t value)

**Description**

Sets the given non-volatile (NV) counter to the specified value.

**Parameter**

- ``counter_id`` - NV counter ID.
- ``value`` - New value of the NV counter. The maximum value that can be set
  depends on the constraints of the underlying implementation, but it always
  must be greater than or equal to the current NV counter value.

**Return values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - The new value is less than the current
  counter value.
- ``TFM_HAL_ERROR_MAX_VALUE`` - The new value is greater than the maximum value
  of the NV counter.
- ``TFM_HAL_ERROR_NOT_SUPPORTED`` - The function is not implemented for the
  given platform or the new value is not re-presentable on the underlying
  counter implementation.
- ``TFM_HAL_ERROR_GENERIC`` - An unspecified error occurred (none of the
  other standard error codes are applicable).

**Note**

When a version counter reaches its maximum value, it must not roll over, and no
further changes must be possible.

Cryptographic Keys
==================
Cryptographic keys are the fundamental to the security of a system, and they
provide the authenticity and confidentiality of the assets that the system uses.

.. note::
  There is a interface ``tfm_plat_get_rotpk_hash()`` only used in BL2, so that
  it is not covered in this document.

Functions
---------
tfm_hal_get_huk_derived_key()
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_get_huk_derived_key(const uint8_t *label,
                                               size_t label_size,
                                               const uint8_t *context,
                                               size_t context_size,
                                               uint8_t *key_buf,
                                               size_t key_size)

**Description**

Gets key material derived from the hardware unique key.

**Parameter**

- ``label`` - Label for key derivation function (KDF).
- ``label_size``  - Size of the label.
- ``context`` - Context for KDF.
- ``context_size`` - Size of the context.
- ``key_buf`` - Buffer to output the derived key material. It must be at least
  of ``key_size``.
- ``key_size`` - Requested size of the derived key material and minimum size
  of the key buffer in bytes.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid input parameter.
- ``TFM_HAL_ERROR_BUFFER_TOO_SMALL`` - Input buffer is too small.
- ``TFM_HAL_ERROR_GENERIC`` - An unspecified error occurred (none of the other
  standard error codes are applicable).

**Note**

None.

tfm_hal_get_initial_attest_key()
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_get_initial_attest_key(uint8_t *key_buf,
                                                  size_t key_buf_size,
                                                  size_t *key_size,
                                                  psa_ecc_curve_t *curve_type)

**Description**

Get the initial attestation key.

**Parameter**

- ``key_buf`` - Buffer to store the initial attestation key.
- ``key_buf_size`` - Size of the buffer in bytes.
- ``key_size`` - Actual size of the output key in bytes.
- ``curve_type`` - The type of the ECC curve, which the key belongs to according
  to the ``psa_ecc_curve_t``. For the definition of ``psa_ecc_curve_t``, please
  refer to `PSA Cryptography API`_.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid input parameter.
- ``TFM_HAL_ERROR_BUFFER_TOO_SMALL`` - Input buffer is too small.
- ``TFM_HAL_ERROR_GENERIC`` - An unspecified error occurred (none of the
  other standard error codes are applicable).

**Note**

- The device MUST contain an initial attestation key, which is used to sign the
  token. Initial attestation service supports elliptic curve signing algorithms.
- Device maker just needs provide the private key on the device. Public key can
  be recomputed based on private key.
- Keys must be provided in raw format, just binary data without any encoding
  (DER, COSE).

Attestation
===========
Functions
---------
tfm_hal_get_verification_service()
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_get_verification_service(char *buf,
                                                    size_t buf_size,
                                                    size_t *size)

**Description**

Retrieves the verification service indicator for initial attestation.

This function is used by relying party to locate a validation service for the
token. It can be a text string that can be used to locate the service or can be
a URL specifying the address of the service.

**Parameter**

- ``buf``- Buffer to store the verification service string.
- ``buf_szie`` - Size of the buffer in bytes.
- ``size`` - Length of the string, without the termination zero byte.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid input parameter.
- ``TFM_HAL_ERROR_BUFFER_TOO_SMALL`` - Input buffer is too small.
- ``TFM_HAL_ERROR_GENERIC`` - An unspecified error occurred (none of the other
  standard error codes are applicable).

**Note**

None.

tfm_hal_get_profile_definition()
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_get_profile_definition(char *buf,
                                                  size_t buf_size,
                                                  size_t *size)

**Description**

Retrieves the name of the profile definition document for initial attestation.

There is a document describes the 'profile' of the initial attestation token,
being a full description of the claims, their usage, verification, and token
signing. This function is used to retrieve the name of this document.

**Parameter**

- ``buf``- Buffer to store the verification service string.
- ``buf_szie`` - Size of the buffer in bytes.
- ``size`` - Length of the string, without the termination zero byte.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid input parameter.
- ``TFM_HAL_ERROR_BUFFER_TOO_SMALL`` - Input buffer is too small.
- ``TFM_HAL_ERROR_GENERIC`` - An unspecified error occurred (none of the
  other standard error codes are applicable).

**Note**

None.

Lifecycle
=========
This lifecycle HAL API is only used by the `psa_rot_lifecycle_state()` defined
in the :term:`PSA-FF-M`, but not the whole device lifecycle management
introduced in the :term:`TBSA-M`.

Macros
------
For the detail macro defines, please refer to :term:`PSA-FF-M`.

Functions
---------
tfm_hal_get_lifecycle_state()
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  uint32_t tfm_hal_get_lifecycle_state(void)

**Description**

Retrieves the current security lifecycle state of device.

**Parameter**

- ``void`` - None.

**Return Values**

- The current security lifecycle state. The PSA state and implementation state
  are encoded as follows:

  - bits[15:8] — PSA lifecycle state.
  - bits[7:0] — Implementation state.

**Note**

None.

Boot Seed
=========
Boot seed is used by a validating entity to ensure multiple reports were
generated in the same boot session. Boot seed is a random number, generated only
once during a boot cycle and its value is constant in the same cycle. Size
recommendation is 256-bit to meet the statistically improbable property. Boot
seed can be generated by secure boot loader an included to the measured boot
state or can be generated by PRoT SW.

Macros
------
TFM_HAL_BOOT_SEED_SIZE
^^^^^^^^^^^^^^^^^^^^^^
This value indicates the size of boot seed in bytes.

.. code-block:: c

  #define TFM_HAL_BOOT_SEED_SIZE (32u)

Functions
---------
tfm_hal_get_boot_seed()
^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_get_boot_seed(char *buf, size_t size)

**Description**

Retrieves the boot seed, which is a constant random number during a boot cycle.

**Parameter**

- ``buf`` - Buffer to store the boot seed data.
- ``size`` - The required size of boot seed in bytes.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - The input ``size`` is not equal to
  `TFM_HAL_BOOT_SEED_SIZE`_.
- ``TFM_HAL_ERROR_BUFFER_TOO_SMALL`` - Input buffer is too small.
- ``TFM_HAL_ERROR_GENERIC`` - An unspecified error occurred (none of the other
  standard error codes are applicable).

**Note**

None.

*********
Reference
*********

| `PSA Cryptography API`_

.. _PSA Cryptography API: https://developer.arm.com/-/media/Files/pdf/PlatformSecurityArchitecture/Implement/IHI0086-PSA_Cryptography_API-1.0.0.pdf?revision=d1f1c364-ec79-4fd0-aac4-65923a0b9a0e&la=en&hash=9419687186081634B15A839434367DE293F4AF09

--------------

*Copyright (c) 2020, Arm Limited. All rights reserved.*
