################################
Secure Partition Runtime Library
################################

:Authors: Ken Liu
:Organization: Arm Limited
:Contact: ken.liu@arm.com
:Status: Detailed

**********
Background
**********
TF-M used toolchain provided runtime library and supervisor call for PSA FF API
to achieve a straight integration. This working model works well under isolation
level 1 since there is no data isolation requirements. After TF-M evolves and
more PSA RoT Service API get involved, this model could not serve well due to:

.. note::
  - The high-level isolation requires isolating data but some library interfaces
    have their own private data management mechanism.
  - The toolchain libraries are designed without enough security consideration.

A secure partition runtime library provided by TF-M needs to be available. TF-M
could take these advantages with this new library:

.. note::
  - Be evaluated or certificated on security standards.
  - Each component's source code of TF-M is reachable.
  - Save storage and runtime space for TF-M.

PSA Firmware Framework specification also describes the requirements of Secure
Partition C runtime API.

This runtime library is named as 'Secure Partition Runtime Library', and the
abbreviation is 'SPRTL'.

****************
Design Principal
****************
As the PSA Firmware Framework proposes the behaviour of the runtime library, the
following requirements are mandatory for SPRTL implementation:

.. important::
  - **CODE ONLY** - No read-write data could be introduced into runtime library
    implementation.
  - **Thread safe** - All functions are designed with thread-safe consideration.
    These APIs access caller stack and caller provided memory reference only.
  - **Isolation** - Runtime API are set as executable and read-only in high
    isolation levels.
  - **Security first** - SPRTL is designed for security purpose and it may come
    with performance loss.

API Catagories
==============
Several known types of functions are included in SPRTL:

.. note::
  - C runtime API.
  - RoT Service API.
  - PSA Client and Service API.
  - [Future expansion] other secure API.

The following section describes the first two API types and the design
requirements.

C Runtime API
-------------
PSA Firmware Framework also proposes a minor set of C Runtime API. The toolchain
provided library can be used if the toolchain can show the design principal such
as source code or design documents. The toolchain 'header' and 'types' can be
reused to simplify the implementation.

These APIs can take the toolchain provided version, or implementing in case
there are stronger audit requirements:

.. note::
  - 'memcpy()/memmove()/memset()'
  - String API

These APIs are proposed to be implemented with the security consideration
mentioned in `Requirements`_:

.. note::
  - 'memcmp()'
  - Other comparison API if referenced ('strcmp' e.g.).

The following functions are optional, but if present, they must conform to
additional `Requirements`_:

.. note::
  - 'malloc()/free()/realloc()'
  - 'assert()/printf()'

And these APIs are *nice to have* since they are quite a low layer and toolchain
can provide the implementation with the best performance:

.. note::
  - Division and modulo - arithmetic operations.
  - Other low layer or compiler specific API (such as 'va_list').

Besides API mentioned in the upper list, the runtime APIs listed below are the
precondition for runtime APIs with private runtime context ('malloc' e.g.):

.. note::
  - '__sprtmain()' - partition entry runtime wrapper.

RoT Service API
---------------
The description of RoT Service API in PSA FF:

.. note::
  Arm recommends that the RoT Service developer also defines an RoT Service API
  and implementation to encapsulate the use of the IPC protocol, and improve the
  usability of the service for client firmware.

Part of the RoT Service API have proposed specifications, such as PSA
Cryptography API, PSA Storage API, and PSA Attestation API. It is suggested that
the service provider create documents of RoT Service API.

The RoT Service API has a large amount and it is the main part of SPRTL. This
chapter describes the general implementation of the RoT Service API and the
reason for putting them into SPRTL.

In general, a client needs to call PSA Client API to access a secure service
in the following sequence:

.. code-block:: c

  /* Example, not real implementation */
  caller_status_t psa_example_service(void)
  {
    ...
    handle = psa_connect(SERVICE_SID, SERVICE_VERSION);
    if (INVALID_HANDLE(handle)) {
      return INVALID_RETURN;
    }

    status = psa_call(handle, type, invecs, inlen, outvecs, outlen);

    psa_close(handle);

    return TO_CALLER_STATUS(status);
  }

This API encapsulates call of PSA Client API, can be named as a generic API for
clients call. It is not applicable to link this API to each Secure Partition
statically to fulfil isolation requirements because of the limited storage size.
The ideal solution is to put it inside SPRTL and share it to all Secure
Partitions. This would simplify the caller logic into this:

.. code-block:: c

  if (psa_example_service() != STATUS_SUCCESS) {
    /* do something */
  }

This is the simplest case of encapsulating PSA Client API. There are RoT
Service API working under context-based manner, in this case, the encapsulating
can be changed a bit to keep a connection handle in API context data structure.
This context data structure type is defined in RoT Service headers and the
instance is allocated by API caller since API implementation does not have
private data.

.. note::
  - Even the RoT Service API are provided in SPRTL for all clients, the SPM
    performs the access check eventually and decides if the access to service
    can be processed.
  - For those RoT Service API only get called by a specific client, they can be
    implemented inside the caller client, instead of putting it into SPRTL.

Requirements
------------
If ``malloc/realloc/free`` are provided, they must obey additional requirements
compared to the C standard: newly allocated memory must be initialized to
ZERO, and freed memory must be wiped immediately in case the block contained
sensitive data.

The comparison API ('memcmp' e.g.), they should not return immediately when the
fault case is detected. The implementation should execute in linear time based
on input to avoid execution timing side channel attack.

The pointer validation needs to be considerate. In general, at least a
'non-NULL' checking is mandatory. A detected invalid pointer leads to a
``psa_panic()``.

