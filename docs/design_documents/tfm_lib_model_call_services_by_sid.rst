############################################
Call Secure services by SID in Library model
############################################

:Author: Mate Toth-Pal
:Organization: Arm Limited
:Contact: Mate Toth-Pal <mate.toth-pal@arm.com>
:Status: Draft

This document is to propose a new programmers model for calling secure services
in library model.

.. Important::

    The changes proposed by this document does not affect the
    `PSA developer APIs <https://www.psacertified.org/functional-api-certification/psa-developer-apis>`__.

.. Important::

    The changes proposed by this document does not affect the IPC model.

*************
Current Model
*************
Currently the veneer functions generated automatically based on the
``secure_functions`` list in the partition manifest. The veneers are declared in
the automatically generated ``tfm_veneers.c`` and ``tfm_veneers.h`` files.
Clients (either secure or Non-secure) call the veneer function directly.

**************
Proposed model
**************

This proposal introduces the macro

.. code-block:: c

    TFM_CALL_SECURE_SERVICE(service_name, type,  \
                            in_vec, in_len,      \
                            out_vec, out_len)

Where:

- **service_name** is the name of the secure services as defined in the PSA
  Firmware Framework specification ("The name attribute is a symbolic name for
  the RoT Service.")
- **type** is the request type, as it is described in the PSA Firmware Framework
  specification for ``psa_call(...)``
- **in_vec** is an array of input psa_invec structures.
- **in_len** is the number of input psa_invec structures.
- **out_vec** is an array of output psa_outvec structures.
- **out_len** is the number of output psa_outvec structures.

Clients must call the macro to call a Secure service.

Implementation details
======================

For each service enumerated in the secure partition's manifest a veneer function
is generated automatically with the following signature:

.. code-block:: c

   tfm_SECURE_SERVICE_NAME_veneer(int32_t type,
                                  psa_invec *in_vecs,
                                  psa_invec *out_vecs)

.. note::

    The name of the veneer contains the symbolic name of the secure service, as
    it is defined in the secure partition's manifest file at the ``name``
    attribute of the service definition. This design assumes that the name of
    the service is unique accross the system.

- **type** is the request type, as it is described in the PSA Firmware Framework
  specification for ``psa_call(...)``
- **in_vec** is an array of psa_invec structures containing the invecs for the
  secure service call
- **out_vec** is an array of psa_outvec structures containing the outvecs for
  the secure service call

Secure code implementation
--------------------------

The macro ``TFM_CALL_SECURE_SERVICE`` is substituted to directly call the secure
functions that are the entry points of the secure services.

Non-Secure code implementation
------------------------------

The macro ``TFM_CALL_SECURE_SERVICE`` is substituted to a call to the
``tfm_ns_interface_dispatch(...)`` function.

The tfm_ns_interface_dispatch function is modified to pack the ``in_vec`` and
``out_vec`` parameters into ``in_vecs`` and ``out_vecs`` as it is expected by
the generated veneer function.

Advantages
==========

- This implementation makes possible the the packaging of the secure service
  input parameters (packaging is necessary because toolchains only support 4
  parameters for secure function calls)

- Aligns the library model's secure service call more similar to the IPC model:

    - ``type`` parameter can be passed to the service

- Partition manifest files can be simplified as the redundand and not PSA
  compilant ``secure_functions`` node can be removed

--------------

*Copyright (c) 2019, Arm Limited. All rights reserved.*
