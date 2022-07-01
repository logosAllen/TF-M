#############################
TF-M Secure Partition Manager
#############################
This document is a brief introduction of the TF-M Secure Partition Manager
(SPM). It is a compliant implementation of the Firmware Framework M (FF-M).
See FF-M [1]_ [2]_ for details of SPM.

********
Backends
********
The implementations of the FF-M APIs can be divided into two layers.
The top layer is codes that implement the common behaviours of the APIs.
The bottom layer is different, which are called the backends.

FF-M provides two different programming models for Secure Partitions.
They are the ``SFN`` and ``IPC`` model. They share the same FF-M APIs.
To support both of the models, the implementations of the APIs are divided into
two layers.
The top layer is common while the bottom layer is different between the two
different models.
The common part of API implementations can be regarded as ``frontend`` and the
different part as ``backend``.

The SPM has two different backends:

- The ``SFN`` backend
- The ``IPC`` backend

The following table summarizes the capabilities of the backends.

.. table::
    :widths: auto

    +--------------+--------------------+-----------------+
    | Backend      | Secure Partitions  | Isolation Level |
    +==============+====================+=================+
    | SFN          | SFN model only     | 1               |
    +--------------+--------------------+-----------------+
    | IPC          | SFN & IPC model    | 1, 2, 3         |
    +--------------+--------------------+-----------------+

SFN Backend
===========
The SFN backend SPM shares a single-thread execution context with all the Secure
Partitions.
All the interactions between SPM and Secure Partitions are function calls, i.e.
``Secure FuNctions (SFN)``.
This aligns with the programming model of SFN Secure Partitions.

Therefore both the memory footprint and runtime performance are better compared
to the IPC backend.
It is designed for ultra resource-constrained devices.
The disadvantage is that it only supports isolation level 1 and does not support
IPC model Secure Partitions.

IPC Backend
===========
The IPC backend implements the Interprocess communication (IPC) mechanism
defined in FF-M which aligns with the programming model of IPC Secure
Partitions.

In the IPC backend, the SPM and each Secure Partition have their own execution
contexts. Each Secure Partition runs in an individual single thread.
The SPM has to implement scheduling and thread management.

It requires more memory footprint and might have worse runtime performance.
However, it supports higher isolation levels.

.. Note::

  The IPC backend supports SFN Secure Partitions as well.

******************
SFN or IPC Backend
******************
If an implementation doesn't contain any IPC model Secure Partition and only
requires isolation level 1, then it is recommended to select the SFN backend.

If an the implementation contains IPC model Secure Partition or requires
isolation level 2 or 3, then the IPC backend is required.

*******************************
Select Backend in Build Command
*******************************
In the TF-M build system, the ``CONFIG_TFM_SPM_BACKEND`` configuration is used
to select the backend of SPM.
The valid values are ``SFN`` and ``IPC``.

.. code-block:: bash

  -DCONFIG_TFM_SPM_BACKEND=SFN

If ``CONFIG_TFM_SPM_BACKEND`` is not set, then ``IPC`` is the default value.

**********
References
**********

.. [1] `FF-M v1.0 Specification <https://developer.arm.com/-/media/Files/pdf/PlatformSecurityArchitecture/Architect/DEN0063-PSA_Firmware_Framework-1.0.0-2.pdf?revision=2d1429fa-4b5b-461a-a60e-4ef3d8f7f4b4>`__

.. [2] `FF-M v1.1 Extention <https://documentation-service.arm.com/static/600067c09b9c2d1bb22cd1c5?token=>`__

--------------

*Copyright (c) 2022, Arm Limited. All rights reserved.*
