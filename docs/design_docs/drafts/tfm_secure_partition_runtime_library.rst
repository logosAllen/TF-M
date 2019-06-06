#####################################
TF-M Secure Partition Runtime Library
#####################################

:Authors: Ken Liu
:Organization: Arm Limited
:Contact: ken.liu@arm.com
:Status: Draft

************
Introduction
************
TF-M uses toolchain provided runtime library for a straight integration. This
library works well under isolation level 1. After TF-M evolves, toolchain
provided runtime library could not service well due to:

- These libraries are not designed with security consideration
- The implementation mechanism is out of TF-M's control
- Involve unnecessary symbols into TF-M

A secure partition runtime library provided by TF-M needs to be available. TF-M
could take the following advantages with this new library:

- Be evaluated or certificated on security topics
- Each component's source code of TF-M is reachable
- Save storage and runtime space for TF-M

PSA Firmware Framework specification also describes the requirements of Secure
Partition C runtime APIs.

This runtime library is named as 'Secure Partition Runtime Library', and the
abbreviation is 'SPRTL'.

******
Design
******
As the PSA Firmware Framework proposes the behaviour of the runtime library, the
following requirements are mandatory for SPRTL implementation:

- **CODE ONLY** - No read-write data could be introduced into runtime library
  implementation.
- **Thread safe** - All functions are designed with thread-safe consideration.
  These APIs access caller stack and caller provided memory reference only.
- **Isolation** - Runtime API is set as executable and read-only in high
  isolation levels.
- **Security first** - SPRTL is designed for security purpose and it may come
  with performance loss.

API Catagories
==============
Several known types of functions are included in SPRTL:

- PSA Firmware Framework defined C runtime APIs
- Developer APIs of services
- [Future expansion] other secure APIs

C Runtime APIs
==============
PSA Firmware Framework proposes a full set of C Runtime. Besides the 'types' and
'header files', the following APIs are necessary:

- memcmp()/memcpy()/memmove()/memset()

The following functions are optional, but if present, they must conform to
additional **requirements**:

- malloc()/free()/realloc()
- assert()/printf()

**Requirements:**

If malloc/realloc/free are provided, they should obey additional requirements
compared to the C standard: newly allocated memory should be initialized to
ZERO, and freed memory should be wiped immediately in case the block contained
sensitive data.

Besides APIs mentioned in the upper list, at least below extra APIs are
necessary:

- Division and modulo - arithmetic operations for linker after 'nostdlib'.
- '__sprtmain' - generic partition entry.
- String APIs - On demand string APIs like 'strstr'.

After comparison with real requirements of the existing services, the following
APIs are required as the first priority:

- memcmp()/memcpy()/memmove()/memset()
- assert()/printf()
- _lludivmod()
- strstr()

Optional APIs for SPRTL:

- Heap APIs (malloc()/free()/realloc())

Most of the APIs are straight and have no requirement of global data. Below APIs
have special requirement of design:

- 'printf', which needs to access privileged STDIO driver.
- Heap APIs, which need to caller provide extra impiled parameters for instance.
- Secure service, may have the same requirement with heap APIs.

The implementation of these APIs are introduced in the `Implementation`_
chapters.

Developer APIs
==============
The implementation of these APIs is under secure service design scope.

Core Supporting
===============
Due to specified APIs (printf, e.g.) need to access privileged resources, TF-M
Core needs to provide interface for the resources accessing. The permission
checking must happen in Core while caller is calling these interface for
privileged accessing.

Tooling Support on Partition Entry
==================================
PSA Firmware Framework proposes secure partition entry as:

.. code-block:: c

  /* The entry point function must not return. */
  void entry_point(void);

But actually, each partition has dedicated metadata (Stores partition and heap
information) and background initialization (heap initialization e.g.) is
necessary based on this metadata. The metadata is designed to be saved at the
read-write data area of a partition with specified naming. A generic entry
point needs to be available to get partition metadata and do initialization
before calling into partition entry. This generic entry point is defined as
'__sprtmain':

