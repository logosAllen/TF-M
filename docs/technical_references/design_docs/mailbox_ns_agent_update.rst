##############################
Mailbox NS Agent Design Update
##############################

:Organization: Arm Limited
:Contact: tf-m@lists.trustedfirmware.org

**********
Background
**********
The SPE component that maintains the non-secure clients' request is called
'NS Agent' in TF-M. Besides the Trustzone-based isolation mechanism, isolation
can be achieved by implementing individual PEs in physically isolated cores
respectively. NSPE and SPE transfer non-secure client requests via
inter-processor communication based on mailboxes. The component that handles
inter-processor communication messages is called 'mailbox NS Agent'.

When the first version mailbox NS Agent was introduced, the generic FFM
interrupt handling was not supported. Hence a customized implementation is
implemented. This customized implementation is running under a privileged mode
with SPM, couples with SPM tightly, SPM can not work in a light-weight way
because SPM has to contain this customization.

An updated design shall:

- Make SPM manage all components in a unified way (processes under the IPC
  model, e.g.).
- Use standard API (FFM API) and apply standard mechanism (FFM Interrupt) as
  much possible as could.

The mailbox data transmit/receive part can be moved into partition level
easily, as FF-M support mapping partition private peripherals register address
into partition space, and the common interrupt handling API is available now.
The key problems are:

- SPM treats FFM Client API caller's ID as the client ID. While the mailbox NS
  agent may represent multiple non-secure clients. Hence it needs to tell
  SPM which non-secure client it is representing. The default FFM Client API
  can not do this.
- FFM Client API blocks caller when the call is under handling; while the
  mailbox NS Agent needs to respond to the non-secure interrupts in time,
  hence the call can't be blockable.

To address these two problems, points in the following chapter need to be
applied.

*************
Design Update
*************
The below figure shows the overall design to cover various component types.
NS Agents are the implementation-defined components that provide FF-M compliant
Client API to the non-secure clients. Hence from the view of the non-secure
clients, the FF-M client API behaviour follows the FF-M definition. And NS
Agent needs customization in SPM since it has extra requirements compared to
a generic secure partition.

.. figure:: media/mailbox_ns_agent1.*
    :align: center
    :name: fig-mailbox1
    :width: 70%

    TF-M design for various component types

.. note::
  Trustzone-based NS Agent is mentioned here for the comparison between
  different component types. The implementation details of this NS Agent type
  is not involved in this document.

The service relies on the ``client_id`` to apply policy-chekcing. Hence SPM
needs to know which ``client_id`` the mailbox NS Agent is representing when
mailbox API is calling Client API. To comply with the FF-M programming model,
the mailbox NS agent has one thread only which could make SPM treat it as a
generic 'Secure Partition', hence one extra parameter must be added in the
Client API, which makes the Client API get extended.

The ``mailbox NS Agent`` runs as a secure component with a positive partition
ID. The secure mapped memory for mailbox communication is one of the agent's
assets. As the agent has the capability to forward and represent non-secure
clients, it is the agent's duty to identify the non-secure clients it is
representing.

Before the message is delivered to the service, the ``client_id`` in the
``psa_msg_t`` must be changed to indicate the correct client. The solution
provided in this updated design is to assign the NS ``client_id`` given by
NS Agent into the message member ``client_id``.

The mailbox is expected to be in a while loop keep waiting for signals
including NS mailbox interrupts. This requires these ``Extended APIs`` can
not be blockable, which is different to the common FF-M Client APIs. This can
improve the communication efficiency between NS clients and mailbox NS Agent.
Extra signals and APIs for message acknowledges are also required.

.. note::
  These extended client APIs must be called by ``Mailbox NS Agent``. A
  generic Secure Partition gets errors when calling these as ``Extended API``.

Updated Programming Items
=========================
These Client APIs are the expansion based on the standard Client APIs:

- ``agent_psa_connect`` is expanded from ``psa_connect``.
- ``agent_psa_call`` is expanded from ``psa_call``.

And to cooperate with the changed behaviour of these APIs, extra defined
signals and types are also involved.

.. note::
  Namespace ``agent`` is involved for NS Agent callable API; namespace ``tfm``
  is involved for TF-M specific concepts. Even though ``agent`` is TF-M
  specific at the current stage, it is proposed to be a common concept for
  general FF-M compliant implementations, hence assigning ``agent`` for
  proposed API and data structures.

Agent-specific Client API
=========================
``agent_psa_connect`` is the API added to support agent forwarding NS
requests.

