#######################################
Secure Partition Manager Implementation
#######################################
This document describes the Secure Partition Manager(`SPM`) implementation
design in Trusted Firmware-M (`TF-M`).

.. note::
  - The FF-M in this document refers to the accumulated result of two
    specifications:
    `FF-M v1.1 Update <https://developer.arm.com/documentation/aes0039/latest>`_
    on
    `FF-M v1.0 <https://developer.arm.com/-/media/Files/pdf/PlatformSecurityArchitecture/Architect/DEN0063-PSA_Firmware_Framework-1.0.0-2.pdf?revision=2d1429fa-4b5b-461a-a60e-4ef3d8f7f4b4&la=en&hash=BE8C59DBC98212591E1F935C2312D497011CD8C7>`_.
  - The words marked as `interpreted` are defined terms. Find the terms in
    referenced documents if it is not described in this document.

************
Introduction
************
The client and service interact model of FF-M:

.. figure:: media/tfmdev.*
    :align: center
    :name: fig-tfmdev
    :width: 80%

    FF-M service access model

Secure services (aka `Service`) is the component providing services in `SPE`
under the support of `SPM`, and `Client` is the user of the `Service`.
Services are put into `Secure Partition` (aka `partition`) to:

- Declare a program unit, makes services be represented in one runtime
  component.
- Be categorized, same scope services can be developed in one build target.

The services are function entries inside the partitions, expose their
`Service ID` (`SID`) and `Handle` to clients. FF-M `Client API` is for clients
to access services by `SID` or `Handle`. FF-M `Secure Partition API` is for
partitions to interact with other services or access client data. These TWO
public API sets - `Client API` and `Secure Partition API` - are standard
interfaces of `SPM`.

Partition model and implementation model
========================================
`SPM` manages partitions, the partition runtime management is the central item.
One partition must work with ONE of the `TWO` runtime models: `IPC` or `SFN`.

The `Inter-process communication` (`IPC`) model make a partition close to
a `process`. SPM converts `Client API` call into a `message` and uses a signal
to notify the target partition that a specific service is going to be accessed.
The signal and message system here is the FF-M `IPC` mechanism. As a `process`,
there is `ONE` thread inside the partition waiting for signals. The partition
calls corresponded service function after parsing the signal and its bound
message. This model provides better isolation by taking the advantage of
the concept `process`, as `process` is required to be isolated from each
other, and interact with each other by `IPC` mechanism.

The `Secure Function` (`SFN`) model makes a partition as `library`. Each
service is registered as a function entry inside the partition. SPM lanches
the target service function after the service lookup procedure. The whole
procedure (from client to service function) is close to a function call. This
model saves the effort spent on threading under the `IPC` model. The `SFN`
partition boundary can be thin enough or even reuse the caller's stack under a
no-boundary case.

An implementation with only `SFN` partitions fits better in the
resource-constrained devices, it is called an `SFN model implementation`. And
`IPC` partitions work better in a system that requires advanced usages such as
multi-thread or asynchronous applications, the implementation contains `IPC`
partitions is called an `IPC model implementation`.

.. note::
  The implementation model is decided by the containing FF-M compliant
  partitions. Components not following FF-M can not affect the implementation
  model definition.

SPE components and isolation levels
===================================
There are `THREE` isolation levels defined in `FF-M`. These definitions can
provide more granular isolation boundaries to address different security
requirements.

.. figure:: media/modelisolation.*
    :align: center
    :name: fig-modelisolation
    :width: 80%

    Runtime models and isolation boundaries

.. note::
  An FF-M `NSPE` client can not directly interact (A function call directly
  from NSPE) with SPM, it is mainly limited by the security architectures:

    In a multiple-CPU implementation, SPM aware of service access by API call
    from a local program parsing `RPC` messages, there is no conceptual way
    for SPM to manipulate NSPE execution directly. And in a Trustzone-based
    implementation, a secure function call needs to cross the boundary to
    arrive at the SPE before further operations.

  The component `NS Agent` in :numref:`fig-modelisolation` are designed for
  forwarding NSPE service access requests. Check `NS Agent`_ for details.

Implementation contents
=======================
TF-M SPM implementation contains these contents:

