Runtime Security Subsystem (RSS)
================================

Introduction
------------

Runtime Security Subsystem (RSS) is an Arm subsystem that provides a reference
implementation of the HES Host in the
`Arm Confidential Compute Architecture (CCA) <https://www.arm.com/architecture/security-features/arm-confidential-compute-architecture>`_.
It is designed to be integrated into A-profile compute subsystems that implement
Arm CCA, where it serves as the Root of Trust.

RSS initially boots from immutable code (BL1_1) in its internal ROM, before
jumping to BL1_2, which is provisioned and hash-locked in RSS OTP. The updatable
MCUBoot BL2 boot stage is loaded from host system flash into RSS SRAM, where it
is authenticated. BL2 loads and authenticates the TF-M runtime into RSS SRAM
from host flash. BL2 is also responsible for loading initial boot code into
other subsystems within the host.

The RSS platform port supports the TF-M Crypto, TF-M Initial Attestation,
Measured Boot and TF-M Platform services along with the corresponding
regression tests. It supports the IPC model in multi-core topology with
Isolation Level 1 and 2.

Building TF-M
-------------

Follow the instructions in :doc:`Build instructions </building/tfm_build_instruction>`.
Build TF-M with platform name: `arm/rss/<rss platform name>`

For example for building RSS for Total Compute platforms:
``-DTFM_PLATFORM=arm/rss/tc``

Signing host images
-------------------

RSS BL2 can load boot images into other subsystems within the host system. It
expects images to be signed, with the signatures attached to the images in the
MCUBoot metadata format.

The `imgtool Python package <https://pypi.org/project/imgtool/>`_ can be used to
sign images in the required format. To sign a host image using the development
key distributed with TF-M, use the following command::

    imgtool sign \
        -k <TF-M base directory>/bl2/ext/mcuboot/root-RSA-3072.pem \
        --public-key-format full \
        --max-align 8 \
        --align 1 \
        -v "0.0.1" \
        -s 1 \
        -H 0x1000 \
        --pad-header \
        -S 0x80000 \
        --pad \
        --boot-record "HOST" \
        -L <load address> \
        <binary infile> \
        <signed binary outfile>

The ``load address`` is the logical address in the RSS memory map to which BL2
will load the image. RSS FW expects the first host image to be loaded to address
``0x70000000`` (the beginning of the RSS ATU host access region), and each
subsequent host image to be loaded at an offset of ``0x100000`` from the
previous image. The RSS ATU should be configured to map these logical addresses
to the physical addresses in the host system that the images need to be loaded
to.

For more information on the ``imgtool`` parameters, see the MCUBoot
`imgtool documentation <https://docs.mcuboot.com/imgtool.html>`_.

.. warning::

    The TF-M development key must never be used in production. To generate a
    production key, follow the imgtool documentation.

Running the code
----------------

To run the built images, they need to be concatenated into binaries that can be
placed in ROM and flash. To do this, navigate to the TF-M build directory and
run the following ``srec_cat`` commands::

    srec_cat \
        bl1_1.bin -Binary -offset 0x0 \
        bl1_provisioning_bundle.bin -Binary -offset 0xE000 \
        -o rom.bin -Binary

    srec_cat \
        bl2_signed.bin -Binary -offset 0x0 \
        bl2_signed.bin -Binary -offset 0x20000 \
        tfm_s_ns_signed.bin -Binary -offset 0x40000 \
        tfm_s_ns_signed.bin -Binary -offset 0x140000 \
        <Host AP BL1 image> -Binary -offset 0x240000 \
        <SCP BL1 image> -Binary -offset 0x2C0000 \
        <Host AP BL1 image>  -Binary -offset 0x340000 \
        <SCP BL1 image> -Binary -offset 0x3C0000 \
        -o flash.bin -Binary

For development purposes, the OTP image is included as a provisioning bundle in
the ROM image and provisioned into OTP by BL1_1. The flash image should include
the signed host images from the previous section. For each boot image, there is
a primary and secondary image; if these are different then BL2 will load the one
with the higher version number.

The ROM binary should be placed in RSS ROM at ``0x11000000`` and the flash
binary should be placed at ``0x31000000``.

RSS provisioning
----------------

The LifeCycle Manager controls access to the RSS OTP, and includes a
state-machine that controls Lifecycle-state transitions. The LCM is derived from
the OTP management and state machine components of the CryptoCell-3XX series
accelerators, and will be familiar to those who have worked with them.

