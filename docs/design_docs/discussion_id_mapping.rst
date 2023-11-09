#################################
Discussion: Non-secure ID Mapping
#################################
This is a temporary document for discussion, it won't be merged and the
discussion result will be moved into dedicated documents.

**********
Background
**********
FF-M domain requires unique Client IDs for secure. And recommended non-secure
client ID to be unique if the ID is assigned by NSPE or NS Agents.

The secure Client ID now is verified during the building stage by the tooling,
because secure clients are built together as one single image. While the
non-secure client's ID is told to the SPM in runtime, it is not applicable to
perform static validation towards non-secure IDs.

As the out-of-FF-M domain might have its own ID scheme, those original ID needs
to be mapped into the FF-M domain before calling FF-M Client API. The mapping
mechanism needs to happen before API calls, which means it is mostly done in
the Agent. There are cases which NSPE gives an ID compatible with FF-M ID so
the mapping can be straightforward in the Agent.

Another case is that different remotes containing multiple clients might assign
client IDs clashing with other remotes. For example, two remotes have the same
client ID 'one'. In this case, the agent needs to map these IDs into unique
FF-M domain IDs. SPM needs to check if there are non-secure ID clashes between
the agents. Hence there is one extra mechanism inside SPM to detect non-secure
ID range clashing.

.. parsed-literal::

                                                   FF-M Domain
  +-------------+            +----------+        +-------------+
  | Local ID: A | .......... |          | ...... | FFM ID: -1  |
  +-------------+            |          |        +-------------+
  | Local ID: B | .......... |          | ...... | FFM ID: -2  |
  +-------------+            |          |        +-------------+
  |  ...        |            |          |        |  ...        |
  +-------------+            | ID       |        +-------------+
     NSPE 1                  | Mapping  |        |  ...        |
                             | prior/in |        +-------------+
                             | Agent(s) |        |             |
         +-------------+     |          |        +-------------+
         | Local ID: A | ... |          | ...... | FFM ID: -10 |
         +-------------+     |          |        +-------------+
         | Local ID: Y | ... |          | ...... | FFM ID: -11 |
         +-------------+     |          |        +-------------+
         |  ...        |     |          |        |  ...        |
         +-------------+     +----------+        +-------------+
            NSPE 2

Both Trustzone NS Agent and Mailbox NS Agent apply the 'NSPE driven ID
allocation' scheme. As FFM described, it is recommended to assign different
IDs for tasks/processes to provide better asset isolation. The following
chapters introduce the details of Trustzone NS Agent and Mailbox NS Agent.

Trustzone NS Agent
==================
In this scheme, the FFM API is exposed as a function. The client could be one
thread or process or other modularized program unit that may not know its own
ID in the system, so it could not call an FFM API with parameters to tell its
own ID (Keep telling callee own ID is also counter-intuitive). The ID is
assigned by the operating system kernel or a higher privileged module.

Because of the secure context requirements (Check References #1), there are
APIs for non-secure kernel calling, to notify TFM the current kernel is going
to schedule. As the kernel knows who is the running thread, it can be used to
tell TFM the current non-secure thread's ID. Knowing that what the kernel gets
is the original ID, there needs to be a mapping system in the secure context
management API so that when SPM retrieves the current ID, it can see an FFM
domain ID.

.. parsed-literal::

                            Non-secure PE | Secure PE
                           Data structure | Data structure
                                          |
  User application    Task Control Block  |    Mapping Table
  +--------------+    +----------------+  |  +---+--------+      +----------+
  | Thread ID: A | -> | SCTX Handle: X |  |  | X | ID: -1 | Set  | TZ NS    |
  +--------------+    +----------------+  |  +---+--------+ ---> | Agent's  |
  | Thread ID: B | -> | SCTX Handle: Y |  |  | Y | ID: -2 |      | ID       |
  +--------------+    +----------------+  |  +---+--------+      +----------+
  | Thread ID: C | -> | SCTX Handle: Y |  |                           |
  +--------------+    +----------------+  |            +--------------+
                Secure Call Procedure     |            V
  +--------------+                        |    +----------+       +-------+
  | Thread code  | --------------------------> | TZ Agent | ----> |  SPM  |
  +--------------+                        |    +----------+       +-------+

There is one mechanism to extend the secure context management to support
groupings, the intention is to support sharing the same ID between grouped
clients. And it looks to bring some code unnecessary in the near future.
Sharing the same client ID can be straight - kernel could assign one handle
TFM generated with multiple threads.

Mailbox NS Agent
================
Each NSPE task/process ID is transmitted to the Mailbox NS Agent by Mailbox
payload. The Mailbox driver in NSPE is part of the kernel (Macro Kernel case)
or isolated from other tasks/processes (Micro Kernel case). The ID is generally
fetched by the NS Mailbox driver and encoded into the payload. The ID encoded
can be an NSPE native ID or an FFM negative ID. No matter which ID it is, the
mapped ID to be passed via ``ns_client_id`` parameters of Mailbox NS Agent API
must be an FFM negative ID. The mapping needs to happen before calling the
Agent API.

Non-secure Client ID overlap
============================
Similar to the secure client ID (Secure Partition ID), non-secure IDs being
represented by Agents are not allowed to  be overlapped. Because ID is the key
to SPM and services's access policy. As the agent might have its own Secure
Partition ID, the non-secure IDs it could represent needs to be exposed to SPM,
to let SPM have a chance to validate the overlap.

The range needs to be claimed in the Agents' manifest with the key
"ns_client_ids". The tooling performs static checks while building, and SPM
runtime checks if a representing non-secure ID is in the claimed range of the
Agent calling Mailbox NS Agent API.

Non-secure Client ID sharing
============================
The non-secure ID sharing is allowed only inside one Agent. For example, one
NSPE decided to share the same ID for all tasks/processes, and it passes the
same ID to its corresponding Agent. The Agent can allow this to happen.

Fixed mapping after partial image update
========================================
There would be cases in TFM or NSPE software being updated individually, but
some of the new tasks need to inherit their predecessor's ID (to access the
same asset). A credential-based mapping table needs to be saved in TFM. This
mapping table needs to be maintained as the same even though TFM is updated.
This table tracks the ID for a given credential.

For Mailbox NS Agent, the NSPE native ID or its surroundings can be used as
the credential. For Trustzone NS Agent, the secure context allocation API can
reserve one parameter for NS to pass in the credentials.

The credential mapping table can be hard-coded in sources or using an extra
tool to do that.

References
==========
| `Armv8-M Trutzone usage`_

.. _Armv8-M Trutzone usage:
  https://documentation-service.arm.com/static/60fac2fc3d73a34b640e1b3f

--------------

*Copyright (c) 2023, Arm Limited. All rights reserved.*