- `Runtime management`_, includes runtime components, types, and procedures.
- `Implementation-specific`_, customized components and mechanisms.
- `Integration and development`_, interacting by HAL and systems.

******************
Runtime management
******************
TF-M implements the FF-M explicit defined items to follow the specification,
and the implementation-defined items to help adopting the framework to a
practical implementation. The general components in TF-M:

.. figure:: media/tfmspm.*
    :align: center
    :name: fig-tfmspm
    :width: 80%

    TF-M components

The components with the `CYAN` background are partitions - the FF-M
compliant components, others are implementation-specific components. To make
the components usage clearer, clarify the component type here.

.. list-table:: Component Type
    :header-rows: 1
    :name: tbl-component
    :widths: 20 70

    * - Component Type
      - Description
    * - IPC Partition
      - Partition, which has one thread and associated
        assets.
    * - SFN Partition
      - Partition, which has library code and associated assets.
    * - Process
      - Non FF-M compliant components that contain threads and associated
        assets.
    * - Library
      - Non FF-M compliant components that contain library code and associated
        assets.

Runtime state
=============
The program executes among the components, for the secure execution, it has
**4** states:

- `Initializing` state, to set up the SPM runtime environment after system
  powers up
- `Ready` state, when SPM runtime environment is set up and partitions are
  ready for service access.
- `Secure execution` state, for partition initialization or service access
  handling.
- `Background` state, such as the arrival of secure interrupt or unexpected
  faults. `Background` state returns to the foreground state it preempts
  always.

The state transition diagram:

.. figure:: media/spestate.*
    :align: center
    :name: fig-spestate
    :width: 70%

    SPE runtime execution states

Initializing state
------------------
The goal of TF-M initializing is to perform necessary initialization and then
launch `NSPE` software to move to the **Ready** state. The sequence is:

#. Platform-specific power up and runtime initialization.
#. Architecture extensions initialization.
#. Isolation and lifecycle initialization.
#. Platform-specific initialization.
#. `FF-M` runtime initialization.

.. note::
  The sequence listed here is recommended to be implemented with a measurement
  mechanism to mitigate the `Hardware Fault Injection` effects. Check
  `Execution Measurement`_ chapter for details.


**Platform-specific power up and runtime initialization**

The guidelines or examples for this part are provided by the platform provider.
Some general functionalities can be:

- Hardware clock and power setup and platform-specific initialization.
- Necessary runtime initialization: data relocation and memory cleaning.

Please check platform specifications for details. And check
`Bootup stack assignment`_ to know the stack assignment when booting.


**Architecture extensions initialization**

This stage sets the necessary architecture related settings, such as:

- Stack limit if architecture capable.
- Exception settings (priority e.g.).

Check chapter `Architecture security settings`_ for detailed information.


**Isolation and lifecycle initialization**

The load isolation boundaries need to be set up here, such as SPE/NSPE
boundary, and ARoT/PRoT boundary if isolation level 2 is applied. A HAL
API is provided for this:

.. code-block:: c

  tfm_hal_status_t tfm_hal_set_up_load_boundaries(void)

.. important::
  Recommend to set boundaries for SPM at this stage if the hardware
  capability allows, for example, when `Privileged Execute Never` feature is
  present. This would help mitigating the `Hardware Fault Injection` caused
  troubles.

The lifecycle is set up by a secure bootloader in general. In this stage, the
logic double-checks the lifecycle set up status (following the lifecycle
management guidelines). Note that the hardware debugger setting is a important
part of lifecycle settings.

.. important::
  Double-check debugger setting when performing a product release.


**Platform-specific initialization**

This stage is simply calling HAL API to give platform a chance for a second
initialization. Here is the right time because fundamental settings have been
set up, such as under-layer settings and isolation boundaries. The HAL API:

.. code-block:: c

  enum tfm_hal_status_t tfm_hal_platform_init(void)

.. note::
  The logging-related peripheral can be set up **AT THIS STAGE**, if logging
  is enabled and it needs peripheral support. There is no standalone
  initializing HAL API proposed for logging, so here is an ideal time for
  initializing.


**FF-M runtime initialization**

This stage initializes necessary runtime operations such as memory allocator,
loading partitions and partition specific initialization, such as binding
partitons with platform resources.

