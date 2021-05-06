#########################################
Secure Partition Manager Design Rationale
#########################################
This document describes the Secure Partition Manager(`SPM`) implementation
design in Trusted Firmware-M (`TF-M`). The implementation is to provide an
`FF-M` compliance `SPE` software. Fundamental concepts can be found in the
`FF-M` specification as this document focuses the implementation design items.

************
Introduction
************
TF-M follows the `FF-M` specification to provide secure services. The
programming model is described as this diagram:

.. figure:: media/tfmdev.*
    :align: center
    :name: fig-tfmdev
    :width: 80%

    FF-M programming model

Secure services (aka `Service`) is the component developed after `TF-M` is
ported to a specific platform, and a `Client` is the user of the `Service`.
Services are put into `Secure Partitions` (aka `partition`) to:

- Have a conceptual isolation boundary.
- Be categorized and unified.

The services are function entries inside the partitions and exported as
`Service ID` (`SID`) and `Handle` for client access. `Client API` defined in
`FF-M` is for clients to access services by `SID` or `Handle`.
`Secure Partition API` defined in `FF-M` is for services or partitions to
interact with other components or access client data. These TWO set API is
the public interface of `SPM`.

There are `TWO` defined runtime models for client and service interacting.

The `Inter-process communication` (`IPC`) model takes partitions as
`processes`. SPM converts the Client API call into a `message` and uses a
signal to notify the partition. There is `ONE` thread inside the partition
that keeps waiting for signals. The partition calls corresponded service
function after the signal is retrieved. This model provides better isolation,
as the concept `process` itself is designed for isolation.

The `Secure Function` (`SFN`) model takes partitions as `libraries`. SPM finds
the corresponded service function inside a partition and launches the function
directly. This model saves the effort spent on threading under the `IPC`
model. The partition can be thin enough to have no isolation boundaries
between itself and the client, which makes efficient usages like using the
caller's stack possible. But even though the partition is thin enough, it is
still recommended to put services in a partition for unified expression and
management.

An implementation with only `SFN` partitions works better in the
resource-constrained device, it is usually called the `SFN model`
implementation. And `IPC` partitions work better in a system that requires
advanced usages such as multi-thread or asynchronous applications, this model
is usally called the `IPC model` implementation.

There are `THREE` isolation levels and `TWO` isolation domains defined in
`FF-M`. These definitions can provide more granular isolation boundaries to
address different security requirements. Check the following diagram:

.. figure:: media/modelisolation.*
    :align: center
    :name: fig-modelisolation
    :width: 80%

    Runtime models and isolation boundaries

.. note::
  In general cases, the NSPE can not directly interact with SPM. So an agent
  needs to be created as a forwarder for the NSPE service access, that is the
  `NS Agent` mentioned in the above diagram. Check `NS Agent`_ for details.

From the descriptions and diagrams, several **characteristics** can be seen
that:

.. important::
  - `SPM` is a special `SFN` model `partition` inside the PRoT domain, even in
    a pure `IPC model` implementation without other `SFN` partitions.
  - `NS Agent` is a special `IPC` model partition, even in a pure  `SFN model`
    implementation without any `IPC` partitions. As it is 'special', calling
    it `process` would be proper. Because `NS Agent` must have an execution
    body and mandatory runtime resources such as the stack. The `IPC`
    scheduler can be absent in a pure `SFN model` implementation.

The following chapter describes the design items in a general way without
focusing on a specific runtime model unless explicitly mentioned.

*****************
Runtime procedure
*****************
After the secure booting stage, the secure firmware is launched to get ready
for providing services. `SPM` is the centre of this secure firmware, it
provides these functionalities:

- Set up the runtime environment to get ready for secure service access.
- Handling runtime FF-M and TF-M specific API call.

The following diagram shows the components involved in `TF-M` and where the
`SPM` is:

.. figure:: media/tfmspm.*
    :align: center
    :name: fig-tfmspm
    :width: 80%

    TF-M SPM

The following chapters start the introduction with the runtime execution order.

Set up
======
The goal of TF-M set up (aka 'booting') is to perform necessary initialization
and then launch `NSPE` software. The sequence is described as below:

