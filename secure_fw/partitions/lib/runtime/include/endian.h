/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef _ENDIAN_H_
#define _ENDIAN_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Conveniently, the compiler is smart enough to make this a single-instruction
 * endianness reversal where the architecture has such an instruction
 */
static inline uint16_t bswap_16(uint16_t in)
{
    uint64_t out = 0;

    out |= (in & 0xFF00) >> 8;
    out |= (in & 0x00FF) << 8;

    return out;
}

static inline uint32_t bswap_32(uint32_t in)
{
    uint32_t out = 0;

    out |= (in & 0xFF000000) >> 24;
    out |= (in & 0x00FF0000) >> 8;
    out |= (in & 0x0000FF00) << 8;
    out |= (in & 0x000000FF) << 24;

    return out;
}

static inline uint64_t bswap_64(uint64_t in)
{
    uint64_t out = 0;

    out |= (in & 0xFF00000000000000) >> 56;
    out |= (in & 0x00FF000000000000) >> 40;
    out |= (in & 0x0000FF0000000000) >> 24;
    out |= (in & 0x000000FF00000000) >> 8;
    out |= (in & 0x00000000FF000000) << 8;
    out |= (in & 0x0000000000FF0000) << 24;
    out |= (in & 0x000000000000FF00) << 40;
    out |= (in & 0x00000000000000FF) << 56;

    return out;
}

/* LE to BE */
#define htobe16(x)  bswap_16((x))
#define htobe32(x)  bswap_32((x))

/* BE to LE */
#define be16toh(x)  bswap_16((x))
#define be32toh(x)  bswap_32((x))

#ifdef __cplusplus
}
#endif

#endif /*_ENDIAN_H_*/