The general process:

#. Initialize runtime functionalities, such as memory allocator.
#. Load partitions:

    * Find a partition load information.
    * Allocate runtime objects for this partition.
    * Link the runtime objects with load information.
    * Init partition contexts (Thread and call context).
    * Init partition isolation boundaries (MMIO included).
    * Init partition interrupts.

#. Call partition initialization entries.

The last step above indicates the finish of initializing state and switches to
the `secure execution` state.

Check `Partition`_ chapters for partition loading details.

Secure execution state
----------------------
Two operations can work under this state:

- `Partition initialization`.
- `Secure service access`.

In this state, SPM has set up the runtime environment successfully. SPM acts
as a library at this stage to process incoming component calls.


**Partition initialization**

The partition initialization entries get called. One partition may access its
depending services during initializing, this procedure follows a secure
service access process.

**Secure service access**

The process of service access:

#. A `client` calls an FF-M Client API.
#. `SPM` validates inputs and looks up for the targeted service.
#. `SPM` constructs the request to be delivered under a proper runtime
   mechanism.
#. The target service gets executed. It can perform internal executions or
   access depending services to prepare the response. It also can wait for
   specific signals.
#. The target service calls FF-M Secure Partition API to request a reply to
   the client.
#. SPM delivers the response to the client, and the API called by the client
   returns.

The mechanism SPM delivers request and response depend on the partition
runtime model. Check `Runtime model`_ for details.

The `Execution Measurement`_ feature is recommended to apply to the service
access process.

Ready state
-----------
A ready state can be indicated by the launching of `NS Agent`.

The `NS Agent functionalties`:

- Deliver the SPE ready signal to NSPE by launching NSPE software (Trustzone
  case, e.g.), or send a signal to NSPE software (RPC case, e.g.).
- Wait for the NSPE service access request, it can be a call or a message.

Check the `NS Agent`_ for details.

Background state
----------------
As mentioned above, background execution can happen at any time. An ongoing
background execution indicates the state is a `Background state`. The
characteristics:

- The background state has a higher execution priority than other states -
  other states stall when the background state is ongoing.
- Background state subject - the execution - can be nested. For example, an
  interrupt handler can preempt an ongoing interrupt execution.
- Particular partition code can be involved in the background state, for
  example, the `First Level Interrupt Handler (FLIH)` of one partition.
- Background state MUST return to the state it preempts. All changed settings
  MUST be recovered when returning.

.. note::
  Interrupt handling is a common background state example. Check Interrupt
  related design document for details.

Runtime model
=============
TF-M implementation runtime characteristics: (Represent with the concepts
defined in :numref:`tbl-component`):

- `NS Agent` is a `process` in the system. So there is at least ONE process
  in the system (The simplest case).
- `SPM` is a `library` in the system.
- Access to an SFN partition does not switch the current process.
- Access to an IPC partition switches to the process to be accessed.
- When the execution walks between components, the isolation boundaries MAY
  switched, if there are boundaries between components.

.. figure:: media/hybridruntime.*
  :align: center
  :name: fig-hybridruntime
  :width: 60%

No matter what kinds of partition a client is accessing, the SPM API is
called firstly. As SPM is a library in the system, the call here is the
function call. Then SPM decides the subsequent call type to the target
partition, based on the target partition runtime model.

SPM implements **TWO** catagories API:

- FF-M API.
  **The behavior and description of FF-M API is described in `FF-M`.**
- Implementation-specific API, for implementation purposes which SHOULD NOT
  be callable for FF-M compliant partitions.

SPM API call type
-----------------
SPM is placed in the PRoT domain. It MAY have isolation boundaries under
particular isolation levels. For example:

- There are boundaries between ARoT components and SPM under isolated level 2
  and 3.

Then API SPM provided needs to support the direct call (no boundary switching)
and cross-boundary call. A direct call can skip unnecessary preparation and
just reach the API implementation body, while a cross-boundary call
(Supervisor call e.g.) needs to switch the boundaries before reaching the
implementation body.

.. figure:: media/twocalltypes.*
    :align: center
    :name: fig-twocalltypes
    :width: 60%

    SPM call types

Check `SPM API call`_ for implementation details.