#. Platform-specific power up and runtime initialization.
#. Architecture extensions initialization.
#. Isolation and lifecycle initialization.
#. Platform-specific initialization.
#. `FF-M` API runtime initialization.
#. Launch `NSPE` software.

.. note::
  The sequence listed here is recommended to be implemented with a measurement
  mechanism to mitigate the `Hardware Fault Injection` effects. Check
  `Execution Measurement`_ chapter for details.

**Power up and runtime initialization in platform code**

The main functionalities of this stage:

- Hardware clock and power setup and platform-specific initialization.
- Necessary runtime initialization: data relocation and memory cleaning.

The default stack pointer must be assigned in this stage, as the subsequent
functions are produced by C compilers. After assigned the stack pointer, call
symbol `main` to jump to `SPM` entry. Check `Bootup stack assignment`_ for
details.

**Architecture extensions initialization**

This stage sets the necessary architecture related settings, such as:

- Set stack limit if architecture capable.
- Set exception priority settings.
- Set extensions settings if necessary.

Check chapter `Architecture security settings`_ for detailed settings.

**Isolation and lifecycle initialization**

The static isolation boundaries need to be set up here, such as SPE/NSPE
boundary, and ARoT/PRoT boundary if isolation level 2 is applied. A HAL
API is provided for this:

.. code-block:: c

  tfm_hal_status_t tfm_hal_set_up_static_boundaries(void)

.. important::
  Recommend to set boundaries for SPM at this stage if the hardware
  capability allows, for example, if a `Privileged Execute Never` feature is
  present. This would help mitigating the `Hardware Fault Injection` caused
  troubles.

The lifecycle is set up by a secure bootloader in general. In this stage, the
logic double-checks the lifecycle set up status (mostly follows the lifecycle
management guidelines). Note that the hardware debugger setting is mostly
part of lifecycle settings.

.. important::
  Review debugger setting when applying `TF-M` on a release product.

**Platform-specific initialization**

This stage is simply calling HAL API to let the platform has a chance for a
second initialization. The reason to put it is that the specific SPM API is
accessible at this stage and the static boundaries are set up. The HAL API
called in this stage:

.. code-block:: c

  enum tfm_hal_status_t tfm_hal_platform_init(void)

.. note::
  The logging functionalities need to be set up **at** this stage if required.
  There is no specific HAL API for logging initializing (but there is HAL API
  for usage), hence it can be covered in the platform initialization.

**FF-M API runtime initialization**

This stage initializes necessary runtime operations such as memory allocator,
loading partitions and partition specific initialization, such as binding
partitons with platform resources.

The general process:

#. Initialize runtime functionalities, such as memory allocator.
#. Load partitions by looping the sequences below:

    * Find a partition static information.
    * Allocate runtime objects for this partition.
    * Link the runtime objects with static information.
    * Init partition contexts (Thread and call context).
    * Init partition isolation boundaries (MMIO included).
    * Init partition interrupts.

#. Initialize the partitions.

Check `Partition`_ chapters for details.

**Launch NSPE software**

`NS Agent` is also used for NSPE launching. Check the `NS Agent`_ chapter for
details.

Service access
==============
After `NSPE` get launched, these initiators can trigger a `SPE` execution:

- `NSPE` secure service access.
- The arrival of a secure interrupt.

.. note::
  The secure interrupt triggers a short period of background secure execution,
  and eventually, a signal is delivered to the waiting routine. The waiting
  routine needs to handle the signal and continue the execution, this
  procedure is the same as service handling client requests. For the short
  period background execution implementation please check the interrupt design
  document.

The `NSPE` service access which is forwarded by `NS Agent` activates the
execution of the target service and its dependencies, this access is the
initial `client`. The general process is:

#. The `client` performs the secure function call to `SPM`.
#. `SPM` validates inputs and look up for the targeted service.
#. `SPM` prepares the request to be delivered under proper runtime mechanism.
#. The target service gets executed.
#. If a target service needs to wait interrupt, it is blocked. It can continue
   only when SPM assigns the exeuction back.

The target service may call its depending services on demand. The target
service acts as the `client` to his dependencies when calling depending
services and the process is the same as the above process.

There are also APIs other than FF-M API for direct calling, such as C runtime
API. This would bring a tricky that implement some functionalities as API
instead, because it LOOKS inconvenient for accessing services by FF-M API.
Please consider the concept for a service before doing this:

