##########################################################
Adding external secure Flash support in Trusted Firmware M
##########################################################

:Author: Poppy Wu
:Organization: Macronix Limited
:Contact: Poppy Wu <poppywu@mxic.com.cn>
:Status: Draft

********
Abstract
********
This document firstly introduces the motivation of adding external secure Flash support in TF-M, then gives a brief description of the possible design proposal.

**********
Motivation
**********
Having a secure storage solution is very important when storage is external to MCU. Currently ARM TF-M provides protected storage service(PS service for short) to implement security protection on external normal Flash except for a few exceptions:

1)As this external normal Flash is inherently untrustworthy and vulnerable to physical attacks, unauthorized physical modification and clone cannot be resisted.

2)If there is no internal Flash or enough OTP memory inside the MCU, it will be difficult to achieve security properties with PS service only.

Macronix and other Flash memory suppliers have developed secure Flash which provides strong confidentiality, integrity and availability protection on external Flash memory. This secure Flash operates by authenticating received command packets to prevent unauthorized modifications. Besides, the communication channel between host MCU/SoC and secure Flash is protected by encryption, authentication, data scrambling, and frame sequencing with monotonic counters as shown in :ref:`secure communication channel between host and secure Flash`, so the secure Flash provides dependable defense against unauthorised access, man-in-the-middle, replay, sniffing and other security threats.

.. _secure communication channel between host and secure Flash:

.. figure:: media/add_secureFlash_support/secure_communication_channel.png
    :align: center


    Secure communication channel between host and secure Flash


**************
Design concept
**************

Overview
========

The secure Flash mainly has following modules:
HW Crypto engine, TRNG(True random number generator), RPMC(Replay protection monotonic counter), unique PUF(Physically unclonable function) code, key storage and management(There is a specific memory region in secure Flash used to store nonvolatile keys and several key management commands are available to setup keys according to use cases). Some certain secure Flash may support multiple independent secure data zones, persistent root keys, multiple sessions and associated transient session keys. If a certain secure Flash supports multi-zone, then each secure data zone can be protected with associated secret root key. If a certain secure Flash supports multi-session, then each session can be binded with dynamic/symmetric session key for securityprotection. Multi-zone and multi-session facilitate independent access control of each secure data zone or user space to support multiple users for multiple applications.

To support external secure Flash in TF-M, one possible solution would be:

Introduce a third secure storage service ETSS(External trusted secure storage) service enabled by secure Flash to provide high secure external Flash storage solution complementary to TF-M ITS service and PS service. The overall design diagram is shown as :ref:`overall-diagram-figure` below. A new ETSS partition is integrated in TF-M PSA RoT [1]_ from the software perspective while the secure Flash is complementary to TBSA-M hardware.

.. _overall-diagram-figure:

.. figure:: media/add_secureFlash_support/tfm_with_secure_flash.png
    :align: center


    Overall design diagram

The ETSS service can be used by other services running in the SPE, or by applications running in the NSPE, to provide external trusted secure storage functionalities. The new ETSS service has a dependency on existing TF-M Crypto service to perform cryptographic operations. This design assumes that the secret root keys shared between host SoC and secure Flash have been provisioned during manufacture process. The provisioning process of these secret keys is outside the scope of this proposal. One possible solution is to store the secret root keys in SoC NVM and import these root keys as psa crypto transient keys before calling Crypto service. Only the authenticated access from ETSS partition can be accepted by external secure Flash. The ETSS service is even more essential if the Flash interface peripheral doesn't support ARM TrustZone.


Code structure
==============

The code structure of ETSS partition in TF-M repo may be as follows:

.. _etss-partition-code-structure-figure:

.. figure:: media/add_secureFlash_support/ETSS_partition_code_structure.png
    :align: center

    ETSS partition code structure

As shown in :ref:`etss-partition-code-structure-figure` above, the ETSS partition code consists of two parts, one part is located in secure_fw/partitions/etss_partition, the other one is placed in platform. The software driver of secure Flash marked by the red box is divided into three layers: API layer, transport layer and data link layer. From the point view of software, the API layer is abstracted as a package with different modules(such as RPMC, Cipher, PKI, UID, Secure storage, TRNG module) converged to represent underlying various secure Flash device. Each module offers its own API which can be used by not only upper applications but also other modules. The API layer simplifies application by only exposing uniform functions the application needs. Because the communication protocol, command packet format and content between host and secure Flash may vary with secure Flash vendors, the transport layer implementation defined in this framework is diversified according to different device vendors. The data link layer is mainly responsible to send/receive transport message through xSPI operations.


If the solution is adopted, according to the reference manual of adding secure partition [2]_ , the following folders and files will be added in TF-M repo:

``interface/``

- ``include/etss/tfm_external_trusted_secure_storage.h`` -  NSPE client ETSS API interface
- ``src/tfm_etss_api.c`` - ETSS API implementation for NSPE

``secure_fw/partitions/external_trusted_secure_storage/``

- ``tfm_external_trusted_secure_storage.yaml`` - Partition manifest
- ``tfm_etss_secure_api.c`` - ETSS API implementation for SPE
- ``tfm_etss_req_mngr.c`` - Uniform secure functions and IPC request handlers
- ``tfm_external_trusted_secure_storage.h`` - TF-M ETSS API
- ``tfm_external_trusted_secure_storage.c`` - TF-M ETSS implementation

- ``secure_flash/`` - Secure Flash modules and associated API

``platform/ext/secureFlash``

- ``interface/`` - Secure Flash transport layer interface
- ``vendors/`` - The specific transport layer implementation of different secure Flash vendors


TF-M ETSS implementation
------------------------
The following TF-M ETSS APIs will be exposed by ``tfm_external_trusted_secure_storage.h``::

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

    psa_status_t tfm_etss_rpmc_increment(int32_t counter_id);

    psa_status_t tfm_etss_rpmc_get(int32_t counter_id);

    psa_status_t tfm_etss_uid_get(int32_t uid_length, void *uid_data);

    psa_status_t tfm_etss_rnd_get(int32_t num_length, void *num);


A simplified ETSS set service flowchart is shown as :ref:`etss-set-service-flowchart-figure` below.

.. _etss-set-service-flowchart-figure:

.. figure:: media/add_secureFlash_support/etss_set_service_flowchart.png
    :align: center

    ETSS set service flowchart

When the client calls ETSS set service, the tfm_etss_set() implementation in ETSS partition calls file write API to write data to the secure Flash. To avoid code duplication, ETSS partition will share the same file system code with ITS partition. The file write calls secure_storage_write() API in secure storage module of secure Flash API layer, the secure_storage_write() implementation calls Crypto service to encrypt data and calculate authentication tag. The ciphertext and authentication tag are delivered to tranport layer to assemble secure write packet, this depends on secure Flash vendor-specific implementation. Then the packet is transferred to secure Flash via xSPI operations, secure Flash will authenticate and decrypt the ciphertext, and write the clear data to certain secure data region if there are no errors during authentication and decryption.


*********
Reference
*********

.. [1] 'Introduction of Trusted Firmware M  <https://ci.trustedfirmware.org/view/TF-M/job/tf-m-build-docs-nightly/lastStableBuild/artifact/trusted-firmware-m/build/install/doc/user_guide/html/docs/introduction/readme.html>'_
.. [2] :doc:'Secure Partition Addition Guide </docs/reference/services/tfm_secure_partition_addition>'
