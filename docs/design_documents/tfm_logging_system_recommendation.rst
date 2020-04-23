#############################
Logging system recommendation
#############################

:Authors: Shawn Shan
:Organization: Arm Limited
:Contact: shawn.shan@arm.com

**********
Background
**********

The situation of the existing TF-M logging system:

  - At first, both SPE & NSPE applied toolchain stdio based logging system.
  - To avoid involve toolchain built-in symbols a manual 'tfm_log_prinf' is
    provided as the underlayer of logging.

While TF-M is evolving, and the demand is changing:

  - There are various requirements for the logging system - someone rely on this
    part much for developing and validation purpose, while someone else has no
    requirements at all on this part.
  - In the logging required case, some require rich formatting while others
    want a direct string outputting.

In SPM log side, TF-M use the macro ``LOG_MSG``, which redirected to
``tfm_log_printf``. ``LOG_MSG`` in the existing implementation have the
limitations:

  - SPM and partitions shares the same logging API.
  - Rich formatting involved in SPM logging which is not necessary.

Due to the above shotages and limitations, the logging system need evolving.

******
Design
******

To enable quick configurations, the logging interfaces are defined as MACROs.
The implementation relies on the HAL API completely, which means there is less
implementation involved in TF-M native logic. The logging level setting and log
message are separated for SPM and partition logging.

The design requirements of TF-M logging system:

  - Configurable turn on/off by MACROs.
  - Due to different requirements for SPM and partition logging, the logging
    system design is separated for SPM and partitions.
  - The platform provided implementation.

SPM logging system
===================

Logging APIs
------------
Define SPM logging APIs:

  SPM_LOG_DBG(type, size, data);
  SPM_LOG_INF(type, size, data);
  SPM_LOG_ERR(type, size, data);

  SPM_LOG_DBGMSG(msg);
  SPM_LOG_INFMSG(msg);
  SPM_LOG_ERRMSG(msg);

Define three log levels for SPM logging system:

.. code-block:: c

  #define TFM_SPM_LOG_LEVEL_SILENCE    0
  #define TFM_SPM_LOG_LEVEL_RELEASE    1
  #define TFM_SPM_LOG_LEVEL_DEBUG      2

Then define a MACRO TFM_SPM_LOG_LEVEL as an indicator: If it equal to
FM_SPM_LOG_LEVEL_DEBUG, all APIs have actual log actions. If it equal
to TFM_SPM_LOG_LEVEL_RELEASE, info and error APIs are allowed, debug is
discarded. If it equal to TFM_SPM_LOG_LEVEL_SILENCE, all log APIs are
discarded.

The Log HAL API supports various logging devices, a type is involved to
provide flexibility for the underlayer implementation. For example, a
memory-based logging device may use this type as saved data indicator,
while a serial based logging device may generate different formatting
for specific type.

There are two default types defined:
RAW: this type indicate the input is a binary, suggest the logging
device could log it as binaries.
MSG: this type indicate the input is a string, suggest the logging
device log it in string manner, such as render as a textual output.

.. code-block:: c

  #define CLOG_RAW   0xfc79e001
  #define CLOG_MSG   0xfc79e002

.. note::
  User can define other types but must not conflict with default types,
  and the first two bytes must be 0xfc79.

HAL APIs
--------
Define HAL API for SPM logging system:

.. code-block:: c

  /* String, integer and binary use one log API. */
  int32_t tfm_hal_output_spm_log(uint32_t type, size_t size, void *pval);

Define three common types here for instance, take Debug message as an example:

.. code-block:: c

  /* For string type*/
  #define SPM_LOG_DBGMSG(x) tfm_hal_output_spm_log(TFM_LOG_TYPE_INFO, strlen(x), x)
  /* For integer type*/
  #define SPM_LOG_DBGMSG(x) tfm_hal_output_spm_log(TFM_LOG_TYPE_INT, sizeof(x), &x)
  /* For binary type*/
  #define SPM_LOG_DBG(type, s, p) tfm_hal_output_spm_log(TFM_LOG_TYPE_BIN, s, p)

Partition logging system
========================
In the partitions, TF-M use ``LOG_MSG``, ``TEST_LOG`` and ``TEST_FAIL`` to
print logs, redirection them to the existing printf function ``tfm_log_printf``.
Change the dependency, override the toolchain libc, rename ``tfm_log_print`` to
``printf``.
Partitions may need rich formatting. There is a customized print inside TF-M, and
it wrapped as MACRO. User can use these macros, or they could skip this rich
formatting to call the HAL API directly.

Logging APIs
------------
Define partition logging APIs:

PARTITION_LOG_DBG(type, size, data);
PARTITION_LOG_INF(type, size, data);
PARTITION_LOG_ERR(type, size, data);

