################
RSE threat model
################

************
Introduction
************

Runtime Security Engine
=======================

Runtime Security Engine (RSE) is an Arm subsystem designed to be integrated into
A-profile compute subsystems. It provides a physically-isolated execution
environment, with hardware protections against fault-injection and side-channel
analysis.

RSE serves as the Root of Trust for the system, offering critical platform
security services and holding and protecting the most sensitive assets in the
system. Additionally, it implements the requirements of the HES Host in the Arm
Confidential Compute Architecture (CCA) [CCA]_.

This introduces new security requirements and threats compared to the standard
TF-M model.

RSE offers the following services:

- Secure boot
- Capture of measured boot metrics
- Creation of attestation tokens (CCA attestation, DICE attestation)
- Cryptographic operations, with hardware acceleration
- Secure provisioning and security lifecycle management
- Access to provisioned values and anti-rollback counters in OTP
- Authenticated debug
- Firmware upgrade

RSE implements the TrustZone Cortex-M security extension, which provides a
Secure Processing Environment (SPE) isolated from the Non-secure Processing
Environment (NSPE). The above services reside in the RSE SPE, with the RSE NSPE
available to system integrators to implement further runtime security services.
The TrustZone-based isolation implemented by TF-M isolates the RoT and CCA HES
services in the SPE from the NSPE.

Threat modelling methodology
============================

RSE is evaluated using the STRIDE methodology. The system's behavior is analyzed
on a data-flow diagram, the critical assets identified, and threats analyzed
following the standard methodology.

+---------------------------------------+--------------------------------------+
| Threat                                | Desired property                     |
+=======================================+======================================+
| Spoofing                              | Authenticity                         |
+---------------------------------------+--------------------------------------+
| Tampering                             | Integrity                            |
+---------------------------------------+--------------------------------------+
| Repudiation                           | Non-repudiability                    |
+---------------------------------------+--------------------------------------+
| Information disclosure                | Confidentiality                      |
+---------------------------------------+--------------------------------------+
| Denial of service                     | Availability                         |
+---------------------------------------+--------------------------------------+
| Elevation of privilege                | Authorization                        |
+---------------------------------------+--------------------------------------+

Assets are grouped and evaluated together if they are stored in the same medium,
and accessed together, by the same stage of the boot process, by the same
functional logic (e.g. boot image and hash).

Target of evaluation
====================

The target of evaluation in this threat model is the firmware running in the
Secure Processing Environment (SPE) of RSE. The relevant firmware components are
those inside the "boundary of evaluation" in the below diagram. The RSE NSPE is
outside of the target of evaluation of this threat model.

In the CCA Security Model [CCA]_, the RSE SPE resides inside the CCA Platform
Security Domain, but other components in the CCA Platform Security domain (such
as SCP) are not part of the target of evaluation of this threat model.

The following diagram gives an overview of the components considered:

.. image:: media/tgt_of_evaluation.png

Scope
=====

The rest of the system interacts with RSE through MHUs between the Application
Processor (AP) and RSE and between other trusted subsystems (such as SCP) and
RSE. The RSE NSPE can only interact with the RSE SPE through the TrustZone
secure gateways defined by TF-M. In these transactions the other entities are
untrusted and so their behavior is outside the scope of this evaluation.

Threats associated with the RSE NSPE are covered by the TF-M generic threat
model [TF-M-Threat-Model]_.

The following assumptions are made:

- The system boots by chain loading a series of firmwares, after decrypting and
  authenticating each firmware component, with verification rooted in trusted
  hardware components.

  - Thus, each firmware inherently trusts the integrity of the previous actors
    in the boot process.

- During boot, the firmware runs in an exclusive single thread, having full
  control of the processor. After the runtime firmware has been loaded,
  multithreaded operation is possible.

- During RSE runtime, API calls are handled with a first in, first out approach.

- The evaluation of the model ends after the RSE runtime and SCP firmware are
  fully loaded and running, the AP has fully booted, and the RSE API calls have
  been invoked to capture the measured boot data from the other PEs and return
  an attestation token.

- Subsequent calls use the same RSE service interface as measured boot and so
  are covered by the previous stage's security assumptions.

RSE boot flow
=============

.. image:: media/boot_flow.png

As shown in the diagram above, RSE execution flow comprises of the following
three conceptual phases:

- Bootloader
- Measured boot & attestation services
- Runtime services

The security assumptions, threats and countermeasures are evaluated separately
for each phase.

Bootloader
----------

RSE boot begins from immutable root of trust code in ROM, and proceeds by
chain loading boot stages of increasing complexity. The boot flow is designed to
meet the requirements of CCA firmware boot. [CCA]_ The most critical assets are
stored and processed by trusted hardware components, such as the Key Management
Unit (KMU), Lifecycle Manager (LCM) and OTP memory.

The following boot stages are present:

+------------------+-----------------------------------------------------------+
| TF-M boot stage  | Description                                               |
+==================+===========================================================+
| BL1-1            | First stage immutable bootloader in trusted ROM           |
+------------------+-----------------------------------------------------------+
| BL1-2            | First stage provisioned bootloader in trusted OTP         |
+------------------+-----------------------------------------------------------+
| BL2              | Second stage updatable bootloader in untrusted flash      |
+------------------+-----------------------------------------------------------+

The security properties of the TF-M bootloaders are described in [BL1]_ and
[BL2]_.

Measured boot & attestation
---------------------------

Once RSE has booted to its runtime and initiated the boot of the rest of the
system, RSE provides measured boot and attestation services to the AP as it
boots.

First, the RSE runtime collects the boot measurements that were stored by the
earlier RSE boot stages using the measured boot offline APIs. Then the runtime
waits for the AP to complete each of its boot stages and submit corresponding
boot measurements over MHU using the online APIs.

