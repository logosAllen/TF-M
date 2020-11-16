#################################################
Physical attack mitigation in Trusted Firmware-M
#################################################

:Authors: Tamas Ban
:Organization: Arm Limited
:Contact: tamas.ban@arm.com
:Status: Draft

***********************
Terms and abbreviations
***********************
This document uses the following terms and abbreviations.

.. table:: term table
   :widths: auto

   ================== ==================================
    **Term**          **Meaning**
   ================== ==================================
   FIH                Fault Injection Hardening
   IDAU               Implementation Defined Attribution Unit
   MPC                Memory Protection Controller
   MPU                Memory Protection Unit
   PPC                Peripheral Protection Controller
   PSA                Platform Security Architecture
   RoT                Root of Trust
   SAU                Security Attribution Unit
   SPM                Secure Partition Manager
   TF-M               Trusted Firmware-M
   ================== ==================================

************
Requirements
************
PSA Certified Level 3 Lightweight Protection Profile [1]_ requires protection
against physical attacks. This includes protection against manipulation of the
hardware and any data, undetected manipulation of memory contents, physical
probing on the chip's surface. The RoT detects or prevents its operation outside
the normal operating conditions (such as voltage, clock frequency, temperature,
or external energy fields) where reliability and secure operation has not been
proven or tested.

.. note::

   Mitigation against certain level of physical attacks is a mandatory
   requirement for PSA Level 3 certification . The "TF-M capabilities against
   physical attacks" discussed below doesn't provide mitigation against all the
   physical attacks considered in scope for PSA L3 certification. Please check
   the Protection Profile document for an exhaustive list of requirements.

****************
Physical attacks
****************
The goal of physical attacks is to alter the expected behavior of a circuit.
This can be achieved by changing the device's normal operating conditions to
untested operating conditions. As a result a hazard might be triggered on the
circuit level, whose impact is unpredictable in advance but its effect can be
observed. With frequent attempts, a weak point of the system could be identified
and the attacker could gain access to the entire device. There is a wide variety
of physical attacks, the following is not a comprehensive list rather just give
a taste of the possibilities:

  - Inject a glitch into the device power supply or clock line.
  - Operate the device outside its temperature range: cool down or warm it up.
  - Shoot the chip with an electromagnetic field. Just close to a small coil to
    the chip surface, no physical contact or modification of the PCB (soldering)
    is necessary.
  - Point a laser beam on the chip surface. It could flip bits in memory or a
    register, but precise knowledge of chip layout and design is necessary.

The required equipment and cost of these attacks varies. But in general, we can
say that the first three of this list can easily be performed by anyone. There
are commercial products to perform such attacks. Furthermore, they are shipped
with a scripting environment, good documentation, and a lot of examples. In
general, there is a ton of videos, research paper and blogs about fault
injection attacks. As a result the threshold, that even non-proficient can
successfully perform such attack, gets lower over time.

*****************************************************************
Effects of physical attacks in hardware and in software execution
*****************************************************************
The change in the behavior of the hardware and software cannot be seen in
advance when performing a physical attack. On circuit-level they manifest
in bit faults. These bit faults can cause varied effects in the behavior of
the device microarchitecture:

  - Instruction decoding pipeline is flushed.
  - Altering instructions when decoding.
  - Altering data when fetching or storing.
  - Altering register content, and the program counter.
  - Flip bits in register or memory.

These phenomenons happen at random and cannot be observed directly but the
effect can be traced in software execution. On the software level the following
can happen:

  - A few instructions are skipped. This can lead to taking different branch
    than normal.
  - Corrupted CPU register or data fetch could alter the result of a comparison
    instruction. Or might function return value has changed.
  - Corrupted data store could alter the config of peripherals.
  - Very precise attacks with laser can flip bits in any register or might in
    memory.

This is a complex domain. Faults are not well-understood. Different fault models
exist but all of them target a specific aspect of fault injection. One of the
most common and probably the easily applicable fault model is the instruction
skip.

