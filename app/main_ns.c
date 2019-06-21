/*
 * Copyright (c) 2017-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>

#include "tfm_api.h"
#include "cmsis_os2.h"
#include "tfm_integ_test.h"
#include "tfm_ns_svc.h"
#include "tfm_ns_interface.h"
#ifdef TEST_FRAMEWORK_NS
#include "test/framework/test_framework_integ_test.h"
#endif
#ifdef PSA_API_TEST_NS
#include "psa_api_test.h"
#endif
#include "target_cfg.h"
#include "Driver_USART.h"

/* The USART_STDIO_DRIVER define must be aliased in the platform
 * configuration to the Driver_USARTx object to be used for
 * stdio retargeting
 */
extern ARM_DRIVER_USART USART_STDIO_DRIVER;

static int uart_send_string(const unsigned char *str, int len)
{
    int32_t ret = ARM_DRIVER_OK;

    /* Send to UART */
    ret = USART_STDIO_DRIVER.Send(str, len);
    assert(ret == ARM_DRIVER_OK);

    /* Add a busy wait as the UART is not used in interrupt based mode */
    while (USART_STDIO_DRIVER.GetStatus().tx_busy);

    return len;
}

/* Redirects printf to USART_STDIO_DRIVER in case of ARMCLANG*/
/* __ARMCC_VERSION is only defined starting from Arm compiler version 6 */
#if defined(__ARMCC_VERSION)
#include "rt_sys.h"
FILEHANDLE _sys_open(const char *name, int openmode)
{
    /* Uses the same handle which means same output device */
    return 1;
}

int _sys_close(FILEHANDLE fh)
{
    /* Always successful */
    return 0;
}

int _sys_write(FILEHANDLE fh, const unsigned char *buf,
               unsigned len, int mode)
{
    (void)fh;
    (void)mode;

    (void)uart_send_string(buf, len);

    /* Returns success */
    return 0;
}

int _sys_read(FILEHANDLE fh, unsigned char *buf,
              unsigned len, int mode)
{
    /* Read is not supported */
    return -1;
}

int _sys_istty(FILEHANDLE fh)
{
    /* Buffered output */
    return 0;
}

int _sys_seek(FILEHANDLE fh, long pos)
{
    /* Seek is not supported */
    return -1;
}

long _sys_flen(FILEHANDLE fh)
{
    /* File length is not supported */
    return -1;
}
#elif defined(__GNUC__)
/* Redirects printf to USART_STDIO_DRIVER in case of GNUARM */
int _write(int fd, char *str, int len)
{
    (void)fd;

    return uart_send_string((const unsigned char *)str, len);
}

int _read(int fd, char *str, int len)
{
    (void)fd;
    (void)str;
    (void)len;

    /* Read is not supported */
    return -1;
}
#elif defined(__ICCARM__)
int putchar(int ch)
{
    /* Send byte to USART */
    (void)uart_send_string((const unsigned char *)&ch, 1);

    /* Return character written */
    return ch;
}
#endif

#if defined(__ARMCC_VERSION) || defined(__GNUC__)
void _ttywrch(int ch)
{
    (void)uart_send_string((const unsigned char *)&ch, 1);
}
#endif

void stdio_init(void)
{
    int32_t ret = ARM_DRIVER_OK;
    ret = USART_STDIO_DRIVER.Initialize(NULL);
    assert(ret == ARM_DRIVER_OK);

    ret = USART_STDIO_DRIVER.PowerControl(ARM_POWER_FULL);
    assert(ret == ARM_DRIVER_OK);

    ret = USART_STDIO_DRIVER.Control(ARM_USART_MODE_ASYNCHRONOUS, 115200);
    assert(ret == ARM_DRIVER_OK);
}

void stdio_uninit(void)
{
    int32_t ret = ARM_DRIVER_OK;
    ret = USART_STDIO_DRIVER.Uninitialize();
    assert(ret == ARM_DRIVER_OK);
}

/**
 * \brief Modified table template for user defined SVC functions
 *
 * \details RTX has a weak definition of osRtxUserSVC, which
 *          is overridden here
 */
#if (defined(__ARMCC_VERSION) && (__ARMCC_VERSION == 6110004))
/* Workaround needed for a bug in Armclang 6.11, more details at:
 * http://www.keil.com/support/docs/4089.htm
 */
__attribute__((section(".gnu.linkonce")))
#endif
extern void * const osRtxUserSVC[1+USER_SVC_COUNT];
       void * const osRtxUserSVC[1+USER_SVC_COUNT] = {
  (void *)USER_SVC_COUNT,

#define X(SVC_ENUM, SVC_HANDLER) (void*)SVC_HANDLER,

    /* SVC API for Services */
#ifdef TFM_NS_CLIENT_IDENTIFICATION
    LIST_SVC_NSPM
#endif

#undef X

/*
 * (void *)user_function1,
 *  ...
 */
};

/**
 * \brief List of RTOS thread attributes
 */
#if defined(TEST_FRAMEWORK_NS) || defined(PSA_API_TEST_NS)
static uint64_t test_app_stack[(3u * 1024u) / (sizeof(uint64_t))]; /* 3KB */
static const osThreadAttr_t thread_attr = {
    .name = "test_thread",
    .stack_mem = test_app_stack,
    .stack_size = sizeof(test_app_stack),
};
#endif

/**
 * \brief Static globals to hold RTOS related quantities,
 *        main thread
 */
static osStatus_t     status;
static osThreadId_t   thread_id;
static osThreadFunc_t thread_func;

/**
 * \brief main() function
 */
#ifndef __GNUC__
__attribute__((noreturn))
#endif
int main(void)
{
    /* Initialise the stdio retargeting */
    stdio_init();

    status = osKernelInitialize();

    /* Initialize the TFM NS interface */
    tfm_ns_interface_init();

#if defined(TEST_FRAMEWORK_NS)
    thread_func = test_app;
#elif defined(PSA_API_TEST_NS)
    thread_func = psa_api_test;
#endif

#if defined(TEST_FRAMEWORK_NS) || defined(PSA_API_TEST_NS)
    thread_id = osThreadNew(thread_func, NULL, &thread_attr);
#else
    UNUSED_VARIABLE(thread_id);
    UNUSED_VARIABLE(thread_func);
#endif

    status = osKernelStart();

    /* Reached only in case of error */
    for (;;) {
    }
}
