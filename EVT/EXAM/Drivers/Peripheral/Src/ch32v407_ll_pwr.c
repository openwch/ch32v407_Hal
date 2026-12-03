/**
  ******************************************************************************
  * @file    ch32v407_ll_pwr.c
  * @author  MCU Application Team
  * @brief   CH32V407 PWR LL module driver.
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

#if defined(USE_FULL_LL_DRIVER)

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_ll_pwr.h"

/** @addtogroup CH32V407_LL_Driver
  * @{
  */

#if defined(PWR)

/** @addtogroup PWR_LL
  * @{
  */

/* Private types -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private constants ---------------------------------------------------------*/
/* Private macros ------------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/

/* Exported functions --------------------------------------------------------*/
/** @addtogroup PWR_LL_Exported_Functions
  * @{
  */
/** @addtogroup PWR_LL_EF_Init
  * @{
  */

/**
  * @brief  De-initialize PWR through its APB1 peripheral reset.
  * @note   This does not issue a backup-domain reset. R32KSTY, R32KVBAT and
  *         RAMLV are documented as backup-reset-only bits; use their explicit
  *         disable functions when a different SRAM configuration is required.
  * @note   EXTEN_CTR (including VDD18 level) is not reset by this operation.
  *         Other peripherals' reset bits and clock enable bits are preserved.
  * @retval READY: PWR peripheral reset has been asserted and released.
  */
ErrorStatus LL_PWR_DeInit(void)
{
  /* Force reset of PWR peripheral. */
  SET_BIT(RCC->PB1PRSTR, RCC_PB1PRSTR_PWRRST_Msk);

  /* Release reset of PWR peripheral. */
  CLEAR_BIT(RCC->PB1PRSTR, RCC_PB1PRSTR_PWRRST_Msk);

  return SUCCESS;
}

/**
  * @}
  */
/**
  * @}
  */
/**
  * @}
  */
#endif /* defined(PWR) */
/**
  * @}
  */

#endif /* USE_FULL_LL_DRIVER */