The captured measured boot data are kept in RSE internal SRAM and set as
immutable until reset by software policy. The AP can then retrieve the completed
attestation token through the attestation API.

Runtime services
----------------

Once the system has fully booted, the RSE runtime continues to wait for calls to
the runtime service APIs. RSE runs in parallel with the other processing
elements that call the services, so concurrency attacks must be considered.

The communication channels with the AP are hardware Message Handling Units
(MHUs), with messages originating from the AP via one MHU sender/receiver pair
per AP World. Depending on the use case, only some of the MHUs may be configured
to target the RSE SPE, with the rest targeting the NSPE. The messages to the SPE
are handled by the TF-M mailbox agent partition. It expects MHU messages to use
the RSE comms protocol, which is a serialization of the ``psa_call()`` API. RSE
must verify message validity.

If the RSE NSPE needs to call any of the RSE SPE services, it must use the
``psa_call()`` veneer function, and is not trusted by the SPE.

*****************
Data flow diagram
*****************

.. image:: media/data_flow.png

Data flows are identified by the Dn-m indexes, where n indicates the stage of
the RSE boot sequence where a flow occurs, and m is an incrementing identifier
for each data flow. Jumping into the next firmware and handing control of
execution is marked by Xn indexes.

Flows may contain more than one type of data, grouped by the medium the data is
accessed.

Data flows between the RSE NSPE and RSE SPE are not considered, since these are
covered by [TF-M-Threat-Model]_.

+---------+--------------------------------------------------------------------+
| Data    | Description                                                        |
| flow    |                                                                    |
| index   |                                                                    |
+=========+====================================================================+
| X1-1    | Execute in-place BL1-1 from ROM.                                   |
+---------+--------------------------------------------------------------------+
| D1-1    | Read lifecycle state, BL1-2 image and its SHA-256 hash from OTP.   |
+---------+--------------------------------------------------------------------+
| D1-2    | Write BL1-2 code to RSE RAM and verify its hash.                   |
+---------+--------------------------------------------------------------------+
| X1-2    | Jump to BL1-2 reset vector.                                        |
+---------+--------------------------------------------------------------------+
| D1-3    | Fetch BL1-2 instructions from RSE RAM.                             |
+---------+--------------------------------------------------------------------+
| D1-4    | Read public key and non-volatile anti-rollback counter for BL2     |
|         | from OTP.                                                          |
+---------+--------------------------------------------------------------------+
| D1-5    | Read BL2 image from flash.                                         |
+---------+--------------------------------------------------------------------+
| D1-6    | Write BL2 image to RSE RAM and verify its signature & security     |
|         | version.                                                           |
+---------+--------------------------------------------------------------------+
| X2-1    | Jump to BL2 reset vector.                                          |
+---------+--------------------------------------------------------------------+
| D2-1    | Fetch BL2 instructions from RSE RAM.                               |
+---------+--------------------------------------------------------------------+
| D2-2    | Read public keys and non-volatile counters for SCP BL1, AP BL1 and |
|         | TF-M runtime from OTP.                                             |
+---------+--------------------------------------------------------------------+
| D2-3    | Read SCP BL1, AP BL1 and TF-M runtime image (or TF-M runtime       |
|         | Secure I-cache hash table) from flash.                             |
+---------+--------------------------------------------------------------------+
| D2-4    | Write TF-M runtime image to RSE RAM and verify it (or write TF-M   |
|         | runtime hash table to RSE Secure I-cache hash RAM).                |
+---------+--------------------------------------------------------------------+
| D2-5    | Write SCP BL1 image to SCP RAM and verify it.                      |
+---------+--------------------------------------------------------------------+
| D2-6    | De-assert SCP wait state, receive SCP MHU doorbell, send MHU       |
|         | doorbell to SCP.                                                   |
+---------+--------------------------------------------------------------------+
| D2-7    | Write AP BL1 image to AP RAM and verify it.                        |
+---------+--------------------------------------------------------------------+
| X3-1    | Jump to TF-M Secure runtime reset vector.                          |
+---------+--------------------------------------------------------------------+
| D3-1    | Process Measured Boot offline API calls. Read measurements from    |
|         | shared memory region in RSE RAM, set there by previous stages.     |
+---------+--------------------------------------------------------------------+
| D3-2    | AP Root World invokes an RSE service call (e.g. Measured Boot      |
|         | online API call, or public key read API) by sending a message over |
|         | MHU.                                                               |
+---------+--------------------------------------------------------------------+
| D3-3    | RSE reads further RSE service API input parameters from AP RAM.    |
+---------+--------------------------------------------------------------------+
| D3-4    | RSE writes RSE service API output parameters to AP RAM.            |
+---------+--------------------------------------------------------------------+
| D3-5    | RSE replies to AP Root World service call by sending a message     |
|         | over MHU.                                                          |
+---------+--------------------------------------------------------------------+
| D3-6    | TF-M runtime reads provisioned OTP keys (e.g. HUK, AP ROTPK).      |
+---------+--------------------------------------------------------------------+
| D3-7    | TF-M runtime reads derived built-in keys from KMU (e.g. DAK).      |
+---------+--------------------------------------------------------------------+

******
Assets
******

The following assets have been identified as critical for the security of the
system.

