/*
 * Copyright (c) 2021-2022 ARM Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * $Date:        19. Oct 2021
 * $Revision:    V1.0
 *
 * Project:      ATU (Address Translation Unit) Driver definitions
 */

/* History:
 *  Version 1.00
 *    Initial release
 */

#ifndef DRIVER_ATU_H_
#define DRIVER_ATU_H_

#ifdef  __cplusplus
extern "C"
{
#endif

#include "Driver_Common.h"

#define ARM_ATU_API_VERSION ARM_DRIVER_VERSION_MAJOR_MINOR(1,0)  /* API version */

/**
\brief ATU Region Parameters
*/
typedef struct _ATU_Region_Params {
  uint64_t phys_addr;  ///< Start of Physical Address
  uint32_t log_addr;   ///< Start of Logical Address
  uint32_t size;       ///< Window size
  uint8_t  region;     ///< Region number
} ATU_Region_Params;

// Function documentation
/**
  \fn          int32_t ARM_ATU_Initialize (const ATU_Region_Params *params)
  \brief       Initialize ATU Interface.
  \param[in]   params  Pointer to \ref ATU_Region_Params
  \return      \ref execution_status

  \fn          int32_t ARM_ATU_Uninitialize (const ATU_Region_Params *params)
  \brief       De-initialize ATU Interface.
  \param[in]   params  Pointer to \ref ATU_Region_Params
  \return      \ref execution_status
*/

/**
\brief Access structure of the ATU Driver.
*/
typedef struct _ARM_DRIVER_ATU {
  int32_t (*Initialize)  (const ATU_Region_Params *params); ///< Pointer to \ref ARM_ATU_Initialize : Initialize ATU Interface.
  int32_t (*Uninitialize)(const ATU_Region_Params *params); ///< Pointer to \ref ARM_ATU_Uninitialize : De-initialize ATU Interface.
} const ARM_DRIVER_ATU;

#ifdef  __cplusplus
}
#endif

#endif /* DRIVER_ATU_H_ */
