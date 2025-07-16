/*
 * Copyright (c) 2025, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdbool.h>
#include <string.h>

#include <stdint.h>
#include "hardware/spi.h"
#include "hardware/gpio.h"
#include "time.h"
#include "tfm_log_unpriv.h"

#include <tpm_client/tpm2.h>
#include <tpm_client/tpm2_chip.h>
#include <tpm_client/tpm2_interface.h>

#include "tfm_log_unpriv.h"

#define ENCODE_LIMIT		128
#define CS_ASSERT_OFFSET	0xD4
#define RETRY_COUNT		50

#define TPM_READ	false
#define TPM_WRITE	true

#define SPI_MISO 23
#define SPI_MOSI 20
#define SPI_CLK  22
#define SPI_CSL  25

extern struct spi_plat *spidev;

static inline void cs_select() {
	asm volatile("nop \n nop \n nop");
	gpio_put(SPI_CSL, 0);  // Active low
	asm volatile("nop \n nop \n nop");
}

static inline void cs_deselect() {
	asm volatile("nop \n nop \n nop");
	gpio_put(SPI_CSL, 1);
	asm volatile("nop \n nop \n nop");
}

/*
 * Reference: TCG PC Client Platform TPM Profile (PTP) Specification v1.05
 * TODO: Implement wait state logic
 */
static int tpm2_spi_start_transaction(uint16_t tpm_reg, bool write, uint8_t len)
{
	int rc;
	uint8_t header[4];

	/* check to make sure len does not exceed the encoding limit */
	if (len > ENCODE_LIMIT) {
		return TPM_INVALID_PARAM;
	}

	/*
	 * 7.4.6 TPM SPI Bit protocol calls for the following header
	 * to be sent to the TPM at the start of every attempted read/write.
	 */

	/* header[0] contains the r/w and the xfer size, if the msb is not
	 * set, the operation is write, if it is set then it is read.
	 * The size of the transfer is encoded, and must not overwrite
	 * the msb, therefore an ENCODE LIMIT of 128 is present.
	 */
	header[0] = ((write) ? 0x00 : 0x80) | (len - 1);

	/*
	 * header[1] contains the address offset 0xD4_xxxx as defined
	 * in the TPM spec, since the CS# is asserted.
	 */
	header[1] = CS_ASSERT_OFFSET;

	/*
	 * header[2] and header[3] contain the address of the register
	 * to be read/written.
	 */
	header[2] = tpm_reg >> 8;
	header[3] = tpm_reg;

    // TODO: Remove magic nums
    rc = spi_write_blocking(spi_default, header, 4);
	if (rc <= 0) {
		return TPM_ERR_TRANSFER;
	}

	return TPM_SUCCESS;
}

void tpm2_spi_deinit(void)
{
    spi_deinit(spi_default);
}

void tpm2_spi_init(void)
{
	uint ret_val = 0;

	// Initialize to 1Mhz
	ret_val = spi_init(spi_default, 10 * 1000 * 1000);
	if(ret_val > 0)
	{
		VERBOSE_UNPRIV_RAW("SPI baud %d\n", ret_val);
	}

	gpio_set_function(SPI_MOSI, GPIO_FUNC_SPI);
	gpio_set_function(SPI_MISO, GPIO_FUNC_SPI);
	gpio_set_function(SPI_CLK, GPIO_FUNC_SPI);

	// Chip select is active-low, so we'll initialise it to a driven-high state
	gpio_init(SPI_CSL);
	gpio_set_dir(SPI_CSL, GPIO_OUT);
	gpio_put(SPI_CSL, 1);

	VERBOSE_UNPRIV_RAW("SPI initialized\n");
}

static int tpm2_fifo_io(uint16_t tpm_reg, bool is_write, uint8_t len, void *val)
{
	int rc;

	cs_select();
	rc = tpm2_spi_start_transaction(tpm_reg, is_write, len);
	if (rc != 0) {
		cs_deselect();
		ERROR_UNPRIV_RAW("%s Header send failed\n", __func__);
		return rc;
	}

	if(is_write) {
		rc = spi_write_blocking(spi_default, val, len);
	}
	else {
		rc = spi_read_blocking(spi_default, 0, val, len);
	}

	cs_deselect();

	if (rc <= 0) {
		return TPM_ERR_TRANSFER;
}

return TPM_SUCCESS;
}

int tpm2_fifo_write_byte(uint16_t tpm_reg, uint8_t val)
{
	return tpm2_fifo_io(tpm_reg, TPM_WRITE, BYTE, &val);
}

int tpm2_fifo_read_byte(uint16_t tpm_reg, uint8_t *val)
{
	return tpm2_fifo_io(tpm_reg, TPM_READ, BYTE, val);
}

int tpm2_fifo_read_chunk(uint16_t tpm_reg, uint8_t len, void *val)
{
	if ((len != BYTE) && (len != WORD) && (len != DWORD)) {
		return TPM_INVALID_PARAM;
	}

	return tpm2_fifo_io(tpm_reg, TPM_READ, len, val);
}