.. important::
  - Service works for protected assets.

*****************************
FF-M compliant implementation
*****************************
The FF-M API itself is synchronous. FF-M API is the interface of SPM. SPM gets
executed when a caller calls the interfaces.

**The general procedure of a FF-M API is described in `FF-M`.** These
standardized operations are abstracted as a module named `FF-M` (folder name
`ffm`) in TF-M sources.

This chapter is mainly about how to implement the logic for launching the
target service interface. For data access API such as `psa_read`, `psa_write`,
`psa_skip` and `psa_get`, the behaviour is almost the same as `FF-M` defined,
so it is skipped in this introduction.

SPM interface
=============
SPM interface contains FF-M API and custom API for a specific purpose. The API
can be called directly if there are no isolation boundaries between SPM and
the caller, otherwise, a cross-boundary call is necessary. Because it is
possible that the boundaries exist under isolation levels 2 and 3, when ARoT
services call the SPM interface under these levels, there are boundaries to be
crossed. When specific PRoT services without boundaries between SPM are
calling the interface, a direct call can be performed.

This leads to two different implementation needs to be available under
high-level isolation: The direct call implementation and the cross-boundary
call implementation.

The cross-boundary call mechanism is typically a supervisor call. A supervisor
call handling may run with a high hardware priority that blocks interrupt
preempting. This is unacceptable under emergency application scenarios. A
solution here is to put the SPM logic with long executions (such as service
lookup) into a preemptable state. The supervisor call handling execution is
used for switching the context, which is short enough.

.. figure:: media/twocalltypes.*
    :align: center
    :name: fig-twocalltypes
    :width: 80%

    Two SPM interface call mechanisms

When the SPM interface is called by `IPC` services, the SPM interface work
needs to run with the highest software priority in the system to prevent SPM
reentrant. This highest software priority is for SPM only, it can not be set
to other generic partitions.

.. figure:: media/boostspmpriority.*
    :align: center
    :name: fig-boostspmpriority
    :width: 80%

    Boost SPM priority

Signal and message
==================
An `IPC` partition thread has a while loop that keeps calling `psa_wait` to
wait for signals. The return value of `psa_wait` is a 32-bit integer contains
available signals received. This bits-set value would allow the partition to
handle the signal by local priority.

The logic would be simple: once a signal is set to the target partition, the
thread state of this partition is set as 'runnable'. The message can be
allocated when the signal is going to be set, or at the point when `psa_get`
gets called. The existing SPM prefers the former one as it simplifies the
implementation - the latter one requires the access request being stashed
somewhere before `psa_get` gets called, which also needs extra storage.

The actual scheduling is required to happen after SPM execution exits. The
reason is these operations may require hardware assisting (triggering an
exception for scheduling e.g.), these hardware operations may preempt SPM
execution because SPM has the highest software priority only, not hardware
priority.

Signals are simplified for an `SFN` partition, only the interrupt signal is
available for such a partition. For messages - to keep compatibility and give
a chance for service developers to convert services from `IPC` to `SFN`, the
`SFN` service interface parameters contain a message. This message is created
by SPM before launching an `SFN` service.

Threading
=========
SPM requires the threading API to support IPC model implementation. These APIs
are defined in a header file to be implemented by the system. The threading
requirements from SPM:

- Can represent the 3 priorities (`LOW`, `MEDIUM` and `HIGH`) defined in FF-M.
- Provide 2 extra priorities for special components: `SPM` (`HIGHEST`) and
  `NS Agent` (`LOWEST`).
- Support boost thread priority to lock scheduling.
- Fast runnable thread lookup.

A native scheduler implementation to comply the threading requirements with:

- Limited numbers of priority level: LOWEST, LOW, MEDIUM, HIGH and HIGHEST.
- Relies on caller allocated instance. No dynamic allocation required.
- Thread priority boostable to a higher priority. Boosted priority can be
  recovered to origin by an explicit function call or the thread get blocked.

The threads initialization inside SPM when partitions get loaded.

The native scheduler implementation details:

.. figure:: media/threading.*
    :align: center
    :name: fig-threading
    :width: 80%

    SPM Threading

- Chain threads with the same priority into a circled chain.
- A 5-size thread object pointer array is allocated, each points to the head
  of the thread chain with the same priority.