SPM runtime priority
--------------------
SPM maintains the partition context. The partition context is sharable between
other SPM execution, for example, the generic interrupt handling MAY update
partition context as well. To prevent these background execution preempts SPM
and schedules to a new thread then lead to SPM reentrant, SPM needs to run
with the highest SOFTWARE priority, which is similar to a scheduler `LOCK`.

.. code-block:: c

  /* No scheduling would happen. */
  void lock_scheduler(void);

When the SPM interface is called by `IPC` services, the SPM interface work
needs to run with the highest software priority in the system to prevent SPM
reentrant. This highest software priority is for SPM only, it can not be set
to other generic partitions.

Implementation body return
--------------------------
When SPM API implementation body returns, possible subsequent actions are:

- API return value indicating asynchronous objects (signals and messages e.g.)
  are prepared and request scheduling. This happens when accessing a service
  contained in an IPC partition or a process. The scheduler is the next
  execution unit.
- API return value indicating synchronous objects (function call messages)
  are prepared and request a synchronous context switch. This happens when
  accessing an SFN model partition or a library **`AND`** there are
  boundaries between the client and the target component.
- If there is no boundary between SPM and the target SFN partition or library,
  SPM MAY call the target function directly.
- API return value indicating a service result is ready and request
  scheduling. This happens when the client to be returned is an IPC partition
  or process (NS Agent e.g.).
- API return value indicating a service result is ready and requests a direct
  return (no boundaries) or context switch (to cross boundary). This happens
  when the client to be returned is an SFN partition or a library.

Scheduler and context switch
----------------------------
Scheduler has one extra thread management then performs a final context
switch, while context switch maintains contexts only. When there are
boundaries between SFN partitions or libraries, a context switch is performed
when execution walks.

Contexts and isolation boundaries
---------------------------------
Isolation boundary is part of the context. There would be cases that multiple
calls simultaneously handling is needed but there is no boundary between the
client and the target.

***********************
Implementation-specific
***********************
This chapter describes implementation-specific components.

.. important::
  Arm M-profile is the only supported architecture, hence it is the default
  hardware architecture when describing architecture-related items.

Architecture security settings
==============================
This chapter describes the settings when an `Armv8m Security Extension` is
available in the system. These settings are recommended:

- Boost the secure handler mode priority to prevent NSPE from preempting SPE
  (`AIRCR.PRIS`).
- Disable NSPE hardware faults when a secure fault is happening. TF-M now
  trapped when faults are there, so it has been mitigated.
- Push seals on the stack top when a stack is allocated (`TFMV-1`).

If `Floatpoint Extension` is enabled:

- `FPCCR.TS`, `FPCCR.CLRONRET` and `FPCCR.CLRONRETS` need to be set when
  booting.
- `CPACR.CP10` and `CPACR.CP11` need to be set when booting.

For an Arm M-profile architecture:

- The thread lookup and context switching logic are put inside `PendSV` mode
  to serve the interrupt handling well.
- Switching the context inside `PendSV` mode would manage the context well
  by invovling architecture features (Auto context save/restore and FP context
  control).

Stack seal
----------
When Trustzone-M is applied, the architecture specification recommends sealing
the secure stack by:

- Push two SEAL values (`0xFEF5EDA5`) at the stack bottom, when a stack is
  allocated.
- Push two SEAL values on the stack pointer which is going to be switched out.

Check architecture specification and vulnerability `TFMV-1` for details.

Trustzone-M reentrant
---------------------
The Trustzone-M has these characteristics:

- SPE keeps the last stack pointer assignment when SPE gets executed again.
- SPE execution can be preempted by NSPE.

Combine these two characteristics would easy to trigger a reentrant. This
obviously causes information leakage and state inconsistent.

Armv8.1-M provides the hardware setting `CCR_S.TRD` to prevent the reentrant.
On an Armv8.0-M architecture, extra software logic needs to be added at the
veneer entry:

- Check if the local stack points to a `SEAL` when just arrived at the SPE.
  Error if it is not.

.. code-block:: c

  veneer() {
      content = get_sp_value();
      if (context != SEAL) /* Error if reentrant detected */
          error();
  }