PARTITION_LOG_DBGFMT(fmt, ...);
PARTITION_LOG_INFFMT(fmt, ...);
PARTITION_LOG_ERRFMT(fmt, ...);

Define three log levels for partition logging system:

.. code-block:: c

  #define TFM_PARTITION_LOG_LEVEL_SILENCE    0
  #define TFM_PARTITION_LOG_LEVEL_RELEASE    1
  #define TFM_PARTITION_LOG_LEVEL_DEBUG      2

Then define a MACRO TFM_PARTITION_LOG_LEVEL as an indicator: If it equal to
TFM_PARTITION_LOG_LEVEL_DEBUG, all APIs have actual log actions. If it equal
to TFM_PARTITION_LOG_LEVEL_RELEASE, info and error APIs are allowed, debug is
discarded. If it equal to TFM_PARTITION_LOG_LEVEL_SILENCE, all log APIs are
discarded.

There are three default types defined for partition logging system:
RAW: This type indicate the input is a binary, suggest the logging
device could log it as binaries.
FMT1: This type indicate the input is a string, staging flush.
FMT2: This type indicate the input is a string, end flush.

.. code-block:: c

  #define LOG_TYPE_RAW   0xfc790001
  #define LOG_TYPE_FMT1  0xfc790002
  #define LOG_TYPE_FMT2  0xfc790003

.. note::
  user can define other types but must not conflict with default types,
  and the first two bytes must be 0xfc79.

HAL APIs
--------
The function ``tfm_hal_init_partition_log`` is used to initialize the log device,
such as power on, setting baud rate, work modes, etc.

.. code-block:: c

  void tfm_hal_init_partition_log(void)
  {
      int32_t ret;
      ret = TFM_DRIVER_STDIO.Initialize(NULL);
      ASSERT_HIGH(ret);
      ret = TFM_DRIVER_STDIO.PowerControl(ARM_POWER_FULL);
      ASSERT_HIGH(ret);
      ret = TFM_DRIVER_STDIO.Control(ARM_USART_MODE_ASYNCHRONOUS,
                                     DEFAULT_UART_BAUDRATE);
      ASSERT_HIGH(ret);
      (void)TFM_DRIVER_STDIO.Control(ARM_USART_CONTROL_TX, 1);
  }

The function ``tfm_hal_uninit_partition_log`` is used to uninitialize the log
device.

.. code-block:: c

  void tfm_hal_uninit_partition_log(void)
  {
      int32_t ret;
      (void)TFM_DRIVER_STDIO.PowerControl(ARM_POWER_OFF);
      ret = TFM_DRIVER_STDIO.Uninitialize();
      ASSERT_HIGH(ret);
  }

The function ``tfm_hal_output_partition_log`` is used to output the string
through the log device.

.. code-block:: c

  int tfm_hal_output_partition_log(const unsigned char *str, uint32_t len)
  {
      int32_t ret;
      ret = TFM_DRIVER_STDIO.Send(str, len);
      if (ret != ARM_DRIVER_OK) {
          return 0;
      }
      /* Add a busy wait after sending. */
      while (TFM_DRIVER_STDIO.GetStatus().tx_busy);
      return TFM_DRIVER_STDIO.GetTxCount();
  }

The parameter ``str`` means the point to the output string, ``len`` means the
string lenth in bytes.

**************
Implementation
**************

  - It is the platform's decision to support logging or not.
  - The underlayer outputting device is the logging devices.
  - The logging device implementation decides the way for logging output.

The SPM log device can be selectable: UART or memory.

Memory based logging system
===========================
For the memory-based implementation, the file ``tfm_hal_spm_logdev_memory.c``
is put under platform folder as HAL implementation.

.. code-block:: c

  #define ALIGN4(X)  (X + 3) & 0xFFFFFFFC
  uint32_t p_membuf[SIZE];
  void tfm_hal_output_spm_log(uint32_t type, void *p, size_t sz)
  {
      *p_membuf++ = type;
      *p_membuf++ = sz;
      memcpy((char *)p_membuf, p, sz);
      sz = ALIGN4(sz);
      p_membuf += sz >> 2;
  }

Peripheral based logging system
===============================
For the UART part, put function into file ``tfm_hal_spm_logdev_peripheral.c``.

.. code-block:: c

  void tfm_hal_output_spm_log(uint32_t type, void *p, size_t sz)
  {
      if (type == TFM_LOG_TYPE_INFO)
          tfm_hal_log_output_string(p, sz);
      else
          tfm_log_tlv();
  }

--------------

*Copyright (c) 2020, Arm Limited. All rights reserved.*
