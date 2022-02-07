######################
BL1 ROM/OTP bootloader
######################

:Author: Raef Coles
:Organization: Arm Limited
:Contact: raef.coles@arm.com

**********
Motivation
**********
Most devices require some initial boot code in ROM, in order to configure the
platform to access a second stage bootloader stored in flash. TF-M provides a
reference second-stage bootloader which implements the secure boot functionality
needed to provide a secure chain of trust. TF-M integration will be made easier
by providing a reference first-stage bootloader, either by allowing it to be
directly used or by providing a template for features needed/recommended by a
first-stage bootloader.

Further, it is an opportunity to integrate some more advanced features than
might be available in other BL1 bootloaders. A particular issue in TF-M
currently is that BL2 cannot be upgraded over the air, which means that any
security or correctness issues in that bootloader cannot be addressed in the
field. Because BL2 contains large amounts of software cryptographic code and
advanced image loading logic, this is not an unlikely scenario. A further
advanced feature that can be integrated is Post-quantum cryptography, which can
be used to prevent security issues in devices with longer lifespans.

*******************
Technical challenge
*******************

Because ROM code cannot be changed after manufacturing, it is very important
that the code is correct and free of bugs and security flaws. The best way to
accomplish this is via testing, static analysis, and crucially by keeping the
amount of code running in ROM to an absolute minimum. This requires careful
analysis of which features are required in BL1, and programming to to be kept
both minimal and clean.

Because software cryptography requires large amounts of code, it is advantageous
to use a hardware cryptographic accelerator in ROM code. However, it is also
important that any drivers for accelerators are minimal and tailored to the
requirements. Notably, in TF-M the CryptoCell-312 runtime driver is ~50
kilobytes of code, which is unacceptable in ROM.

Because simplicity is required, current image signing formats may not be
acceptable. If new image formats are required, image signing tools will also be
necessary.

**************
Design concept
**************

In order to minimize the amount of code in ROM, and avoid the large costs
involved if code in ROM has bugs, BL1 is split into two stages. The first stage
(BL1_1) is in ROM, and the second stage (BL1_2) is stored in OTP. The OTP
bootloader is immutable, but crucially if errors exist in the code they can be
fixed at factory provisioning time, which makes fixes far less costly. Because
OTP bits cannot be erased once programmed, making the OTP bootloader immutable
is very easy. A hash of the bootloader can be stored in OTP, and the bootloader
can be verified against the hash. BL1_2 can either be copied into RAM, or
executed in place from OTP if the OTP implementation supports this.

To make BL2 upgradeable, asymmetric cryptography must be included. Because of
the code-size limitations, this is provided by a cryptographic accelerator, with
a minimal driver. For the CryptoCell-312, a new ROM-specific driver has been
written. The asymmetric cryptography uses keys stored in OTP. Because the
verification of BL2 is done by BL1_2, it's possible to have more complexity in
the cryptographic code. Unlike Bl2, only very basic image upgrading is
supported. BL1_2 has two slots, which will be loaded in order, unless a previous
upgrade failed (The exact mechanism for detecting failure has not yet been
determined).

Because of limitations in the CryptoCell-312, RSA and ECC require algorithms
implemented in software, which imposes significant code complexity. Due to this,
and as a further benefit to using the reference BL1, a post-quantum signature
scheme is used. Leighton-Michaeli signatures (LMS), as per
`NIST SP800-208, <https://nvlpubs.nist.gov/nistpubs/SpecialPublications/NIST.SP.800-208.pdf>`_
uses SHA256 as a primitive (which is provided by CryptoCell-312). LMS is a
relatively simple asymmetric signature scheme, and is therefore acceptable to be
included in the OTP code. LMS is currently in progress of being merged into
MbedTLS, until then BL2 is not upgradeable and is hash-locked.

Because this is a generic BL1, a HAL is required in order to make these
functions work with cryptographic accelerators on other platforms.

BL1_2 is in OTP, which requires large amounts of chip area. Because of this, the
code size of BL1_2 must also be minimized. In order to allow this, BL1_2 reuses
some code from BL1_1 via the code-sharing interface. If a bug is discovered in
the BL1_1 code that is used by BL1_2, a future BL1_2 image can be created that
includes a working version of that code.

BL1 contains countermeasures against both fault injection and differential power
analysis, similar to BL2.

BL1 creates boot measurements in the same way as BL2, which can then be
expressed in the attestation token.

*********
Boot Flow
*********

1) BL1_1 begins executing in place from ROM
2) BL1_1 copies BL1_2 from OTP into RAM
3) BL1_1 verifies BL1_2 against the hash stored in OTP
4) BL1_1 jumps to BL1_2
5) BL1_2 copies the primary BL2 image from flash into RAM
6) BL1_2 verifies the BL2 image, either against a hash or a LMS signature
7) If verification fails, BL1_2 repeats 5 and 6 with the secondary BL2 image
8) BL1_2 jumps to BL2

**************************
Using BL1 on new platforms
**************************

New platforms must define the following macros in their ``region_defs.h``:

* ``BL1_1_HEAP_SIZE``
* ``BL1_1_STACK_SIZE``
* ``BL1_2_HEAP_SIZE``
* ``BL1_2_STACK_SIZE``
* ``BL1_1_CODE_START``
* ``BL1_1_CODE_LIMIT``
* ``BL1_1_CODE_SIZE``
* ``BL1_2_CODE_START``
* ``BL1_2_CODE_LIMIT``
* ``BL1_2_CODE_SIZE``
* ``PROVISIONING_DATA_START``
* ``PROVISIONING_DATA_LIMIT``
* ``PROVISIONING_DATA_SIZE``

The ``PROVISIONING_DATA_*`` defines are required as the provisioning bundle
needs to contain the entire BL1_2 image, usually >= 8KiB in size, which is too
large to be placed in the static data area as is done for all other dummy
provisioning data. On development platforms with reprogrammable ROM, this is
often placed in unused ROM. On production platforms, this should be located in
RAM and then filled with provisioning data.

The platform must also implement the HAL functions defined in the following
headers:

* ``bl1/bl1_1/shared_lib/interface/trng.h``
* ``bl1/bl1_1/shared_lib/interface/crypto.h``
* ``bl1/bl1_1/shared_lib/interface/otp.h``

If the platform integrates a CryptoCell-312, then it can reuse the existing
implementation.

***********
BL1 Testing
***********

Because of the correctness requirement for BL1 ROM code, new tests have been
written to test both the HAL implementation, and the integration of those
functions for verifying images. These tests are stored in the ``tf-m-tests``
repository, under the ``test/bl1/`` directory, and further subdivided into BL1_1
and BL1_2 tests.

--------------

*Copyright (c) 2022, Arm Limited. All rights reserved.*
