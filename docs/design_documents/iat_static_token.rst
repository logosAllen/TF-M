################################
Static Initial Attestation Token
################################

    :Author: Tamas Ban
    :Organization: Arm Limited
    :Contact: Tamas Ban <tamas.ban@arm.com>
    :Status: Draft

************
Introduction
************
TF-M Initial Attestation Service allows the application to prove the device
identity during an authentication process to a verification entity. The initial
attestation service can create a token on request, which contains a fix set of
device specific data. This service implements the API and token specified by
`PSA Attestation API <https://armkeil.blob.core.windows.net/developer/Files/pdf/PlatformSecurityArchitecture/Implement/IHI0085-PSA_Attestation_API-1.0.1-2.pdf>`__
(IHI 0085).

The implementation of the initial attestation service can produce tokens either
statically or dynamically. Dynamic means that data is collected and encoded in
CBOR data format upon request. In contrast the static creation uses a hard-coded
CBOR encoded structure, and just updates a few dynamic claims in the token.

An additional difference is between the two creation mode is the token
authentication. In case of dynamic token creation the authentication is based on
ECDSA, but in case of static token it is based on HMAC. The main goal of static
token creation is to has a low footprint implementation, which does not rely
on any asymmetric cryptographic algorithm.

The goal of this document:

- Highlight the implementation differences between dynamic and static token
  creation.
- Restrict the list of claims which must be included to a static token and add
  any further restriction on specific claims, like length of the claim, etc.
- Describe implementation principles.
- Describe HMAC based token authentication.
- Highlight uses case differences between ECDSA and HMAC based authentication.

*******************************************************
Comparison of ECDSA and HMAC based token authentication
*******************************************************
.. Warning::

    The content of this proposal is not accordance with PSA specification. PSA
    requires the asymmetric based token authentication with COSE_Sign1
    signature.

The HMAC based authentication which uses symmetric keys make the system more
vulnerable to secret disclosure. Symmetric keys must be kept secret because they
are sensitive asset, like the private key in case of asymmetric cryptographic
algorithms. The main difference is that private keys are only stored on
device, with proper hardware protection against external access, but symmetric
keys must be known by both party (device and verifier), so they must also be
stored in a central database of a relying party (who verifies the tokens).
If keys are revealed then devices can be impersonated. If the database with
the symmetric keys becomes compromised then all corresponding devices become
untrusted. Since a centralised database of symmetric keys may need to be network
connected, this can be considered to be a valuable target for attackers. The
advantage of ECDSA based token authentication is that sensitive assets is only
stored one place (in the device) and only one unique key per device. So if a
device is compromised then only that single device become untrusted. In this
case, the database of the relying party contains the corresponding public keys,
which are not considered to be a confidential assets, so they can be shared with
anybody. This shows the main advantage of asymmetric based authentication,
because verification of attestation tokens can be done by a third party,
such as cloud service providers (CSP). Thus Device Maker (DM) or Chip Maker (CM)
does not need to operate such a service.

+-----------------------+-------------+---------------------+
|                       | ECDSA       | HMAC                |
+-----------------------+-------------+---------------------+
| PSA compliant         | Yes         | No                  |
+-----------------------+-------------+---------------------+
| Secrets stored        | Device only | Device and database |
+-----------------------+-------------+---------------------+
| Verification database | Public keys | Same symmetric key  |
+-----------------------+-------------+---------------------+
| Who can verify token? | Third party | CM or DM            |
+-----------------------+-------------+---------------------+

