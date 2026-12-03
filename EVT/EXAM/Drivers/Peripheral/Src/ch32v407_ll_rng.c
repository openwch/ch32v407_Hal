/**
  ******************************************************************************
  * @file    ch32v407_ll_rng.c
  * @author  MCU Application Team
  * @brief   RNG LL module driver.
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
#if defined(USE_FULL_LL_DRIVER) || defined(CH32V407)

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_ll_rng.h"

#ifdef  USE_FULL_ASSERT
#include "ch32_assert.h"
#else
#define assert_param(expr) ((void)0U)
#endif /* USE_FULL_ASSERT */

/** @addtogroup CH32V407_LL_Driver
  * @{
  */

#if defined (RNG)

/* CH32V407 LL RNG implementation */

/**
  * @brief  De-initialize the RNG.
  * @param  RNGx RNG Instance
  * @retval An ErrorStatus enumeration value (READY, the CH32 success value)
  */
ErrorStatus LL_RNG_DeInit(RNG_TypeDef *RNGx)
{
  /* Disable the random number generator */
  LL_RNG_Disable(RNGx);

  return SUCCESS;
}


#endif /* RNG */

/**
  * @}
  */

#endif /* USE_FULL_LL_DRIVER || CH32V407 */

