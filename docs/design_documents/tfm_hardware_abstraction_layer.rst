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
    </docs/design_documents/mailbox_design_on_dual_core_system>`.
  - The minimal :term:`TF-M` :term:`HAL` is sufficient for Secure Partitions to
    operate using customized peripheral interfaces. To provide easier
    portability for the Secure Partitions, a Secure Partition :term:`HAL` design
    would come as a supplement for this :term:`HAL` design.
  - The debug mechanisms give the external entity the corresponding right to
    access the system assets. :term:`TF-M` ensures that the external entity is
    permitted access to those assets. Currently, :term:`TF-M` only needs the
    debug authentication. The whole debug mechanism and related :term:`HAL` will
    be enhanced in the future. Please refer to the :doc:`Debug authentication
    settings section </platform/readme>` for more detail.

Sequence Diagrams
=================
The following diagrams are to help to make the border between the platform and
:term:`SPM` stand out, and make it more easy to understand the :term:`HAL` API.

Initialization Sequence
-----------------------

.. uml::

  @startuml

  title Initialization Sequence

  participant pendSV
  participant SPM
  participant platform

  SPM -> platform: tfm_hal_init_platform()
  platform -> platform: init_isolation()
  platform -> platform: init_debug()
  platform -> platform: init_log()
  platform -> platform: config_ns_code()
  platform -> platform: init_interrupt()
  platform --> SPM: return

  loop for all Memory information Types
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
  SPM -> pendSV: tfm_core_thrd_start_scheduler()

  ... TF-M is in operational state ...

  @enduml

Partition Scheduling and operation
----------------------------------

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
  Deactivate the active partition,
  and activate the new one
  end rnote
  return return

  SPM --> SP: schedule

  opt on print operations
      SP -> platform: tfm_hal_output_service_log()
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

  ... handle interrupt signal ...

  SP -> SPM: psa_eoi()

  SPM -> platform: tfm_hal_clear_pending_irq()
  rnote over platform
  Cleare pending IRQs of the single interrupt
  that is being handled
  end rnote
  return return

  SPM -> platform: tfm_hal_enable_irq()
  rnote over platform
  Enable the single interrupt that is being handled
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

****************
Design Principle
****************
This section is mainly to describe the guideline used in the design of
:term:`HAL`, include the function naming, macro, prototype, etc.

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
- **Description**: Basic description of what is this function does.
- **Parameter**: The type of every input and output parameter, and their usages.
- **Return Values**: Return values and descriptions.
- **Usage**: Describe how to use this function.
- **Condition Required**: Required execution mode(privileged or unprivileged)
  and availability in isolation levels (All level needed if not mention).
- **Note**: More addition.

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

************
Status Codes
************
These are common status and error codes for all :term:`HAL` APIs.

TFM_HAL_VERSION
===============
This macro indicates the version of the :term:`HAL` design the current
:term:`TF-M` or platform conforms to.

.. code-block:: c

  #define TFM_HAL_VERSION (0x0009u)

The version value is a 16-bit integer with the major version in bits[15:8] and
the minor version in bits[7:0]. An implementation of this version of the design,
v0.9, must be 0x0009.

:term:`TF-M` inquires the platform-implemented :term:`HAL` version by
`tfm_hal_version()`_ and compares to its implemented version to check the
compatibility of the different versions between :term:`TF-M` and the platforms.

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

Types
=====
tfm_hal_status_t
----------------
This is a status code to be used as the return type of :term:`HAL` APIs.

.. code-block:: c

  typedef int32_t tfm_hal_status_t

****************************
API Definition for TF-M SPM
****************************
Platform API
============
The platform API is a higher-level abstraction layer of the platform, other than
a dedicated API set for a special hardware device.

Macros
------
Platform Measurement Type
^^^^^^^^^^^^^^^^^^^^^^^^^
The measurement type provides hints that a platform should do.

It provides a way to check the alignment between :term:`TF-M` and platform. For
example, in the TrustZone(TZ) system, :term:`SPM` would assign TrustZone related
settings, and if the platform does not implement that there would be problems.
This is also a potential expansion for implementing the measured boot.

The platform needs to unclear the related bit after each operation.

TFM_HAL_MEASUREMENT_ARCH
~~~~~~~~~~~~~~~~~~~~~~~~~
Properties: Required.
This value indicates an architecture measurement type.

.. code-block:: c

  #define TFM_HAL_MEASUREMENT_ARCH 0x0001U

TFM_HAL_MEASUREMENT_ISOLATION
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Properties: Required.
This value indicates an isolation measurement type.

.. code-block:: c

  #define TFM_HAL_MEASUREMENT_ISOLATION 0x0002U

TFM_HAL_MEASUREMENT_INTERRUPT
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Properties: Required if interrupt function is enable.
This value indicates an interrupt measurement type.

.. code-block:: c

  #define TFM_HAL_MEASUREMENT_INTERRUPT 0x0004U

TFM_HAL_MEASUREMENT_RESET
~~~~~~~~~~~~~~~~~~~~~~~~~
Properties: Required.
This value indicates a system reset measurement type.

.. code-block:: c

  #define TFM_HAL_MEASUREMENT_RESET 0x0008U

TFM_HAL_MEASUREMENT_SPM_LOG
~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Properties: Required if :term:`SPM` log function is enable.
This value indicates a :term:`SPM` log measurement type.

.. code-block:: c

  #define TFM_HAL_MEASUREMENT_SPM_LOG 0x0010U

TFM_HAL_MEASUREMENT_PARTITION_LOG
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
Properties: Required if the service log function is enable.
This value indicates a service log measurement type.

.. code-block:: c

  #define TFM_HAL_MEASUREMENT_PARTITION_LOG 0x0020U

TFM_HAL_MEASUREMENT_DEBUG
~~~~~~~~~~~~~~~~~~~~~~~~~
Properties: Required if debug function is enable.
This value indicates a debug measurement type.

.. code-block:: c

  #define TFM_HAL_MEASUREMENT_DEBUG 0x0040U

TFM_HAL_MEASUREMENT_NS_CODE
~~~~~~~~~~~~~~~~~~~~~~~~~~~
Properties: Required.
This value indicates a non-secure code measurement type.

.. code-block:: c

  #define TFM_HAL_MEASUREMENT_NS_CODE 0x00080U

Types
-----
Memory information Type
^^^^^^^^^^^^^^^^^^^^^^^
This enum is used by `tfm_hal_get_meminfo()`_ to indicate which memory type it
want to retrieve. The definition is this:

.. code-block:: c

  enum tfm_hal_meminfo_t {
    TFM_HAL_MEMINFO_NS_ENTRY_AREA = 1,
    TFM_HAL_MEMINFO_NS_LAUNCH_ADDR,
    TFM_HAL_MEMINFO_PARTITION_META_POINTER
  };

Each attribute is described in detail below:

- ``TFM_HAL_MEMINFO_NS_ENTRY_AREA``: This value is a Memory Information Type
  that indicate a non_secure entry area.
- ``TFM_HAL_MEMINFO_PARTITION_META_POINTER``: This value is a Memory Information
  Type that indicates a partition metadata pointer. For more information about
  metadata please refer to :doc:`Secure Partition Runtime Library
  </docs/design_documents/tfm_secure_partition_runtime_library>`.
- ``TFM_HAL_MEMINFO_NS_LAUNCH_ADDR``: This value is a Memory Information Type
  that indicates the launch address of the non-secure image.

Functions
---------
tfm_hal_version()
^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  uint32_t tfm_hal_version(void)

**Description**

Retrieves the version of the :term:`HAL` API that the platform is implemented.

**Parameter**

- ``void`` - None

**Return Values**

- version - The :term:`HAL` version the platform is aligned to.

**Usage**

This function is used by :term:`TF-M` to check the alignment of the different
:term:`HAL` versions with the platforms.

An implementation of this version of the design, must return `TFM_HAL_VERSION`_.

**Condition Required**

- Privileged execution.

**Note**

None.

tfm_hal_init_platform()
^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_init_platform(uint32_t measurements)

**Description**

Initials platform specific resource.

**Parameter**

- ``measurements`` - Measurements type, refer to `Platform Measurement Type`_.

**Return Values**

- ``>= 0`` - Success, measurement status.
- ``TFM_HAL_ERROR_GENERIC_ERROR`` - Fail.

**Usage**

This function is used to do the platform specific initialization, overriding
arch initial setting is possible.

- `TFM_HAL_MEASUREMENT_ARCH`_: The architecture initialization needs to do
  these:

  - Sets the limitation for the main stack pointer and process stack pointer if
    they exist.
  - Enables the fault handlers and sets the secure fault priority to highest.
  - Prioritize Secure exceptions. Boosts the secure exception priority so that
    all non-secure interrupts cannot interrupt the secure interrupts.
  - Sets secure pendSV priority to the lowest of secure state. Although the
    priority of the secure PendSV must be the lowest possible among other
    interrupts in the Secure state, it must be ensured that PendSV is not
    preempted nor masked by Non-Secure interrupts to ensure the integrity of the
    Secure operation.
  - Clears float point status. Float point (FP) is forbidden during SPM
    initialization, clear it before handler mode SPM initialization. And return
    the generic EXC_RETURN for subsequent thread scheduling. The usage of FP is
    still valid before SPM initialization and the subsequent thread execution,
    just do not happen during SPM initialization.

- `TFM_HAL_MEASUREMENT_ISOLATION`_: The isolation initialization is done here
  if it is not done yet and shrink the accessible region into the :term:`TF-M`
  :term:`SPM` region only if possible.

  The isolation initialization initials the hardware used for isolation and sets
  the default configuration for them. The below items should be done for the
  isolation:

  - Separate the secure world from the non-secure world, include all memory and
    peripherals.
  - Configure the secure memory access rules according to the below memory
    access table:

    .. table:: Memory access table
        :widths: auto

        ================== ============== ================== =================
        **Type**            **Readable**  **Writable**       **Executable**
        ================== ============== ================== =================
        Code                Yes                              Yes
        Constant data       Yes
        Private data        Yes           Yes
        ================== ============== ================== =================

  - The platform can decide if to do some default configuration to the memory
    and peripherals. And these default configurations could be re-configured
    when the partition initialing by `tfm_hal_create_isolation_region()`_.
  - In isolation level 2, separate the :term:`Application RoT` from
    :term:`PSA RoT`.

- `TFM_HAL_MEASUREMENT_NS_CODE`_: Before starting the non-secure world, secure
  needs to do some necessary configuration for the non-secure code, such as set
  the vector table, NS MSP, etc.

- `TFM_HAL_MEASUREMENT_INTERRUPT`_: The interrupt initialization configures all
  external interrupts to target the NS state, apart for the ones that are
  associated with peripherals providing isolation (either secure/non-secure or
  :term:`Application RoT`/:term:`PSA RoT`).

- `TFM_HAL_MEASUREMENT_RESET`_: Configures the system reset request properties.

- `TFM_HAL_MEASUREMENT_SPM_LOG`_: Configures the log device used by the
  :term:`TF-M` :term:`SPM`.

- `TFM_HAL_MEASUREMENT_PARTITION_LOG`_: Configures the log device used by the
  Secure Partition.

- `TFM_HAL_MEASUREMENT_DEBUG`_: For debug initialization, please refer to
  :doc:`Debug authentication settings section </platform/readme>`.

The platform resource(memory and peripheral devices) belong to the Secure
Partition could be not included here.

This function is called during system early startup after architecture
initialization finish.

:term:`TF-M` inputs the necessary measurement types through the
``measurements``, and the platform need unclear the related bit after each
operation and return the final status to :term:`TF-M`. Clear all bits without
finishing the initialization breaks the principle of this function. :term:`TF-M`
checks final measurement status to confirm the alignment with the platform.
Please refer to `Platform Measurement Type`_ to see what type is required.

**Condition Required**

- Privileged execution.

**Note**

- This could be a common initial function which all platform use use it directly
  and all related functions must be implemented too.
- For the security of the system, there is no un-initialize function for the
  isolation.
- Vendor can double-check the security related hardware setting again here to
  ensure they are set correctly. For platforms have a earlier protection
  initialization, there would be chance the protection setup being skipped by
  hardware attacks like glitching.

tfm_hal_reset_platform()
^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  void tfm_hal_reset_platform(void)

**Description**

Resets the system.

**Parameter**

- ``void`` - None

**Return Values**

- ``void`` - None

**Usage**

This function is used to trigger a system warm reset.

The platform can uninitialize some resources before reset.

**Condition Required**

- Privileged execution.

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

Retrieves specific memory information.

**Parameter**

- ``type`` - Which target want to retrieve. Refer to `Memory Information Type`_
  for more detail.
- ``base`` - Output. The base address of the target.
- ``len`` - Output. The length of the target.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid input parameter.
- ``TFM_HAL_ERROR_GENERIC_ERROR`` - Fail.

**Usage**

This function is used by :term:`SPM` to retrieve below necessary platform
information:

- The base address and length of the veneer region.
- The base address and length of the Secure Partition metadata.
- The NS entry point. It is only required when TrustZone support.

**Condition Required**

- Privileged execution.

**Note**

Platform must provide the necessary data according to the
`Memory Information Type`_.

Loader API
==========
The Loader API is used to load the Secure Partition and secure services, and
provide necessary data to :term:`SPM`.

- The platform needs to provide the whole memory space of the partition
  information to :term:`SPM`, includes the platform data space used by platform
  and runtime data space used by :term:`SPM`.
- The platform data provided by the platform, include memory information, device
  resources, irqs, etc.
- The runtime data is only used and managed by the :term:`SPM`.
- The platform can decide how to place data memory. But at least, the runtime
  data needs to be writable.

Types
-----
Partition Information
^^^^^^^^^^^^^^^^^^^^^
This structure is used to describe the necessary information about the secure
partition.

.. code-block:: c

  struct partition_t {
      struct partition_static_t  *p_static;
      void                       *p_platform;
      struct tfm_hal_interrupt_t *p_interrupts;
      void                       *p_metadata;
      struct thread_t            sp_thread;
      struct event_t             event;
      uint32_t                   signals_allowed;
      uint32_t                   signals_waited;
      uint32_t                   signals_asserted;
  };

Each attribute is described in detail below:

- **p_static**

  The static data are constant data for the partitions. The definition of its
  structure is this:

  .. code-block:: c

    struct partition_static_t {
        uint32_t        psa_ff_ver;
        uint32_t        pid;
        uint32_t        flags;
        uint32_t        priority;
        sp_entry_point  entry;
        uintptr_t       stack_addr;
        size_t          stack_size;
        uintptr_t       heap_addr;
        size_t          heap_size;
        uint32_t        ndeps;
        uint32_t        deps[];
    };

  The description for each attribute is:

  - **psa_ff_ver**: The version value of the :term:`PSA-FF-M` exported by the
    manifest file.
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

  - **entry**: The entry point of the partition exported by the manifest file.
    The signature of sp_entry_point is:

    .. code-block:: c

      void sp_entry_point(void);

  - **stack_addr**: The stack base of the partition.
  - **stack_size**: The stack size of the partition.
  - **heap_addr**: The heap base of the partition.
  - **heap_size**: The heap size of the partition.
  - **ndeps**: The actually dependencies number of the partition.
  - **deps**: Dependencies array exported by the manifest file.

- **p_platform**

  It provides the platform information of a Secure Partition. It is just a
  ``void`` pointer in the :term:`HAL` header file and the actual definition
  is decided by the platform. It may have a different definition for each
  platform.

  The platform information must include these two parts:

  - All the properties of memory regions for the :term:`HAL` API functions that
    are prototyped in this document and are responsible for configuring the
    isolation of the Secure Partition. Such as code region, data region,
    zero-initialized region, stack region and heap region(if exists).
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

  The even object, please refer TF-M source code for the detail definition of
  ``struct event_t``.

- **signals_allowed**: The allowed signals exported from the manifest.
- **signals_waited**: The waited signals passed by ``psa_wait()``.
- **signals_asserted**: The asserted signals have been triggered.

Service Information
^^^^^^^^^^^^^^^^^^^
This structure is used to describe the necessary information of the secure
service.

.. code-block:: c

  struct service_t {
      struct service_static_t *p_static;
      struct partition_t      *p_owner;
      struct service_t        *p_next;
  };

Each attribute is described in detail below:

- **p_static**

  The static data are constant data for the service. The definition of its
  structure is this:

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
                                          struct partition_t *p_partition)

**Description**

Load a Secure Partition and return the partition description pointer.

**Parameter**

- ``load_data`` - in/out. Load data pointer. It is used by platform to save the
  necessary to find the related partition.

  - In the first call, the value of ``*load_data`` will be zero to indicate that
    no partition has been loaded. The platform needs to assign a new value to it
    for the following calling.
  - For others, it inputs the former output value.

- ``p_partition`` - in/out. Pointer to the loaded partition information.

  - ``NULL`` - Load finish, end of the load list.
  - Not ``NULL`` - Success, Pointer to the load service information.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid input parameter.
- ``TFM_HAL_ERROR_GENERIC_ERROR`` - Fail.

**Usage**

This function is used to load the Secure Partition and return the partition
information.

**Condition Required**

- Privileged execution.

**Note**

The platform should provide all the memory resource the :term:`SPM` need.

tfm_hal_load_service()
^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_load_service(uint32_t *load_data,
                                        struct service_t *p_service)

**Description**

Load a secure service and return the service description pointer.

**Parameter**

- ``load_data`` - in/out. Load data pointer. It is used by platform to save the
  necessary to find the related service.

  - In the first call, the value of ``*load_data`` will be zero to indicate that
    no service has been loaded. The platform needs to assign a new value to it
    for the following calling.
  - For others, it inputs the former output value.

- ``p_service`` - in/out. Pointer to the loaded service information.

  - ``NULL`` - Load finish, end of the load list.
  - Not ``NULL`` - Success, Pointer to the load service information.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid input parameter.
- ``TFM_HAL_ERROR_GENERIC_ERROR`` - Fail.

**Usage**

This function is used to load the secure service and return the service
information.

**Condition Required**

 - Privileged execution.

**Note**

The platform should provide all the memory resource the :term:`SPM` need.

Isolation API
=============
There are 3 isolation levels and a memory access rule in :term:`PSA-FF-M`. The
isolation API provides the functions to implement the above requirements.

The platforms perform the actual protection hardware operations, while
:term:`SPM` provides the indicator and purpose for these operations - the
Isolation API connects these two layers.

Macros
------
TFM_HAL_ACCESS_MODE_READ
^^^^^^^^^^^^^^^^^^^^^^^^
This value is used by `tfm_hal_access_to_region()`_ to indicate the read access
mode.

.. code-block:: c

  #define TFM_HAL_ACCESS_MODE_READ 1U

TFM_HAL_ACCESS_MODE_READWRITE
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
This value is used by `tfm_hal_access_to_region()`_ to indicate the read-write
access mode.

.. code-block:: c

  #define TFM_HAL_ACCESS_MODE_READWRITE 2U

Functions
---------
tfm_hal_create_isolation_region()
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t
    tfm_hal_create_isolation_region(struct partition_t *partition)

**Description**

Creates an isolation region and associates it with given partition-specific
platform data.

**Parameter**

- ``partition`` - Partition information pointer, return by
  `tfm_hal_load_partition()`_.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_GENERIC_ERROR`` - Fail.
- ``TFM_HAL_ERROR_NOT_INIT`` - The isolation is not initialized.
- ``TFM_HAL_ERROR_MAX_VALUE`` - The supported region has got the limitation.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid input parameter.

**Usage**

This function is used to create an isolation region for a Secure Partition and
associate it with the given partition-specific platform data:

- There is a "mmio_regions" in :term:`PSA-FF-M` which is a list of MMIO region
  objects the Secure Partition needs access to. The MMIO can be either
  peripheral or memory. Platform needs to configure all the mmio_region
  according to the permission attribute before the Secure Partition accesses
  them for isolation level 1, 2, and 3.

**Condition Required**

- Privileged execution.

**Note**

- This function will be called before the jump to the Secure Partition.
- The "mmio_regions" could be a "number_region" or "named_region". For
  "number_region" which consists of address and size, it needs a tool to parse
  numbered elements and replace it to a pointer. For "named_region",
  :term:`TF-M` needs to know the detailed information about region address and
  size to catch the error that the MMIO regions overlap.
- There are some permission attribute in :term:`PSA-FF-M`, tools need to convert
  it to the real configuration value to different platform and put in the data
  structure.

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
- ``TFM_HAL_ERROR_GENERIC_ERROR`` - Fail.
- ``TFM_HAL_ERROR_NOT_INIT`` - The isolation is not initialized.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid input parameter.

**Usage**

This function is used to destroy an isolation region for a partition and
disassociate it from given partition-specific platform data.

**Condition Required**

- Privileged execution.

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

Switches the isolation regions.

**Parameter**

- ``p_activate`` - The activated partition information pointer.
- ``p_deactivate`` - The deactivated partition information pointer.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_GENERIC_ERROR`` - Fail.
- ``TFM_HAL_ERROR_NOT_INIT`` - The isolation is not initialized.

**Usage**

This function is used to switch the active isolation region by deactivating the
region for 'p_deactivate' and activating the 'p_activate'.

**Condition Required**

- Privileged execution.

**Note**

The parameters can be NULL to skip region-setting for absent partitions.

tfm_hal_access_to_region()
^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_access_to_region(const void *p,
                                            size_t s,
                                            uint32_t mode,
                                            bool ns_caller,
                                            bool privileged)

**Description**

Checks whether the current partition has access to a memory range.

**Parameter**

- ``p`` -  The start address of the range to check.
- ``s`` -  The size of the range to check.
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
- ``TFM_HAL_ERROR_MEM_CHECK`` - Fail.

**Usage**

:term:`SPM` needs to check if the caller of the PSA API is permitted to access
this memory range. The caller could come from secure or non-secure with
privileged execution or unprivileged execution.

**Condition Required**

- Privileged execution.

**Note**

None.

Log API
=======
The :term:`TF-M` log :term:`HAL` API is used by the :term:`TF-M` log system. The
log device could be uart, memory, usb, etc.

Macros
------
Log Type
^^^^^^^^
These values are used by `tfm_hal_output_spm_log()`_ to indicate the log types.

TFM_LOG_TYPE_RAW
~~~~~~~~~~~~~~~~
This value indicates this is a RAW message.

.. code-block:: c

  #define TFM_LOG_TYPE_RAW  0xfc790001

TFM_LOG_TYPE_FMT1
~~~~~~~~~~~~~~~~~
This value indicates this is a formatted string staging flush.

.. code-block:: c

  #define TFM_LOG_TYPE_FMT1 0xfc790002

TFM_LOG_TYPE_FMT2
~~~~~~~~~~~~~~~~~
This value indicates this is a formatted string end flush.

.. code-block:: c

  #define TFM_LOG_TYPE_FMT2 0xfc790003

Functions
---------
tfm_hal_output_service_log()
^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  int32_t tfm_hal_output_service_log(const unsigned char *str, uint32_t len)

**Description**

Outputs the service log.

**Parameter**

- ``str`` - The pointer to the output string.
- ``len`` - String length in bytes.

**Return Values**

- ``number`` - How many characters are output through this function.
- ``TFM_HAL_ERROR_NOT_INIT`` - The log device is not initialed.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - This ``str`` is ``NULL`` or the ``len`` is
  zero.

**Usage**

This function is used to output the service log through the log device.

**Condition Required**

- Unprivileged execution.

**Note**

None.

tfm_hal_output_spm_log()
^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  int32_t tfm_hal_output_spm_log(uint32_t type, void *pval, size_t size)

**Description**

Outputs the :term:`SPM` log.

**Parameter**

- ``type`` - Log type, refer to `Log Type`_.
- ``pval`` - The pointer to the output buffer.
- ``size`` - Buffer size in bytes.

**Return Values**

- ``number`` - How many characters are output through this function.
- ``TFM_HAL_ERROR_NOT_INIT`` - The log device is not initialed.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - ``pval`` == NULL or ``len`` == 0.

**Usage**

This function is used to output the :term:`SPM` log through the log device.

**Condition Required**

- Privileged execution.

**Note**

None.

Interrupt API
=============
The interrupt API is only a system-level interrupt operation to control the
NVIC configuration. The device interrupt is covered by every device module. The
architecture interrupt is covered by the arch module.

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

Configures the IRQ.

**Parameter**

- ``intr`` - Interrupt information pointer.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_GENERIC_ERROR`` - Fail.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid input parameter.

**Usage**

This function is used to do the IRQ configuration, such as the priority, target
state.
The precision of the priority value might be adjusted to match the available
priority bits in the underlying target platform.

**Condition Required**

- Privileged execution.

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

- ``irq_line`` - The IRQ to be enabled.

**Return Values**

- ``void`` - None.

**Usage**

This function is used to enable an IRQ related to a Secure Partition.

**Condition Required**

- Privileged execution.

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

- ``irq_line`` - The IRQ to be disabled.

**Return Values**

- ``void`` - None.

**Usage**

This function is used to disable an IRQ related to a Secure Partition.

**Condition Required**

- Privileged execution.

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

**Usage**

This function is used to clear a pending IRQ related to a Secure Partition.

**Condition Required**

- Privileged execution.

**Note**

None.

***********************************
API Definition for Secure Partition
***********************************
The Secure Partition(SP) :term:`HAL` mainly focuses two parts:

- Peripheral API. The peripherals needed to be accessed by the :term:`TF-M`
  default :term:`SP`.
- :term:`SP` abstraction support. The :term:`SP` defined data need to be
  supported by the platform.

The :term:`SP` abstraction support will be introduced in the peripheral API
definition.

Flash API
=========

There are two kinds of flash:

- Internal flash. Accessed by the PSA internal Trusted Storage(ITS) module.
- External flash. Accessed by the PSA Protected storage(PS) module.

.. note::
  It is not required that all the flashes are used as ITS or PS. So the flash
  API will cover two parts: common flash interfaces and ITS and PS extension.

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

Each of the attribute is described in the detail below:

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

Initializes the Flash Interface.

**Parameter**

- void - None

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_STORAGE_FAILURE`` - Fail.

**Usage**

This function is used to initialize the flash device.

**Condition Required**

- Privileged execution.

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

**Usage**

This function is used to read data from flash according to the position
specified by the address.

**Condition Required**

- Privileged execution for internal flash.
- Unprivileged execution for external flash.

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

**Usage**

This function is used to write data to the flash according to the position
specified by the address.

**Condition Required**

- Privileged execution for internal flash.
- Unprivileged execution for external flash.

**Note**

This function assumes all input values are valid. That is, the range, based on
address and size, is a valid range in flash.

erase_sector()
^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t (*erase_sector)(uint32_t addr);

**Description**

Erases flash sector.

**Parameter**

- ``addr`` - Sector address.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_STORAGE_FAILURE`` - Fail.

**Usage**

This function is used to erase a flash sector according to the position
specified by the address.

**Condition Required**

- Privileged execution for internal flash.
- Unprivileged execution for external flash.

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
- ``TFM_HAL_ERROR_GENERIC_ERROR`` - Fail.

**Usage**

This function is used to initialize all NV counters.

**Condition Required**

Privileged execution.

**Note**

None.

tfm_hal_read_nv_counter()
^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_read_nv_counter(uint32_t counter_id, uint32_t size,
                                           uint8_t *val)

**Description**

Reads the given non-volatile (NV) counter.

**Parameter**

- ``counter_id`` - NV counter ID.
- ``size`` - Size of the buffer to store NV counter value in bytes.
- ``val`` - Pointer to store the current NV counter value.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_GENERIC_ERROR`` - Fail.

**Usage**

This function is used to read a NV counter value according to the given counter
ID.

**Condition Required**

- Privileged execution.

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

**Usage**

This function is used to increment a NV counter value according to the given
counter ID.

**Condition Required**

Privileged execution.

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
- ``TFM_HAL_ERROR_GENERIC_ERROR`` - An unspecified error occurred (none of the
  other standard error codes are applicable).

**Usage**

This function is used to set a NV counter value to the given counter ID.

**Condition Required**

Privileged execution.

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
                                               size_t key_size);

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
- ``TFM_HAL_ERROR_GENERIC_ERROR`` - An unspecified error occurred (none of the
  other standard error codes are applicable).

**Usage**

This function is used to get the key material derived from the hardware unique
key.

**Condition Required**

Privileged execution.

**Note**

None.

tfm_hal_get_initial_attest_key()
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
**Prototype**

.. code-block:: c

  tfm_hal_status_t tfm_hal_get_initial_attest_key(uint8_t *key_buf,
                                                  size_t key_buf_size,
                                                  size_t *key_size,
                                                  psa_ecc_curve_t *curve_type);

**Description**

Get the initial attestation key.

**Parameter**

- ``key_buf`` - Buffer to store the initial attestation key.
- ``key_buf_size`` - Size of the buffer.
- ``key_size`` - Actual size of the output key in bytes.
- ``curve_type`` - The type of the ECC curve, which the key belongs to according
  to the ``psa_ecc_curve_t``. For the definition of ``psa_ecc_curve_t``, please
  refer to `PSA Cryptography API`_.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid input parameter.
- ``TFM_HAL_ERROR_BUFFER_TOO_SMALL`` - Input buffer is too small.
- ``TFM_HAL_ERROR_GENERIC_ERROR`` - An unspecified error occurred (none of the
  other standard error codes are applicable).

**Usage**

This function is used to get the initial attestation key.

**Condition Required**

Privileged execution.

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

**Parameter**

- ``buf``- Buffer to store the verification service string.
- ``buf_szie`` - Size of the buffer in bytes.
- ``size`` - Length of the string, without the termination zero byte.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid input parameter.
- ``TFM_HAL_ERROR_BUFFER_TOO_SMALL`` - Input buffer is too small.
- ``TFM_HAL_ERROR_GENERIC_ERROR`` - An unspecified error occurred (none of the
  other standard error codes are applicable).

**Usage**

This function is used by relying party to locate a validation service for the
token. It can be a text string that can be used to locate the service or can be
a URL specifying the address of the service.

**Condition Required**

Privileged execution.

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

**Parameter**

- ``buf``- Buffer to store the verification service string.
- ``buf_szie`` - Size of the buffer in bytes.
- ``size`` - Length of the string, without the termination zero byte.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - Invalid input parameter.
- ``TFM_HAL_ERROR_BUFFER_TOO_SMALL`` - Input buffer is too small.
- ``TFM_HAL_ERROR_GENERIC_ERROR`` - An unspecified error occurred (none of the
  other standard error codes are applicable).

**Usage**

There is a document describes the 'profile' of the initial attestation token,
being a full description of the claims, their usage, verification, and token
signing. This function is used to retrieve the name of this document.

**Condition Required**

Privileged execution.

**Note**

None.

Lifecycle
=========
This lifecycle HAL API is only used by the `psa_rot_lifecycle_state()` defined
in the :term:`PSA-FF-M`, but not the whole device lifecycle management defined
in the :term:`TBSA-M`.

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

**Usage**

This function is used to retrieve the current lifecycle state of the device.

**Condition Required**

Privileged execution.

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

Retrieves the boot seed.

**Parameter**

- ``buf`` - Buffer to store the boot seed data.
- ``size`` - The required size of boot seed in bytes.

**Return Values**

- ``TFM_HAL_SUCCESS`` - Success.
- ``TFM_HAL_ERROR_INVALID_INPUT`` - The input ``size`` is not equal to
  `TFM_HAL_BOOT_SEED_SIZE`_.
- ``TFM_HAL_ERROR_BUFFER_TOO_SMALL`` - Input buffer is too small.
- ``TFM_HAL_ERROR_GENERIC_ERROR`` - An unspecified error occurred (none of the
  other standard error codes are applicable).

**Usage**

This function is used to retrieve the boot seed, which is a constant random
number during a boot cycle.

**Condition Required**

Privileged execution.

**Note**

None.

*********
Reference
*********

| `PSA Cryptography API`_

.. _PSA Cryptography API: https://developer.arm.com/-/media/Files/pdf/PlatformSecurityArchitecture/Implement/IHI0086-PSA_Cryptography_API-1.0.0.pdf?revision=d1f1c364-ec79-4fd0-aac4-65923a0b9a0e&la=en&hash=9419687186081634B15A839434367DE293F4AF09

--------------

*Copyright (c) 2020, Arm Limited. All rights reserved.*
