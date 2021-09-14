#######################
Floating-Point Support
#######################

:Authors: Feder Liang
:Organization: Arm Limited
:Contact: feder.liang@arm.com


***********
Background
***********
Floating-point unit (FPU), is the hardware unit integrated in the processor
which can be used to accelerate the calculations of floating-point numbers.
The Arm architecture provides high-performance and high-efficiency hardware
support for floating-point operations in half-, single-, and double-precision
arithmetic.
Arm floating-point technology is fully IEEE-754 compliant with full software
library support.
FPU is optional in several Cortex-M processors.
This document describes the guidelines for floating-point support and necessary
security analysis in a system with TF-M inside, based on Armv8-M mainline
architecture [1]_ and later.

Registers
============
The FPU adds several registers to the processor.

* Coprocessor power control register (CPPWR)

  This register is used for coprocessor power management purposes.

  The SUS11, SU11, SUS10, and SU10 bits in the CPPWR register are allocated to
  the FPU.

  The State Unknown (SU<n>)bit, if set to 1, allows the coprocessor to be
  completely powered down when it is disabled by the Coprocessor Access Control
  Register (CPACR) register. If the SU<n> bit is set to 0 (default), then the
  coprocessor is not allowed to completely power down.
  The State Unknown Secure (SUS) bit indicates whether the corresponding SU<n>
  bit is secure access only (when the SUS is set to 1) or whether it is
  accessible from both the secure and non-secure worlds.

* Coprocessor Access Control Register (CPACR)

  This register is in system control block (SCB) which can be used to enable
  FPU by specifying the access privilege of CP10 and CP11.

* Non-secure Access Control Register (NSACR)

  This register in the SCB allows to define whether can be accessed from the
  non-secure state for each coprocessor.

  By default, the access control bits for CP10 and CP11 are zero after reset,
  which means the FPU is secure access only. To enable the FPU can be used by
  non-secure software, secure software needs to set both the CP10 and the CP11
  to 1.

* FP register bank

  Contains 32 single-precision extension registers. These can be accessed as 32
  single precision data registers or used in pairs as 16 double precision
  registers, depends on the FPU architecture on target.

  With the requirements outlined by the Procedure Call Standard for the ARM
  Architecture (AAPCS) [2]_, S0-S15 are caller saved register and S16-S31 are
  callee saved register.
  Caller function must save the contents of S0-S15 registers before calling
  callee function, because these registers can be changed by the function call.
  If callee function needs to use more than 16 registers for its calculations,
  it must save the contents of S16-S31 registers and then restore these
  registers from the stack before returning to caller function.

  .. note::
    FPU architecture on some processor only support 32 single-precision
    extension registers, check processor hardware manual first.

* Floating-point Status and Control Register (FPSCR)

  Special register holds the result flags and sticky status flags for
  arithmetical operations, as well as bit fields to control the behavior of the
  FPU.

* Floating-point context control register (FPCCR)

  This register allows the exception handling behavior to be controlled, and
  other behavior and feature including lazy stacking and the security settings
  for handling the floating-point context. In addition, this register allows
  access to some of the control information.

* Floating-point context address register (FPCAR)

  The FPCAR register is part of the lazy stacking mechanism. It holds the
  address of the allocated space for the FPU registers in the stack frame so
  that the lazy stacking mechanism knows where to push the FPU registers to
  if required to do so.

* Floating-point default status control register (FPDSCR)

  Holds the default values for the floating-point status control data that the
  processor assigns to FPSCR when it creates a new floating-point context.

* MVFR0,1,2

  Describes the features provided by the floating-point extension. Read-only
  registers to allow software to determine what instruction features are
  supported.


FP context in Exceptions
========================

During exception entry, if the FPU has been used, the processor is required to
automatically save FP context on the stack, in addition to state context and
additional state context, which are already saved in an existing Cortex-M stack
frame. If the FPU has not been used, only the state context and additional
state context are saved.

  * State context: R0-R3, R12, LR(R14), Return Address, xPSR

  * Additional state context: Integrity signature, Reserved word, R4-R11.

  * FP context: S0-S15, FPSCR, Reserved word.

  * Additional FP context: S16-S31.

During exception return, all these registers stacked are restored from the
stack automatically by hardware.


Lazy Stacking
=============

Lazy stacking is a feature for reducing interrupt latency.