***********************************
Mitigation against physical attacks
***********************************
The applicability of these attacks highly depends on the device. Some
devices are more sensitive than others. Protection is possible at hardware and
software levels as well. On the hardware level, there are chip design principles
and system IPs that are resistant to fault injection attacks. These can make it
harder to perform a successful attack and as a result the chip might reset or
erase sensitive content. The device maker needs to consider what level of
physical attack is in scope and choose a SoC according to it. On top of
hardware-level protection, a secondary protection layer can be implemented in
software. This approach is known as "defence in depth". Neither hardware nor
software level protection is perfect because both can be bypassed. The
combination of them provides the maximum level of protection. However, even when
both are in place, it is not certain that they provide 100% protection against
physical attacks. The best of what is to achievable to harden the system to
increase the cost of a successful attack (in terms of time and equipment),
thereby making it non profitable to perform them.


Software countermeasures against physical attacks
=================================================
There are practical coding techniques which can be applied to harden software
against fault injection attacks. They significantly decrease the probability of
a successful attack:

  - Control flow monitor: To catch malicious modification of the expected
    control flow. When an important portion of a program is executed, a flow
    monitor counter is incremented. The program moves to the next stage only if
    the accumulated flow monitor counter is equal to an expected value.

  - Default failure: The return value variable should always contain a value
     indicating failure. Changing its value to success is done only under one
     protected flow (preferably protected by double checks).

  - Complex constant: It is hard to change a memory region or register to a
    pre-defined value, but usual boolean values (0 or 1) are easier to
    manipulate.

  - Redundant variables and condition checks: To make branch condition attack
    harder it is recommended to check the relevant condition twice (it is better
    to have a random delay between the two comparisons).

  - Random delay: Successful fault injection attacks requires very precise
    timing. Adding random delay to the code execution makes the timing of an
    attack much harder.

  - Loop integrity check: To avoid to skip critical loop iterations. It can
    weaken the cryptographic algorithms. After a loop has executed, check
    the loop counter whether it indeed has the expected value.

These techniques should be applied in a thoughtful way. If it is applied
everywhere then it can result in messy code that makes the maintenance harder.
Code must be analysed and sensitive parts and critical call path must be
identified. Furthermore, these techniques increasing the overall code size
which might an issue on the constrained devices.

Currently, compilers are not providing any support to implement these
countermeasures automatically. On the contrary, they can eliminate the
protection code during optimization. As a result, the C level protection does
not add any guarantee about the final behavior of the system. The effectiveness
of these protections highly depends on the actual compiler and the optimization
level. The compiled assembly code must be visually inspected and tested to make
sure that proper countermeasures are in-place and perform as expected.

There is no open-source library which implements these generic techniques. TF-M
project implements a portion of these techniques. It was first introduced and
tested in the MCUboot project (version 1.7.0) [2]_ which TF-M relies on. The
implementation of the different techniques was assigned to fault injection
protection profiles. Four profile (OFF, LOW, MEDIUM, HIGH) was introduced to fit
better to the device capability (memory size, TRNG availability) and to
protection requirements mandated by the device thread model. Fault injection
protection profile is configurable at compile-time, default value: OFF.


+--------------------------------+------------------+-------------------+
|        Countermeasure          |     Status       |      Profile      |
+--------------------------------+------------------+-------------------+
| Control flow monitor           | Implemented      | LOW               |
+--------------------------------+------------------+-------------------+
| Failure loop hardening         | Implemented      | LOW               |
+--------------------------------+------------------+-------------------+
| Complex constant               | Implemented      | MEDIUM            |
+--------------------------------+------------------+-------------------+
| Redundant variables and checks | Implemented      | MEDIUM            |
+--------------------------------+------------------+-------------------+
| Random delay                   | Implemented, but | HIGH              |
|                                | depends on HW    |                   |
|                                | capability       |                   |
+--------------------------------+------------------+-------------------+
| Loop integrity check           | Not implemented  | -                 |
+--------------------------------+------------------+-------------------+

