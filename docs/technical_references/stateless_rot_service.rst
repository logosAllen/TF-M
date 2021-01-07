################################
Stateless Root of Trust Services
################################

:Authors: Mingyang Sun
:Organization: Arm Limited
:Contact: mingyang.sun@arm.com

************
Introduction
************

This document describes the rationale, design, and usage of stateless RoT
service in TF-M, added in FF-M v1.1 [2], being an extension of original
FF-M v1.0 [1]. It is recommended to familiarise with the original FF-M v1.0
and FF-M v1.1 extensions in advance.

************************
Implementation Rationale
************************

This chapter describes the implementation-defined items of stateless service
in FF-M v1.1, such as the handle value definition, tooling and the interactive
mechanism update compared to the legacy connection-based mechanism.

Handle Value Definition
=======================

The stateless handle value consists of index, set in the manifest file, an
indicator flag and client version information. The information is encoded into
a final handle by manifest tooling, and written to header file ``sid.h``.

The index is used for organizing stateless services in manifest tool and
locating a stateless service in SPM processing. A range of index is [1, 32] in
the initial implementation. Future expansion is possible.

.. table:: Bit Field of Stateless Handle Value
    :widths: auto
    :align: left

    +-----------------+-----------------------------------------+
    | Bits            | Usage                                   |
    +=================+=========================================+
    | bit 31          | reserved                                |
    +-----------------+-----------------------------------------+
    | bit 30          | stateless handle indicator, always 1    |
    +-----------------+-----------------------------------------+
    | bit 29 - bit 16 | reserved                                |
    +-----------------+-----------------------------------------+
    | bit 15 - bit 8  | client version                          |
    +-----------------+-----------------------------------------+
    | bit 7 - bit 0   | stateless handle index, 1 ~ 32.         |
    +-----------------+-----------------------------------------+

Tooling Update
==============

The manifest tool is responsible for collecting stateless services and
generating stateless handles for them.

First, tool scans all the services that have ``psa_framework_version`` set to
``1.1``, picks up stateless services by checking if their ``connection_based``
attributes are set to ``false``.

Then, the tool fills these stateless services into an empty list. Currently the
list length implemented in TF-M is 32. Tool fills the list with following steps:

1. Find from stateless services whose ``stateless_handle`` is set to an integer,
   use ``stateless_handle - 1`` as list index to place them. Conflict indexes
   setting could be detected and reported by the tool.
2. Scan the remaining stateless services. If ``stateless_handle`` is set to
   ``auto`` or not set, fill them into the rest positions of the service list,
   otherwise report an error.

Finally, tool processes services in the list, encodes the handle according to
definitions in `Handle Value Definition`_ section, and writes them to ``sid.h``
header file.

Interactive Mechanism Update
============================

This chapter describes the change in interactive mechanism for stateless
services. Behavior of some APIs differ from processing connection-based
services.

psa_connect()
-------------

According to FF-M v1.1, client calling ``psa_connect()`` with the SID of a
stateless RoT Service is a ``PROGRAMMER_ERROR``.

psa_close()
-----------

According to FF-M v1.1, client passing a stateless handle to call this API is a
``PROGRAMMER_ERROR``.

psa_call()
----------

.. code-block:: c

    psa_status_t psa_call(psa_handle_t handle, int32_t type,
                          const psa_invec *in_vec, size_t in_len,
                          psa_outvec *out_vec, size_t out_len)

When requesting a stateless service:

1. The ``handle`` parameter must be a stateless handle defined in
   ``psa_manifest/sid.h`` when requesting a stateless service.
2. This API will validate stateless handle, and decode index, client version
   information from it. With the index, SPM can know which stateless service
   is requested.
3. This API performs some other process like what ``psa_connect()`` does, such
   as authorization check, client version check, and handle space allocation.

After the service finishes process and calls ``psa_reply()``, handle space is
freed back to handle pool.

Client requests a stateless service via a single ``psa_call()``.

psa_set_rhandle()
-----------------

According to FF-M v1.1, stateless service calling this API on a message is a
``PROGRAMMER_ERROR`` and it will never return.

psa_msg_t type
--------------

The ``rhandle`` member of a ``psa_msg_t`` type received by a stateless RoT
Service is always ``NULL``.

**************************
Application Recommendation
**************************

There are particular services that do not need sessions. The access to service
is a one-shot connection. No context is kept, and no non-volatile resources
are maintained between standalone operations. Such services are proposed to be
implemented as stateless, to provide quick access and avoid extra overheads.

But if services need to keep non-volatile resources with the ``rhandle``,
they must work with a connection-based mechanism.

Analysis of Existing Services
=============================

TF-M originally provided services are used widely. They only need standalone
operations and do not need to keep state between sessions. Thus all of them
can be implemented as stateless.

Analysis for them:

.. table:: TF-M Partition Services Analysis
    :widths: auto
    :align: left

    +----------------------+--------------------+--------------------+
    | Partition            | Number of Services | Can be Stateless   |
    +======================+====================+====================+
    | ITS                  | 4                  | All of them        |
    +----------------------+--------------------+--------------------+
    | PS                   | 5                  | All of them        |
    +----------------------+--------------------+--------------------+
    | Crypto               | 1                  | All of them        |
    +----------------------+--------------------+--------------------+
    | FWU                  | 6                  | All of them        |
    +----------------------+--------------------+--------------------+
    | Platform             | 4                  | All of them        |
    +----------------------+-----------------------------------------+
    | Initial Attestation  | 3                  | All of them        |
    +----------------------+--------------------+--------------------+

Customized services and test services are not in the scope of analysis.


Grouping Services
=================

A stateless handle is created for each stateless service and stored statically
into a tacking table. If too many stateless services are implemented, they might
occupy a lot of memory space.

Similar stateless services in a partition could be grouped into one service,
and assign one ``SID`` for the group. SPM first identifies the "service group"
by ``SID`` and then finds the exact service with the ``type`` parameter in the
message.

FF-M v1.0 says the message type value need to be ``>=0`` when making requests.
In TF-M, the type value is ``PSA_IPC_CALL``, which equals ``0``, when requesting
a service. Other values are not used. They could be used to indicate different
internal services of the "service group".

Therefore, TF-M could create one stateless handle for this "service group" and
identify the specific service by the ``type`` in messages. More stateless
services could be implemented supported.


[1] `FF-M v1.0 Specification <https://armkeil.blob.core.windows.net/developer/Files/pdf/PlatformSecurityArchitecture/Architect/DEN0063-PSA_Firmware_Framework-1.0.0-2.pdf>`__
[2] `FF-M v1.1 Extention <https://documentation-service.arm.com/static/600067c09b9c2d1bb22cd1c5?token=>`__

--------------

*Copyright (c) 2021, Arm Limited. All rights reserved.*
