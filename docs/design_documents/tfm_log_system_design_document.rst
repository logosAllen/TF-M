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
  - To avoid involve many toolchain built-in symbols, a manual ``tfm_log_prinf``
    is provided as the underlayer of the log system.

In SPM log side, TF-M use the macro ``LOG_MSG``, which redirected to
``tfm_log_printf``. ``LOG_MSG`` in the existing implementation has the
limitations:

  - SPM and partitions share the same log API, which mixes the privacy levels
    of both sides. And without distinguishing between SPM and SP log API, it is
    not intuitive to users.
  - Rich formatting involved in SPM log which is not necessary. It is enough
    to support simple formats like hex and string.

While TF-M is evolving, the requirements are updated:

  - The log system is useful for developing, debugging before release and
    validation if the system resource is available.
  - The constrained module such as SPM needs simple and direct log outputting,
    while Secure Partitions has more functionalities such as formatting.

******
Design
******

To allow customizable configurations, the log interfaces are defined as macros.
The macros are easy to be forwarded or even empty. The implementation relies on
a wrapper function, and finally output the formatted message by the HAL API.
The SPM and SP have standalone log level definitions.

The design requirements of TF-M log system:

  - Configurable log levels.
  - Separated  SPM and SP log configurations.
  - The platform provided log HAL implementations.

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

API Definition
--------------
Define SPM log APIs:

.. code-block::

  SPMLOG_DBGMSGVAL(msg, val);
  SPMLOG_INFMSGVAL(msg, val);
  SPMLOG_ERRMSGVAL(msg, val);

  SPMLOG_DBGMSG(msg);
  SPMLOG_INFMSG(msg);
  SPMLOG_ERRMSG(msg);

SPMLOG_DSGMSGVAL, SPMLOG_INFMSGVAL and SPMLOG_ERRMSGVAL output a combined
message with 'msg' and 'val' in HEX string. This is useful for outputting
digits. As SPM is a constrained module, rich formatting is not supported in it.
SPMLOG_DBGMSG, SPMLOG_INFMSGVAL and SPMLOG_ERRMSG output a message in HEX
string.

A middle layer API is added to combine the message and the value, and call the
HAL API tfm_hal_output_spm_log.

.. code-block:: c

  /*
   * SPM output API to combine message and value together as a joint message,
   * and call the HAL API tfm_hal_output_spm_log.
   * msg:   a message in HEX string
   * len:   the length of the message
   * value: a value need to be output
   */
  spm_log_msgval(const char *msg, size_t len, uint32_t value)

HAL API
-------
Define HAL API for SPM log system:

.. code-block:: c

  /* SPM log HAL API */
  int32_t tfm_hal_output_spm_log(void *p, size_t sz);

Take debug message as an example:

.. code-block:: c

  /* For debug message */
  #define SPMLOG_DBGMSG(msg) \
              tfm_hal_output_spm_log(msg, sizeof(msg))
  /* For debug message with a value */
  #define SPMLOG_DBGMSGVAL(msg, val) \
                    spm_log_msgval(msg, sizeof(msg), val)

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