**********************************************
Claims in the static initial attestation token
**********************************************
The initial attestation token is formed of claims. A claim is a data item,
which is represented in a key - value structure. The claim descriptions are
focusing here on the limitations, more generic description can be found in the
`PSA Attestation API <https://armkeil.blob.core.windows.net/developer/Files/pdf/PlatformSecurityArchitecture/Implement/IHI0085-PSA_Attestation_API-1.0.1-2.pdf>`__
specification. The following restricted list of claims must be included in the
static token:

    - **Challenge**: Input object from caller. The size MUST BE 32 bytes. Value
      is encoded as byte string.

    - **Instance ID**: It represents the unique identifier of the instance. The
      claim is modeled to be eventually represented by the EAT standard claim
      UEID of type GUID. When using a asymmetric keypair for the Initial
      Attestation Key (IAK), the Instance ID is a hash of the corresponding
      public key.  The size is 33 bytes. Value is encoded as byte string.

    .. Warning::

      When using a symmetric key for the IAK, special conditions apply:
      If the length of a key, K, is larger than the HMAC block size then
      IAK = H(H(K)), where H represents a hash operation. Otherwise, IAK=H(K),
      where H represents a hash operation.

    - **Implementation ID**: It represents the original implementation
      signer of the attestation key and identifies the contract between the
      report and verification. A verification service will use this claim
      to locate the details of the verification process. Custom claim with a
      value encoded as byte string.

    - **Security lifecycle**: It represents the current lifecycle state of
      the instance. The size is 2 bytes. Custom claim with a value encoded as
      an integer.

    - **Client ID**: It might could be hard-code -1, indicating the non-secure
      caller. Furthermore the secure calling can be disabled. It seems unlikely
      that on a constrained device there will be a delegated attestation model
      implementation.

    - **Boot seed**: The size is 32 bytes. Custom claim with a value is encoded
      as byte string.

    - **Software components**: Optional, recommended claim. This claim is
      received from bootloader in already CBOR encoded format, it just need to
      be pasted to the static token at the right offset. Size can be vary.

    - **No software measurements**: In the event that the implementation
      does not contain any software measurements then includer this custom
      claim a value is encoded as an unsigned integer set to 1.

*********************************************
Initial attestation token (IAT) data encoding
*********************************************
The initial attestation token is planned to be aligned with future version of
`Entity Attestation Token <https://tools.ietf.org/html/draft-mandyam-eat-01>`__
format. The token is encoded according to the
`CBOR <https://tools.ietf.org/html/rfc7049>`__ format and authentication tag is
created according to `COSE <https://tools.ietf.org/html/rfc8152>`__ standard.

**************
Code structure
**************
The PSA interface for the Initial Attestation Service is located in
``interface/include``. The only header to be included by applications that want
to use functions from the PSA API is ``psa/initial_attestation.h``.

The TF-M Initial Attestation Service source files are located in
``secure_fw/services/initial_attestation``.

The static token creation DOES NOT require any CBOR encoder and not requires
the COSE library to create a COSE_Sign1 signature.

Service source files
====================
- Initial Attestation Service:

    - ``attestation_core.c`` : Not needed for static token creation.
    - ``attest_token.c``: Not needed for static token creation.
    - ``attestation_key.c``: Not needed for static token creation.
    - ``tfm_attestation.c``: Implements the SPM abstraction layer, and bind
      the attestation service to the SPM implementation in TF-M project.
    - ``tfm_attestation_secure_api.c``: It could be removed if secure callers
      can be avoided.
    - ``tfm_attestation_req_mngr.c``: Not needed for static token creation,
      because the intention to use library model and not IPC.
    - ``attest_static_token.c``: NEW FILE implements APIs, updates dynamic
      claims in static token, create authentication tag and add to token.


Service interface definitions
=============================
- **Boot loader interface**: The attestation service might include data
  in the token about the distinct software components in the device. This data
  is provided by the boot loader and must be encoded in the TLV format,
  definition is described below in the boot loader interface paragraph. Possible
  claims in the boot status are describe above in the software components
  paragraph.
- **Hardware abstraction layer**:

    - Headers are located in ``platform/include`` folder.
    - ``tfm_attest_hal.h``: Expose an API to get the following claims:
      security lifecycle, implementation_id(???).
    - ``tfm_plat_boot_seed.h``: Expose an API to get the boot seed claim.
- **SPM interface**:

    - ``attestation.h``: Limited usage of these API. Client ID might has a fix
      value indicating non-secure caller, public key is not available.
- **PSA interface**:

    - ``psa/initial_attestation.h``: Public API definition of initial
      attestation service. Public key is not available.

PSA interface
=============
The TF-M Initial Attestation Service exposes the following PSA interface in
case of static token creation:

.. note::

    API below is according to PSA Initial Attestation API 1.0 version. Currently
    master is aligned with API 1.0-beta-0 version. The API 1.0 version is
    available on `feature-psa-dev-api-update  <https://git.trustedfirmware.org/trusted-firmware-m.git/tree/interface/include/psa/initial_attestation.h?h=feature-psa-dev-api-update>`__
    branch.

.. code-block:: c

    psa_status_t
    psa_initial_attest_get_token(const uint8_t *auth_challenge,
                                 size_t         challenge_size,
                                 uint8_t       *token_buf,
                                 size_t         token_buf_size,
                                 size_t        *token_size);

    psa_status_t
    psa_initial_attest_get_token_size(size_t  challenge_size,
                                      size_t *token_size);

.. note::

    It can be considered that might not support the
    ``psa_initial_attest_get_token_size(..)`` API call to spare with flash, but
    it makes implementation incompliance with API specification.

