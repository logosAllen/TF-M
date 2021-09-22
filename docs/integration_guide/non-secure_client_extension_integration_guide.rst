#############################################
Non-secure Client Extension Integration Guide
#############################################

This document introduces TF-M Non-secure Client Extension (NSCE) and how to
integrate it with Non-secure Processing Environment (NSPE) RTOS.

****************
What is NSCE for
****************

Besides the secure services provided via PSA API, there are two interactions
between TF-M and NSPE RTOS.

- Non-secure context management in TF-M

  When a NS task calls a secure service, a context is maintained in TF-M. If
  TF-M supports multiple secure service calls, the context needs to be loaded
  and saved with the corresponding NS task when the RTOS kernel (the kernel)
  does scheduling.

- Non-secure client ID (NSID) management

  As per PSA Firmware Framework specification, NSID is required for a secure
  service call from the NSPE. The NSID can be managed by either SPM (the same
  NSID must be used for all connections) or the NSPE RTOS. For the latter case,
  the NSPE RTOS must provide the NSID for each connection.

NSCE is implemented to support the interactions above.

- Provide the interface to NSPE RTOS for managing the context in TF-M.

- Provide a mechanism to NSPE RTOS for providing the NSID for each connection.

**********************
NSCE component diagram
**********************

.. figure:: nsce-integ.svg
  :align: center

  Non-secure Client Extension Component Diagram

This diagram shows the components of NSCE.

- NSCE interface: The NSCE API interface to NSPE RTOS.

- NS Client Context Manager: It is the internal component of SPM that is used to
  manage the NS client context. It is not accessible to NSPE.

******************************
Group-based context management
******************************

NSCE introduces a group-based context management for NS clients. The purpose is
to support diverse use scenarios in the IoT world.

For rich-resource devices, TF-M could assign separate contexts for each
connection. For resource-constrained devices, TF-M may support very limited
context slots. Multiple NS connections could share the same context provided
they have mutual exclusion access to the secure services.

To support this flexibility, a group ID (gid) and a thread ID (tid) are
specified for the connection of the NS client. NSCE allocates only one context
for a given group. Threads in the same group share the context.

The gid and tid are specified by NSPE RTOS via NSCE interface.

**************
NSCE interface
**************

NSCE defines a set of API as the interface for NSPE RTOS to manage the context
in TF-M. NSID is provided as an input parameter of `ns_client_load_ctx()`.

NSCE APIs are typically called by the kernel and must be called from the
non-secure handler mode.

.. code-block:: c

  uint32_t ns_client_ext_init(uint32_t ctx_requested);

This function should be called before any other NSCE APIs below to do non-secure
context intialization in NSCE for the calling NS entity. `ctx_requested` is the
number of the contexts requested by the NS entity. The number of assigned
context will be returned. It may be equal to or smaller than the equested
context number based on the current available resource in TF-M. If
`ctx_requested` is `0`, then the maximum available context number will be
assigned and returned. If the initialization is failed, `0` should be returned.

.. Note::
  As TF-M only supports one context for now, so the return value is always `1`
  if no error. Currently, it is safe to skip calling `ns_client_ext_init()`.
  But, for future compatibility, it is recommended to do so.

.. code-block:: c

  uint32_t ns_client_acquire_ctx(uint8_t group_id, uint8_t thread_id)

This function allocates a context for the NS client connection. The `gid` and
`tid` are the input paramemters. A token will be returned to the NSPE if TF-M
has an available context slot. Otherwise, `TFM_NS_CLIENT_INVALID_TOKEN` is
returned.
It is the responsibility of NSPE RTOS to assign gid and tid for each NS client.

.. code-block:: c

  uint32_t ns_client_release_ctx(uint32_t token)

This function tries to release the context which was retrieved by
`ns_client_acquire_ctx()`. As the context may be shared with other threads
within the same group, the context is only freed and back to the available
context pool after all threads in the same group release the context.

.. code-block:: c

  uint32_t ns_client_load_ctx(uint32_t token, int32_t nsid)

This function should be called when NSPE RTOS schedules in a NS client. `token`
is returned by `ns_client_acquire_ctx()`. `nsid` is the non-secure client ID
used for the following PSA service calls.

