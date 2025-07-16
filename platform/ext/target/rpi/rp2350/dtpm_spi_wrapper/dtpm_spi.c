/*
 *  SPDX-License-Identifier: BSD-3-Clause
 *  SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 */

#include <stdint.h>

#include "tpm_client/gpio_spi.h"
#include "tfm_log.h"

#include "hardware/spi.h"
#include "hardware/gpio.h"

static struct spi_plat gpio_spidev;

static inline void cs_select() {
	asm volatile("nop \n nop \n nop");
	gpio_put(gpio_spidev.gpio_data.cs_gpio, 0);  // Active low
	asm volatile("nop \n nop \n nop");
}

static inline void cs_deselect() {
	asm volatile("nop \n nop \n nop");
	gpio_put(gpio_spidev.gpio_data.cs_gpio, 1);
	asm volatile("nop \n nop \n nop");
}

static void gpio_spi_start(void)
{
    cs_select();
}

static void gpio_spi_stop(void)
{
    cs_deselect();
    spi_deinit(spi_default);
}

static void gpio_spi_get_access(void)
{
    int ret_val;
	// Initialize to 1Mhz
	ret_val = spi_init(spi_default, 10 * 1000 * 1000);
	if (ret_val >= 0) {
        return;
	}

    ERROR("SPI init failed");
}

static int gpio_spi_xfer(unsigned int bytes, const void *out, void *in)
{

	int ret;

	if ((out == NULL) && (in == NULL)) {
		return -1;
	}

	ret = spi_write_read_blocking(spi_default, out, in, bytes);
	if (ret <= 0) {
		return -1;
	}

	return 0;
}

struct spi_ops gpio_spidev_ops = {
	.get_access	= gpio_spi_get_access,
	.start		= gpio_spi_start,
	.stop		= gpio_spi_stop,
	.xfer		= gpio_spi_xfer,
};

struct spi_plat *gpio_spi_init(struct gpio_spi_data *gpio_spi_data)
{
	gpio_set_function(gpio_spi_data->mosi_gpio, GPIO_FUNC_SPI);
	gpio_set_function(gpio_spi_data->miso_gpio, GPIO_FUNC_SPI);
	gpio_set_function(gpio_spi_data->sclk_gpio, GPIO_FUNC_SPI);

	// Chip select is active-low, so we'll initialise it to a driven-high state
	gpio_init(gpio_spi_data->cs_gpio);
	gpio_set_dir(gpio_spi_data->cs_gpio, GPIO_OUT);
	gpio_put(gpio_spi_data->cs_gpio, 1);

	gpio_spidev.gpio_data = *gpio_spi_data;
	gpio_spidev.ops = &gpio_spidev_ops;

	VERBOSE("SPI initialized\n");

	return &gpio_spidev;
}