+------------+----------+----------+-----------+---------+---------------------+
| Asset name | Category | Data     | Component | Storage | Comment             |
|            |          | flow     |           |         |                     |
|            |          | index    |           |         |                     |
+============+==========+==========+===========+=========+=====================+
| HUK        | Device   | D3-6     | RSE       | LCM OTP | Hardware unique key |
|            | keys     |          |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| GUK        | Device   | D3-6     | RSE       | LCM OTP | Group unique key    |
|            | keys     |          |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| VHUK       | Derived  | D3-7     | RSE       | KMU     | Virtual HUK         |
|            | keys     |          |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| IAK (CPAK) | Derived  | D3-7     | RSE       | KMU     | Initial attestation |
|            | keys     |          |           |         | key (CCA platform   |
|            |          |          |           |         | attestation key, in |
|            |          |          |           |         | CCA HES use case)   |
+------------+----------+----------+-----------+---------+---------------------+
| DAK        | Derived  | D3-7     | RSE       | KMU     | Delegated           |
|            | keys     |          |           |         | attestation key     |
+------------+----------+----------+-----------+---------+---------------------+
| BL2 code   | Private  | D1-4     | RSE       | LCM OTP |                     |
| encryption | key      |          |           |         |                     |
| key        |          |          |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| BL2        | Anti     | D1-4     | RSE       | LCM OTP |                     |
| rollback   | rollback |          |           |         |                     |
| counter    |          |          |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| TF-M       | Anti     | D2-2     | RSE       | LCM OTP |                     |
| Runtime    | rollback |          |           |         |                     |
| rollback   |          |          |           |         |                     |
| counter    |          |          |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| AP BL1     | Anti     | D2-2     | RSE       | LCM OTP |                     |
| rollback   | rollback |          |           |         |                     |
| counter    |          |          |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| SCP BL1    | Anti     | D2-2     | RSE       | LCM OTP |                     |
| rollback   | rollback |          |           |         |                     |
| counter    |          |          |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| BL1-2      | Hash     | D1-1     | RSE       | LCM OTP |                     |
| hash       |          |          |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| BL2        | Public   | D1-3     | RSE       | LCM OTP |                     |
| public     | key      |          |           |         |                     |
| key        |          |          |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| TF-M       | Public   | D2-2     | RSE       | LCM OTP | May be full public  |
| Runtime    | key      |          |           |         | key or a hash of it |
| public key |          |          |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| AP BL1     | Public   | D2-2     | RSE       | LCM OTP |                     |
| public     | key      |          |           |         |                     |
| key        |          |          |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| SCP BL1    | Public   | D2-2     | RSE       | LCM OTP |                     |
| public key | key      |          |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| AP ROTPKs  | Public   | D3-6     | RSE       | LCM OTP | AP root of trust    |
|            | key      |          |           |         | public keys in RSE  |
|            |          |          |           |         | OTP for AP usage    |
+------------+----------+----------+-----------+---------+---------------------+
| BL1-1      | Code     | X1-1     | RSE       | ROM     |                     |
| image      |          |          |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| BL1-2      | Code     | D1-1     | RSE       | LCM OTP |                     |
| image      |          |          |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| BL2 image  | Code     | D1-5,    | Host      | Flash   |                     |
|            |          | D1-6     |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| TF-M       | Code     | D2-3,    | Host      | Flash   |                     |
| Runtime    |          | D2-4     |           |         |                     |
| image      |          |          |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| SCP image  | Code     | D2-3,    | Host      | Flash   |                     |
|            |          | D2-5     |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| AP BL1     | Code     | D2-3,    | Host      | Flash   |                     |
| image      |          | D2-7     |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| LCS        | State    | D1-1     | RSE       | LCM OTP | Lifecycle state     |
+------------+----------+----------+-----------+---------+---------------------+
| Program    | State    | N/A      | RSE       | RAM     |                     |
| state      |          |          |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| Execution  | State    | X1-2,    | RSE       | CPU     |                     |
| flow asset |          | X2-1     |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+
| Measured   | State    | D3-1     | RSE       | RAM     |                     |
| boot       |          |          |           |         |                     |
| metrics    |          |          |           |         |                     |
+------------+----------+----------+-----------+---------+---------------------+

*******
Threats
*******

The RSE threat model uses the same likelihood and priority matrices as the
Trusted Firmware-M threat model [TF-M-Threat-Model]_.

Prioritize threats
==================

The judgement of the priority is based on the matrix of likelihood and impact.

Definition of likelihood
------------------------

The following example table shows the relationship between the required level of
attack factors and the corresponding likelihood to achieve the attack.

+--------------------------+-----------------+----------------+----------------+
| Required factor /        | High            | Medium         | Low            |
| Likelihood               |                 |                |                |
+==========================+=================+================+================+
| **Attacker**             | - Layman        | - Proficient   | - Expert       |
|                          |                 |                |                |
|                          |                 |                | - Multiple     |
|                          |                 |                |   experts      |
+--------------------------+-----------------+----------------+----------------+
| **Device knowledge**     | - Public        | - Restricted   | - Sensitive    |
|                          |                 |                |                |
|                          |                 |                | - Critical     |
+--------------------------+-----------------+----------------+----------------+
| **Window of              | - Unnecessary   | - Moderate     | - Difficult    |
| opportunity**            |                 |                |                |
|                          | - Unlimited     |                | - None         |
|                          |                 |                |                |
|                          | - Easy          |                |                |
+--------------------------+-----------------+----------------+----------------+
| **Equipment**            | - Standard      | - Specialized  | - Bespoke      |
|                          |                 |                |                |
|                          |                 |                | - Multiple     |
|                          |                 |                |   bespoke      |
+--------------------------+-----------------+----------------+----------------+

Threat classification
---------------------

Threats explored in this document are classified using First's Common
Vulnerability Scoring System
(`Specification <https://www.first.org/cvss/v3.1/specification-document>`__).

Mitigations
===========