When an application has previously used the FPU, if an exception occurs, the
processor reserves extra space in the stack frame for the FP context. However,
the actual stacking of these registers does not take place.

If the exception handler does not use the FPU, the unstacking of the FP
registers is ignored. If the exception handler uses the FPU, the processor is
stalled when the first floating-point instruction takes place, while the FP
context, are pushed to the stack.

By utilizing lazy stacking feature, exceptions that do not use FPU services
more quickly.


ABI Options for FP
==================
Application Binary Interface (ABI) [3]_ arrangements are used to specify how
the parameters and the results of the floating point calculations are
transferred across function boundaries.

Normally, there are three ABI options provided by toolchain for floating-point
processing.

* Software option

  The compiler uses software library functions for floating-point operations,
  and software floating-point linkage. Integer registers are used to save and
  passing floating-point numbers.

* Hybrid option

  The compiler generates hardware floating-point instructions, but it still
  uses the software floating-point calling conventions via integer registers.

* Hardware option

  The compiler generates hardware floating-point instructions and hardware
  floating-point linkage. Floating-point arguments are saved and passed by
  FP data registers directly.

Combination of options for compilers and linkers lsited below are related items
for FPU support.

FPU support options for compilers:

+-----------------------------+-----------------+--------------+--------------+
| Option                      |  Armclang [4]_  |    GNU [5]_  |    IAR [6]_  |
+=============================+=================+==============+==============+
| Specify target processor    | -mcpu(armclang) |     -mcpu    |              |
|                             |                 |              |              |
|                             | --cpu(armasm)   |              |              |
+-----------------------------+-----------------+--------------+--------------+
| Specify target architecture | -march(armclang)|    -march    |              |
|                             |                 |              |              |
|                             | --cpu(armasm)   |              |              |
+-----------------------------+-----------------+--------------+--------------+
| Specify FP architecture     | -mfpu(armclang) |     -mfpu    |              |
|                             |                 |              |              |
|                             | --fpu(armasm)   |              |              |
+-----------------------------+-----------------+--------------+--------------+
| Specify FP linkage (ABI)    | -mfloat-abi     |  -mfloat-abi |              |
|                             | (armclang)      |              |              |
|                             |                 |              |              |
|                             | --apcs(armasm)  |              |              |
+-----------------------------+-----------------+--------------+--------------+

FPU support options for linkers:

+-----------------------------+----------------+---------------+--------------+
| Option                      |    Armclang    |      GNU      |      IAR     |
+=============================+================+===============+==============+
| Specify FP architecture     |     --fpu      |     -mfpu     |              |
+-----------------------------+----------------+---------------+--------------+

.. note::
  * FP linkage (ABI) must be specified.
  * FP architecture option overrides the default FPU option implied by the
    target architecture.
  * If specify FP linkage (ABI) as soft, then specifying the -mfpu option does
    not have an effect.
  * Compiler option and linker options should be consistent for FPU
    architecture.


************
Design Goal
************
This design document focuses on hybrid and hardware ABI options. The reason is
for software ABI option, FP data is stored in integer register bank which are
already saved and restored in SPM (Secure Partition Manager) scheduler during
context switching.

For system with TrustZone support, if secure software uses FPU, these FP
registers might contains secure information. 

These secure FP data consists:

  * FP data registers and Floating-point Status and Control Register (FPSCR).

    For FP data registers and FPSCR are not banked with security states, those
    registers should be protectd in secure system.

  * Floating-point context address register (FPCAR) when lazy stacking enabled
    for isolation level 2 and 3.

    Although this register is banked between security states, but for isolation
    level 2 and 3, this register still needs to be protected to prevent current
    thread’s FP context being viewed and tampered by other threads.

The desgin objective is to protect secure FP data before secure state changes,
depends on isolation level. 

  * For isolation level 1:

    * Protect FP data in secure side before switch to non-secure side, and
      avoid FP data being destroyed by other thread.

  * For isolation level 2:

    * Protect FP data in secure side before switch to non-secure side.

    * Protect FP data in PRot [7]_ partition before switch to ARot [7]_
      partition.

  * For isolation level 3:

    * Protect FP data in secure side before switch to non-secure side.

    * Protect FP data in PRot partition before switch to ARot partition.

    * Protect FP data in ARot partition before switch to other ARot partition.