******************************************
TF-M capabilities against physical attacks
******************************************
There are two important SW building blocks from the device security point of
view: secure bootloader and secure runtime firmware. Secure boot functionality
is provided by the MCUboot project and it has already implement countermeasures
against fault injection attacks [3]_. The current analysis focuses on
identifying the critical code in runtime secure firmware, which are important to
maintaining device integrity, and due to their importance they are good targets
for physical attacks. The setup of memory isolation hardware is SPM's
responsibility during the init phase. If this is missed or not done correctly
then it might be possible for non-secure code to access some secure memory area
or an external device can access to assets in the device through a debug port.
Therefore, hindering the setup of memory isolation hardware is an obvious
candidate for physical attacks. The init phase has a constant time execution
(like the previous boot-up state), therefore the timing of the attack is
simpler, compared to cases when secure and non-secure runtime firmware is
up-and-running for a while and IRQs make timing unpredictable. Therefore, the
analysis is focusing only on the secure firmware init phase.

****************************************************
Physical attack scenarios in runtime secure firmware
****************************************************

Attacker goal
=============
A malicious actor wants to disclose assets, which are stored in the device. This
can be sensitive data, credentials, crypto keys. These assets are protected from
non-secure code by memory isolation and stored in internal non-volatile memory.
If stored in external non-volatile memory then they are encrypted and the key is
only accessible by PSA RoT code.

How to access to the assets by physical attacks:

  - Reopen the debug port or hinder the closure of it then connect to the device
    with a debugger and dump memory.
  - Bypass secure boot to replace authentic firmware with a malicious image.
    Then arbitrary memory can be read.
  - Assuming that secure boot cannot be bypassed then an attacker can try to
    hinder the setup of the memory isolation hardware by SPM and manage to
    execute the non-secure image in secure state. If this is achieved then still
    an exploitable vulnerability is needed in the non-secure code which can be
    used to inject and execute arbitrary code to read the assets.
  - Device might contain unsigned binary blob next to the official firmware.
    This can be any data, not necessarily code. If an attacker manages to
    replace this data with arbitrary content (might a NOP slide leads to a
    malicious code) then he can try to manipulate the program counter to jump to
    this area before setting up the memory isolation.

Requirements on secure firmware
===============================
This is not a comprehensive list it is just focusing on some major capabilities
which are important from an asset protection point of view:

  - Secure firmware is authenticated by the immutable secure bootloader.
  - Secure firmware setting up memory isolation hardware before passing
    execution to non-secure code.
  - Its exposed interface (PSA APIs) are well tested, there is no place for
    injecting arbitrary code and execute it in secure state.

Assumptions on attacker capability
==================================

  - Has physical access to the device.
  - Not able to sign an arbitrary image, do not know the signing key.
  - Not able to access to the chip through debug port.
  - Not able to directly access the internal memory.
  - Able to access to external memory, read and might tamper it.
  - Able to load arbitrary candidate images for firmware upgrade.
  - Able to manage that bootloader tries to upgrade the arbitrary image from
    staging area.
  - Able to inject faults on hardware level (voltage or power glitch, EM pulse,
    etc.) to the system.
  - Precise timing of fault injection is possible once or a few times, but in
    general the more intervention is required to a successful attack the harder
    will be to succeed.
  - No knowledge of the layout of the die or the memory arrangement of the
    secure code, so precise attack against specific registers or memory
    addresses are out of scope.

Physical attacks against SPM
============================
The following analysis focusing on platforms which support the memory isolation
and create a secure and a non-secure processing environment within the SoC. Two
major areas were identified as a potential target for physical attacks:

  - Setting of memory isolation hardware.
  - Setting of the debug access.

Memory isolation settings
-------------------------
The following hardware components are responsible for memory isolation in a SoC,
which is based on SSE-200 subsystem. System integrators must examine the chip
specific memory isolation solution, identify the key components and harden the
configuration of those. This list just serves as an example here for easier
understanding:

  - IDAU: Implementation defined, it can be a static config or dynamic. Contains
    the default security access permissions of the memory map.
  - SAU: The main module in the CPU to determine the security settings of the
    memory.
  - MPC: External module from the CPU point of view. It protects the non
    security aware memories from unauthenticated access. Having a properly
    configured MPC significantly increases the security of the system.
  - PPC: External module from the CPU point of view. Protects the non security
    aware peripherals from unauthenticated access.
  - MPU: Protects memory from unprivileged access. ARoT code has only a
    restricted access in secure domain. It mitigates that a vulnerable or
    malicious ARoT partition can access to device assets.

