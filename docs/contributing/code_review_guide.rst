#####################
Code Review Guideline
#####################
The purpose of this document is to clarify design items to be reviewed during
the code review process.

Please contact :doc:`maintainers </docs/contributing/maintainers>` or write an e-mail
thread on the `TF-M mailing list <mailto:tf-m@lists.trustedfirmware.org>`_ for
any questions.

**********************
List of the guidelines
**********************
The prerequisites before going to the review stage:

- Read the :doc:`Contributing Guidelines </docs/contributing/contributing>`
  to know basic concepts.
- Read the :doc:`Source Structure </docs/design_documents/source_structure>`
  for structure related reference.

The review guidelines consist of these items:

#. `Exceptions`_.
#. `Non-source files`_.
#. `Namespace`_.
#. `Assembler code`_.
#. `Include`_.
#. `Auto-doc`_.
#. `Commit Message`_.

.. note::
  Each guideline item is assigned with a unique symbol in the format ``Rx.y``,
  while ``x`` and ``y`` are numeric symbols. These symbols are created for easy
  referencing during the code review process.

Exceptions
==========
Files contained by the listed folders below are fully or partially imported
from 3rd party projects, these files follow the import original defined
guidelines and styles which means these files could skip following the rest
guidelines items:

.. important::
  - R1.1 ``ext`` and its subfolders.

Non-source files
================
For all non-source files such as build system files or configuration files:

.. important::
  - R2.1 Follow the existing style while making changes.

Namespace
=========
TF-M assign the namespace to files and symbols for an easier code reading. The
symbol here includes functions, variables, types and MACROs. The prerequisites:

.. important::
  - R3.1 Follow the documents or specifications if they propose namespaces
    ('psa\_' for PSA defined items E.g.,). Ask the contributor to tell the
    documents or specifications if the reviewer is not sure about a namespace.
  - R3.2 Assign TF-M specific namespace 'tfm\_' or 'TFM\_' for symbols
    implementing TF-M specific features. Ask the contributor to clarify the
    purpose of the patch if the reviewer is not sure about the namespace.

For the sources out of the above prerequisites (R3.1 and R3.2):

.. important::
  - R3.3 Do not assign a namespace for source files.
  - R3.4 Assigning a namespace for interface symbols is recommended. The
    namespace needs to be expressed in one word to be followed by other words
    into a phrase can represent the functionalities implemented. One word
    naming is allowed if the namespace can represent the functionality
    perfectly.
  - R3.5 Assign a namespace for private symbols is recommended. Follow the
    existing private namespace if there is one inside the module.
  - R3.6 Do not assign characters out of alphabets as the leading character.

.. note::
  A private symbol is a symbol defined inside one single file, typically a
  symbol with a 'static' qualifier.

  Assigning a namespace for private symbol helps the code viewing. A reader
  could identify whether the referenced symbol is private by its namespace and
  then focus on the logic being viewed, instead of look for the symbol in the
  whole project during reading to find out what the symbol type is, as some
  toolchain symbols do not assign namespaces.

Examples:

.. code-block:: c

  /* R3.1 FILE: s/spm/common/psa_client.c */

  /* R3.2 FILE: s/spm/cmsis_psa/tfm_secure_context.c */

  /* R3.3 FILE: s/spm/cmsis_psa/main.c */

  /* R3.4 FILE: s/spm/cmsis_psa/main.c, 'main' is a good entry name. */
  void main(void);
  /* R3.4 FILE: s/spm/common/spm.c, 'spm\_' as the namespace. */
  void spm_init(void);

  /* R3.5 FILE: s/spm/common/main.c - 'prv\_' for the private namespace. */
  static void prv_init_functions(void);

  /* R3.6 Not permitted: */
  /* static uint32_t __count; */

Assembler code
==============

.. important::
  - R4.1 Pure assembler sources or inline assembler code are required to be put
    under the platform-independent or architecture-independent folders.
    The logic folders should not contain any assembler code, referring to
    external MACRO wrapped assembler code is allowed. Here is one example of the
    logic folder:

    - 'secure_fw/spm/common'.

Examples:

.. code-block:: c

  /*
   * R4.1 The following MACRO is allowed to be referenced under
   * 'secure_fw/spm/common'
   */
  #define SVC(code) __asm volatile("svc  %0", ::"I"(code))

Include
=======
This chapter describes the placement of the headers and including. The
``header`` here is one C header file. There are two categories for headers:

.. important::
  - An ``interface`` header file contains the symbols provided by other
    targets. This a typical abstraction usage.
  - An ``include`` header contains the symbols used by other targets' usage.

A ``target`` mentioned above indicates the processed output of one module,
typically a library, an archived object or a single object file.

.. important::
  - R5.1 The ``interface`` headers must not be put inside the folder of the
    target who is providing the symbol declared in the ``interface`` headers.

  - R5.2 The ``include`` headers must not be put inside the folder of the
    target who is referencing the symbol declared in the ``include`` headers
    for usage.

  - R5.3 The headers can be put into a dedicated folder. Folder hierarchy is
    still allowed inside this dedicated header folder.

  - R5.4 The sources inside one target can be placed in different subfolders
    to represent more granular modulization. The above rules are still valid
    for this internal modulization case, just the 'target' there may be
    replaced by 'subfolders'.

  - R5.5 Use ``<>`` when including headers out of referencing target (aka
    public headers).

  - R5.6 Use ``""`` when including headers inside referencing target (aka
    private headers).

  - R5.7 Path hierarchy including is allowed since there are subfolders under
    the header folder.

  - R5.8 The including header first sorted by categories: the first-ordered
    category is ``toolchain headers``, then follows the ``public headers`` and
    finally the ``private headers``.

  - R5.9 The including statement order inside a category are sorted by the
    string comparison.

  - R5.10 The header for the referenced symbol or definition must be included
    even the developer is aware that this header is included by other existing
    headers.

Examples:

.. code-block:: c

  /* First the toolchain headers */
  #include <stdio.h>

  /* Then public headers */
  #include <func1.h>
  #include <func2/fmain.h>
  #include <funcx.h>

  /* Finally the private headers */
  #include "funcxi.h"
  #include "funcy/fsub.h"

Auto-doc
========
Auto document system such as doxygen is useful for describing interfaces. While
it would be a development burden since the details are described in the design
documents already. The guidelines for auto-doc:

.. important::
  - R6.1 Headers and sources under these folders need to apply auto-doc style
    comments: ``*include``.
  - R6.2 Developers decide the comment style for sources out of listed folders.

Commit Message
==============
TF-M has the requirements on commit message:

.. important::
  - R7.1 Assign correct topic for a patch. Check the following table.

============== ====================================================
Topic          Justification
============== ====================================================
Boot           bl2/*
Build          For build system related purpose.
Docs           All \*.rst changes.
Dualcpu        Dual-cpu related changes.
HAL            Generic HAL interface/implementation changes.
Pack           For packing purpose.
Platform       Generic platform related changes under `platform/*`.
Platform Name  Specific platform changes.
Partition      Multiple partition related changes.
Partition Name Specific partition related changes.
Service        Multiple service related changes.
Service Name   Specific service related changes.
SPM            secure_fw/spm/*
SPRTL          secure-fw/partitions/lib/sprt/*
============== ====================================================

.. note::
  Ideally, one topic should cover one specific type of changes. For crossing
  topic changes, check the main part of the change and use the main part
  related topic as patch topic. If there is no suitable topics to cover the
  change, contact the community for an update.

--------------

*Copyright (c) 2020, Arm Limited. All rights reserved.*