- There is an indicator recording the highest runnable thread pointer.
- There is an indicator recording the current running thread.
- Look up from the runnable indicator to the lowest priority chain node to
  find the next runnable thread. Return `NULL` if no run-able thread is found.
- Setting a thread state affects the runnable indicator.
- Lock the scheduler by set thread priority to the highest is allowed and
  affects the runnable indicator, and the lock invalidates when the locking
  thread state changed from runnable to other states - the boosted priority
  recovered back to origin.
- Reduce thread priority is not permitted because of no usage scenarios.

The threading API is exposed for `SPM` internal usage. These API are not
callable by generic RoT services.

The threading logic is modularized by abstract the actual hardware architecture
settings into system adapters. Check `Implementation-defined items`_ chapter
for details.

Service Function Call
=====================
Method for calling into `SPM` would be different based on the availability of
isolation boundaries between client and `SPM`. The method is a direct function
call if there is no boundaries between them. Otherwise, a cross-boundary call
needs to happen.

Calling an `SFN` model service function directly in SPM is quick and straight:

.. code-block:: c

  if (service->state == INITING) {
      service->init();
      service->state = INITED;
  }

  service->fn(params);

SPM context has to be included in the call frames in this case. This direct
call can happen when there are no boundaries between SPM and service, for
example:

- Isolation level 1.
- PRoT services without being putting inside a partition.

If there are boundaries between SPM and service, directly calling is not
convenient even a stack switching mechanism is involved, because:

- The execution privilege may need to be changed.
- Part of the context has to be cleared (general purpose registers, e.g.).

In this case, a supervisor call has to be involved to take the hardware
advantages of maintaining the context. To hide the supervisor call of
returning from being seen by the service developer, a runtime wrapper code is
necessary:

.. code-block:: c

  void service_call_wrapper(void)
  {
      service->fn();
      supervisor_call(); /* Use supervisor call to cross boundary. */
  }

This wrapper code is also applicable for init code. When initializing, SPM
needs to do an enumeration on the service init entries. When service with and
without boundaries are interleaved in the runtime storage, it is hard for SPM
to manage the context. This dilemma can be resolved by putting the launching
factors into the target service's stack instead of a direct function call.
This means a unified wrapper for two types of services should be available.
This wrapper can extract functions and parameters from the stack and decides
where to jump and return:

.. code-block:: c

  void service_call_wrapper(void)
  {
      fn = pop_stack();
      parameter = pop_stack();
      fn(parameter);
      if (direct_return)
          return;
      else
          supervisor_call(); /* Use supervisor call to cross boundary. */
  }

And then the above direct call methond can be converted into:

.. code-block:: c

  if (service->state == INITING) {
      ARRANGE(service->init);
  }
  ARRANGE(service->fn, params);

Compare to the direct function call, it has extra words of stack pushing and
popping, which almost has no significant effects on the performance.

Stack Allocation
================
The `SFN` based services can rely on the caller's stack if there are no
boundaries between the SFN service and the caller. In this case, the caller
needs to consider the stack size. A service without a stack can not work when
there are boundaries between the caller and itself. A stack allocation
estimation is listed as below:

.. list-table:: Stack allocation policy
    :header-rows: 1
    :widths: 20 40 40

    * - Client/Service
      - IPC Partition
      - SFN Partition/Service
    * - Caller without boundary
      - Individual allocation
      - Accumulate to caller
    * - Caller with boundary
      - Individual allocation
      - Individual allocation

.. note::
  - It is recommended to provide the `stack_size` in the manifest to help to
    estimate the stack usage. Assigned the `init_entry` but without
    `stack_size` is an error under isolation level 3.
  - In the `Accumulate to caller` case, the 'stack_size' of partition/service
    is accumulated to the caller's stack size.
  - A partition must provide `stack_size` if it claims to interrupt usage, and
    this stack must be allocated instead of accumulating to the caller stack
    even there are no boundaries between it and its caller.
  - SPM needs to allocate stack under high-level isolation, in case there
    are callers have boundaries between SPM.

Hybrid runtime
==============
When a hybrid model - `IPC` and `SFN` partitions are working together - is
implemented, a typical scenario is that the calling service calls block-able
APIs such as `psa_wait` or client API, these block-able APIs would block the
calling process, as:

- `SFN` service routine does not change the current calling thread, as it
  is a `function`.
- `SFN` service may change the calling thread attribute, such as boundaries
  and priority.

When a `IPC` service calling a `SFN` service and the target service has
different boundaries or priority, SPM would update the `IPC` service's
attribute with the `SFN` service's, and backup the original attribute in the
`SFN` contexts.

.. figure:: media/hybridruntime.*
    :align: center
    :name: fig-hybridruntime
    :width: 80%

    Hybrid runtime

This blocking behaviour is acceptable, or expected by generic partitions.
But this MAY be unacceptable for the RPC based `NS Agent`:

- RPC based `NS Agent` is sensitive to RPC events. Blocking it by a
  subsequent service call makes it can not handle RPC events in time.

A possible **solution** for solving this:

- Allow `NS Agent` to register a callback function for notifying a blocking
  state. This give a chance for `NS Agent` to create a local `multi-thread`
  event handling.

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

Partition
=========
A partition is a set of services in the same domain. Services are generally
implemented as functions, and the partition exposes the services in different
ways bases on the partition model: `IPC` or `SFN`.

Ideally a partition should generate these outputs while building:

- A partition static information, used by SPM.
- A partition program containing service interface and logic, typically a
  library.
- An optional service API set for easier client usage, by encapsulating
  the low-level `FF-M` Client API. These API needs to be integrated
  into client space.

Partition Loading
-----------------
SPM needs to set up runtime objects to manage partitions by parsing the static
information of partitions. At present, the partition static information is
stored in a const memory are can be random read directly, hence SPM can direct
link runtime objects to the static information without a copy operation.

Each partition has different dependencies and service numbers, this makes the
static information size of each partition is different, it would be hard to
put such variable size elements in an array. The solution here is putting
these elements in a dedicated section, for SPM enumerating while loading.
Each partition can define variable size static information type bases on the
common static info type.

The example for common static information:

.. code-block:: c

  /* file: service_partition_defs.h */
  #define STRID_TO_STRING_PTR(strid)    (char *)(strid)
  #define STRING_PTR_TO_STRID(str)      (uintptr_t)(str)

  struct service_static_info_t {
      uintptr_t      name_strid;   /* String ID for name                   */
      psa_signal_t   signal;       /* Service signal                       */
      uint32_t       sid;          /* Service ID                           */
      uint32_t       flags;        /* Flags (NS, stateless, version policy)*/
      uint32_t       version;      /* Version number                       */
  } __attribute__ (aligned(4));

  #define ENTRY_TO_POSITION(x)     x
  #define POSITION_TO_ENTRY(x)     x

  struct partition_static_info_t {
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
  } __attribute__ (aligned(4));

  struct irq_static_t {
      uintptr_t      cookie;       /* Interrupt platform cookie            */
      flih_t         flih_fn;      /* Interrupt FLIH                       */
      uint32_t       signal;       /* Interrupt signal                     */
  };

  #define ADDR_ATTR_ADDR_MASK      (~0x7)UL
  #define ATTR_READABLE            0x1
  #define ATTR_WRITEABLE           0x2
  #define ATTR_PERIPHERAL          0x4
  #define ADDR_ATTR(x, f)          (((x) & ADDR_ATTR_ADDR_MASK) | (f))
  #define SIZE_TYPE_NAMED_MMIO     ((ssize_t)-1)

  struct memory_region_t {
      uintptr_t      addr_attr;    /* Region address and attribute         */
      ssize_t        size_type;    /* Region size or type                  */
  };

If a partition named as `XXPART` is included into the build, the example of
the static information source code:

.. code-block:: c

  /* file: partition_static_load.h */
  #define STATIC_INFSZ_BYTES(ps)                         \
      (sizeof(*(ps)) + ndeps *sizeof(uint32_t) +         \
       nservices * sizeof(struct service_static_info_t))
  #define STATIC_INF_ENDPOS(ps)    ((ps) + STATIC_INFSZ_BYTES(ps))

  #define POS_TO_PTR(x)            x
  #define PTR_TO_POS(x)            x

  #define ALLOC_STACK_ASSURED(p)   (p)->cmninfo.vars[0]
  #define ALLOC_HEAP_ASSURED(p)    (p)->cmninfo.vars[1]

  /* file: partition_xxpart_info.c */
  struct partition_xxpart_static_info_t {
      struct partition_static_info_t cmninfo;
      uintptr_t                      stack_pos;
      uintptr_t                      heap_pos;
      uint32_t                       deps[XXPART_DEPS_NUM];
      struct service_static_info_t   services[XXPART_SVS_NUM];
      struct irq_static_t            irqs[XXPART_IRQ_NUM];
      struct memory_region_t         mems[XXPART_MEMS_NUM];
  } __attribute__ (aligned(4));

  /* Put this object into dedicated section. */
  __attribute__((section(".ptxnlist")))
  const static struct partition_xxpart_static_info_t xxpart_sinf = {
      .stack_pos = PTR_TO_POS(stack_xxpart_array);
      .heap_pos  = PTR_TO_POS(heap_xxpart_array);

      /* Other tooling outputs */

  };

During the loading process, SPM call into dedicated load logics:

.. code-block:: c

  /* file: partition_static_load.c */
  struct partition_static_info_t *p_cmninf;
  ptxnl_sta = &ptxnlist_base;
  ptxnl_end = &ptxnlist_end;

  while (ptxnl_sta < ptxnl_end) {
      p_cmninf = (struct partition_static_info_t *)ptxnl_sta;

      if (STATIC_INF_ENDPOS(p_cmninf) >= ptxnl_end) panic();

      p_ptxn = ALLOCATE_PARTITION(1);
      p_servs = ALLOCATE_SERVICES(p_cmninf->nservices);

      /* Fill-in runtime data structures. */

      thread_init(POSITION_TO_ENTRY(p_ptxn->static_info.entry_pos),
                  ALLOC_STACK_ASSURED(&p_ptxn->static_info));

      /* Init MMIO, boundaries and interrupt */
      p_ptxn->isolation_handle =
                 tfm_hal_isolation_bind(p_ptxn->static_info.isolation_cookie);

      tfm_hal_interrupt_bind(p_ptxn, GET_IRQS(p_ptxn->static_info),
                                     p_ptxn->static_info.nirqs);

      ptxnl_sta += STATIC_INFSZ_BYTES(p_cmninf);
  }

Check `Source Structure`_ chapter for placement of listed example files.
Check `Peripheral Binding`_ chapter for peripheral binding related information.

Peripheral Binding
------------------
A partition can declare multiple peripherals (Interrupts are part of
peripherals). The peripherals binding process:

- The tooling would find specific peripheral symbols and save them into the
  partition static information data as a `cookie`.