In addition, the objective is also including: 

  * Protect FP data in secure thread during non-secure exception entry.

  * Protect FP data in secure exception during secure exception return to
    non-secure thread.


****************
Design Overview
****************
This design explains how to enable FP support on system with TF-M, and how to
avoid secure FP data leakage.

This design is based on Inter-Process Communication (IPC) mode, not applicable
for library mode.

For SPM currently doesn't support exception premption in handler mode, this
design is not applicable for FLIH and SLIH at this time.

Secure partitions provide secure services which can be accessed from other
partitions or from non-secure side via the interface (SVC exception) of PSA
Secure IPC framework which is implemented in SPM. Please reference to TF-M
Inter-Process Communication [8]_ for more information.

Recommended Guidelines
======================
From security view, there are several recommended guidelines for FP support in
TF-M. These guidelines are fundamental infrastructure for protecting secure FP
data.

* Treat floating-point registers as secure

  If the oprion of Treat floating-point registers as secure in FPCCR register
  is set as 1 (FPCCR.TS = 1) and the background state is secure state, when the
  exception is taken, the processor either stacks both the S0-S15, FPSCR and
  additional S16-S31 when lazy stacking disabled, or reserves space on the
  stack for both the S0-S15, FPSCR and additional S16-S31 when lazy stacking
  enabled.

* Clear floating-point caller saved registers on exception return from non
  -secure state

  When option of Clear floating-point caller saved registers on exception
  return from non-secure state in FPCCR register is set as 1 (FPCCR.CLRONRET
  = 1), together with previous treat floating-point registers as secure option,
  protect FP data in secure exception during exception return to non-secure
  thread.

* Non-secure exceptions are de-prioritized

  The Secure exceptions prioritization is controlled by a programmable bit in
  the AIRCR register called PRIS (Prioritize Secure exception). when this bit
  is set as 1. Non-secure exception priority level is placed in the lower half
  of priority range of secure exception.
  Secure exception cannot be interrupted by non-secure exceptions. Also, there
  is no tail chaining between the secure and non-secure exception handlers.

* All PSA call in TF-M is Supervisor call (SVC)

  SVC priority is set as zero, the highest in exceptions except fault
  exceptions, to guarantee SVC handler cannot be interrupted by other
  non-faults exceptions.

* SPM does not use FPU, but partitions may use FPU

  No side effect caused by Secure Partition Manager (SPM) itself.


Enable / disable FPU
====================
This is the digram about enabling FPU. Several registers are used to control
FPU.
    +------------+
    |            |
    | Non-Secure |_______/_______/_____
    |            |   CPACR_NS  NSACR  |
    +------------+                    |           +--------+
                                      |           |        |
    +------------+                    |_____/ ____|  FPU   |
    |            |                    |   CPPWR   |        |
    |   Secure   |___________/________|           +--------+
    |            |        CPACR_S
    +------------+

  * Coprocessor Access Control Register (CPACR)

    Enable FPU by setting the CP11 and CP10 bit fields in Coprocessor Access
    Control Register.

  * Coprocessor Power Control Register (CPPWR)

    This register is used for power management purposes of coprocessor.

  * Non-secure Access Control Register (NSACR)

    Secure software controls whether non-secure software is allowed to access
    FPU.

For a system with TF-M inside, user may use FPU on secure side only, or
non-secure side only, or both secure and non-secure sides. Depends on FPU usage
in secure and non-seucre side, software needs to configure different registers:

+-----------------------------+-----------------+--------------+--------------+
|          FPU Usage          |                                               |
+--------------+--------------+                        Note                   +
|  Non-Secure  |    Secure    |                                               |
+==============+==============+=================+==============+==============+
|      Use     |     No       | Secure software: NSACR                        |
|              |              | Non-secure software: CPACR_NS                 |
+--------------+--------------+-----------------+--------------+--------------+
|       No     |     Use      | Secure software: CPPWR, CPACR_S               |
+--------------+--------------+-----------------+--------------+--------------+
|      Use     |     Use      | Secure software: NSACR, CPACR_S               |
|              |              | Non-secure software: CPACR_NS                 |
+--------------+--------------+-----------------+--------------+--------------+

  * Non-secure software uses FPU only

    First secure software needs to configure both CP10 and CP11 to 1 in NSCAR
    register, to allow non-secure software using FPU. 
    Also non-secure software configures both CP10 and CP11 to 1 in CPACR
    register to enable the FPU.

