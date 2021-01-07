################################
Stateless Root of Trust Services
################################

:Authors: Mingyang Sun
:Organization: Arm Limited
:Contact: mingyang.sun@arm.com

************
Introduction
************

This document describes the rationale, design and usage of stateless RoT
service in TF-M, added in FF-M v1.1, being an extension of original
FF-M v1.0 [1]. It is recommended to familiarise with the original FF-M 1.1
specification in advance.

**********************************
Rationale of Stateless RoT Service
**********************************
The original FF-M v1.0 [1] specification defines a connection_based mechanism to
access secure services, which requires to perform 3 steps of initiate, request
and close connection for every service call despite a service nature.

But some services are state-independent and do not benifit from the
connection-based mechanism to carry the overhead of maintaining connections
anyway. For example: A RoT service does in connection and disconnection process,
so not utilize the ``rhandle`` feature.

In FF-M v1.1, the stateless RoT service uses quite simple mechanism: a fixed
connection handle and a single call to a service. No session information
required to keep.

Fixed-value connection handles
==============================

Handle index of stateless RoT services are statically defined in the manifest
file. The index, together with an indicator flag and client version information
are encoded into a final stateless handle value by framework automatically, and
written to file ``sid.h`` at build time.

.. table:: Bit Map for stateless handle
    :widths: auto
    :align: left

    +-----------------+-----------------------------+
    | Bits            | Usage                       |
    +=================+=============================+
    | bit 30          | stateless handle indicator  |
    +-----------------+-----------------------------+
    | bit 15 - bit 8  | stateless client version    |
    +-----------------+-----------------------------+
    | bit 7 - bit 0   | stateless handle index      |
    +-----------------+-----------------------------+


Use a single API call to request a service
==========================================

Users can access to a stateless RoT service via a single function call:

.. code-block:: c

    psa_call(ROT_SERVICE_STATIC_HANDLE, PSA_IPC_CALL, NULL, 0, NULL, 0);


******************
Changes in PSA API
******************

psa_connect()
=============

Calling ``psa_connect()`` with the SID of a stateless RoT Service causes the
``PROGRAMMER_ERROR``.

psa_call()
==========

.. code-block:: c

    psa_status_t psa_call(psa_handle_t handle, int32_t type,
                          const psa_invec *in_vec, size_t in_len,
                          psa_outvec *out_vec, size_t out_len)

Parameters format:

- The ``handle`` must be a stateless handle defined in ``psa_manifest/sid.h``
- The ``type`` must be alwayse >= 0
- The other parameters are the same as requesting a connection-based service

psa_close()
===========

Passing a stateless handle to this API is a ``PROGRAMMER_ERROR``.

psa_msg_t
=========

The ``rhandle`` member of a ``psa_msg_t`` type received by a stateless RoT
Service is alwayse ``NULL``.

psa_set_rhandle()
=================

Calling this function on a message for a stateless RoT Service will caause the
``PROGRAMMER_ERROR`` and will never return.


****************************
Creating a stateless service
****************************

Developers define a service in partition manifest file, but some additional
attributes shall be also set for the stateless services.

connection_based
================

This is the **mandatory** attribute for the services of Secure Partition with
FF-M v1.1.
``connection_based`` is a boolean attribute with value ``true`` or ``false``.

- true: The service is a connection-based service
- false: The service is a stateless service
- attribute not set: Framework will report an error

In FF-M v1.0, all RoT services are connection-based so developers do not need
to specify ``connection_based``. It will be ignored if support of FF-M v1.0
declared.

stateless_handle
================

This is the optional attribute for a service of Secure Partition with FF-M v1.1.
The connection-based services must not have this attribute specified.

The presence of this attribute instructs framework to automatically generate a
stateless handle index, to be used for an RoT service access.

If defined as RoT attribute then the value of stateless_handle can be:

- a positive number: Used as handle index, valid index range is
  [1, maximum handle number], in the current implementation maximum is 32.
- "auto": The framework allocates a handle index for the stateless service
- attribute not set: Same behavior as "auto"

[1] `FF-M v1.0 Specification <https://armkeil.blob.core.windows.net/developer/Files/pdf/PlatformSecurityArchitecture/Architect/DEN0063-PSA_Firmware_Framework-1.0.0-2.pdf>`__

--------------

*Copyright (c) 2021, Arm Limited. All rights reserved.*