Privileged Access Supporting
============================
Due to specified API (printf, e.g.) need to access privileged resources, TF-M
Core needs to provide interface for the resources accessing. The permission
checking must happen in Core interface while caller is calling these interface
for privileged accessing.

Secure Partition Scratch Area
=============================
For the API needs partition specific private data, there needs to be a way to
pass the partition specific data into the API. Use C language preprocessor may
work, but it leads to risks for those function declaration in headers who
applies preprocessor already. And use runtime tricks still can not work due to
these potential limitations:

.. note::
  - Can not use the aligned mask on a stack address to get stack bottom where
    the private data pointer stands.
  - Can not get special register such as 'PSPLIMIT' to retrieve the private data
    pointer while execution is unprivileged.
  - Furthermore, some system does not have more special-purpose register.

A system provided scratch area is the premise of implementing API needs implied
private data (such as 'malloc'). The requirements of implementing such an area:

.. important::
  - This area can be ``READ`` by the running Secure Partition. Recommend
    ``READ-ONLY`` accessing.
  - The private data switching is done by TF-M SPM.

With these requirements, the impiled parameter can be retrieved by SPRTL easily.

Tooling Support on Partition Entry
==================================
PSA Firmware Framework proposes secure partition entry as:

.. code-block:: c

  /* The entry point function must not return. */
  void entry_point(void);

Each partition has its own dedicated metadata (Stores partition and heap
information), background initialization (heap initialization e.g.) is
necessary based on this metadata. The metadata is designed to be saved at the
read-write data area of a partition with a specified naming. A generic entry
point needs to be available to get partition metadata and do initialization
before calling into the actual partition entry. This generic entry point is
defined as '__sprtmain':

.. code-block:: c

    void __sprtmain(void)
    {
      /* Get current SP private data from scratch area */
      struct sprt_meta_t *m = (struct sprt_meta_t *m)tfm_sprt_scratch_data;

      /* Potential heap init - check later chapter */
      if (m->heap_size) {
        m->heap_instance = tfm_sprt_heap_init(m->heap_sa, m->heap_sz);
      }

      /* Call thread entry 'entry_point' */
      m->thread_entry();

      /* SVC back to tell Core end this thread */
      SVC(THREAD_EXIT);
    }

Since SPM is not aware of the '__sprtmain' in SPRTL, it just calls into the
entry point listed in partition runtime data structure. And the partition writer
may be not aware of running of '__sprtmain' as the generic wrapper entry,
tooling support needs to happen to support this magic. Here is an example of
partition manifest:

.. code-block:: sh

  {
    "name": "TFM_SP_SERVICE",
    "type": "PSA-ROT",
    "priority": "NORMAL",
    "entry_point": "tfm_service_entry",
    "stack_size": "0x1800",
    "heap_size": "0x1000",
    ...
  }

Tooling would do manipulation to tell SPM the partition entry as '__sprtmain',
and TF-M SPM would switch the activated metadata into the scratch area. Finally,
the partition entry point gets called and run, tooling helps on the decoupling
of SPM and SPRTL implementation. The pseudo code of a tooling result:

.. code-block:: c

  struct partition_t sp1 {
    .name = "TFM_SP_SERVICE",
    .type = PSA_ROT,
    .priority = NORMAL,
    .id = 0x00000100,
    .entry_point = __sprtmain, /* Tell SPM entry is '__sprtmain' */
    .metadata = { /* struct sprt_meta_t */
      .heap_sa = sp1_heap_buf,
      .heap_sz = sizeof(sp1_heap_buf),
      .thread_entry = sp1_entry, /* Actual Partition Entry */
      .heap_instance = NULL,
    },
  }

Implementation
==============
The SPRTL C Runtime sources are put under:
'$TFM_ROOT/secure_fw/lib/sprt/'

All sources with fixed prefix for easy symbol collectinig:
'tfm\_libsprt\_c\_'

The output of this folder is a static library named as 'libtfmsprt.a'. The code
of 'libtfmsprt.a' is put into a dedicated section so that a hardware protected
region can be applied to contain it.

The Rot service API are put under service interface folder. These APIs are
marked with the same section attribute where 'libtfmsprt.a' is put.

Privileged Accessing API - 'printf'
-----------------------------------
'printf' needs to access privileged STDIO driver. TF-M core needs to provide an
interface for this. To be simple, below requirements are defined for 'printf':

- Format keyword 'xXduscp' needs to be supported.
- Take '%' as escape flag, '%%' shows a '%' in the formatted string.
- To save heap usage, 32 bytes buffer in the stack for collecting formatted
  string.
- Flush string outputting due to: a) buffer full b) function ends.

The interface for this API can be a device driver service. The 'STDIO device
driver' is an ideal name for this service.

Function with Implied Parameters Passing
----------------------------------------
Take 'malloc' as an example. There is only one parameter for 'malloc' in
the prototype. Heap management code is put in the SPRTL for sharing with caller
partitions. The heap instance belongs to each partition, which means this
instance needs to be passed into the heap management code as a parameter. For
allocation API in heap management, it needs two parameters - 'size' and
'instance', while for 'malloc' caller it needs a 'malloc' with one parameter
'size' only. As mentioned in the upper chapter, this instance can be retrieved
from the Secure Partition scratch area. The implementation can be:

.. code-block:: c

  void *malloc(size_t sz)
  {
      struct sprt_meta_t *m = (struct sprt_meta_t *m)tfm_sprt_scratch_data;

      return tfm_sprt_alloc(m->heap_instance, sz);
  }

--------------

*Copyright (c) 2019-2020, Arm Limited. All rights reserved.*