.. code-block:: c

    void __sprtmain(struct sprt_meta_t *m) {

      /* Call thread entry 'entry_point' */
      m->thread_entry();

      /* SVC back to tell Core end this thread */
      SVC(THREAD_EXIT);
    }

Since SPM is not aware of the '__sprtmain' in SPRTL, it just calls into the
entry point listed in partition runtime data structure. And the partition author
may be not aware of '__sprtmain' has been the wrapper of the partition entry,
tooling support needs to happen to support this. Here is an example of partition
manifest:

.. code-block:: sh

  {
    "name": "TFM_SP_SERVICE",
    "type": "PSA-ROT",
    "priority": "NORMAL",
    "id": "0x00000100",
    "entry_point": "tfm_service_entry",
    "stack_size": "0x1800",
    "heap_size": "0x1000",
    ...

Tooling would do manipulation to tell SPM the partition entry as '__sprtmain',
and pass partition metadata as a parameter to let '__sprtmain' handle necessary
initialization. Finally, the partition entry point gets called and go, tooling
helps on the decoupling of SPM and SPRTL implementation. The pseudo code of a
tooling result:

.. code-block:: c

  PARTITION_DECLARE(TFM_SP_SERVICE,
    0,
    "PSA-ROT",
    0x00000100,
    tfm_service_entry); /* Actual entry is placed in param */

  PARTITION_ADD_INIT_FUNC(TFM_SP_SERVICE,
    __sprtmain,  /* Tell SPM entry is '__sprtmain' */
    );


**************
Implementation
**************
The secure servcie runtime library sources are put under:
'$TFM_ROOT/secure_fw/services/sprtl/'

All sources with fixed prefix for easy symbol collectinig:
'tfm_sprt\_'

'printf'
========
'printf' needs to access privileged STDIO driver. TF-M core needs to provide an
interface for this. To be simple, below requirements are defined for 'printf':

- Format keyword 'xXduscp' needs to be supported.
- Take '%' as escape flag, '%%' shows a '%' in the formatted string.
- To save heap usage, 32 bytes buffer in the stack for collecting formatted
  string.
- Flush string outputting due to: a) buffer full b) function ends.

Function with implied parameters
================================
Take 'malloc' as an example. There is only one parameter for 'malloc'. Heap
management code is in the shared runtime library while heap buffer and its
instance belong to each partition. 'malloc' needs actually at least one extra
parameter to provide heap instance. A transform needs to be defined for 'malloc'
to:

- Provide one parameter prototype for the caller in a partition.
- Get heap instance as extra parameter implicitly.

This could be done by tooling's help to provide a partition unique global
variable as the default parameter. The following pseudo-code shows the
definition of a tooling generated partition unique global variable:

.. code-block:: c

  /* Secure partition tool generated source */
  #define PARTITION_NAME  misc
  /* This global is defined based on 'PARTITION_NAME' */
  #define PARTITION_INSTANCE  extern uintptr_t sp_misc_instance;

And described in `Tooling Support on Partition Entry`_ section, this value needs
to be pass into '__sprtmain' as a parameter. After '__sprtmain' initialized the
heap, this instance could be passed to 'malloc' with below prototype definition:

.. code-block:: c

  /* memory.h */
  /* PARTITION_NAME is necessary */
  #define PARTITION_INSTANCE  extern uintptr_t sp_##PARTITION_NAME_instance;
  #define INST_PROTO_DEFINE(fn_name, param_type, param_name, ret_type) \
    ret_type fn_name(param_type param_name) {\
      return fn_name_impl(param_name, (void *)PARTITION_INSTANCE); \
    }

  INST_PROTO_DEFINE(malloc, (size_t sz), void *);
  /* ... */

  /* memory.c */
  void *malloc_impl(size_t sz, void *p_inst)
  {
    /* ... */
  }

The 'PARTITION_NAME' is necessary for implied parameter function calling. A
warning should be poped if 'PARTITION_NAME' is not given while compiling a
secure partition.

--------------

*Copyright (c) 2019, Arm Limited. All rights reserved.*