When the chip hasn't been provisioned, the OTP is blank, which means the LCM is
in "Virgin" Test/Production mode "TP mode" state. The first step for
provisioning must be to set the LCM to either test-chip mode "TCI" or
production-chip mode "PCI". In TCI mode the RTL key is masked to avoid
disclosure, several OTP fields are changed from write-only to read-write, to aid
in debugging, and debugging is not limited in secure provisioning mode.

Once the TP mode has been set, the chip is then is Chip Manufacturer
provisioning state "CM". This mode is intended for the provisioning of the HUK,
GUK, CM provisioning key, CM code-encryption key, the root-of-trust public key
and the CM config. To provision these fields, The firmware must first receive a
provisioning bundle via a side-band channel (UART or debug interface). This
bundle either contains just the keys, or more usually the keys and also
provisioning code. The chip must then enter secure provisioning mode by setting
the SP_ENABLE register. This causes a reset (but does not clear the RSS SRAMs),
and allows access to the RTL key by exporting it to the KMU. The RSS must then
decrypt and authenticate the bundle using the RTL key. Under TCI mode the RTL
key is zeroed, so encryption and signing must use a zeroed key. Once the CM
provisioning bundle has been unpacked, run if it contains code, and the CM
values have been set. The RSS must be cold-reset.

After the cold reset, the RSS will then be in Device Manufacturer provisioning
state "DM". This state is designed to provision the DM provisioning key, the DM
code-encryption key and the DM config. The procedure follows the same steps as
the CM provisioning flow, with the exception that the bundle will now be
encrypted and signed using the CM provisioning key. Once the provisioning bundle
has been unpacked/run, the RSS must be cold-reset.

After the cold reset, the device will now be in Secure Enable "SE" mode. Debug
may be limited based on the hardware DCU mask for SE state. Provisioning will
not be run on boot.

RSS key management
------------------

The RSS RSS has a set of hardware components that act together to prevent
hardware protected keys being disclosed to compromised software. This chain
involves the LifeCycle Manager "LCM", the Key Management Unit "KMU", and the
cryptographic accelerator in the integration layer of the RSS (which in
reference RSS builds is a CryptoCell-3XX series accelerator).

Hardware protected keys (henceforth "Hardware Keys") are stored in the LCM, in
protected keyslots. On production-mode "PCI" chips these slots are write-only.
They are protected during provisioning from disclosure by Secure Provisioning
"SP" mode disabling debug, and the encryption with either the RTL key or the CM
provisioning key. On boot, the LCM checks the integrity of the stored hardware
keys by comparing the amount of zeroes with a stored zero-count, which because
of the property of the OTP that does not allow 1-bits to the set to 0-bits
allows detection of any changes in the keys. If the check succeeds it exports
the keys to the KMU over a private memory bus (one that is not accessible
programs running on the RSS' CPU or other controllers on the main bus such as
the DMA).

The KMU has between 2 and 32 hardware keyslots, which are 256 bit (32 byte) in
size. Between 0 and 8 of these are hardware keyslots, and correspond to the
hardware keyslots in the LCM. These slots are filled by the key export from the
LCM, and have their permissions preconfigured so they are not readable or
writable by software. Software KMU keyslots (keyslots that are not defined in
hardware as hardware keyslots) can be read and written, and then subsequently
locked to prevent reading and writing, so that they behave like hardware
keyslots. This allows trusted immutable firmware to set up keys for less-trusted
later stage code, which can be used but cannot be read. KMU keyslots can be
exported over another private bus to the cryptographic accelerator. Hardware
keyslots can be invalidated, making them unusable until a hard reset.

The cryptographic accelerator receives the key into a write-only key register,
and then can use it to perform cryptographic operations. For the CryptoCell-3XX
series, this is limited to AES. As with the previous stages, software cannot
retrieve the key, only use it. Note that currently this can only be used with
the cc3xx_rom_lib driver, not the cryptocell-312-runtime driver, as the latter
requires modification. Note that this path is the only way to use hardware
protected keys on the RSS, they cannot be used by software cryptographic
libraries that require key material to be accessible by software.

The RSS uses this functionality to allow key derivation (based on NIST SP800-108
with an RSA-based PRF that can utilise the hardware keys as described above)
from the HUK and GUK. This allows the derivation of the CCA platform attestation
key / delegated attestation root key without allowing access to the GUK
directly. As a further security measure, these keys are derived by ROM/OTP code,
and the HUK and GUK are then invalidated so they cannot be used by the runtime
firmware and BL2.

--------------

*Copyright (c) 2022, Arm Limited. All rights reserved.*
