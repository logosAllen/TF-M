#################################
The TF-M Secure Partition Manager
#################################
The docuement is an brief introduction of the TF-M Secure Partition Manager
(SPM). It is a compliant implementation of the Firmware Framework M (FF-M).
See FF-M [1]_ for details of SPM.

**************
Runtime Models
**************
The TF-M SPM has two different runtime models which are called as ``backend``,
sometimes ``model`` as well.

- The ``SFN`` backend
- The ``IPC`` backend

You might notice that the models of Secure Partitions have also the ``SFN`` and
the ``IPC`` model.
Please check `SPM Model VS Secure Partition Model`_ for the differences.

SFN Backend
===========
The SFN backend SPM shares a single-thread execution context with all the Secure
Partitions.
All the interactions between SPM and Secure Partitions are function calls.

Therefore both the memory footprint and performance are much better compared to
the IPC backend.

It is designed for devices with very limited resources which do not have rich
security requirements.

The downside is that it only supports isolation level 1 and does not support IPC
model Secure Partitions.

IPC Backend
===========
In the IPC backend, the SPM and eatch Secure Partition have their own execution
contexts.
In isolation level 2 and 3, there might be isolation boundaries with each other.

In this model, each Secure Partition runs in an individual thread, no matter it
is an SFN or IPC model Secure Partition.

It requires more resources and might have worse performance but it is given the
power to support higher isolation levels to fulfill richer security
requirements.

The following table shows the capabilities of both backends.

.. table::
    :widths: auto

    +--------------+--------------------+-----------------+
    | Backend      | Secure Partitions  | Isolation Level |
    +==============+====================+=================+
    | SFN          | SFN model only     | 1               |
    +--------------+--------------------+-----------------+
    | IPC          | SFN & IPC model    | 1, 2, 3         |
    +--------------+--------------------+-----------------+

***********************************
SPM Model VS Secure Partition Model
***********************************
Sometimes ``SFN/IPC model`` is used to refer to both the SPM backend and the
model of Secure Partitions.

The `Runtime Models`_ has introduced the ``models`` of the SPM.
The models of Secure Partitions are FF-M defined Secure Partition programming
models which is independent with the models of the TF-M SPM.

Although the SFN backend only supports SFN Secure Partitions, an SFN Secure
Partition can run with both the IPC and SFN backend. However an IPC Secure
Partition can run only with IPC backend.

******************
SFN or IPC Backend
******************
Secure Partition model
======================
Please refer to section 3.4, FF-M v1.1 [2]_ on how to select a Secure Partition
model.

SPM Backend
===========
If you don't have any IPC model Secure Partitions and requires only isolation
level 1, then it is recommended to select the SFN backend.

If you have any IPC model Secure Partitions or need isolation level 2 or 3,
then you have to select the IPC backend.

***************************
Select Backend for Building
***************************
In the TF-M build system, the ``CONFIG_TFM_SPM_BACKEND`` configuration is used
to select the backend of SPM.

The valid values are ``SFN`` and ``IPC``.

``IPC`` is the default value.

**********
References
**********

.. [1] `FF-M v1.0 Specification <https://developer.arm.com/-/media/Files/pdf/PlatformSecurityArchitecture/Architect/DEN0063-PSA_Firmware_Framework-1.0.0-2.pdf?revision=2d1429fa-4b5b-461a-a60e-4ef3d8f7f4b4>`__

.. [2] `FF-M v1.1 Extention <https://documentation-service.arm.com/static/600067c09b9c2d1bb22cd1c5?token=>`__

--------------

*Copyright (c) 2022, Arm Limited. All rights reserved.*
