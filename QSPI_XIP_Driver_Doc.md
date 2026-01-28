# MPS3 & Corstone-1000 QSPI Flash XIP Driver Documentation

This document details the QSPI Flash XIP (Execute in Place) driver implementation for ARM MPS3 platforms, specifically focusing on the **Corstone-1000** target as requested.

## Overview

On these platforms (MPS3 with Corstone-300/310/1000), the QSPI Flash controller allows switching between two modes:
1.  **QSPI Mode**: The controller is accessible via software registers for issuing commands (read ID, program, erase). This is used for flash programming.
2.  **XIP Mode**: The controller maps the flash memory directly into the system address map, allowing the processor to fetch instructions and read data directly (Execute In Place).

The switching mechanism is handled by a System Configuration Control (SCC) register which controls a multiplexer (MUX).

## Relevant Files

The low-level driver handling the Xilinx AXI QSPI controller is located at:

*   **Header**: `platform/ext/target/arm/drivers/qspi/xilinx_pg153_axi/xilinx_pg153_axi_qspi_controller_drv.h`
*   **Source**: `platform/ext/target/arm/drivers/qspi/xilinx_pg153_axi/xilinx_pg153_axi_qspi_controller_drv.c`

## Driver Implementation

### Header File (`xilinx_pg153_axi_qspi_controller_drv.h`)

```c
/*
 *
 * Copyright (c) 2021-2023, Arm Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef AXI_QSPI_CONTROLLER_DRV_H
#define AXI_QSPI_CONTROLLER_DRV_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Set 1 to enable debug messages */
#define DEBUG_SPI_FLASH         0

#include <stdio.h>
#if (DEBUG_SPI_FLASH == 1)
    #define SPI_FLASH_LOG_MSG(f_, ...) printf((f_), ##__VA_ARGS__)
#else
    #define SPI_FLASH_LOG_MSG(f_, ...)
#endif

/**
 * \brief AXI QSPI error enumeration types
 */
enum axi_qspi_error_t {
    AXI_QSPI_ERR_NONE,
    AXI_QSPI_ERR_WRONG_ARGUMENT,
    AXI_QSPI_ERR_NOT_INITIALIZED
};

/**
 * \brief AXI QSPI device configuration structure
 */
struct axi_qspi_dev_cfg_t {
    const uint32_t base; /*!< AXI QSPI base address */
    const uint32_t scc_base; /*!< SCC base address */
};

/**
 * \brief AXI QSPI controller device structure
 */
struct axi_qspi_dev_t {
    const struct axi_qspi_dev_cfg_t* const cfg;
    bool is_initialized;
};

/**
 * Reset the QSPI controller.
 */
enum axi_qspi_error_t axi_qspi_initialize(struct axi_qspi_dev_t* dev);

/**
 * Unitialize to XIP controller.
 */
void axi_qspi_uninitialize(struct axi_qspi_dev_t* dev);

/**
 * Main function to send data and rcv data through QSPI controller.
 */
enum axi_qspi_error_t spi_transfer_and_receive(struct axi_qspi_dev_t* dev,
        uint8_t *send_buffer, uint8_t *rcv_buffer, uint32_t bytes);

/**
 * Selects the XiP controller by programming the MUX bit.
 */
enum axi_qspi_error_t select_xip_mode(struct axi_qspi_dev_t* dev);

/**
 * Selects the QSPI controller by programming the MUX bit.
 */
enum axi_qspi_error_t select_qspi_mode(struct axi_qspi_dev_t* dev);

#ifdef __cplusplus
}
#endif

#endif /* AXI_QSPI_CONTROLLER_DRV_H */
```

### Source File (`xilinx_pg153_axi_qspi_controller_drv.c`)