Execution Measurement
=====================
`Execution Measurement` is involved to ensure the exeuction is performed as
expected. The execution can be disturbed by some hardware interference method.
It is hard to prevent all the hardware interence by software. The concepts:

- Software mechanism can only protect important part, such as security
  settings.
- Software mechanism should affect the common programming concept as little as
  it could. For example, involving workaround function, define incongruity
  variables, and so on.
- The measurement is applied inside `SPM`, as services are actually
  `applications` of `TF-M`, it is hard to require applications to apply those
  measurements.

`SPM` applies this measurement mechanism:

- Functions are put in a sequential execution table.
- A calculation based on the return result would output the index to the next
  execution item in the table.
- Any return result tampering would cause the index error.
- Any function execution skipping would be detected.

.. code-block:: c

  #define TABLE_NUM_LIMIT   16
  #define PATTERN(x)        ((x) * 4369)
  #define MAGIC(x)          PATTERN(0x10 + (x))
  #define PTN_TO_IDX(x)     (((x) >> 24) & 0xFF)

  #defined EXPECTED_PATTERN(exp_ret)

  struct exec_item_t {
      uintptr_t fn;
      uintptr_t param;
      uint32_t  pattern;
      uint32_t  expected_res;
      uint32_t  magic;
  };

  load uintptr_t exec_item_t[] = {
      { fn1, param1, PATTERN(1), EXPECTED_RES1, MAGIC(1) },
      { fn2, param2, PATTERN(2), EXPECTED_RES1, MAGIC(2) },
  };

  void measured_execution()
  {
      p_item = &exec_item_t[0];
      pattern = p_item.pattern;

      while (pattern == p_item->pattern) {
          res = p_item->fn(p_item->param);
          pattern = (res - p_item->expected_res) & p_item->magic;
          pattern = PATTERN(pattern + !(res - p_item->expected_res));
          index   = PTN_TO_IDX(pattern);
          p_item = &exec_item_t[index];
      }

      /* Got an error here */
      while(1);
  }

Mechanisms like random delay only needed once time during the initializing
process.
This operation randomizes the powerup time but hardware can easily detect the
powerup time especially on a low-frequency MCU device.

NS Agent
========
The `NS Agent`(`NSA`) forwards NSPE service access request to SPM. It is a
special `process`:

- It does not provide SPM managed services.
- It is set as the lowest software priority under the `IPC` model.
- It has standalone isolation boundaries, including a stack.
- It can work in an asynchronous way with a customized mechanism.

There are two known types for NS Agent:

- Trustzone-M based.
- Remote Procedure Call (RPC) based.

This process is put inside the ARoT domain, to prevent assign unnecessary
PRoT permissions to the NSPE request parsing logic.

Trustzone-M specific
--------------------
There is no message loop in the Trustzone-M based NSA. The program body is
actually the secure part of an NSPE execution - it inherits NSPE parameters
but running inside a secure stack. It calls FF-M API and requests service
access.

Different NSPE threads call into NSA MUST use the same secure stack if there
are no special operations - this would cause a reentrant problem because NSA
can be preempted by NSPE. This reentrant needs to be prevented as it leads to
security issues. Hence if multiple NSPE thread access is supported, there
needs to be an extra service for NSPE kernels to tell which NSPE thread is
going to be run, then SPM would switch context correctly for handling the
incoming NSPE thread access. The reentrant detection is recommended even this
extra service is available - it can prevent NSPE kernel misuse of this extra
service.

.. figure:: media/tzcontext.*
    :align: center
    :name: fig-tzcontext
    :width: 60%

    TZ Context Management

Another functionality of NSA is to launch the NSPE. The default NSA thread
(Typically the first one) has the lowest priority in the system if `IPC` model
is applied. So it gets run later than generic partitions. It can jump to NSPE
in its "thread" body and never return.

RPC specific
------------
Compare to Trustzone-M NSA, RPC NSA looks closer to a generic partition:

- It has a message loop, keep waiting for RPC events.
- It converts received RPC events into FF-M API call to target services.

And compare to geneirc partitions, the differences are:

- It needs to represent different NSPE clients, hence a specific API needs to
  be provided for changing the current client ID - if multiple NSPE
  clients are supported.