The following mitigations/countermeasures are available and provided by software
and hardware. Further details about the hardware countermeasures are available
in the RSE Reference Manual [RSE-Ref-Manual]_.

+--------------------+-------------------+-------+-----------------------------+
| Name               | Protection type   | Code  | Description                 |
+====================+===================+=======+=============================+
| ROM parity         | Fault injection   | MT_01 | Each byte in ROM is         |
| protection         |                   |       | protected by odd parity     |
+--------------------+-------------------+-------+-----------------------------+
| Register parity    | Fault injection   | MT_02 |                             |
| protection         |                   |       |                             |
+--------------------+-------------------+-------+-----------------------------+
| Register           | Fault injection   | MT_03 |                             |
| duplication        |                   |       |                             |
+--------------------+-------------------+-------+-----------------------------+
| Processor DCLS     | Fault injection   | MT_04 | Dual-core lockstep          |
+--------------------+-------------------+-------+-----------------------------+
| Processor RAS      | Fault injection   | MT_05 | Reliability, availability   |
|                    |                   |       | and serviceability features |
+--------------------+-------------------+-------+-----------------------------+
| RSE SRAM with ECC  | Fault injection   | MT_06 |                             |
+--------------------+-------------------+-------+-----------------------------+
| LCM Lifecycle      | Fault injection   | MT_07 |                             |
| integrity check    |                   |       |                             |
+--------------------+-------------------+-------+-----------------------------+
| CryptoCell-315 AES | Side channel      | MT_08 |                             |
| Engine masking     |                   |       |                             |
+--------------------+-------------------+-------+-----------------------------+
| CryptoCell-315 RSA | Side channel      | MT_09 | CryptoCell's PKA memory is  |
| PKA RAM encryption |                   |       | encrypted                   |
+--------------------+-------------------+-------+-----------------------------+
| KMU key masking    | Side channel      | MT_10 | Key Management Unit         |
+--------------------+-------------------+-------+-----------------------------+
| Antifuse OTP       | Fault injection   | MT_11 |                             |
| tampering          |                   |       |                             |
| protection         |                   |       |                             |
+--------------------+-------------------+-------+-----------------------------+
| Cryptographic      | Software /        | MT_12 | Verify authenticity of an   |
| authentication     | Hardware          |       | asset using HW-backed       |
|                    |                   |       | cryptography                |
+--------------------+-------------------+-------+-----------------------------+
| Boundary checks    | Software          | MT_13 |                             |
+--------------------+-------------------+-------+-----------------------------+
| Privilege checks   | Software          | MT_14 |                             |
+--------------------+-------------------+-------+-----------------------------+
| Input argument     | Software          | MT_15 |                             |
| checks             |                   |       |                             |
+--------------------+-------------------+-------+-----------------------------+
| Generic purpose    | Software          | MT_16 | Catch-all for safeguard     |
| software check     |                   |       | checks, responsibility of   |
|                    |                   |       | the software stack.         |
+--------------------+-------------------+-------+-----------------------------+

Threat list
===========

BL1-1
-----

+----------------+-------------------------------------------------------------+
| Component      | X1-1 ROM BL1-1 image                                        |
+================+=============================================================+
| Category       | Tampering                                                   |
+----------------+-------------------------------------------------------------+
| Description    | An attacker with physical access may modify the ROM         |
|                | containing the immutable first stage bootloader.            |
+----------------+-------------------------------------------------------------+
| Justification  | The ROM code is inherently trusted, so could be considered  |
|                | a target for an attack. The attacker may attempt to insert  |
|                | faults into the ROM code.                                   |
+----------------+-------------------------------------------------------------+
| Mitigation     | MT_01                                                       |
| Code           |                                                             |
+----------------+-------------------------------------------------------------+
| Mitigation     | The ROM is on-chip and each byte is parity protected,       |
| Desc           | making it infeasible to fault in a way useful to an         |
|                | attacker.                                                   |
+----------------+-------------------------------------------------------------+
| Mitigation     | Yes, required in HW by [RSE-Ref-Manual]_.                   |
| implemented?   |                                                             |
+----------------+-------------------------------------------------------------+
| CVSS Score     | 4.2 (Medium)                                                |
+----------------+-------------------------------------------------------------+
| CVSS Vector    | CVSS:3.1/AV:P/AC:H/PR:N/UI:N/S:U/C:N/I:H/A:N                |
+----------------+-------------------------------------------------------------+

+----------------+-------------------------------------------------------------+
| Component      | D1-1 OTP BL1-2 image and keys                               |
+================+=============================================================+
| Category       | Tampering, Spoofing                                         |
+----------------+-------------------------------------------------------------+
| Description    | An attacker with physical access may attempt to modify the  |
|                | contents of the OTP.                                        |
+----------------+-------------------------------------------------------------+
| Justification  | By getting access to the OTP elements, an attacker could    |
|                | modify BL1-2 code, its hash and the lifecycle state.        |
+----------------+-------------------------------------------------------------+
| Mitigation     | MT_07, MT_11                                                |
| Code           |                                                             |
+----------------+-------------------------------------------------------------+
| Mitigation     | The OTP will be equipped with physical tamper proofing, the |
| Desc           | lifecycle state is integrity checked every boot and the     |
|                | BL1-2 image is verified against its hash in OTP. It would   |
|                | be infeasible for an attacker to fault both the image and   |
|                | the hash in such a way that the image is usefully modified  |
|                | and the hash still verifies the image.                      |
+----------------+-------------------------------------------------------------+
| Mitigation     | Yes, integrity checks implemented in BL1-1.                 |
| implemented?   |                                                             |
+----------------+-------------------------------------------------------------+
| CVSS Score     | 5.1 (Medium)                                                |
+----------------+-------------------------------------------------------------+
| CVSS Vector    | CVSS:3.1/AV:P/AC:H/PR:N/UI:N/S:U/C:N/I:H/A:H                |
+----------------+-------------------------------------------------------------+

