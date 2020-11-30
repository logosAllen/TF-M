####################################################################
Adding External Trusted Secure Storage service in Trusted Firmware M  
####################################################################

:Author: Poppy Wu
:Organization: Macronix Limited
:Contact: Poppy Wu <poppywu@mxic.com.cn>
:Status: Draft

********
Abstract
********
This document summarizes the motivation of adding new External Trusted Secure Storage service (ETSS service for short) in TF-M and introduces a possible design concept of ETSS service.

************
Introduction
************
Having a secure storage solution is very important when storage is external to MCU. Currently ARM TF-M PS service provides protected storage APIs to implement security protection on external normal storage which is vulnerable to attack, however this can't prevent unauthorized modifications and cloning of the external storage. Macronix and other Flash memory suppliers have developed secure Flash products. At its most basic, secure Flash provides security functionality of encryption, authentication, rollback protection and only permits the authorised host to perform access. Complementary to TF-M ITS service and PS service, this design introduces a third service ETSS service enabled by secure Flash to provide high secure external Flash storage solution.

**************
Design concept
**************

Overview
========

The overall design diagram is shown in :ref:`overall-diagram-figure` below. The ETSS partition is integrated in TF-M PSA RoT [1]_ .

.. _overall-diagram-figure:

.. figure:: media/ETSS.png
    :align: center

    
    Overall design diagram

Current design assumes that the secret keys binding host SoC with secure Flash have been provisioned during manufacture process. The provisioning process of these secret keys is outside the scope of this proposal. The ETSS service can be used by other services running in the SPE, or by applications running in the NSPE, to provide External Trusted Secure Storage functionalities. One possible solution is to store the secret keys in SoC NVM as persistent keys which are owned only by ETSS partition. The new ETSS service provided by ETSS partition has a dependency on existing TF-M Crypto service, but this proposal doesn’t require any modification to Crypto service, the ETSS service invokes Crypto service to excute cryptographic operations with binded secret keys. Only the authenticated access from ETSS partition can be accepted by external secure Flash. The ETSS service is even more essential if the Flash interface peripheral doesn't support ARM TrustZone.


Code structure
==============
If this proposal is adopted, according to the reference manual of adding secure partition [2]_ , the code structure of ETSS partition in TF-M repo may be as follows:


``interface/``

- ``include/psa/external_trusted_secure_storage.h`` -  NSPE client ETSS API interface
- ``src/tfm_etss_api.c`` - ETSS API implementation for NSPE

``secure_fw/ns_callable/tfm_veneers.c`` - ETSS veneers (auto-generated from
manifest)

``secure_fw/partitions/external_trusted_secure_storage/``

- ``tfm_external_trusted_secure_storage.yaml`` - Partition manifest
- ``tfm_etss_secure_api.c`` - ETSS API implementation for SPE
- ``tfm_etss_req_mngr.c`` - Uniform secure functions and IPC request handlers
- ``tfm_external_trusted_secure_storage.h`` - TF-M ETSS API
- ``tfm_external_trusted_secure_storage.c`` - TF-M ETSS implementation
- ``secure_flash_fs/`` -Secure flash filesystem
- ``secure_flash/`` - Secure flash interface

TF-M ETSS implementation
------------------------
The TF-M ETSS APIs  have the similar prototypes with TF-M ITS APIs [3]_ ,
following APIs will be exposed by ``tfm_external_trusted_secure_storage.h``::

    psa_status_t tfm_etss_init(void);

    psa_status_t tfm_etss_set(int32_t client_id,
                              psa_storage_uid_t uid,
                              size_t data_length,
                              const void *p_data,
                              psa_storage_create_flags_t create_flags);

    psa_status_t tfm_etss_get(int32_t client_id,
                              psa_storage_uid_t uid,
                              size_t data_offset,
                              size_t data_size,
                              void *p_data,
                              size_t *p_data_length);

    psa_status_t tfm_etss_get_info(int32_t client_id,
                                   psa_storage_uid_t uid,
                                   struct psa_storage_info_t *p_info);

    psa_status_t tfm_etss_remove(int32_t client_id,
                                 psa_storage_uid_t uid);


A simplified ETSS set service flowchart is shown in :ref:`etss-set-service-flowchart-figure` below.

.. _etss-set-service-flowchart-figure:

.. figure:: media/etss_set_service_flowchart.png
    :align: center

    ETSS set service flowchart

Currently ETSS service reuses ITS filesystem, with the flash layer modified to direct storage to secure Flash. ETSS set service calls secure flash write internally, which calls Cryto service to encrypt plaintext and calculate authentication tag with crypto key got by ITS service. Then the ciphertext are transferred to external secure Flash via flash interface.      


*********
Reference
*********

.. [1] 'Introduction of Trusted Firmware M  <https://ci.trustedfirmware.org/view/TF-M/job/tf-m-build-docs-nightly/lastStableBuild/artifact/trusted-firmware-m/build/install/doc/user_guide/html/docs/introduction/readme.html>'_
.. [2] :doc:'Secure Partition Addition Guide </docs/reference/services/tfm_secure_partition_addition>'
.. [3] :doc:'Internal Trusted Storage(ITS) Service Design </docs/design_documents/profiles/tfm_profile_small>'