- Calling a block-able in its depending services block the calling
  thread for a while.

Stack Allocation
================
When a component has boundaries with ANY components in the system, or it needs
to support multiple call simultaneously handling, it needs to allocate a stack.

.. note::
  - It is recommended to provide the `stack_size` in the manifest to help to
    estimate the stack usage. Assigned the `init_entry` but without
    `stack_size` or ZERO `stack_size` is an error under isolation level 3.
  - A partition must provide `stack_size` if it declares interrupt usage, and
    this stack must be allocated instead of accumulating to the caller stack
    even though there are no boundaries between it and its caller.
  - In the re-use caller stack case, the assigned `stack size` CAN accumulate
    to caller stack size, hence the final stack size of the caller MAY be
    greater than the value in its manifest.

Critical section
================
Even SPM is running with the highest software priority, the `critical section`
is still needed in these scenarios:

- When interrupt handler is updating bound partition data - SPM may be
  preempted during exeuction.

The `critical section` can be variously implemented based on architecture
capability. The simplest way is disabling the interrupt.

The `critical section` mentioned here is for SPM usage. Partitions may need
similar functionalities as its interrupt handling routine may update shared
data between the main thread - partitions need to implement a local critical
section.

SPRTL
=====
SPRTL stands for Secure Partition Runtime library. It provides the
functionalities for sharing API between partitions. Check the SPRTL design
document for details.

SPM API call
============
TWO basic SPM API call types (Cross boundary and No cross boundary) are 
introduced:

.. list-table:: Call Types
    :header-rows: 1
    :widths: 40 60

    * - Type
      - Scenario
    * - Direct function call
      - No boundary switching, use caller stack.
    * - Cross boundary call
      - There are boundaries between caller and callee.

With isolation level 2 and above, SPM API needs to be exposed into two
instance libraries, one for `Direct function call` callers and the other for
`Cross boundary call` callers. The same header file is used, and use
preprocessor to forward call into different implementation instance.

.. code-block:: c

  #ifdef HAS_BOUNDARY
  #define api    api_fncall
  #else
  #define api    api_svcall
  #endif

  void api(void);

Partition
=========
A partition is a set of services in the same domain. Services are generally
implemented as functions, and the partition exposes the services in different
ways bases on the partition model: `IPC` or `SFN`.

A partition build generates these outputs:

- A partition load information, used by SPM.
- A partition program containing service interface and logic, typically a
  library.
- An optional service API set for easier client usage, by encapsulating
  the low-level `FF-M` Client API. These API needs to be integrated
  into client space.

Partition Loading
-----------------
SPM needs to set up runtime objects to manage partitions by parsing the load
information of partitions. At present, the partition load information is
stored in a const memory are can be random read directly, hence SPM can direct
link runtime objects to the load information without a copy operation.

Each partition has different numbers of dependencies and services, this makes
the load information size of each partition is different, it would be hard
to put such variable size elements in an array. The solution here is putting
these elements in a dedicated section, for SPM enumerating while loading.
Each partition can define variable size load information type bases on the
common load info type.

The example for common load information:

.. code-block:: c

  struct service_load_info_t {
      uintptr_t      name_strid;   /* String ID for name                   */
      psa_signal_t   signal;       /* Service signal                       */
      uint32_t       sid;          /* Service ID                           */
      uint32_t       flags;        /* Flags (NS, stateless, version policy)*/
      uint32_t       version;      /* Version number                       */
  };

  struct partition_load_info_t {
      uint32_t       psa_ff_ver;   /* Encode the version with magic        */
      uint32_t       pid;          /* Partition ID                         */
      uint32_t       flags;        /* ARoT/PRoT, SFN/IPC, priority         */
      sp_entry_point entry_pos;    /* Entry point position                 */
      size_t         stack_size;   /* Static size                          */
      size_t         heap_size;    /* Heap size                            */
      uint32_t       ndeps;        /* Dependencies Number                  */
      uint32_t       nirqs;        /* Bound IRQ Number                     */
      uint32_t       nservices;    /* Services Number                      */
      uint32_t       n_mems;       /* Number of memory regions             */
  };

If a partition named as `XXPART` is included into the build, the example of
the load information source code:

