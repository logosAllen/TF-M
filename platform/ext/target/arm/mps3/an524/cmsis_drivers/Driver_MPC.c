/*
 * Copyright (c) 2016-2023 Arm Limited. All rights reserved.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "cmsis_driver_config.h"
#include "RTE_Device.h"
#include "Driver_MPC_Sie.h"

#if (defined (RTE_ISRAM0_MPC) && (RTE_ISRAM0_MPC == 1)) || \
    (defined (RTE_ISRAM1_MPC) && (RTE_ISRAM1_MPC == 1)) || \
    (defined (RTE_ISRAM2_MPC) && (RTE_ISRAM2_MPC == 1)) || \
    (defined (RTE_ISRAM3_MPC) && (RTE_ISRAM3_MPC == 1)) || \
    (defined (RTE_CODE_SRAM_MPC) && (RTE_CODE_SRAM_MPC == 1)) || \
    (defined (RTE_SSRAM1_MPC) && (RTE_SSRAM1_MPC == 1)) || \
    (defined (RTE_SSRAM2_MPC) && (RTE_SSRAM2_MPC == 1)) || \
    (defined (RTE_SSRAM3_MPC) && (RTE_SSRAM3_MPC == 1)) || \
    (defined (RTE_QSPI_MPC) && (RTE_QSPI_MPC == 1)) || \
    (defined (RTE_EFLASH0_MPC) && (RTE_EFLASH0_MPC == 1)) || \
    (defined (RTE_EFLASH1_MPC) && (RTE_EFLASH1_MPC == 1)) || \
    (defined (RTE_BRAM_MPC) && (RTE_BRAM_MPC == 1))

#if (defined (RTE_ISRAM0_MPC) && (RTE_ISRAM0_MPC == 1))
ARM_DRIVER_MPC(ISRAM0_MPC, MPC_ISRAM0_DEV);
#endif /* RTE_ISRAM0_MPC */

#if (defined (RTE_ISRAM1_MPC) && (RTE_ISRAM1_MPC == 1))
ARM_DRIVER_MPC(ISRAM1_MPC, MPC_ISRAM1_DEV);
#endif /* RTE_ISRAM1_MPC */

#if (defined (RTE_ISRAM2_MPC) && (RTE_ISRAM2_MPC == 1))
ARM_DRIVER_MPC(ISRAM2_MPC, MPC_ISRAM2_DEV);
#endif /* RTE_ISRAM2_MPC */

#if (defined (RTE_ISRAM3_MPC) && (RTE_ISRAM3_MPC == 1))
ARM_DRIVER_MPC(ISRAM3_MPC, MPC_ISRAM3_DEV);
#endif /* RTE_ISRAM3_MPC */

#if (defined (RTE_CODE_SRAM_MPC) && (RTE_CODE_SRAM_MPC == 1))
ARM_DRIVER_MPC(CODE_SRAM_MPC, MPC_CODE_SRAM_DEV);
#endif /* RTE_CODE_SRAM_MPC */

#if (defined (RTE_SSRAM1_MPC) && (RTE_SSRAM1_MPC == 1))
ARM_DRIVER_MPC(SSRAM1_MPC, MPC_SSRAM1_DEV);
#endif /* RTE_SSRAM1_MPC */

#if (defined (RTE_SSRAM2_MPC) && (RTE_SSRAM2_MPC == 1))
ARM_DRIVER_MPC(SSRAM2_MPC, MPC_SSRAM2_DEV);
#endif /* RTE_SSRAM2_MPC */

#if (defined (RTE_SSRAM3_MPC) && (RTE_SSRAM3_MPC == 1))
ARM_DRIVER_MPC(SSRAM3_MPC, MPC_SSRAM3_DEV);
#endif /* RTE_SSRAM3_MPC */

#if (defined (RTE_QSPI_MPC) && (RTE_QSPI_MPC == 1))
ARM_DRIVER_MPC(QSPI_MPC, MPC_QSPI_DEV);
#endif /* RTE_QSPI_MPC */

#if (defined (RTE_EFLASH0_MPC) && (RTE_EFLASH0_MPC == 1))
ARM_DRIVER_MPC(EFLASH0_MPC, MPC_EFLASH0_DEV);
#endif /* RTE_EFLASH0_MPC */

#if (defined (RTE_EFLASH1_MPC) && (RTE_EFLASH1_MPC == 1))
ARM_DRIVER_MPC(EFLASH1_MPC, MPC_EFLASH1_DEV);
#endif /* RTE_EFLASH1_MPC */

#if (defined (RTE_BRAM_MPC) && (RTE_BRAM_MPC == 1))
ARM_DRIVER_MPC(BRAM_MPC, MPC_BRAM_DEV);
#endif /* RTE_BRAM_MPC */

#endif
