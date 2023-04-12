/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stddef.h>
#include <stdint.h>

#if defined( __ICCARM__ )
__WEAK
#else
__attribute__((weak))
#endif
void _close(void)
{
}

#if defined( __ICCARM__ )
__WEAK
#else
__attribute__((weak))
#endif
void _fstat(void)
{
}

#if defined( __ICCARM__ )
__WEAK
#else
__attribute__((weak))
#endif
void _getpid(void)
{
}

#if defined( __ICCARM__ )
__WEAK
#else
__attribute__((weak))
#endif
void _isatty(void)
{
}

#if defined( __ICCARM__ )
__WEAK
#else
__attribute__((weak))
#endif
void _kill(void)
{
}

#if defined( __ICCARM__ )
__WEAK
#else
__attribute__((weak))
#endif
void _lseek(void)
{
}

#if defined( __ICCARM__ )
__WEAK
#else
__attribute__((weak))
#endif
void _read(void)
{
}

#if defined( __ICCARM__ )
__WEAK
#else
__attribute__((weak))
#endif
void _write(void)
{
}
