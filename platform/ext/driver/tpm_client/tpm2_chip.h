/*
 * Copyright (c) 2025, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdbool.h>
#include <stdint.h>
#include "tfm_log_unpriv.h"

#ifndef TPM2_CHIP_H
#define TPM2_CHIP_H

#define BYTE		(0x1)
#define WORD		(0x2)
#define DWORD		(0x4)


/* Conveniently, the compiler is smart enough to make this a single-instruction
 * endianness reversal where the architecture has such an instruction
 */
static inline uint32_t bswap_32(uint32_t in) {
	uint32_t out = 0;

	out |= (in & 0xFF000000) >> 24;
	out |= (in & 0x00FF0000) >> 8;
	out |= (in & 0x0000FF00) << 8;
	out |= (in & 0x000000FF) << 24;

	return out;
}

static inline uint16_t bswap_16(uint16_t in) {
	uint64_t out = 0;

	out |= (in & 0xFF00) >> 8;
	out |= (in & 0x00FF) << 8;

	return out;
}

struct tpm_chip_data {
	uint8_t locality;
	unsigned long timeout_msec_a, timeout_msec_b;
	unsigned long timeout_msec_c, timeout_msec_d;
	uint16_t address;
};

/* LE to BE */
#define	htobe16(x)	bswap_16((x))
#define	htobe32(x)	bswap_32((x))

/* BE to LE */
#define	be16toh(x)	bswap_16((x))
#define	be32toh(x)	bswap_32((x))

void tpm2_spi_init();

void tpm2_spi_deinit();

#endif /* TPM2_CHIP_H */