SPM configures these modules during the init phase. It exposes a HAL API for
this purpose. The system integrator is responsible to implement these API on a
particular SoC and harden it against physical attacks.

.. code-block:: c

    enum tfm_plat_err_t tfm_spm_hal_init_isolation_hw(void);
    enum tfm_plat_err_t tfm_spm_hal_configure_default_isolation(
                 uint32_t partition_idx,
                 const struct tfm_spm_partition_platform_data_t *platform_data);
    enum tfm_plat_err_t tfm_spm_hal_setup_isolation_hw(void);

Debug access
------------
SPM configures debug access according to device lifecycle and accessible
debug certificates. In general, SPM locks down the debug port if the device is
in secure production state. SPM exposed a HAL API for this purpose. The system
integrator is responsible to implement this API on a particular SoC and
harden it against physical attacks:

.. code-block:: c

    enum tfm_plat_err_t tfm_spm_hal_init_debug(void);


Attack scenarios against SPM
----------------------------
The following list is a potential attack scenario to gain access from
external or from non-secure code to otherwise secure memory region:

  - Hinder the setting of security regions. Try to execute non-secure code as
    secure.
  - Manipulate the setting of secure regions, try to extend the non-secure
    regions to cover a memory area which otherwise is intended to be secure
    area.
  - Hinder the setting of secure MPU. In this case rough or vulnerable ARoT code
    has access to all memory.
  - Hinder the setting of execute-never flag in the MPU and try to manipulate
    the program counter to jump to otherwise data section. Arbitrary code can be
    copied to secure memory with a regular PSA API call: ``psa_hash_compute()``,
    then as a result of a soft reset malicious code can be still present in
    secure data region.
  - Manipulate debug access configuration try to keep debug port open.
  - Manipulate peripheral configuration to give access to non-secure code to a
    peripheral which otherwise intended to be secure.
  - Manipulate program counter to jump to a region where the attacker is capable
    to load arbitrary code.

Physical attacks against crypto
===============================
Since crypto operations are done by mbedTLS library or by a custom crypto
accelerator engine and its related software driver stack, the analysis of
physical attacks against crypto operations is out-of-scope for this document.
However, in general the same requirements is applicable for the crypto, to be
compliant with PSA Level 3 certification. That is, it must be resistant against
physical attacks. So crypto software and hardware must be hardened against
side-channel and physical attacks.

Software mitigation against physical attacks
============================================
A small library was added to TF-M code base which is intended to protect against
fault injection attacks. This is the same library which is used in MCUboot:

  ``lib/fih/``

Similar to MCUboot four profile is supported, it can be configured at build
time by setting(default is OFF):

  ``-DTFM_FIH_PROFILE=<OFF, LOW, MEDIUM, HIGH>``

How to use this library
-----------------------
A reference implementation is done on AN521 and Musca-B1 platforms. Musca-B1
supports all the four profile if ``CRYPTO_HW_ACCELERATOR`` is enabled. The
reference implementation:

  - Identify critical function call path which is mandatory for configuring
    memory isolation or debug access. Transfer them to ``fih_int`` functions
    with the usage of ``FIH_CALL`` and ``FIH_RET`` macros. These are providing
    the extra checking functionality (control flow monitor, redundant checks and
    variables, random delay, complex constant) according to the profile
    settings. More details about usage can be found here:
    ``tf-m/lib/fih/inc/fault_injection_hardening.h``

  .. code-block:: c

      main()->
            tfm_core_init()->
                            tfm_spm_hal_init_isolation_hw()->
                                                            sau_and_idau_cfg()
                                                            mpc_init_cfg()
                                                            ppc_init_cfg
      main()->
             tfm_spm_hal_init_debug()->
                                       init_debug()

  - Might make the important setting of peripheral config register redundant
    and verify them to match expectations before continue.

  - Implements an extra verification function which checks the critical hardware
    config before secure code switches to non-secure. Proposed API for this
    purpose:

    .. code-block:: c

        fih_int tfm_spm_hal_verify_isolation_hw(void);

    This function is intended to call just before the security state transition
    and responsible to check all critical hardware configuration. The goal is
    to catch if something is missed and act according to system policy. The
    introduction of one more checking point requires one more intervention with
    precise timing. The system integrator is responsible to implement this API
    on a particular SoC and harden it against physical attacks. Make sure that
    all platform dependent security feature is properly configured.

  - The most powerful mitigation technique is to add random delay to the code
    execution. This makes the timing of the attack much harder. However it
    requires an entropy source. It is recommended to use the ``HIGH`` profile
    when hardware support is available. On Musca-B1 this is achieved by calling
    ``mbedtls_ctr_drbg_random`` which is a deterministic random number generator
    but during its init phase it is seeded with real random number provided by
    a TRNG in the CryptoCell (CC312) subsystem. There is a porting API layer to
    fetch random numbers in FIH library:

    .. code-block:: c

        int fih_delay_init(void);
        unsigned char fih_delay_random_uchar(void);

    In the TF-M port the implementation relies on the PSA Crypto API. The
    entropy generation is initialized by the ``crypto_init()`` call and the
    ``psa_generate_random()`` is used to obtain a random number.

