/**
  ******************************************************************************
  * @file    ch32v407_ll_exti.c
  * @author  MCU Application Team
  * @brief   EXTI LL module driver.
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
#include "ch32v407_ll_exti.h"
#ifdef  USE_FULL_ASSERT
#include "ch32_assert.h"
#else
#define assert_param(expr) ((void)0U)
#endif

/** @addtogroup CH32V407_LL_Driver
  * @{
  */

#if defined (EXTI)

/* ========================================================================== */
/*                     CH32V407 LL EXTI implementation                        */
/* ========================================================================== */

/* Exported functions --------------------------------------------------------*/
/**
  * @brief  Initialize the EXTI lines according to the specified parameters.
  * @param  EXTI_InitStruct pointer to a @ref LL_EXTI_InitTypeDef structure
  * @retval An ErrorStatus enumeration value (READY, the CH32 success value)
  */
ErrorStatus LL_EXTI_Init(LL_EXTI_InitTypeDef *EXTI_InitStruct)
{
  /* Configure the edge trigger */
  switch (EXTI_InitStruct->Trigger)
  {
    case LL_EXTI_TRIGGER_RISING:
      LL_EXTI_EnableRisingTrig_0_31(EXTI_InitStruct->Line_0_31);
      LL_EXTI_DisableFallingTrig_0_31(EXTI_InitStruct->Line_0_31);
      break;

    case LL_EXTI_TRIGGER_FALLING:
      LL_EXTI_EnableFallingTrig_0_31(EXTI_InitStruct->Line_0_31);
      LL_EXTI_DisableRisingTrig_0_31(EXTI_InitStruct->Line_0_31);
      break;

    case LL_EXTI_TRIGGER_RISING_FALLING:
      LL_EXTI_EnableRisingTrig_0_31(EXTI_InitStruct->Line_0_31);
      LL_EXTI_EnableFallingTrig_0_31(EXTI_InitStruct->Line_0_31);
      break;

    case LL_EXTI_TRIGGER_NONE:
    default:
      LL_EXTI_DisableRisingTrig_0_31(EXTI_InitStruct->Line_0_31);
      LL_EXTI_DisableFallingTrig_0_31(EXTI_InitStruct->Line_0_31);
      break;
  }

  /* Configure the interrupt or the event */
  switch (EXTI_InitStruct->Mode)
  {
    case LL_EXTI_MODE_EVENT:
      if (EXTI_InitStruct->LineCommand == LL_EXTI_LINE_ENABLE)
      {
        LL_EXTI_EnableEvent_0_31(EXTI_InitStruct->Line_0_31);
      }
      else
      {
        LL_EXTI_DisableEvent_0_31(EXTI_InitStruct->Line_0_31);
      }
      break;

    case LL_EXTI_MODE_IT:
    default:
      if (EXTI_InitStruct->LineCommand == LL_EXTI_LINE_ENABLE)
      {
        LL_EXTI_EnableIT_0_31(EXTI_InitStruct->Line_0_31);
      }
      else
      {
        LL_EXTI_DisableIT_0_31(EXTI_InitStruct->Line_0_31);
      }
      break;
  }

  return SUCCESS;
}

/**
  * @brief  De-initialize the EXTI registers.
  * @retval An ErrorStatus enumeration value (READY, the CH32 success value)
  */
ErrorStatus LL_EXTI_DeInit(void)
{
  /* Disable every line */
  WRITE_REG(EXTI->INTENR, 0x00000000U);
  WRITE_REG(EXTI->EVENR, 0x00000000U);
  WRITE_REG(EXTI->RTENR, 0x00000000U);
  WRITE_REG(EXTI->FTENR, 0x00000000U);

  /* Clear the pending flags */
  WRITE_REG(EXTI->INTFR, LL_EXTI_LINE_ALL);

  return SUCCESS;
}

/**
  * @brief  Set each field of a @ref LL_EXTI_InitTypeDef structure to its default value.
  * @param  EXTI_InitStruct pointer to a @ref LL_EXTI_InitTypeDef structure
  * @retval None
  */
void LL_EXTI_StructInit(LL_EXTI_InitTypeDef *EXTI_InitStruct)
{
  EXTI_InitStruct->Line_0_31   = LL_EXTI_LINE_NONE;
  EXTI_InitStruct->Mode        = LL_EXTI_MODE_IT;
  EXTI_InitStruct->Trigger     = LL_EXTI_TRIGGER_NONE;
  EXTI_InitStruct->LineCommand = LL_EXTI_LINE_DISABLE;
}

#endif /* defined (EXTI) */

/**
  * @}
  */

#endif /* USE_FULL_LL_DRIVER || CH32V407 */

