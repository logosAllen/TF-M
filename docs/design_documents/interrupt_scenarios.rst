###################
Interrupt Scenarios
###################

:Organization: Arm Limited
:Contact: tf-m@lists.trustedfirmware.org

.. note::
  Refernce the document :doc:`Glossary </docs/glossary>` for terms and
  abbreviations.

**********
Background
**********
The interrupt usage is a important topic in Trusted Firmware - M (TF-M). This
document analyzes the possible user scenarios to figure out balanced solutions
for interrupt handling.

.. note::
  This document is a feasibility study instead of an design document.

**************
User Scenarios
**************
The M-profile architecture NVIC provides a priority-based interrupt handling
mechanism:

- The executions including interrupt handling are assigned with priorities.
- A coming interrupt with an execution priority the same or lower than the
  ongoing execution, its handling execution will be postponed.
- A coming interrupt with a higher priority than the ongoing execution, its
  handling execution is going to preempt ongoing execution.

The execution of the interrupt handling mentioned above is guaranteed in most
of the cases unless a higher-level execution cancels the pending interrupt.
This interrupt handling routine is called as 'First-Level Interrupt Handling
(FLIH)" in this document.

PSA-FF-M proposes delivering a signal to the Secure Partition who is expecting
an interrupt. This signal is defined by software, set by the FLIH and delivered
by the SPM scheduling. This interrupt signal handling routine is called as
'Second-Level Interrupt Handling (SLIH)' in this document.

The following sections describe the possible user scenarios and solutions based
on the NVIC interrupt handling characteristics. The subject of the following
section title is the 'interrupt'.

Can be lost
===========
In this scenario, ensure the corresponded signal is set in the FLIH is all the
developer needs to do.
This scenario is rare, and the following chapters describe the interrupts
can not be lost cases.

Without Handling Time Limit
===========================
The NVIC ensures the successful arrival of a new coming interrupt unless an
intentionally cancellation, the only chance of lost interrupts is the
repeating of the same interrupts. To avoid the lost:

- There are counters to record the pending interrupts count. The SLIH can know
  the count of incoming interrupts and process them.

This counter can be implemented in both hardware or software, depends on the
requirements.

For some interrupts indicates the arrival of data, there is a handling time
limit to avoid loss of data caused by some reasons such as lack of storage
resources.

With Handling Time Limit
========================
The execution of SLIH is not guaranteed, so the data fetching must be done in
the FLIH:

- A mechanism must be provided to fetch the data in FLIH.

Since FLIH needs to be very quick in case it blocks other execution for a long
time, the design of mechanisms needs to put the interrupt handling speed in
FLIH as the first priority.

******************
Possible Solutions
******************
As mentioned above, the execution of FLIH is guaranteed by the hardware, while
SLIH is not guaranteed. Especially the TrustZone based implementation, the SLIH
has the possibility of being preempted by Non-secure execution for quite a long
time. These cases lead to the possible solutions:

- Move the FLIH into the Secure Partition scope.
- Provide a mechanism for fetching data in FLIH.

FLIH in Secure Partition
========================
It is do-able that perform the FLIH in Secure Partition, which is running under
the hardware 'thread mode' of M-profiel architecture. While FLIH is executing,
the priority is the same as the interrupt being handling.

.. note::
  Check this document for the details:
  :doc:`Secure Interrupt Handling </docs/design_documents/tfm_non-secure_interrupt_handling>`

The concerns here is:

- The Secure Partition FLIH entering/exiting costs much runtime effort.
- Cost more if Isolation Level 2/3 is implemented - isolation boundary set up
  costs.
- The developer needs to have a strong interrupt handling sense while writing
  FLIH code.

The advantages:

- Easy to be understood.
- Secure Partition developer implements everything without cooperating from
  platform sources.

FLIH Data Handling Mechanism
============================
This mechanism works based on the memory sharing between platform sources
(where FLIH is) and the Secure Partitions. The platform sources need to
implement generic logics while an interrupt is coming, and the Secure Partition
interactive with platform logics.

Shared Buffers
--------------
The Secure Partition has the capability of managing buffers, the ideal place of
generating shared buffers is in the Secure Partition. The Secure Partition
needs to tell platform sources where the buffer is.

Atomic Accessing
----------------
It is a common problem that the FLIH may need to access the shared buffer which
is accessing by the Secure Partitions. Since the FLIH can not wait, a direct
way is to provide multiple buffers and mark those enqueued buffers as locked to
the Secure Partition.

Customized Buffer Usage
-----------------------
The data handling mechanism works well for the big block-based data
transitions, while there is some customized usage:

- Tiny fragment data gathering.
- The hardware works on an ACK based protocol, for example, several bytes ACK
  needs to be repaid or extra logic is necessary before big block data
  transmission.

The fragment data gathering can be handled easily, while the second point is
not easy because it involves logics instead of data in FLIH (even in SLIH).

.. note::
  Complicating interactive protocol happen between FLIH/SLIH and the hardware
  is not recommended.

Conclusion
----------
The concerns:

- Well designed API.
- May be not applicable for all cases.

The advantages:

- The developers care about the API only, do not need to have a strong sense of
  interrupt.
- The interrupt handling is fast, no need of setting up special runtime
  execution environments.

TrustZone Extension
===================
In a Non-TrustZone based SPE design, the FLIH and SLIH work in a generic system.
While TrustZone (M-profile specific) get involved, the secure execution can be
preempted by non-secure execution, which brings more cases.
Since the FLIH runs under a privileged mode in general and it is quickly
executed, preventing non-secure preempting FLIH execution would simplify the
FLIH design. For other cases, a cooperative scheduling document describes the rules:

:doc:`Cooperative Scheduling Rules </docs/design_documents/tfm_cooperative_scheduling_rules>`

--------------

*Copyright (c) 2020, Arm Limited. All rights reserved.*