.. note::
    Special case should be noticed in TF-M, if only non-seucre side uses FPU
    and lazy stacking disabled, seucre software also needs to set CP10 and CP11
    to 1 in CPACR register to enable the FPU in secure side either. The reason
    is that for all PSA call in TF-M is Supervisor call (SVC), if FP context is
    active in non-secure side, during SVC exception entry in secure side, the
    processor needs to save FP context (belongs to non-secure side) to
    non-secure's stack. If FPU is not enabled in secure side, fault generates.

  * Secure software uses FPU only

    Secure software must configure CPPWR register to prevent non-secure world
    from modifying FPU's power control setting. 
    Also seucre software needs to set both CP10 and CP11 to 1 in CPACR register
    to enable the FPU.

  * Secure and non-secure software use FPU both

    Secure software configures CP10 and CP11 to 1 in NSCAR register to allow
    non-secure sofrware using FPU, then configures CP10 and CP11 to 1 in CPACR
    register to enable the FPU.
    Non-secure sofrware also configures CP10 and CP11 to 1 in CPACR register to
    enable the FPU.


Enable / disable lazy stacking
==============================

  Lazy stacking feature can be enabled/disabled by setting LSPEN bit[30] in
  floating-point context control register (FPCCR), this bit is not banked
  between security states. So this feature can be configured from secure side
  or non-secure side.


FP data protection
==================

When the processor starts up from reset, the processor executes in secure
privileged thread mode, then after secure software startup, non-secure starts.

After the who system has started up, security data and state transitions happen
when:

  * Secure code branches into the non-secure application code to start up the
    non-secure world. This is single-trip in TF-M.
 
  * A non-secure application calls a secure API and returns to the non-secure
    world when the API has executed its task.

  * A secure function calls a non-secure function and returns to the secure
    world when the function has executed its task.

  * A secure exception occurs during the execution of the non-secure thead. The
    state transition will occur for both the exception entry and the return.

  * A non-secure exception occurs during the execution of secure thread.
    The state transition will occur for both the exception entry and the return.

  * For isolation level 2 and 3, secure state transation inside SPM.

For isolation level 1, there are three scenarios for FP data protection:

  * Function call to or funtion return to non-secrue side

    Arm has introduced a range of C compiler support features called the
    Cortex-M Security Extension (CMSE). 
    With this feature, C compiler generates a code sequence which ensures that
    secure data inside the register banks, including secure FP data, except the
    return result, is erased before it is returned to the non-secure world.

  * Secure thread interrupted by non-secure exceptions

    Secure thread can be interrupted by non-secure exceptions, if secure thread
    uses FPU:
    
    With option of treat floating-point registers as secure (FPCCR.TS) is set
    as 1, all secure FP registers (S0-S31) are save and restored during
    non-secure exception.

  * Secure exception return to non-secure threads

    Non-secure thread can also be interrupted by secure exceptions, if FPU is
    used in secure exception:

    With option of treat floating-point registers as secure (FPCCR.TS) is set
    as 1, and option of clear floating-point caller saved registers on
    exception return from non-secure state (FPCCR.CLRONRET = 1), all secure FP
    registers (S0-S31) is cleared during secure exception.  

