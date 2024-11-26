--------
STM32WBA
--------

TF-M is supported on STM32WBA family

https://www.st.com/en/microcontrollers-microprocessors/stm32wba-series.html


Directory content
^^^^^^^^^^^^^^^^^

- stm/common/stm32wbaxx/stm32wbaxx_hal:
   Content from https://github.com/STMicroelectronics/stm32wbaxx_hal_driver

- stm/common/stm32wbaxx/Device:
   Content from https://github.com/STMicroelectronics/cmsis_device_wba

- stm/common/stm32wbaxx/secure:
   stm32wbaxx Secure porting adaptation from https://github.com/STMicroelectronics/STM32CubeWBA.git (Projects/NUCLEO_WBA52CG/Applications/TFM)

- stm/common/stm32wbaxx/boards:
   Adaptation and tools specific to stm32 board using stm32wbaxx soc from https://github.com/STMicroelectronics/STM32CubeWBA.git
   for wba5 : (Projects/NUCLEO_WBA52CG/Applications/TFM)
   for wba6 : (Projects/NUCLEO_WBA52CG/Applications/ROT)

- stm/common/stm32wbaxx/CMSIS_Driver:
   Flash and uart driver for stm32wbaxx platform

- stm/common/stm32wbaxx/Native_Driver:
   Random generator and tickless implementation

Specific Software Requirements
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

STM32_Programmer_CLI is required.(see https://www.st.com/en/development-tools/stm32cubeprog.html)

Limitations to Consider When Using the Platform
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
Support TF-M without bl2, FWU desactiveted (limitation to fix)

Write software on target
^^^^^^^^^^^^^^^^^^^^^^^^
In build folder (api_ns):

for nucleo_wba52cg:

  - ``postbuild.sh``: Updates regression.sh and TFM_UPDATE.sh scripts according to flash_layout.h
  - ``regression.sh``: Erases flash and configures option bytes on target
  - ``TFM_UPDATE.sh``: Programs TFM secure and non-secure appli, and provisions target

for stm32wba65i-dk:

  - ``postbuild.sh``: Updates regression.sh and TFM_UPDATE.sh scripts according to flash_layout.h
  - ``regression.sh``: Erases flash and configures option bytes on target
  - ``TFM_UPDATE.sh``: Programs TFM secure and non-secure appli, and provisions target

Connects board to ST-Link USB, then executes the 3 scripts in following order, to program the target:
postbuild.sh, regression.sh, TFM_UPDATE.sh

The virtual com port from STLINK is used for TFM Applications log and serial port configuration should be:

  - Baud rate    = 115200
  - Data         = 8 bits
  - Parity       = none
  - Stop         = 1 bit
  - Flow control = none

-------------

*Copyright (c) 2024 STMicroelectronics. All rights reserved.*
*SPDX-License-Identifier: BSD-3-Clause*