+----------------+-------------------------------------------------------------+
| Component      | D1-2/D1-3 BL1-2 image loaded to RAM                         |
+================+=============================================================+
| Category       | Tampering, Spoofing                                         |
+----------------+-------------------------------------------------------------+
| Description    | An attacker with physical access may attempt to modify RSE  |
|                | RAM before executing BL1-2                                  |
+----------------+-------------------------------------------------------------+
| Justification  | Modifying the RAM contents, where the BL1-2 image is        |
|                | stored, right after it has been verified by BL1-1, and      |
|                | right before jumping to execute BL1-2 could compromise the  |
|                | boot integrity.                                             |
+----------------+-------------------------------------------------------------+
| Mitigation     | MT_06                                                       |
| Code           |                                                             |
+----------------+-------------------------------------------------------------+
| Mitigation     | RSE RAM will be on-chip with ECC single error correction    |
| Desc           | and double error detection for each 64-bit line.            |
+----------------+-------------------------------------------------------------+
| Mitigation     | Yes, required in HW by [RSE-Ref-Manual]_.                   |
| implemented?   |                                                             |
+----------------+-------------------------------------------------------------+
| CVSS Score     | 5.7 (Medium)                                                |
+----------------+-------------------------------------------------------------+
| CVSS Vector    | CVSS:3.1/AV:P/AC:H/PR:N/UI:N/S:U/C:N/I:H/A:H                |
+----------------+-------------------------------------------------------------+

BL1-2
-----

+----------------+-------------------------------------------------------------+
| Component      | D1-4 OTP BL2 keys and anti-rollback counters                |
+================+=============================================================+
| Category       | Tampering, Spoofing                                         |
+----------------+-------------------------------------------------------------+
| Description    | An attacker with physical access may attempt to modify the  |
|                | contents of the OTP.                                        |
+----------------+-------------------------------------------------------------+
| Justification  | By getting access to the OTP elements, an attacker could    |
|                | modify keys used to authenticate the BL2 image, and         |
|                | non-volatile counters used for anti-rollback.               |
+----------------+-------------------------------------------------------------+
| Mitigation     | MT_11, MT_16                                                |
| Code           |                                                             |
+----------------+-------------------------------------------------------------+
| Mitigation     | OTP will be equipped with physical tamper proof components  |
| Desc           | and software uses a zero-count to detect modification.      |
+----------------+-------------------------------------------------------------+
| Mitigation     | Yes, zero-count checked each boot in OTP init function.     |
| implemented?   |                                                             |
+----------------+-------------------------------------------------------------+
| CVSS Score     | 5.7 (Medium)                                                |
+----------------+-------------------------------------------------------------+
| CVSS Vector    | CVSS:3.1/AV:P/AC:H/PR:N/UI:N/S:U/C:N/I:H/A:H                |
+----------------+-------------------------------------------------------------+

+----------------+-------------------------------------------------------------+
| Component      | D1-5 BL2 image in flash                                     |
+================+=============================================================+
| Category       | Tampering, Spoofing, Information disclosure                 |
+----------------+-------------------------------------------------------------+
| Description    | An attacker with physical access or who controls less       |
|                | privileged software in the host system may read or modify   |
|                | the BL2 image stored in the flash storage medium.           |
+----------------+-------------------------------------------------------------+
| Justification  | The attacker may attempt to read secrets in the BL2 image,  |
|                | or replace it with a previous version or a modified one.    |
+----------------+-------------------------------------------------------------+
| Mitigation     | MT_11, MT_12                                                |
| Code           |                                                             |
+----------------+-------------------------------------------------------------+
| Mitigation     | The BL2 image is encrypted in flash. It is copied to RSE    |
| Desc           | RAM, decrypted and authenticated using the LMS signature    |
|                | scheme, using encryption key and public key stored in OTP.  |
|                | Freshness is checked using a non-volatile anti-rollback     |
|                | counter in OTP.                                             |
+----------------+-------------------------------------------------------------+
| Mitigation     | Yes, BL1-2 does AES-256 decryption using CC-315 and LMS     |
| implemented?   | authentication, with version checked against OTP counter.   |
+----------------+-------------------------------------------------------------+
| CVSS Score     | 6.1 (Medium)                                                |
+----------------+-------------------------------------------------------------+
| CVSS Vector    | CVSS:3.1/AV:P/AC:L/PR:N/UI:N/S:U/C:N/I:H/A:H                |
+----------------+-------------------------------------------------------------+

+----------------+-------------------------------------------------------------+
| Component      | D1-5 BL2 image in flash                                     |
+================+=============================================================+
| Category       | Denial of service                                           |
+----------------+-------------------------------------------------------------+
| Description    | An attacker who controls less privileged software in the    |
|                | host system may corrupt the BL2 image so that it cannot be  |
|                | loaded.                                                     |
+----------------+-------------------------------------------------------------+
| Justification  | If the BL2 image is deleted or fails verification then      |
|                | device boot cannot proceed beyond RSE BL1-2.                |
+----------------+-------------------------------------------------------------+
| Mitigation     | None - operational                                          |
| Code           |                                                             |
+----------------+-------------------------------------------------------------+
| Mitigation     | The system integrator must implement a boot recovery        |
| Desc           | mechanism in BL1-2 that can restore the BL2 image.          |
+----------------+-------------------------------------------------------------+
| Mitigation     | No, must be implemented by system integrator.               |
| implemented?   |                                                             |
+----------------+-------------------------------------------------------------+
| CVSS Score     | 4.2 (Medium)                                                |
+----------------+-------------------------------------------------------------+
| CVSS Vector    | CVSS:3.1/AV:L/AC:L/PR:H/UI:R/S:U/C:N/I:N/A:H                |
+----------------+-------------------------------------------------------------+