Key handling
------------
The provisioning of the initial attestation key is out of scope of the service
and this document. It is assumed that in case of HMAC based authentication
the device maker provisions the unique SYMMETRIC key during the manufacturing
process. In other case, with asymmetric crypto based authentication, a unique
ECDSA key pair is generated and its private part id provisioned to the device:

- ``tfm_plat_get_initial_attest_key()``: Retrieve the initial attestation key
  from platform layer. It is a private key in case of dynamic token creation
  and a symmetric key in case of static token creation.

.. note::
    Interface CAN BE changed to support better the symmetric key case. See
    proposed format below. ``curve_type`` can be invalid value, in case of
    symmetric key scenario.

.. code-block:: c

    enum tfm_plat_err_t
    tfm_plat_get_initial_attest_key(uint8_t          *key_buf,
                                    uint32_t          size,
                                    psa_ecc_curve_t  *curve_type);

Initial Attestation Service compile time options
================================================
There is a defined set of flags that can be used to compile in/out certain
service features. The ``CommonConfig.cmake`` file sets the default values of
those flags. The list of flags are:

- ``ATTEST_INCLUDE_OPTIONAL_CLAIMS``: Not applicable in case of static token
- ``ATTEST_INCLUDE_TEST_CODE``: Not applicable in case of static token
- ``ATTEST_INCLUDE_COSE_KEY_ID``: Not applicable in case of static token.
- ``ATTEST_BOOT_INTERFACE``: Must be ``CBOR_ENCODED_CLAIMS``.
- ``ATTTES_TOKEN_TYPE``: default: dynamic

    - ``DYNAMIC``: Retrieval of claims and token encoding happens on request.
      Authentication is based on ECDSA signature according to COSE_Sign1
      structure.
    - ``STATIC``: Token has a hard-coded template, which updated with dynamic
      fields. Authentication is based on HMAC according to COSE_Mac0 structure.

Comparison of the two mode
==========================
+------------------------+-----------------------------------------+-----------------------------------------+
|          Field         | Static                                  | Dynamic                                 |
+------------------------+-----------------------------------------+-----------------------------------------+
| Authentication mode    | HMAC                                    | ECDSA P256 over SHA256                  |
+------------------------+-----------------------------------------+-----------------------------------------+
| Supported APIs         | - psa_initial_attest_get_token(..)      | - psa_initial_attest_get_token(..)      |
|                        | - psa_initial_attest_get_token_size(..) | - psa_initial_attest_get_token_size(..) |
|                        |                                         | - tfm_initial_attest_get_public_key(..) |
+------------------------+-----------------------------------------+-----------------------------------------+
| API availability       | Only from NSPE                          | From NSPE and SPE                       |
+------------------------+-----------------------------------------+-----------------------------------------+
| Claims in the token    | - Challenge (32)                        | - Challenge (32, 48, 64)                |
|                        | - Instance ID                           | - Instance ID                           |
|                        | - Implementation ID                     | - Implementation ID                     |
|                        | - Security lifecycle                    | - Security lifecycle                    |
|                        | - Client ID(-1 - only NS caller)        | - Client ID                             |
|                        | - Boot seed                             | - Boot seed                             |
|                        | - Software comp. OR No software comp.   | - Software comp. OR No software comp.   |
|                        |                                         | - Verification service indicator (opt.) |
|                        |                                         | - Profile definition (opt.)             |
|                        |                                         | - HW version (opt.)                     |
+------------------------+-----------------------------------------+-----------------------------------------+
| COSE structure         | COSE_Mac0                               | COSE_Sign1                              |
+------------------------+-----------------------------------------+-----------------------------------------+
| Crypto key type in HW  | Symmetric key                           | ECDSA private key (secp256r1)           |
+------------------------+-----------------------------------------+-----------------------------------------+
| Verification entity    | CM or DM, who provisioned the           | Can be anybody: third party provisioning|
|                        | symmetric key                           | service, cloud service provider, CM, DM |
+------------------------+-----------------------------------------+-----------------------------------------+



Static token template
=====================