```c
/*
 *
 * Copyright (c) 2021-2023, Arm Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cmsis.h"
#include "xilinx_pg153_axi_qspi_controller_drv.h"

__STATIC_INLINE void WRITE_REGISTER(uint32_t reg,
                                    uint32_t mask,
                                    uint32_t val)
{
    uint32_t reg_val = *(volatile uint32_t*)reg;
    reg_val &= ~mask;
    reg_val |= (mask & val);
    *(volatile uint32_t *)reg = reg_val;
}

/* QSPI controller registers */
typedef struct qspi_controller_registers {
    uint8_t    space_1[28];
    uint32_t   dgier;                    /* 0x1C: Global interrupt enable */
    uint32_t   ipisr;                    /* 0x20: Interrupt status */
    uint8_t    space_2[4];
    uint32_t   ipier;                    /* 0x28: Interrupt enable */
    uint8_t    space_3[20];
    uint32_t   srr;                      /* 0x40: Software reset register */
    uint8_t    space_4[28];
    uint32_t   spi_cr;                   /* 0x60: SPI control */
    uint32_t   spi_sr;                   /* 0x64: SPI status */
    uint32_t   spi_dtr;                  /* 0x68: SPI TX FIFO data */
    uint32_t   spi_drr;                  /* 0x6C: SPI RX FIFO data */
    uint32_t   spi_ssr;                  /* 0x70: SPI slave select */
    uint32_t   spi_txf;                  /* 0x74: SPI TX FIFO occupancy */
    uint32_t   spi_rxf;                  /* 0x78: SPI RX FIFO occupancy */
} qspi_controller_registers_t;

#define MODE_REG_OFFSET   0x08  /* Change controller mode */

/* SCC register control */
#define QSPI_READ_WRITE_SELECT_SIGNAL   0x01

#define XIPMODE  0x0  /* XIP controller mode */
#define QSPIMODE 0x1  /* QSPI controller mode */

/* SPI Software Reset Register value. */
#define SRR_RESET_VALUE              0x0000000A

/* SPI Control Register (CR) Masks */
#define CR_ENABLE_MASK         0x00000002 /* System enable */
#define CR_CTRL_MODE_MASK      0x00000004 /* Enable controlling mode */
#define CR_TXFIFO_RESET_MASK   0x00000020 /* Reset transmit FIFO */
#define CR_RXFIFO_RESET_MASK   0x00000040 /* Reset receive FIFO */
#define CR_TRANS_INHIBIT_MASK  0x00000100 /* Transaction inhibit */

#define ENABLE_IER             0x00000004 /* Enable IER */
#define DISABLE_GLOBAL_ITR     0x00000000 /* Disable Global Interrupt */

#define INTR_TX_EMPTY_MASK     0x00000004 /* DTR/TxFIFO is empty */
#define SR_RX_EMPTY_MASK       0x00000001 /* Receive Reg/FIFO is empty */

#define SLAVE_SELECT_MASK      0x00000000
#define SLAVE_DESELECT_MASK    0xFFFFFFFF
#define PAGE_SIZE              256

enum axi_qspi_error_t spi_transfer_and_receive(struct axi_qspi_dev_t* dev,
        uint8_t *send_buffer, uint8_t *rcv_buffer, uint32_t bytes)
{
    uint32_t control_reg;
    uint8_t rcv_data;
    uint32_t j = 0;
    volatile qspi_controller_registers_t *ctrl_regs =
                                (qspi_controller_registers_t*)dev->cfg->base;

    if (!dev->is_initialized) {
        SPI_FLASH_LOG_MSG("%s: not initialized\n\r", __func__);
        return AXI_QSPI_ERR_NOT_INITIALIZED;
    }

    /* FIFO depth is assumed to be PAGE_SIZE */
    /* Max PAGE bytes */
    if ((bytes == 0) || (bytes > PAGE_SIZE)) {
        return AXI_QSPI_ERR_WRONG_ARGUMENT;
    }

    control_reg = ctrl_regs->spi_cr;
    /* Reset fifo and set controlling mode */
    control_reg |= CR_TXFIFO_RESET_MASK | CR_RXFIFO_RESET_MASK |
                                 CR_ENABLE_MASK | CR_CTRL_MODE_MASK;
    /* Transaction disable */
    control_reg |= CR_TRANS_INHIBIT_MASK;
    ctrl_regs->spi_cr = control_reg;

    /* Write to Data Transmit Register */
    /* Even in case of read, there is a need to write dummy data to
       DTR for read to take place. */
    for (uint32_t i = 0; i < bytes; i++) {
        ctrl_regs->spi_dtr = send_buffer[i];
    }

    /* Slave selected */
    ctrl_regs->spi_ssr = SLAVE_SELECT_MASK;

    /* Start the transaction by no longer inhibiting the controller */
    control_reg = ctrl_regs->spi_cr;
    control_reg &= ~CR_TRANS_INHIBIT_MASK;
    ctrl_regs->spi_cr = control_reg;

    /* Polling starts */
    /* Wait for TX FIFO empty */
    while (!(ctrl_regs->ipisr & INTR_TX_EMPTY_MASK));

    /* Clear TX Empty interrupt */
    ctrl_regs->ipisr = INTR_TX_EMPTY_MASK;

    /* Slave de-select */
    ctrl_regs->spi_ssr = SLAVE_DESELECT_MASK;

    /* Loop to read the received data */
    while ((ctrl_regs->spi_sr & SR_RX_EMPTY_MASK) == 0)
    {
        rcv_data = ctrl_regs->spi_drr & 0xFF;
        if (rcv_buffer) {
            rcv_buffer[j++] = rcv_data;
        }
    }

    return AXI_QSPI_ERR_NONE;
}


/**
 * Enable the QSPI controller.
 */
enum axi_qspi_error_t axi_qspi_initialize(struct axi_qspi_dev_t* dev)
{
    volatile qspi_controller_registers_t *ctrl_regs =
                                (qspi_controller_registers_t*)dev->cfg->base;

    if (dev->is_initialized) {
        SPI_FLASH_LOG_MSG("%s: already initialized\n\r", __func__);
        return AXI_QSPI_ERR_NONE;
    }

    /* Switch to QSPI Controller */
    WRITE_REGISTER(dev->cfg->scc_base + MODE_REG_OFFSET,
                   QSPI_READ_WRITE_SELECT_SIGNAL,
                   QSPIMODE);

    /* Reset controller */
    ctrl_regs->srr = SRR_RESET_VALUE;

    /* Enable IER */
    ctrl_regs->ipier = ENABLE_IER;
    /* Disable Global Interrupts */
    ctrl_regs->dgier = DISABLE_GLOBAL_ITR;

    SPI_FLASH_LOG_MSG("%s %s %s QSPI Controller is initialized.\n\r",
            __func__, __DATE__, __TIME__);

    dev->is_initialized = true;
    return AXI_QSPI_ERR_NONE;
}

void axi_qspi_uninitialize(struct axi_qspi_dev_t* dev)
{
    select_xip_mode(dev);
    dev->is_initialized = false;
}

enum axi_qspi_error_t select_xip_mode(struct axi_qspi_dev_t* dev)
{
    if (!dev->is_initialized) {
        return AXI_QSPI_ERR_NOT_INITIALIZED;
    }

    /* Switch to XIP Controller */
    WRITE_REGISTER(dev->cfg->scc_base + MODE_REG_OFFSET,
                   QSPI_READ_WRITE_SELECT_SIGNAL,
                   XIPMODE);

    return AXI_QSPI_ERR_NONE;
}

enum axi_qspi_error_t select_qspi_mode(struct axi_qspi_dev_t* dev)
{
    if (!dev->is_initialized) {
        SPI_FLASH_LOG_MSG("%s: not initialized\n\r", __func__);
        return AXI_QSPI_ERR_NOT_INITIALIZED;
    }

    /* Switch to XIP Controller */
    WRITE_REGISTER(dev->cfg->scc_base + MODE_REG_OFFSET,
                   QSPI_READ_WRITE_SELECT_SIGNAL,
                   QSPIMODE);

    SPI_FLASH_LOG_MSG("Selecting QSPI flash controller.\n\r");

    return AXI_QSPI_ERR_NONE;
}
```

## Integration in Corstone-1000

The Corstone-1000 platform uses this driver in its flash driver implementation.

### Device Definition

In `platform/ext/target/arm/corstone1000/Device/Source/device_definition.c`, the AXI QSPI device structure is defined with the base address and SCC base address:

```c
struct axi_qspi_dev_t AXI_QSPI_DEV_S = {
    .cfg = &AXI_QSPI_DEV_S_CFG,
    .is_initialized = false
};
```

### Usage in CMSIS Driver

In `platform/ext/target/arm/corstone1000/CMSIS_Driver/Driver_Flash.c`, the driver switches modes when needed (note: Corstone-1000 implementation differs slightly from FVP vs hardware, but the principle is the same).

When writing/programming flash:
```c
int32_t Select_Write_Mode_For_Shared_Flash(void)
{
    select_qspi_mode(&AXI_QSPI_DEV_S);
    return ARM_DRIVER_OK;
}
```

When returning to execution (XIP):
```c
int32_t Select_XIP_Mode_For_Shared_Flash(void)
{
    select_xip_mode(&AXI_QSPI_DEV_S);
    return ARM_DRIVER_OK;
}
```

This allows the system to program the flash (e.g. during a firmware update) and then switch back to XIP mode to run the code.