+----------------+-------------------------------------------------------------+
| Component      | D1-6/D2-1 BL2 image loaded to RAM                           |
+================+=============================================================+
| Category       | Tampering, Spoofing                                         |
+----------------+-------------------------------------------------------------+
| Description    | An attacker with physical access may attempt to modify RSE  |
|                | RAM before executing BL2.                                   |
+----------------+-------------------------------------------------------------+
| Justification  | An attacker may replace the contents of the RSE RAM after   |
|                | verification of BL2 and before execution of it.             |
+----------------+-------------------------------------------------------------+
| Mitigation     | MT_06                                                       |
| Code           |                                                             |
+----------------+-------------------------------------------------------------+
| Mitigation     | RSE RAM will be on-chip with ECC single error correction    |
| Desc           | and double error detection for each 64-bit line.            |
+----------------+-------------------------------------------------------------+
| Mitigation     | Yes, required in HW by [RSE-Ref-Manual]_.                   |
| implemented?   |                                                             |
+----------------+-------------------------------------------------------------+
| CVSS Score     | 5.7 (Medium)                                                |
+----------------+-------------------------------------------------------------+
| CVSS Vector    | CVSS:3.1/AV:P/AC:H/PR:N/UI:N/S:U/C:N/I:H/A:H                |
+----------------+-------------------------------------------------------------+

BL2
---

+----------------+-------------------------------------------------------------+
| Component      | D2-2 OTP keys and counters for SCP, AP and TF-M runtime     |
+================+=============================================================+
| Category       | Tampering, Spoofing                                         |
+----------------+-------------------------------------------------------------+
| Description    | An attacker may aim to alter the keys and counters in OTP   |
|                | used to verify the firmware.                                |
+----------------+-------------------------------------------------------------+
| Justification  | The keys and counters assets are used to verify and decrypt |
|                | the firmware. That could lead to untrusted code being       |
|                | executed or rollback attacks.                               |
+----------------+-------------------------------------------------------------+
| Mitigation     | MT_11, MT_16                                                |
| Code           |                                                             |
+----------------+-------------------------------------------------------------+
| Mitigation     | OTP will be equipped with physical tamper proof components  |
| Desc           | and software uses a zero-count to detect modification.      |
+----------------+-------------------------------------------------------------+
| Mitigation     | Yes, zero-count checked each boot in OTP init function.     |
| implemented?   |                                                             |
+----------------+-------------------------------------------------------------+
| CVSS Score     | 5.7 (Medium)                                                |
+----------------+-------------------------------------------------------------+
| CVSS Vector    | CVSS:3.1/AV:P/AC:H/PR:N/UI:N/S:U/C:H/I:H/A:N                |
+----------------+-------------------------------------------------------------+

+----------------+-------------------------------------------------------------+
| Component      | D2-3 SCP, AP and TF-M runtime images in flash               |
+================+=============================================================+
| Category       | Tampering, Spoofing, Information disclosure                 |
+----------------+-------------------------------------------------------------+
| Description    | An attacker with physical access or who controls less       |
|                | privileged software in the host system may read or modify   |
|                | the boot images stored in the flash storage medium.         |
+----------------+-------------------------------------------------------------+
| Justification  | The attacker may attempt to read secrets in the images,     |
|                | or replace them with previous versions or modified ones.    |
+----------------+-------------------------------------------------------------+
| Mitigation     | MT_11, MT_12                                                |
| Code           |                                                             |
+----------------+-------------------------------------------------------------+
| Mitigation     | Hardware-enabled encryption and authentication for the boot |
| Desc           | images, supported by non-volatile anti-rollback counters,   |
|                | encryption key and public key stored in OTP.                |
+----------------+-------------------------------------------------------------+
| Mitigation     | Yes, BL2 does AES-256 decryption using CC-315 and RSA-3072  |
| implemented?   | authentication, with versions checked against OTP counters. |
+----------------+-------------------------------------------------------------+
| CVSS Score     | 6.1 (Medium)                                                |
+----------------+-------------------------------------------------------------+
| CVSS Vector    | CVSS:3.1/AV:P/AC:L/PR:N/UI:N/S:U/C:N/I:H/A:H                |
+----------------+-------------------------------------------------------------+

+----------------+-------------------------------------------------------------+
| Component      | D2-5/D2-7 SCP and AP images loaded to RAM                   |
+================+=============================================================+
| Category       | Spoofing, Information disclosure                            |
+----------------+-------------------------------------------------------------+
| Description    | An attacker may spoof the destination of the SCP or AP      |
|                | image in the host system.                                   |
+----------------+-------------------------------------------------------------+
| Justification  | An attacker could use RSE as a decryption oracle by         |
|                | by spoofing the destination address of the SCP or AP image  |
|                | to a location they can access. Alternatively, they could    |
|                | cause RSE to overwrite memory to which they do not have     |
|                | have write access.                                          |
+----------------+-------------------------------------------------------------+
| Mitigation     | MT_14, MT_15                                                |
| Code           |                                                             |
+----------------+-------------------------------------------------------------+
| Mitigation     | The destination address of the SCP and AP images is a       |
| Desc           | static value in the authenticated RSE BL2 image.            |
+----------------+-------------------------------------------------------------+
| Mitigation     | Yes, load address is authenticated as part of image. If the |
| implemented?   | system integrator makes it possible to dynamically supply a |
|                | destination address then it must either be boundary checked |
|                | or cryptographically authenticated.                         |
+----------------+-------------------------------------------------------------+
| CVSS Score     | 5.3 (Medium)                                                |
+----------------+-------------------------------------------------------------+
| CVSS Vector    | CVSS:3.1/AV:L/AC:L/PR:H/UI:R/S:U/C:H/I:L/A:L                |
+----------------+-------------------------------------------------------------+