For isolation level 2 and 3, FP seucre data protection is implemented in SPM
scheduler.

  There are two scenarios since system behavior is different according lazy
  stacking status.

    * Lazy stacking disabled

      With the guideline that FP registers are treated as secure (FPCCR.TS =
      1), all FP context (FP data registers and FPSCR register) are saved to
      the stack automatically by hardware when PSA processing starts (SVC
      exception entry).

      Then these registers are invalidated by hardware immediately after
      stacking.
      Before context switching in SPM, all FP data is already well protected
      and invaliated by hardware.
  
      During SVC exception return, all FP data is restored by hardware as well.

      So there is no actions need in SPM for this scenario.

    * Lazy stacking enabled

      Secure FP data protection is achieved by SPM scheduler.

      During secure call from non-secure, if FP context is active in current
      secure thread, when PSA processing starts (SVC exception entry), several
      flags are set by the processor.

        * Hardware reserves extra space in the stack frame for the FP data
          registers and FPSCR. But FP context is still in registers, not in the
          stack frame. System marks lazy state preservation active flag as
          active, by setting FPCCR_S.LSPACT to 1, indicates lazy preservation
          of the floating-point state is active.

        * Bit[4] of the EXC_RETURN value, generated at the exception entry is
          set to 0 to indicate that the exception stack frame contains stack
          space for FP context, although the actual register contents is not
          present.

      SPM scheduler works inside the built in PendSV interrupt which is
      configured as the lowest priority in TF-M. SPM scheduler is in charge of
      secure thread context switching, also this is the timing for protectting
      FP data in secure thread.

        * First check Bit[4] of the EXC_RETURN value, to see whether current
          thread (swapped-out thread) had been using FPU before context
          switching, if FP is not used in current thread then continue context
          switching.

        * If FPU is used by current thread, then check status of lazy FP
        preservation active, if that state is active (FPCCR.LSPACT = 1), using
        one simple FP instruction (VMOV S0, S0), trigger processor to save FP
        data registers (S0-S31) and FPSCR to current thread's stack and
        invaliate them immediately to avoid information leakage to other
        thread.
        For isolation level 1, although ARot and PRot partitions are in same
        security zone, saving FP context is still necessary by using lazy
        stacking mechanism.

        * For isolation level 2 and 3, FP context address register (FPCAR) of
          current thread should also be cleared, to avoid FP context being
          viewed and snooped by other thread.
          For isolation level 1, no need to clear FPCAR register since all ARot
          and PRot partitions are in same security zone.

        * The context switching continues, new thread is swapped-in, all FP
          context is restored by hardware during SVC exception return.

In summary, for isolation level 1, FP secure data protection is done by CMSE
feature in compiler for function call to or function return from non-secure
side, and by correct register setting for exceptions with secure to non-secure
state transation. For isolation level 2 and 3, FP secure data protection is
achieved inside SPM scheduler.


Security analysis
=================
If lazy stacking enabled, faults may generate if current secure thread uses FP
but lazy stacking is not triggered in SPM scheduler:

  * HardFault may generate for isolation level 2, if PRot partition uses FPU,
    and lazy stacking is triggered in another ARot partition, for security
    violation reason.

  * HardFault may generate for isolation level 3, if ARot partition uses FPU,
    and lazy stacking is triggered in another ARot partition, same for
    security violation reason.

SPM scheduler in PendSV interrupt cannot be preempted by other secure
exceptions. With requirements described in Arm® Platform Security Architecture
Firmware Framework 1.0 [7]_, the secure partitions must use PSA Secure IPC
framework [8]_ for peripheral drivers. All interrupts from secure peripheral
drivers are managed by SPM, there is no risk for secure FP data leakage duering
peripheral interrupt.

SPM scheduler cannot be preempted by non-secure exceptions as well. The reason
is that all non-secure exceptions are configured as lower priority than secure
exceptions due to AIRCR.PRIS = 1.

If PendSV interrupt is raised during excution of previous PendSV interrupt,
then it becomes pending state. With tail chain optimization, once the current
PendSV interrupt handler is finished, the unstacking and stacking process are
skipped, new PendSV interrupt runs. For tail chain only removes unstacking and
stacking operations, these is no impact on FP context. Those FP context is
saved and invalidated if pending interrupt occurs, no leakage risk.


FPU Exception
=============
Arithmetic floating point instructions may cause exceptions.

* IDC: Input Denormal cumulative exception.
* IXC: Inexact cumulative exception.
* UFC: Underflow cumulative exception.
* OFC: Overflow cumulative exception.
* DZC: Divide by Zero cumulative exception.
* IOC: Invalid Operation cumulative exception.

These exceptions bit shown in floating-point status and control register
(FPSCR), are cumulative and can only be cleared to zero by software.
FPU exception handler is IMPLEMENTATION_DEFINED, it is not covered in this
design. See the Arm®v8-M Architecture Reference Manual [1]_ for more
information.


***********
Usage Note
***********
This part describes how to enable FP support in TF-M on platforms.

Upgrade Compiler
================
Please update compiler with mitigation of FPU vulnerability (CVE-2021-35465).
For more information, please check VLLDM instruction Security Vulnerability
[9]_.

CMake Parameter for FP support
==============================
Following are CMake parameters to enable FPU in TF-M.

