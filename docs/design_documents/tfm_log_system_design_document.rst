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

  - At first, both SPE & NSPE applied toolchain stdio based log system.
  - To avoid involve toolchain built-in symbols a manual 'tfm_log_prinf' is
    provided as the underlayer of log.

While TF-M is evolving, and the demand is changing:

  - There are various requirements for the log system - someone rely on this
    part much for developing and validation purpose, while others have no
    requirements at all on this part.
  - In the log required case, someone require rich formatting while others want
    a direct string outputting.

In SPM log side, TF-M use the macro ``LOG_MSG``, which redirected to
``tfm_log_printf``. ``LOG_MSG`` in the existing implementation have the
limitations:

  - SPM and partitions shares the same log API.
  - Rich formatting involved in SPM log which is not necessary.

******
Design
******

To enable quick configurations, the log interfaces are defined as macros.
The implementation relies on the HAL API completely, which means there is less
implementation involved in TF-M native logic. The log level setting and log
message are separated for SPM and partition log.

The design requirements of TF-M log system:

  - Configurable turn on/off by macros.
  - Due to different requirements for SPM and partition log, the log system
    design is separated for SPM and partitions.
  - The platform provided implementation.

SPM log System
==============

Level Control
-------------
Define three log levels for SPM log system:

.. code-block:: c

  #define TFM_SPM_LOG_LEVEL_SILENCE    0
  #define TFM_SPM_LOG_LEVEL_RELEASE    1
  #define TFM_SPM_LOG_LEVEL_DEBUG      2

Then define a macro TFM_SPM_LOG_LEVEL as an indicator: If it equal to
TFM_SPM_LOG_LEVEL_DEBUG, all APIs have actual log actions. If it equal
to TFM_SPM_LOG_LEVEL_RELEASE, info and error APIs are allowed, debug is
discarded. If it equal to TFM_SPM_LOG_LEVEL_SILENCE, all log APIs are
discarded.

Log Format
----------
A 'hint' is provided to help the underlayer implementation to do a more granular
message forwarding. In most of the cases, the hint is ignored by underlayer
implementation, but for a memory-based log device, a hint could be useful for a
direct log outputting.

There are two default hints defined:
HEX: this hint indicate the input is a binary, suggest the log
device could log it as binaries.
MSG: this hint indicate the input is a string, suggest the log
device log it in string manner, such as render as a textual output.

.. code-block:: c

  #define TFM_SPM_LOG_HAL_HINT_HEX   0xfc790001
  #define TFM_SPM_LOG_HAL_HINT_MSG   0xfc790002

.. note::
  Users can define other hints but must not conflict with default hints,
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

Partition log system
====================
Partitions may need rich formatting. There is a customized print inside TF-M
(tfm_log_prinf), and it wrapped as macro.

Level Control
-------------
Define three log levels for partition log system:

.. code-block:: c

  #define TFM_PARTITION_LOG_LEVEL_SILENCE    0
  #define TFM_PARTITION_LOG_LEVEL_RELEASE    1
  #define TFM_PARTITION_LOG_LEVEL_DEBUG      2

Then define a MACRO TFM_PARTITION_LOG_LEVEL as an indicator: If it equal to
TFM_PARTITION_LOG_LEVEL_DEBUG, all APIs have actual log actions. If it equal
to TFM_PARTITION_LOG_LEVEL_RELEASE, info and error APIs are allowed, debug is
discarded. If it equal to TFM_PARTITION_LOG_LEVEL_SILENCE, all log APIs are
discarded. TFM_PARTITION_LOG_LEVEL is an overall setting for all partitions,
Each partition can override this setting for specific needs.

Log Format
----------
Compare to SPM, SP log API supports formatting. Similar to printf, these log
APIs uses a format outputting to output various type of data:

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
In most of the cases, a serial device could be used as a log device. And in some
other cases, a memory-based log device could be applied as well. These log
device interfaces are abstracted into HAL APIs.

.. note::
  It is not recommended that re-use the same HAL for both SPM and SP log
  outputting especially when SPM and SP run under different privileged level,
  which makes them have a different information confidence level.

--------------

*Copyright (c) 2020, Arm Limited. All rights reserved.*
