/*
 * Copyright (c) 2017-2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_CORE_SVC_H__
#define __TFM_CORE_SVC_H__

#include "tfm_hal_device_header.h"
#include "tfm_spm_log.h"

/* SVC numbers */
#ifdef TFM_PSA_API
/* 0x0 ~ 0x7F can be only called from Thread Mode */
/* PSA Client APIs */
#define TFM_SVC_PSA_FRAMEWORK_VERSION   (0x0)
#define TFM_SVC_PSA_VERSION             (0x1)
#define TFM_SVC_PSA_CONNECT             (0x2)
#define TFM_SVC_PSA_CALL                (0x3)
#define TFM_SVC_PSA_CLOSE               (0x4)
/* PSA Secure Partition APIs */
#define TFM_SVC_PSA_WAIT                (0x5)
#define TFM_SVC_PSA_GET                 (0x6)
#define TFM_SVC_PSA_SET_RHANDLE         (0x7)
#define TFM_SVC_PSA_READ                (0x8)
#define TFM_SVC_PSA_SKIP                (0x9)
#define TFM_SVC_PSA_WRITE               (0xA)
#define TFM_SVC_PSA_REPLY               (0xB)
#define TFM_SVC_PSA_NOTIFY              (0xC)
#define TFM_SVC_PSA_CLEAR               (0xD)
#define TFM_SVC_PSA_EOI                 (0xE)
#define TFM_SVC_PSA_LIFECYCLE           (0xF)
/* TF-M specific */
#define TFM_SVC_SPM_REQUEST             (0x40)
#define TFM_SVC_GET_BOOT_DATA           (0x41)
#define TFM_SVC_HANDLER_MODE            (0x42)
#if (TFM_SPM_LOG_LEVEL > TFM_SPM_LOG_LEVEL_SILENCE)
#define TFM_SVC_OUTPUT_UNPRIV_STRING    (0x7F)
#endif
#define TFM_SVC_NUMBER_DIVIDER          (0x7F)
/******************************************************************************/
#define TFM_SVC_PSA_PANIC               (0x80)
#define TFM_SVC_PSA_IRQ_ENABLE          (0x81)
#define TFM_SVC_PSA_IRQ_DISABLE         (0x82)
#else
#define TFM_SVC_PSA_WAIT                (0x0)
#define TFM_SVC_PSA_EOI                 (0x1)
#define TFM_SVC_SFN_REQUEST             (0x2)
#define TFM_SVC_SFN_RETURN              (0x3)
#define TFM_SVC_GET_CALLER_CLIENT_ID    (0x4)
#define TFM_SVC_SPM_REQUEST             (0x5)
#define TFM_SVC_GET_BOOT_DATA           (0x6)
#define TFM_SVC_DEPRIV_REQ              (0x7)
#define TFM_SVC_DEPRIV_RET              (0x8)
#define TFM_SVC_ENABLE_IRQ              (0x9)
#define TFM_SVC_DISABLE_IRQ             (0xA)
#define TFM_SVC_OUTPUT_UNPRIV_STRING    (0xB)
#endif

#define SVC(code) __ASM volatile("svc %0" : : "I" (code))

#endif /* __TFM_CORE_SVC_H__ */