.. code-block:: c

  struct partition_xxpart_load_info_t {
      struct partition_load_info_t   ldinfo;
      uintptr_t                      stack_pos;
      uintptr_t                      heap_pos;
      uint32_t                       deps[XXPART_DEPS_NUM];
      struct service_load_info_t     services[XXPART_SVS_NUM];
      struct irq_load_t              irqs[XXPART_IRQ_NUM];
      struct memory_region_t         mems[XXPART_MEMS_NUM];
  } __attribute__ (aligned(4));

During the loading process, SPM call into dedicated load logics:

.. code-block:: c

  /* file: partition_load_load.c */
  struct partition_load_info_t *p_cmninf;
  ptxnl_sta = &ptxnlist_base;
  ptxnl_end = &ptxnlist_end;

  while (ptxnl_sta < ptxnl_end) {
      p_cmninf = (struct partition_load_info_t *)ptxnl_sta;

      if (STATIC_INF_ENDPOS(p_cmninf) >= ptxnl_end) panic();

      p_ptxn = ALLOCATE_PARTITION(1);
      p_servs = ALLOCATE_SERVICES(p_cmninf->nservices);

      /* Fill-in runtime data structures. */

      thread_init(POSITION_TO_ENTRY(p_ptxn->load_info.entry_pos),
                  ALLOC_STACK_ASSURED(&p_ptxn->load_info));

      /* Init MMIO, boundaries and interrupt */
      p_ptxn->isolation_handle =
                 tfm_hal_isolation_bind(p_ptxn->load_info.isolation_cookie);

      tfm_hal_interrupt_bind(p_ptxn, GET_IRQS(p_ptxn->load_info),
                                     p_ptxn->load_info.nirqs);

      ptxnl_sta += STATIC_INFSZ_BYTES(p_cmninf);
  }

Check `Source Structure`_ chapter for placement of listed example files.
Check `Peripheral Binding`_ chapter for peripheral binding related information.

Peripheral Binding
------------------
A partition can declare multiple peripherals (Interrupts are part of
peripherals). The peripherals binding process:

- The tooling would find specific peripheral symbols and save them into the
  partition load information data as a `cookie`.

.. code-block:: c

  /* file: partition_xxpart_info.c */
  const struct partition_xxpart_load_info_t xxpart_load_data = {
      /* ... */
      .irqs = {
          {TO_COOKIE(&plat_uart1_data), NULL, 0x04000000},
          {TO_COOKIE(&plat_spi1_data),  NULL, 0x02000000},
      },
      .mems = {
          {TO_COOKIE(&plat_periph_uart1), SIZE_TYPE_NAMED_MMIO},
          {ADDR_ATTR(0x40000000, ATTR_PERIPHERAL|ATTR_PERIPHERAL) , 0x100},
      },
  };

- SPM now knows the irqs bound to a partition, it needs to let the platform
  code bind the partition with specific irq data for subsequent operations.

.. code-block:: c

  /* file: platform.c */
  struct plat_irq_t {
      void      *bound_owner;   /* Interrupt owner        */
      uintptr_t control;        /* Interrutp control data */
  };

  load plat_irq_t plat_uart1_data = {NULL, UART1_IRQ_CONTROL);
  void Uart1_Handler()
  {
      spm_handle_interrupt(plat_uart1_data.bound_owner,
                           TO_COOKIE(&plat_uart1_data));
  }

  load plat_irq_t plat_spi1_data = {NULL, SPI1_IRQ_CONTROL);
  void SPI1_Handler()
  {
      spm_handle_interrupt(plat_spi1_data.bound_owner,
                           TO_COOKIE(&plat_spi1_data));
  }

  void tfm_hal_bind_irq_partition(void *owner_partition,
                                  struct struct irq_load_t *irq_si,
                                  size_t n)
  {
      for(i = 0; i < n; i++) {
          p_plat_irq = TO_IRQ(irq_si[i].cookie);
          p_plat_irq->bound_owner = onwer_partition;
      }
  }

  status_t tfm_hal_interrupt_control(uintptr_t cookie, uint32_t opcode)
  {
      p_plat_irq = TO_IRQ(cookie);
      irq_control(p_plat_irq.control, opcode);
  }