.. code-block:: c

    D1                        - Tag(17)  indicating COSE_Mac0 structure
      84                      - Array(4) with 4 element
        A1                    - Protected header - Map(1) with one element
          01 05               - Identifies algorithm: HMAC with SHA-256
        A0                    - Unprotected header: empty map
        59 01 12              - Payload: 274 long byte stream
                              - 3 bytes is enough to encode 256 - 65535 long byte
                              - stream
             A7               - Map(7) with 7 elements
               3A 00 01 24 FF - Negative(75008) Challenge
               58 20          - Challenge, 32 bytes placeholder
                    00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
                    00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
               3A 00 01 24 FA - Negative(75003) Implementation-ID
               58 20          - Implementation id, 32 bytes placeholder
                    00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
                    00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
               3A 00 01 25 00 - Negative(75009) Instance-ID
               58 21          - Instance ID, 32 bytes placeholder
                    01        - First byte is a constant 0x01
                    00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
                    00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
               3A 00 01 24 FB - Negative(75004) Boot seed
               58 20          - Boot seed, 32 bytes placeholder
                    00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
                    00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
               3A 00 01 24 F8  - Negative(75001) Client-ID
               20              - Signed(-1)
               3A 00 01 24 F9  - Negative(75002) Security lifecycle
               19 30 00        - Unsigned(0x3000)
               3A 00 01 24 FD  - Negative(75006) SW_components
                 81            - Array(1) with 1 element: S - NS signed together
                   A5          - Map(5) with 5 elements
                     01        - Unsigned(1) Measurement type
                     68        - Text(8) "NSPE+SPE"
                       4E 53 50 45 2B 53 50 45
                     04        - Unsigned(4) Version
                     65        - Text(5) "0.0.0"
                       30 2E 30 2E 30
                     02      - Unsigned(2) Measurement value
                     58 20   - Bytes(32)
                          00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
                          00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
                     06      - Unsigned(6) Measurement description
                     66      - Text(6) "SHA256"
                       53 48 41 32 35 36
                     05      - Unsigned(5) Signer-ID
                     58 20   - Bytes(32) 32 bytes placeholder
                          00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
                          00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
        58 20                - HMAC tag: 32 bytes placeholder
             00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
             00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00

.. code-block:: c

    uint8_t template_iat_token[317] = {
        0xD1, 0x84, 0xA1, 0x01, 0x05, 0xA0, 0x59, 0x01, 0x12, 0xA7, 0x3A, 0x00,
        0x01, 0x24, 0xFF, 0x58, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x3A, 0x00, 0x01, 0x24, 0xFB, 0x58, 0x20, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x3A, 0x00, 0x01, 0x25, 0x00, 0x58, 0x21, 0x01,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3A, 0x00, 0x01, 0x24,
        0xFB, 0x58, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3A,
        0x00, 0x01, 0x24, 0xF8, 0x20, 0x3A, 0x00, 0x01, 0x24, 0xF9, 0x19, 0x30,
        0x00, 0x3A, 0x00, 0x01, 0x24, 0xFD, 0x81, 0xA5, 0x01, 0x68, 0x4E, 0x53,
        0x50, 0x45, 0x5F, 0x53, 0x50, 0x45, 0x04, 0x65, 0x30, 0x2E, 0x30, 0x2E,
        0x30, 0x02, 0x58, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x06, 0x66, 0x53, 0x48, 0x41, 0x32, 0x35, 0x36, 0x05, 0x58, 0x20, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x58, 0x20, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00
    };

Dynamic fields and notable offsets
==================================
The following fields has a dynamic value, which need to be updated on request.
Values are calculated with the assumption the protected and unprotected headers
are empty, thus the CBOR encoding of the header has a fixed length. Furthermore
the length of the payload will be in the range of 256-65535 bytes thus its size
can be encoded on 2 bytes. As a result the only variable size claim in the token
would be only the SW components array, which received in already CBOR encoded
format from the bootloader in the shared data area. The offset of the HMAC
authentication tag depends on the size of the SW components claim.

+------------------------+-------------+------+
|          Field         |   Offset    | Size |
+------------------------+-------------+------+
| Payload starts         |       6     |  n.a.|
+------------------------+-------------+------+
| Size of payload        |       7     |   2  |
+------------------------+-------------+------+
| Number of claims       |       9     |   1  |
+------------------------+-------------+------+
| Challenge              |      17     |  32  |
+------------------------+-------------+------+
| Implementation id      |      56     |  32  |
+------------------------+-------------+------+
| Instance id            |      96     |  32  |
+------------------------+-------------+------+
| Boot seed              |     135     |  32  |
+------------------------+-------------+------+
| Security lifecycle     |     179     |   2  |
+------------------------+-------------+------+
| Array size of SW comp. |     186     |   1  |
+------------------------+-------------+------+
| SW components          |     187     |   X  |
+------------------------+-------------+------+
| HMAC auth. tag         | 187 + X + 2 |  32  |
+------------------------+-------------+------+

HMAC based authentication
=========================
The HMAC authentication tag must be calculated according to
`COSE chapter 6.3 <https://tools.ietf.org/html/rfc8152#section-6.3>`__