Impact on code size
-------------------
The addition of protection code against physical attacks increases the code
size. The actual increase depends on the selected profile and how many place
was the mitigation coded added. Measurements based on Musca-B1 with TF-M default
config comparing against TF-M-v1.2 release:

+-------------+-------------------+
|             | GNUARM-MinSizeRel |
+-------------+-------------------+
|  TF-Mv1.2   |  175420           |
+-------------+-------------------+
|  OFF        |  175548  (+128)   |
+-------------+-------------------+
|  LOW        |  175908  (+488)   |
+-------------+-------------------+
|  MEDIUM     |  177908 (+2488)   |
+-------------+-------------------+
|  HIGH       |  178444 (+3024)   |
+-------------+-------------------+

Attack experiment with SPM
==========================
The goal is to bypass the setting of memory isolation hardware with simulated
instruction skips in fast model execution (FVP_MPS2_AEMv8M) in order to execute
the regular non-secure test code in secure state. This is done by identifying
the configuration steps which must be bypassed to make this happen. The
instruction skip simulation is achieved by breakpoints and manual manipulation
of the program counter. The following steps are done on AN521 target, but this
can be different on another target:

  - Bypass the configuration of isolation HW in tf_spm_hal_isolation_hw(): SAU,
    MPC.
  - Bypass tfm_spm_hal_nvic_interrupt_enable: The state of the MPC is checked
    here whether is it initialized or not.
  - Bypass the setting of the PSP limit register. Otherwise, a stack overflow
    exception will happen. Because the secure PSP will be overwritten by the
    address of the non-secure stack and on this particular target the non-secure
    stack is on lower address than the value in the secure PSP_LIMIT register.
  - Avoid the clearing of the least significant bit in the non-secure entry
    point, where BLXNS/BXNS is jumping to non-secure code. Having the least
    significant bit cleared indicates to the hardware to switch security state.

The previous steps are enough to execute the non-secure Reset_Handler() in
secure state. Usually, RTOS is executing on the non-secure side. In order to
properly boot it up further steps are needed:

  - Set the S_VTOR system register to point the address of the NS Vector table.
    Code is executed in secure state therefore when an IRQ hit then the handler
    address is fetched from the table pointed by S_VTOR register. RTOS usually
    do an SVC call at start-up. If S_VTOR is not modified then SPM's SVC handler
    will be executed.
  - TBC: RTX osKernelStart still failing.

The bottom line is that in order to execute the regular non-secure code in
secure state the attacker need to interfere with the execution flow at many
places. Successful attack can be made even harder by adding the described
mitigation techniques and some random delays.


*********
Reference
*********

.. [1] `PSA Certified Level 3 Lightweight Protection Profile <https://www.psacertified.org/app/uploads/2020/11/JSADEN009-PSA_Certified_Level_3_LW_PP-1.0-ALP02.pdf>`_

.. [2] `MCUboot project <https://github.com/mcu-tools/mcuboot/blob/master/boot/bootutil/include/bootutil/fault_injection_hardening.h>`_

.. [3] `MCUboot fault injection mitigation <https://www.trustedfirmware.org/docs/TF-M_fault_injection_mitigation.pdf>`_