.. code-block:: c

  /* file: partition_xxpart_info.c */
  const struct partition_xxpart_static_info_t xxpart_static_data = {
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

  static plat_irq_t plat_uart1_data = {NULL, UART1_IRQ_CONTROL);
  void Uart1_Handler()
  {
      spm_handle_interrupt(plat_uart1_data.bound_owner,
                           TO_COOKIE(&plat_uart1_data));
  }

  static plat_irq_t plat_spi1_data = {NULL, SPI1_IRQ_CONTROL);
  void SPI1_Handler()
  {
      spm_handle_interrupt(plat_spi1_data.bound_owner,
                           TO_COOKIE(&plat_spi1_data));
  }

  void tfm_hal_bind_irq_partition(void *owner_partition,
                                  struct struct irq_static_t *irq_si,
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

****************************
Implementation-defined items
****************************
This chapter mainly describes the implementation-defined items, mainly
Arm architecture M-profile related.

NS Agent
========
The `NS Agent`(`NSA`) forwards NSPE service access request to SPM. It is a
special `process`:

- It does not provide SPM managed services, so its `manifest` is customized.
- It is set as the lowest software priority under the `IPC` model.
- It has standalone isolation boundaries, including a stack.
- It can work in an asynchronous way with a customized mechanism.

There are two known types for NS Agent:

- Trustzone-M based.
- Remote Procedure Call (RPC) based.

Trustzone-M specific
--------------------
There is no while loop in the Trustzone-M based NSA. The program body is
actually the secure part of an NSPE execution - it inherits NSPE parameters
but running inside a secure stack. It calls FF-M API and requests service
access.

Different NSPE threads call into NSA would use the same secure stack if there
are no special operations - this would cause a reentrant problem because NSA
can be preempted by NSPE. This reentrant needs to be prevented as it leads to
security issues. Hence if multiple NSPE thread access is supported, there
needs to be an extra service for NSPE kernels to tell which NSPE thread is
going to be run, then SPM would switch context correctly for handling the
incoming NSPE thread access. The reentrant detection is recommended even this
extra service is available - it can prevent NSPE kernel misuse of this extra 
ervice (`TZ Context Service` in the `fig-tfmspm`_).

.. figure:: media/tzcontext.*
    :align: center
    :name: fig-tzcontext

    TZ Context Management

Another functionality of NSA is to launch the NSPE. The default NSA thread
(Typically the first one) has the lowest priority in the system if `IPC` model
is applied. So it gets run later than generic partitions. It can jump to NSPE
in its "thread" body and never return. When NSPE returns, the execution turned
into service access mentioned above.

If the `SFN` model is applied, a init function factor is put inside its stack.
Hence it gets initialized and return to SPM for the next init function. After
all `SFN` partition init is performed, SPM return back to the NSA again, and
it continues to jump to NSPE.

A hybrid model combines the TWO above settings.

.. figure:: media/launchnspe.*
    :align: center
    :name: fig-launchnspe
    :width: 80%

    NSA init and NSPE launch

RPC specific
------------
Compare to Trustzone-M NSA, RPC NSA looks closer to a generic partition:

- It has a while loop, keep waiting for RPC events.
- It converts received RPC events into FF-M API call to target services.

And compare to geneirc partitions, the differences:

- It needs to represent different NSPE clients, hence a specific API needs to
  be provided for it for changing the current client ID - if multiple NSPE
  clients are supported.
- Calling a block-able in its depending services would block the calling
  thread for a while.

Privileged mode usage
=====================
On an Arm M-profile architecture, the supervisor call (`SVCall`) is applied as
the cross-boundary call mechanism. It has been assigned with the highest
hardware priority to prevent preempting caused inconsistent.

The `PendSV` mode is asynchronous, can almost be set anywhere. Assigning the
lowest hardware priority just one level higher than `Thread mode` would make
it the most suitable for putting the scheduling logic.

***********************
Modularized integration
***********************
These modules are expected to be object/library level modularization, each
module should be generated into object/library during building:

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
      - The system now SPM is working on.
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
`TF-M` is implemented on Arm M-profile architecture based systems at
present, hence the practical implementation is M-profile based. `TF-M`
sources references the open-source `CMSIS` project to re-use the existing
M-profile architecture based source code.
The platform code mentioned here is provided by platform vendors and mainly
CMSIS based, it provides platform-level functionalities and works as the
underlayer of `HAL`. Power up and runtime initialization code is the very
beginning part of platform code.

Bootup stack assignment
-----------------------
Particular toolchain and CMSIS references default symbols for the stack, such
as `ARM_LIB_STACK`. To unify the stack usage under all supported toolchains,
this symbol is defined in all supported toolchain sources.

Recommend defining the value of `Main stack pointer` (`MSP`) with this symbol,
this follows the default bootup flow in the platform sources.

`MSP` with `Thread mode` can be used till SPM initialization. The SPM
initialization can be performed inside a supervisor call mode, which runs
in `Handler mode` with `MSP`. When all partitions are loaded in SPM
initialization, it returns back to `Thread mode` with an `EXC_RETURN`,
discards all content inside MSP which was used for the booting up logic,
resets MSP value to the default.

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
        and`partition_static_load.h`.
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

********
Security
********
This chapter describes the security-related design items, mainly
architecture-specific.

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
==========
When Trustzone-M is applied, the architecture specification recommends sealing
the secure stack by:

- Push two SEAL values (`0xFEF5EDA5`) at the stack bottom, when a stack is
  allocated.
- Push two SEAL values on the stack pointer which is going to be switched out.

Check architecture specification and vulnerability `TFMV-1` for details.

Trustzone-M reentrant
=====================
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

  static uintptr_t exec_item_t[] = {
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

      /* We got an error here */
      while(1);
  }

Mechanisms like random delay only needed once time during the initializing
process.
This operation randomizes the powerup time but hardware can easily detect the
powerup time especially on a low-frequency MCU device.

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
