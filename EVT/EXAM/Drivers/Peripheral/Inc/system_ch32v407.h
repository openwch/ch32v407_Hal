/**
  ******************************************************************************
  * @file    system_ch32v407.h
  * @author  MCU Application Team
  * @brief   Device System Source File for the CH32V407 (Qingke RISC-V3V).
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2017 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  * @note CH32V407-PORT:
  *   Derived from the corresponding STMicroelectronics STM32F4xx HAL driver
  *   source file. This file has been adapted for the CH32V407 (Qingke RISC-V3V).
  *   Modifications are limited to the MSP layer and register access macros
  *   under the guidance of the CH32V407 reference manual.
  *   ST HAL API names, parameters and return semantics are preserved.
  *   Adaptations: Copyright (c) 2026 Adapt-HAL-V407-MRRS-AI.
  ******************************************************************************
  */

/** @addtogroup CMSIS
  * @{
  */

/** @addtogroup ch32v407_system
  * @{
  */

/**
  * @brief Define to prevent recursive inclusion
  */
#ifndef __CH32V407_SYSTEM_H
#define __CH32V407_SYSTEM_H

#ifdef __cplusplus
extern "C" {
#endif
#include "stdint.h"
/** @addtogroup CH32V407_System_Includes
  * @{
  */

/**
  * @}
  */


/** @addtogroup CH32V407_System_Exported_types
  * @{
  */
/* This variable is updated in three ways:
    1) by calling CMSIS function SystemCoreClockUpdate()
    2) by calling HAL API function HAL_RCC_GetSysClockFreq()
    3) each time HAL_RCC_ClockConfig() is called to configure the system clock frequency
       Note: If you use this function to configure the system clock; then there
             is no need to call the 2 first functions listed above, since SystemCoreClock
             variable is updated automatically.
*/
extern uint32_t SystemCoreClock;          /*!< System Clock Frequency (Core Clock) */

extern const uint8_t  AHBPrescTable[16];    /*!< AHB prescalers table values */
extern const uint8_t  APBPrescTable[8];     /*!< APB prescalers table values */

/**
  * @}
  */

/** @addtogroup CH32V407_System_Exported_Constants
  * @{
  */

/**
  * @}
  */

/** @addtogroup CH32V407_System_Exported_Macros
  * @{
  */

/**
  * @}
  */

/** @addtogroup CH32V407_System_Exported_Functions
  * @{
  */

extern void SystemInit(void);
extern void SystemCoreClockUpdate(void);
/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /*__CH32V407_SYSTEM_H */

/**
  * @}
  */

/**
  * @}
  */