.. code-block:: c

    /* This structure need to be populated with data, the first part has
     * static content. The second part is the actual payload from the token.
     */
    struct COSE_Mac0 {
        uint8_t context[5] = {0x64, 0x4D, 0x41, 0x43, 0x30},
        uint8_t protected_header[3] = {0xA1, 0x01, 0x05},
        uint8_t external_aad[1] = {0x40},
        uint8_t payload[];
    }

    /* Constant content */
    uint8_t COSE_Mac0_first_part[10] = {
        0x84, 0x64, 0x4D, 0x41, 0x43, 0x30, 0xA1, 0x01, 0x05, 0x40
    }

    /* Variable content: Actual payload */
    #define PAYLOAD_OFFSET 6;
    uint8_t *COSE_Mac0_second_part = &template_iat_token[PAYLOAD_OFFSET];

    /* Populated COSE_Mac0 structure, but still with dummy placeholder data
     * in payload.
     */
    84                      - Array(4) with 4 element
      64                    - Text(4) "MAC0"
         4D 41 43 30
      A1                    - Protected header - Map(1) with one element
        01 05               - Identifies algorithm: HMAC with SHA-256
      40                    - External_aad: empty byte stream
      59 01 12              - Payload: 274 long byte stream
                            - 3 bytes is enough to encode 256 - 65535 long byte
                            - stream
           A7               - Map(7) with 7 elements
             3A 00 01 24 FF - Negative(75008) Challenge
             58 20          - Challenge, 32 bytes placeholder
                  00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
                  00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
             3A 00 01 24 FA - Negative(75003) Implementation-ID
             58 20          - Implementation id, 32 bytes placeholder
                  00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
                  00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
             3A 00 01 25 00 - Negative(75009) Instance-ID
             58 21          - Instance ID, 32 bytes placeholder
                  01        - First byte is a constant 0x01
                  00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
                  00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
             3A 00 01 24 FB - Negative(75004) Boot seed
             58 20          - Boot seed, 32 bytes placeholder
                  00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
                  00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
             3A 00 01 24 F8  - Negative(75001) Client-ID
             20              - Signed(-1)
             3A 00 01 24 F9  - Negative(75002) Security lifecycle
             19 30 00        - Unsigned(0x3000)
             3A 00 01 24 FD  - Negative(75006) SW_components
               81            - Array(1) with 1 element: S - NS signed together
                 A5          - Map(5) with 5 elements
                   01        - Unsigned(1) Measurement type
                   68        - Text(8) "NSPE+SPE"
                     4E 53 50 45 2B 53 50 45
                   04        - Unsigned(4) Version
                   65        - Text(5) "0.0.0"
                     30 2E 30 2E 30
                   02      - Unsigned(2) Measurement value
                   58 20   - Bytes(32)
                        00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
                        00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
                   06      - Unsigned(6) Measurement description
                   66      - Text(6) "SHA256"
                     53 48 41 32 35 36
                   05      - Unsigned(5) Signer-ID
                   58 20   - Bytes(32) 32 bytes placeholder
                        00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
                        00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00

****************************************
Creation of HMAC tag authenticated token
****************************************
 - Get symmetric key from HW layer and register to Crypto service.
 - Copy the ``template_iat_token`` to caller provided buffer ``token_buf``.
 - Populates ``token_buf`` with dynamic fields at the right offset and update
   the fields which defines the size of the subsequent data (array, map, byte
   stream).
 - Initialise HMAC operation with calling psa_mac_sign_setup(..).
 - Computation of HMAC tag happens in two step:

    - First call psa_mac_update(..) with the constant ``COSE_Mac0_first_part``
      buffer.
    - Afterwards call psa_mac_update(..) with actual payload from the right
      offset and size from ``token_buf``.
 - Finalise HMAC operation with calling psa_mac_sign_finish(..).
 - Update the HMAC tag placeholder in ``token_buf``, with the computed value.
 - Returns to caller and updating the ``token_size`` parameter.

************
Verification
************
The HMAC authentication tag must be verified according to
`COSE chapter 6.3 <https://tools.ietf.org/html/rfc8152#section-6.3>`__

The HMAC computation and verification feature can be added to the
`t_cose <https://git.trustedfirmware.org/trusted-firmware-m.git/tree/lib/ext/t_cose/src>`__
library, but for token creation it cannot be used to be compliance with static
token creation approach and achieve minimum code size. However it is
recommended to use the extended library for token verification.

--------------

*Copyright (c) 2020, Arm Limited. All rights reserved.*