* TFM_SYSTEM_FP are used to configure FPU support options for secure side.

  +-------------------+---------------------------+
  | TFM_SYSTEM_FP     | Description               |
  +===================+===========================+
  | 0 (default)       | Software FP               |
  +-------------------+---------------------------+
  | 1                 | Hybird FP                 |
  +-------------------+---------------------------+
  | 2                 | Hardware FP               |
  +-------------------+---------------------------+

  Software FP option is enabled for secure side in TF-M as default (mfloat-abi=
  soft).

* TFM_LAZY_FP is used to enable/disable lazy stacking feature from secure
  side. This feature is only valid for hardware FP or hybird FP option.

  +-------------------+---------------------------+
  | TFM_LAZY_FP       | Description               |
  +===================+===========================+
  | 0FF               | Lazy stacking disabled |
  +-------------------+---------------------------+
  | ON (default)      | Lazy stacking enabled  |
  +-------------------+---------------------------+

* TFM_SYSTEM_FP_NS are used to configure FPU support options for non-secure
  side.

  +-------------------+---------------------------+
  | TFM_SYSTEM_FP_NS  | Description               |
  +===================+===========================+
  | 0 (default)       | Software FP               |
  +-------------------+---------------------------+
  | 1                 | Hybird FP                 |
  +-------------------+---------------------------+
  | 2                 | Hardware FP               |
  +-------------------+---------------------------+

  Software FP option is enabled for non-secure side in TF-M as default
  (mfloat-abi=soft).

* TFM_LAZY_FP_NS is used to enable/disable lazy stacking feature from
  non-secure side. This feature is only valid for hardware FP or hybird FP
  option.

  +-------------------+---------------------------+
  | TFM_LAZY_FP_NS    | Description               |
  +===================+===========================+
  | 0FF               | Lazy stacking disabled |
  +-------------------+---------------------------+
  | ON (default)      | Lazy stacking enabled  |
  +-------------------+---------------------------+

  .. note::
    Lazy stacking feature is not banked between security states. After
    system power on, secure side starts fisrt, then non-secure starts. So this
    feature is enabled by the latest change.

    If TFM_LAZY_FP is set as ON, then TFM_LAZY_FP_NS is also set as ON
    irrelatived with value of TFM_SYSTEM_FP_NS.

* TFM_FP_ARCH specifies which FP architecture is available on the target, valid
  for hardware FP or hybird FP option.

  FP architecture is processor dependent. For GNUARM compiler, example value of
  TFM_FP_ARCH are: 'auto', 'fpv5-d16', 'fpv5-sp-d16', etc.

  Default value of TFM_FP_ARCH for GNUARM compiler is fpv5-sp-d16.

  This parameter can be configured by user. Please check compiler reference
  manual and processor hardware manual for more details to set correct FPU
  configuration for the specific platform. Otherwise error happens due to
  mismatched FPU configuration.


*********
Reference
*********

.. [1] `Armv8-M Architecture Reference Manual <https://developer.arm.com/documentation/ddi0553/latest>`_

.. [2] `Procedure Call Standard for the Arm Architecture <https://developer.arm.com/documentation/ihi0042/latest/>`_

.. [3] `ABI for the Arm 32-bit Architecture <https://developer.arm.com/architectures/system-architectures/software-standards/abi>`_

.. [4] `GNU Arm Embedded Toolchain <https://developer.arm.com/tools-and-software/open-source-software/developer-tools/gnu-toolchain/gnu-rm>`_

.. [5] `Arm Compiler armclang Reference Guide <https://developer.arm.com/documentation/100067/latest/>`_

.. [6] `IAR Embedded Workbench for Arm <https://www.iar.com/products/architectures/arm/iar-embedded-workbench-for-arm/>`_

.. [7] `Arm® Platform Security Architecture Firmware Framework 1.0 <https://developer.arm.com/-/media/Files/pdf/PlatformSecurityArchitecture/Architect/DEN0063-PSA_Firmware_Framework-1.0.0-2.pdf?revision=2d1429fa-4b5b-461a-a60e-4ef3d8f7f4b4>`_

.. [8] :doc:`TF-M build instruction </docs/technical_references/tfm_psa_inter_process_communication>`

.. [9] `VLLDM instruction Security Vulnerability <https://developer.arm.com/support/arm-security-updates/vlldm-instruction-security-vulnerability>`_

--------------

*Copyright (c) 2021, Arm Limited. All rights reserved.*