***************************
Integration and development
***************************
These modules are expected to be object/library level modularised, each
module should be generated into object/library at build time:

.. list-table:: Object level modularization
    :header-rows: 1
    :widths: 20 80

    * - Name
      - Description
    * - SPM
      - All SPM related modules such as SPM, system, and so on.
    * - Platform
      - Platform sources are switchable.
    * - Services and Secure Partition
      - These items should be standalone.
    * - Service Runtime Library
      - This is a shared runtime library.

And these modules are expected to be source-level modularization. Source
level modularization requires the sources of these modules needs to be
separated.

.. list-table:: Source level modularization
    :header-rows: 1
    :widths: 20 80

    * - Name
      - Description
    * - FF-M (SPM)
      - FF-M generic code.
    * - CMSIS system
      - One of the support system.
    * - Native system
      - Native implementing items in case the system does not provide one.

HAL
===
The HAL here mainly refers to the SPM HAL. The SPM HAL implementation is
running with the same privilege level and hardware mode with SPM. The
implementation is object level modularized with SPM.

Check the `HAL` design document for details.

System adapter
==============
The practical implementation is M-profile based at present. `TF-M` sources
references the open-source `CMSIS` project to re-use the existing M-profile
architecture based source code.
The platform code mentioned here is provided by platform vendors and mainly
CMSIS based, it provides platform-level functionalities and works as the
underlayer of `HAL`. Power up and runtime initialization code is the very
beginning part of platform code.

Bootup stack assignment
-----------------------
Particular toolchain and CMSIS references default symbols for the stack, such
as `ARM_LIB_STACK`. To unify the stack usage under all supported toolchains,
this symbol is defined in all supported toolchain sources.

`MSP` with `Thread mode` can be used till SPM initialization. The SPM
initialization can be performed inside a supervisor call mode, which runs
in `Handler mode` with `MSP`. When all partitions are loaded in SPM
initialization, it returns back to `Thread mode` with an `EXC_RETURN`,
discards all content inside MSP which was used for the booting up logic,
resets MSP value to the default.

Configurations
==============
The same TF-M code base is flexible to address different implementation
requirements, from the simplest device with isolation level 1 to the most
complicated device with isolation level 3 and optional isolation rules.

These configurations are set by switches, during the build time, as runtime
support costs extra resources. The common configurations are named `profile`.
There are several profiles defined.

A complicated implementation is similiar to :numref:`fig-tfmspm`. Here is the
example for the simplest system:

.. figure:: media/simplestimpl.*
    :align: center
    :name: fig-simplestimpl
    :width: 70%

The removed components and mechanisms:

- It is isolation level 1 so there are no boundaries between ARoT and PRoT
  domain.
- Only one ongoing NSPE call is supported at the same time.
- Only important services are kept (PRoT services).
- The scheduler is removed as partitions are all SFN models.

Source structure
================
There are two types of headers involved inside SPM:

- The header contains SPM implemented items for other component usages, such
  as `FF-M` and `TF-M` specific API.
- The header contains SPM defined items for other components to implement,
  such as `HAL` or other supporting items.

The folders for these two types of headers should be separated. `TF-M`
proposes:

.. list-table:: Source Structure
    :header-rows: 1
    :widths: 20 80

    * - Folder
      - Description
    * - `include`
      - The folder for placing various headers.
    * - `include/hal`
      - HAL related headers.
    * - `include/load`
      - Service and partition load related. Such as `service_partition_defs.h`
        and`partition_load_load.h`.
    * - `ffm`
      - `FF-M` API implementation.
    * - `main`
      - Main entry.
    * - `system`
      - Supporting systems, such as `cmsis`.
    * - `system/cmsis`
      - `CMSIS` related sources.
    * - `system/native`
      - `TF-M` native implemented component, such as `thread.c`.

*******
History
*******

.. list-table:: Revision
    :header-rows: 1
    :widths: 20 80

    * - Date
      - Description
    * - 2021 Apr
      - Updated to cover the implementation for `FF-M v1.1` features.
    * - 2018
      - Created as 'TF-M Inter-Process Communication' which is deprecated as
        this document covers whole SPM content.

--------------

*Copyright (c) 2021, Arm Limited. All rights reserved.*
