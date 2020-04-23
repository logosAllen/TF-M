##########################
Log system design document
##########################

:Authors: Shawn Shan
:Organization: Arm Limited
:Contact: shawn.shan@arm.com

**********
Background
**********

The situation of the existing TF-M log system:

  - At first, both SPE & NSPE applied the toolchain stdio based log system.
  - To avoid involve toolchain built-in symbols, a manual ``tfm_log_prinf`` is
    provided as the underlayer of log.

While TF-M is evolving, and the demand is changing:

  - The log system is useful for developing, debugging before release and
    validation if the system resource is available.
  - The constrained module such as SPM needs simple and direct log outputting,
    while Secure Partitions has more functionalities such as formatting.

In SPM log side, TF-M use the macro ``LOG_MSG``, which redirected to
``tfm_log_printf``. ``LOG_MSG`` in the existing implementation has the
limitations:

  - SPM and partitions share the same log API, which mixed the privacy levels
    of both sides. And without distinguishing between SPM and SP log API, which
    is not intuitive to users.
  - Rich formatting involved in SPM log which is not necessary. It is enough
    to support simple formats like hex and string.

******
Design
******

To enable quick configurations, the log interfaces are defined as macros.
The implementation relies on the HAL API completely, which means there is less
implementation involved in TF-M native logic. The log level setting and log
message is separated for SPM and partition log.

The design requirements of TF-M log system:

  - Configurable switch by macros.
  - The implementations of the log system for SPM and partitions are separated.
  - Platform provide implementation.

SPM Log System
==============

Level Control
-------------
Define three log levels for SPM log system:

.. code-block:: c

  #define TFM_SPM_LOG_LEVEL_SILENCE    0
  #define TFM_SPM_LOG_LEVEL_RELEASE    1
  #define TFM_SPM_LOG_LEVEL_DEBUG      2

Then define a macro ``TFM_SPM_LOG_LEVEL`` as an indicator: If it is equal to
``TFM_SPM_LOG_LEVEL_DEBUG``, all APIs have actual log actions. If it is equal
to ``TFM_SPM_LOG_LEVEL_RELEASE``, info and error APIs are allowed, debug is
discarded. If it is equal to ``TFM_SPM_LOG_LEVEL_SILENCE``, all log APIs are
discarded.

Log Format
----------
A 'hint' is provided to help the underlayer implementation to do a more granular
message forwarding. In most of the cases, the hint is ignored by underlayer
implementation, but for a memory-based log device, a hint could be useful for a
direct log outputting.

There are two default hints defined:

  TFM_SPM_LOG_HAL_HINT_HEX: this hint indicate the input is a binary, suggest
                            the log device to log it as binaries.
  TFM_SPM_LOG_HAL_HINT_MSG: this hint indicate the input is a string, suggest
                            the log device to log it in string manner, such as
                            render as a textual output.

.. code-block:: c

  #define TFM_SPM_LOG_HAL_HINT_HEX   0xfc790001
  #define TFM_SPM_LOG_HAL_HINT_MSG   0xfc790002

.. note::

  Users can define other hints but must not conflict with the default hints,
  and the two most significant bytes must be 0xfc79. The parser can use the
  fixed pattern for positioning the log in a memory-based log device.

API Definition
--------------
Define SPM log APIs:

.. code-block::

  SPMLOG_DBGDATA(data, size);
  SPMLOG_INFDATA(data, size);
  SPMLOG_ERRDATA(data, size);

  SPMLOG_DBGMSG(msg);
  SPMLOG_INFMSG(msg);
  SPMLOG_ERRMSG(msg);

HAL API
-------
Define HAL API for SPM log system:

.. code-block:: c

  /* String, integer and binary use one log API. */
  int32_t tfm_hal_output_spm_log(void *p, size_t sz, uint32_t hint);

Define two common hints here for instance, take debug message as an example:

.. code-block:: c

  /* For string hint */
  #define SPMLOG_DBGMSG(msg) \
              tfm_hal_output_spm_log(msg, sizeof(msg), TFM_SPM_LOG_HAL_HINT_MSG)
  /* For binary hint */
  #define SPMLOG_DBGDATA(data, size, hint) \
                    tfm_hal_output_spm_log(data, size, TFM_SPM_LOG_HAL_HINT_HEX)

Partition Log System
====================
Partition log outputting required rich formatting in particular cases. There is
a customized print inside TF-M(``tfm_log_prinf``), and it is wrapped as macro.

Level Control
-------------
Define three log levels for partition log system:

.. code-block:: c

  #define TFM_PARTITION_LOG_LEVEL_SILENCE    0
  #define TFM_PARTITION_LOG_LEVEL_RELEASE    1
  #define TFM_PARTITION_LOG_LEVEL_DEBUG      2

Then define a MACRO ``TFM_PARTITION_LOG_LEVEL`` as an indicator: If it is equal
to ``TFM_PARTITION_LOG_LEVEL_DEBUG``, all APIs have actual log actions. If it is
equal to ``TFM_PARTITION_LOG_LEVEL_RELEASE``, info and error APIs are allowed,
debug is discarded. If it is equal to ``TFM_PARTITION_LOG_LEVEL_SILENCE``, all
log APIs are discarded. ``TFM_PARTITION_LOG_LEVEL`` is an overall setting for
all partitions. Each partition can override this setting for specific needs.

Log Format
----------
Compared to SPM, SP log API supports formatting. Similar to ``printf``, these
log APIs uses a format outputting to output various type of data:

.. code-block:: c

  %d - decimal signed integer
  %u - decimal unsigned integer
  %x - hex(hexadecimal)
  %c - char(character)
  %s - string

API Definition
--------------
Define partition log APIs:

.. code-block::

  LOG_DBGFMT(...);
  LOG_INFFMT(...);
  LOG_ERRFMT(...);

HAL API
-------
Please refers to the HAL design document.

***********
Log Devices
***********
In most of the cases, a serial device could be used as a log device. And in
other particular cases, a memory-based log device could be applied as well.
These log device interfaces are abstracted into HAL APIs.

.. note::

  It is not recommended to re-use the same HAL for both SPM and SP log
  outputting especially when SPM and SP run under different privileged level,
  which makes them have a different information confidential level. Unless:

  - The SPM log outputting would be disabled as silence in the release version.

--------------

*Copyright (c) 2020, Arm Limited. All rights reserved.*