The assignment of NSID is managed by the NSPE RTOS. It is not required to use
the same NSID for a NS client when calling this function each time. This allows
the NS client changing its NSID in the lifecycle. For example, the provisioning
task may need to switch NSID to provision the keys for different NS clients
created afterwards.

.. code-block:: c

  uint32_t ns_client_save_ctx(uint32_t token)

This function should be called when NSPE RTOS schedules out a NS client. The
input parameter `token` is returned by `ns_client_acquire_ctx()`.
After the context is saved, no secure service call can be made from NSPE until a
context is loaded via `ns_client_load_ctx()`.

**********************
NSCE integration guide
**********************

Enable NSCE in TF-M
===================

To enable NSCE in TF-M, set the build flag `TFM_NS_MANAGE_NSID` to `ON` (default
`OFF`).

RTOS integration
================

The integration with NSCE for NSPE RTOS is straight forward. A typical
integration would be like this:

- Before programming, the system integrator should plan the group assignment for
  the NS tasks that need to call secure services. If the number of tasks is less
  than or equal to TF-M non-secure context slots, then different gid can be
  assigned to each task for taking dedicated context in TF-M.
  Otherwise, the integrator need to think about grouping the tasks to share the
  context.

- In the kernel initialization stage, it calls `ns_client_ext_init()` with
  requested context number to initialize the non-secure context in TF-M. The
  actual allocated context number will be returned. `0` means initialization
  failed. The kernel could use different group assignment sets according to the
  context number allocated to it. TF-M only supports one context for now.

- The kernel calls `ns_client_acquire_ctx()` when creating a new task. This
  should be done before the new task calls any secure service. A valid token
  returned should be saved as part of the task context in NSPE RTOS.

- When the kernel schedules in a task with a valid `token` associated,
  `ns_client_load_ctx()` should be called before resuming the execution of that
  task. The NSID is specified by the kernel through the `nsid` parameter.
  The mapping between NSID and task is managed by the kernel.
  `ns_client_load_ctx()` can be called multiple times without calling
  `ns_client_save_ctx()` for switching the NSID for the same task (same tid and
  gid).

- `ns_client_save_ctx()` should be called if the current task has a valid
  `token` before being switched to another task. Calling `ns_client_load_ctx()`
  for another task before saving the current context may result in NS context
  lost in TF-M for the running task.

- When the task is terminated, destroyed or crashed, the kernel should call
  `ns_client_release_ctx` to make sure the associated resource is back to the
  pool in TF-M.

Integration notes
=================

- `gid`: It is a `uint8_t` value (valid range is 0 - 255). So, maximum 256
  groups (NSCE context slots) are supported by the NSCE interface.
  TF-M only supports single context for now. So, it is recommended to use
  single group ID at this stage.

- `tid`: It is a `uint8_t` value (valid range is 0 - 255). Thread ID is used to
  identify a NS client within a given group. `tid` has no special meaning for
  TF-M. So, usually the kernel only needs to ensure the `tid` is unique within a
  group.

- `gid` and `tid` management: It is the responsibility of NSPE RTOS to manage
  the assignment of `gid` and `tid`. Based on the explaination above, the `gid`
  could be assigned as a constant value. And, the `tid` can be increased
  globally when calling `ns_client_acquire_ctx()` for a new task. Just notice
  `tid` may overflow.

- NSID management: It is the responsibility of NSPE RTOS to manage the
  assignment of the NSID for each task. It is highly recommended that a NS
  client uses the same NSID following a reboot or update. The binding of a NS
  client to a specific NSID will ensure the correct access to the assets. For
  example, the data saved in the protected storage.

- Integrate with the existing secure context management API of NSPE RTOS: The
  NSCE API is designed to be compatible with most known existing secure context
  management API. A shim layer is needed to translate the API calls.

- `ns_client_acquire_ctx()` must be called before calling
  `ns_client_load_ctx()`, `ns_client_save_ctx()` or `ns_client_release_ctx()`.

- `ns_client_release_ctx()` can be called without calling `ns_client_save_ctx()`
  ahead.

--------------

*Copyright (c) 2021, Arm Limited. All rights reserved.*