+----------------+-------------------------------------------------------------+
| Component      | D2-6 Boot synchronization with SCP                          |
+================+=============================================================+
| Category       | Denial of service                                           |
+----------------+-------------------------------------------------------------+
| Description    | An attacker who has compromised SCP could alter the boot    |
|                | synchronization points between RSE and SCP.                 |
+----------------+-------------------------------------------------------------+
| Justification  | The attacker could cause RSE to write to the AP RAM before  |
|                | the system components are initialized, or prevent boot from |
|                | proceeding by withholding the synchronization message.      |
+----------------+-------------------------------------------------------------+
| Mitigation     | None - out of scope                                         |
| Code           |                                                             |
+----------------+-------------------------------------------------------------+
| Mitigation     | SCP is trusted to control system components. RSE cannot     |
| Desc           | mitigate a denial of service attack originating from SCP.   |
+----------------+-------------------------------------------------------------+
| Mitigation     | No, out of scope.                                           |
| implemented?   |                                                             |
+----------------+-------------------------------------------------------------+
| CVSS Score     | 4.2 (Medium)                                                |
+----------------+-------------------------------------------------------------+
| CVSS Vector    | CVSS:3.1/AV:L/AC:L/PR:H/UI:R/S:U/C:N/I:N/A:H                |
+----------------+-------------------------------------------------------------+

+----------------+-------------------------------------------------------------+
| Component      | Boot key revocation                                         |
+================+=============================================================+
| Category       | Spoofing                                                    |
+----------------+-------------------------------------------------------------+
| Description    | An attacker could sign software with a compromised private  |
|                | key.                                                        |
+----------------+-------------------------------------------------------------+
| Justification  | During RSE boot there is no trusted tamper-proof source of  |
|                | time. An attacker could use an expired or compromised key   |
|                | to sign compromised software.                               |
+----------------+-------------------------------------------------------------+
| Mitigation     | MT_16                                                       |
| Code           |                                                             |
+----------------+-------------------------------------------------------------+
| Mitigation     | Software provides a mechanism to put the device in RMA      |
| Desc           | lifecycle state if its keys are compromised. The system     |
|                | integrator may also choose to add a method for securely     |
|                | replacing OTP keys using spare OTP.                         |
+----------------+-------------------------------------------------------------+
| Mitigation     | Yes, but system integrator must implement system for        |
| implemented?   | managing lifecycle of devices in-field.                     |
+----------------+-------------------------------------------------------------+
| CVSS Score     | 4.4 (Medium)                                                |
+----------------+-------------------------------------------------------------+
| CVSS Vector    | CVSS:3.1/AV:L/AC:H/PR:L/UI:R/S:U/C:N/I:H/A:N                |
+----------------+-------------------------------------------------------------+

Runtime
-------

+----------------+-------------------------------------------------------------+
| Component      | D3-2/D3-5 Malicious runtime service API arguments           |
+================+=============================================================+
| Category       | Information disclosure, Elevation of privilege              |
+----------------+-------------------------------------------------------------+
| Description    | An attacker could pass malicious arguments to the runtime   |
|                | service APIs through an MHU message.                        |
+----------------+-------------------------------------------------------------+
| Justification  | Malicious arguments could cause buffer overflow or          |
|                | over-read, integer overflow or out-of-bounds accesses. The  |
|                | attacker could use this to expose sensitive information, or |
|                | inject malicious code into the isolated execution           |
|                | environment.                                                |
+----------------+-------------------------------------------------------------+
| Mitigation     | MT_13, MT_15, MT_16                                         |
| Code           |                                                             |
+----------------+-------------------------------------------------------------+
| Mitigation     | Boundary checks and input validity checks on MHU messages   |
| Desc           | in the RSE communication software stack. MPU isolation of   |
|                | message parsing code from the rest of the RSE SPE.          |
+----------------+-------------------------------------------------------------+
| Mitigation     | Yes, RSE comms layer checks input validity.                 |
| implemented?   |                                                             |
+----------------+-------------------------------------------------------------+
| CVSS Score     | 6.5 (Medium)                                                |
+----------------+-------------------------------------------------------------+
| CVSS Vector    | CVSS:3.1/AV:L/AC:L/PR:L/UI:N/S:C/C:H/I:N/A:N                |
+----------------+-------------------------------------------------------------+

+----------------+-------------------------------------------------------------+
| Component      | D3-2 Unauthorized caller in host                            |
+================+=============================================================+
| Category       | Elevation of privilege                                      |
+----------------+-------------------------------------------------------------+
| Description    | An attacker in one of the host system's processing          |
|                | environments may seek to elevate their privilege by         |
|                | accessing RSE services that exceed their privilege level.   |
+----------------+-------------------------------------------------------------+
| Justification  | Each of the different environments in the host system       |
|                | must only be allowed to access services appropriate to its  |
|                | privilege level.                                            |
+----------------+-------------------------------------------------------------+
| Mitigation     | MT_12, MT_13, MT_14                                         |
| Code           |                                                             |
+----------------+-------------------------------------------------------------+
| Mitigation     | Software checks to verify the service requested by an MHU   |
| Desc           | endpoint against a static table of services permitted for   |
|                | that endpoint. Access control checks to prevent one client  |
|                | accessing assets belonging to another, including using      |
|                | different keys for encrypting assets where necessary. The   |
|                | system integrator must also ensure AP Root World configures |
|                | each MHU to be accessible only to the correct World.        |
+----------------+-------------------------------------------------------------+
| Mitigation     | Yes, RSE comms permissions layer checks access rights.      |
| implemented?   | AP firmware must configure MHU isolation.                   |
+----------------+-------------------------------------------------------------+
| CVSS Score     | 6.5 (Medium)                                                |
+----------------+-------------------------------------------------------------+
| CVSS Vector    | CVSS:3.1/AV:L/AC:L/PR:L/UI:N/S:C/C:H/I:N/A:N                |
+----------------+-------------------------------------------------------------+

