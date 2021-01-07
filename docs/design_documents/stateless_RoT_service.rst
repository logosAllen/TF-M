################################
Stateless Root of Trust Services
################################


************
Introduction
************

This document describes the design of stateless RoT service in TF-M, which is
added in FF-M 1.1. Audience can refer to this document to know the rationale,
and to know how to create and call a stateless RoT service. It is recommeded
that readers read FF-M 1.1 spec before this document.


**********************************
Rationale of Stateless RoT Service
**********************************

The connection-based mechanism in FF-M 1.0 is a classic one which maintains
the state of each connection. Clients need to make multiple connection calls to
services and services could identify the client. 

But some state-independent services do not need to maintain the state for each
connection. The connection-based mechanism is heavy for these stateless
services. RoT service does not do any thing during the connection and
disconnection process, and it does not make use of the ``rhandlee`` feature.

In FF-M 1.1, stateless RoT services use a quite simple mechanism: Use a fixed
connection handle value and a single call to call a service. No session is
kept.

Fixed-value connection handles
==============================

Handle values of stateless RoT services are statically defined and generated
into ``sid.h`` at build time.

Use a single API to call a service
==================================

Users could call a stateless RoT service with a single function call:

.. code-block:: c

    psa_call(ROT_SERVICE_STATIC_HANDLE, PSA_IPC_CALL, NULL, 0, NULL, 0);


******************
Changes in PSA API
******************

psa_connect()
=============

Calling ``psa_connect()`` with the SID of a stateless RoT Service is a
``PROGRAMMER_ERROR``.

psa_call()
==========

Users could call a stateless service with ``psa_call`` directly, the ``handle``
argument passed in must be a stateless handle defined in **psa_manifest/sid.h**.
Refer to `Use a single API to call a service`_.

psa_close()
===========

Passing a stateless handle to this API is a ``PROGRAMMER_ERROR``.

psa_msg_t
=========

The ``rhandle`` member of a ``psa_msg_t`` type received by a stateless RoT
Service is alwayse ``NULL``.

psa_set_rhandle
===============

Calling it on a message for a stateless RoT Service is a ``PROGRAMMER_ERROR``
and will not return.


**************************
Create a stateless service
**************************

Developers could add a service in partition manifest file, but some additional
attributes should be set for stateless services.

connection_based
================

It is a **mandatory** attribute for services of Secure Partition with FF-M v1.1.
``connection_based`` is a boolean attribute with value ``true`` or ``false``.

- true: The service is a connection-based service
- false: The service is a stateless service
- attribute not set: Framework reports an error

In FF-M v1.0, RoT services are always connection-based, developers do not need
to set ``connection_based``. It will be ignored if it is set in FF-M v1.0
services.

stateless_handle
================

It is an optinal attribute for service of Secure Partition with FF-M v1.1.
But a connection-base service must not have this attribute.

This attribute means a stateless handle index, which is used by framework to
construct a stateless handle value for the RoT service.

In a stateless RoT service, value of stateless_handle can be:

- a positive number: Used as handle index, valid index range is
  [1, maximum handle number], in the current implementation maximum is 32.
- "auto": The framework allocates a handle index for the stateless servie
- attribute not set: Same behavior as "auto"