.. code-block:: c

  psa_handle_t agent_psa_connect(uint32_t sid, uint32_t version,
                                 int32_t ns_client_id, void *userdata);

One extra parameter ``ns_client_id`` added to tell SPM which NS client the
agent is representing when API gets called. It is recorded in the handle
association data in SPM and requires to be a negative value; ZERO or positive
values are ignored during the connection lifecycle.

The standard FFM Client API may be blocked until the IPC message gets replied
to. This API is asynchronous which returns without waiting for acknowledgement.
A ``psa_handle_t`` is allocated and returned if no error occurred. Before the
requesting service acknowledges the call, the subsequent ``psa_call`` or
``psa_close`` API family gets an implementation-defined status code returned
to tell a ``in progress`` status.

.. code-block:: c

  typedef struct {
      psa_invec     in_vecs[PSA_MAX_IOVEC];
      psa_outvec    out_vecs[PSA_MAX_IOVEC];
  } agent_vectors_t;

  typedef struct {
      int32_t ns_client_id;
      void    *userdata;
  } client_auxparam_t;

  psa_status_t agent_psa_call(psa_handle_t handle, int32_t type,
                              agent_params_t *params, client_auxparam_t *paux);

Compare to the standard ``psa_call``, this API:

- Is asynchronous.
- Squashes the ``psa_invec_t`` and ``psa_outvec_t`` into a new composited
  parameter to make the ABI APCS compliant.
- one extra parameter ``paux`` for ``agent_psa_call`` stands for the auxiliary
  data added. This member is ignored for connection-based services because
  ``agent_psa_connect`` already assigned one hence this member is for stateless
  services only. And the same, ZERO or positive values are ignored during the
  ``agent_psa_call`` lifecycle.

.. note::
  For stateless services, a temporary ``psa_handle_t`` is allocated and
  returned. This handle is freed after the agent read the acknowledgement by
  ``psa_get``. This is also introduced in the subsequent introduction on
  `Agent-specific signal`_.

Agent-specific signal
=====================
To cooperate with the agent-specific API, one extra acknowledgement signal is
defined:

.. code-block:: c

  #define PSA_MSG_ACK            (0x00000004u)

This signal can be sent to agent type component only. An agent can call
``psa_get`` with this signal to get one of the acknowledged message. SPM
assembles the information into agent provided message object. For the
stateless handle, the internal handle object is freed after this ``psa_get``
call. The agent can know what kind of message is acknowledged by the ``type``
member in the ``psa_msg_t``, and the ``userdata`` passed in is put in member
``rhandle``. If no 'PSA_MSG_ACK' signals pending, calling ``psa_get`` gets an
state representing ``not ready`` to the caller. This state is to be defined.

Code Example
============

.. code-block:: c

  struct __customized_t {
      int32_t client_id;
      psa_handle_t handle;
  };

  void mailbox_main(void)
  {
      psa_signal_t signals;
      psa_status_t status;
      psa_msg_t    msg;
      struct __customized_t ns_msg;

      while (1) {
          signals = psa_wait(ALL, BLOCK);

          if (signals & MAILBOX_INTERRUPT_SIGNAL) {
              /* Memory check needs to be performed. */
              __customized_platform_get_mail(&ns_msg);
              /*
               * The extended API can be called during mailbox messages
               * parsing. Here uses pseudo marcos such as 'ON_CONNECT' to
               * representing the scenario.
               */
              if (ON_CONNECT(ns_msg)) {
                  ns_msg.handle =
                    agent_psa_connect(SID(ns_msg), VER(ns_msg),
                        NSID(ns_msg), &ns_msg);
              } else if (ON_CALL(ns_msg)) {
                  /*
                   * Even the stateless handle will be converted to
                   * a staging handle instance for agent waiting.
                   */
                  ns_msg.handle =
                      agent_psa_call(HANDLE(ns_msg), TYPE(ns_msg),
                                     VECTORS(ns_msg),
                                     AUXILIARY(ns_msg));
              } else {
                  psa_close(HANDLE(ns_msg));
              }
          } else if (signals & PSA_MSG_ACK) {
              /* After psa_get, message in SPM is going to be discarded. */
              status = psa_get(PSA_MSG_ACK, &msg);
              ms_msg = msg.rhandle;
              ns_msg.handle = status;
              __customized_platform__send_mail(&ns_msg);
          }
      }
  }

.. note::
  ``__customized*`` API are implementation-specific APIs to be implemented by
  the mailbox Agent developer.

--------------

*Copyright (c) 2022, Arm Limited. All rights reserved.*