+----------------+-------------------------------------------------------------+
| Component      | D3-3/D3-4 Shared memory mailbox attack                      |
+================+=============================================================+
| Category       | Spoofing, Information disclosure                            |
+----------------+-------------------------------------------------------------+
| Description    | An attacker causes RSE to read or write messages to an      |
|                | address supplied by the attacker in an MHU message.         |
+----------------+-------------------------------------------------------------+
| Justification  | The attacker may pass a pointer to memory that it is not    |
|                | authorized to access. Alternatively it may fool higher      |
|                | privileged software into passing a pointer to memory the    |
|                | attacker controls.                                          |
+----------------+-------------------------------------------------------------+
| Mitigation     | MT_13, MT_14, MT_16                                         |
| Code           |                                                             |
+----------------+-------------------------------------------------------------+
| Mitigation     | Software boundary checks the MHU message pointers against a |
| Desc           | static permissible range. The system integrator must ensure |
|                | the AP Root World software configures the same range to be  |
|                | inaccessible to unauthorized users.                         |
+----------------+-------------------------------------------------------------+
| Mitigation     | Yes, RSE comms permissions layer boundary checks incoming   |
| implemented?   | pointers and opens ATU window only for duration of service. |
+----------------+-------------------------------------------------------------+
| CVSS Score     | 5.3 (Medium)                                                |
+----------------+-------------------------------------------------------------+
| CVSS Vector    | CVSS:3.1/AV:L/AC:H/PR:L/UI:N/S:U/C:L/I:H/A:N                |
+----------------+-------------------------------------------------------------+

+----------------+-------------------------------------------------------------+
| Component      | D3-6 Runtime keys and counters                              |
+================+=============================================================+
| Category       | Spoofing, Tampering                                         |
+----------------+-------------------------------------------------------------+
| Description    | An attacker may attempt to read or modify OTP keys used at  |
|                | runtime.                                                    |
+----------------+-------------------------------------------------------------+
| Justification  | The keys and counters are used for runtime crypto           |
|                | operations by TF-M. Tampering with them could compromise    |
|                | authentication or encryption of objects at runtime.         |
+----------------+-------------------------------------------------------------+
| Mitigation     | MT_11, MT_14, MT_16                                         |
| Code           |                                                             |
+----------------+-------------------------------------------------------------+
| Mitigation     | The OTP is equipped with physical tamper proof components   |
| Desc           | and software uses a zero-count to detect modification.      |
|                | Software also implements access control for OTP assets.     |
+----------------+-------------------------------------------------------------+
| Mitigation     | Yes, zero-count checked each boot in OTP init function.     |
| implemented?   |                                                             |
+----------------+-------------------------------------------------------------+
| CVSS Score     | 5.7 (Medium)                                                |
+----------------+-------------------------------------------------------------+
| CVSS Vector    | CVSS:3.1/AV:P/AC:H/PR:N/UI:N/S:U/C:H/I:H/A:N                |
+----------------+-------------------------------------------------------------+

*******************
About this document
*******************

Revision history
================

+---------+----------------+---------------------------------------------------+
| Version | Date           | Change                                            |
+=========+================+===================================================+
| v1.0    | June 2024      | First version                                     |
+---------+----------------+---------------------------------------------------+

Terms and abbreviations
=======================

This document uses the following terms and abbreviations.

+-------------------+----------------------------------------------------------+
| Term              | Meaning                                                  |
+===================+==========================================================+
| CCA               | Confidential Compute Architecture                        |
+-------------------+----------------------------------------------------------+
| CCA HES           | CCA Hardware Enforced Security                           |
+-------------------+----------------------------------------------------------+
| DCLS              | Dual Core Lock Step                                      |
+-------------------+----------------------------------------------------------+
| OTP               | One Time Programmable (Memory)                           |
+-------------------+----------------------------------------------------------+
| HUK               | Hardware Unique Key                                      |
+-------------------+----------------------------------------------------------+
| PE                | Processing Element                                       |
+-------------------+----------------------------------------------------------+
| AP                | Application Processor                                    |
+-------------------+----------------------------------------------------------+
| SCP               | System Control Processor                                 |
+-------------------+----------------------------------------------------------+
| MHU               | Message Handling Unit                                    |
+-------------------+----------------------------------------------------------+

References
==========

.. [RSE-Ref-Manual] `Arm Runtime Security Engine (RSE-100) Reference Manual`

.. [CCA] `CCA Security Model <https://developer.arm.com/documentation/DEN0096/latest>`_

.. [TF-M-Threat-Model] :doc:`Trusted Firmware-M Generic Threat Model </security/threat_models/generic_threat_model>`

.. [BL1] :doc:`BL1 design document </design_docs/booting/bl1>`

.. [BL2] :doc:`BL2 design document </design_docs/booting/tfm_secure_boot>`

--------------

*Copyright (c) 2024, Arm Limited. All rights reserved.*
