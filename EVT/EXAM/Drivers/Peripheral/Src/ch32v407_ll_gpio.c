/**
  ******************************************************************************
  * @file    ch32v407_ll_gpio.c
  * @author  MCU Application Team
  * @brief   GPIO LL module driver.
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
#include "ch32v407_ll_gpio.h"
#ifdef  USE_FULL_ASSERT
#include "ch32_assert.h"
#else
#define assert_param(expr) ((void)0U)
#endif

/** @addtogroup CH32V407_LL_Driver
  * @{
  */

#if defined (GPIOA) || defined (GPIOB) || defined (GPIOC) || defined (GPIOD) || defined (GPIOE) || defined (GPIOF) || defined (GPIOG) || defined (GPIOH) || defined (GPIOI) || defined (GPIOJ) || defined (GPIOK)

/* ========================================================================== */
/*                     CH32V407 LL GPIO implementation                        */
/* ========================================================================== */

/* Private constants ---------------------------------------------------------*/
/** @brief  One pin configuration nibble: CNF[1:0] and MODE[1:0] */
#define GPIO_LL_CONFIG_MASK      (GPIO_CFGLR_MODE0_Msk | GPIO_CFGLR_CNF0_Msk)

/* Exported functions --------------------------------------------------------*/
/**
  * @brief  De-initialize the GPIOx registers (every pin as floating input).
  * @param  GPIOx GPIO Port
  * @retval An ErrorStatus enumeration value (READY, the CH32 success value)
  */
ErrorStatus LL_GPIO_DeInit(GPIO_TypeDef *GPIOx)
{
  assert_param(IS_GPIO_ALL_INSTANCE(GPIOx));

  /* CFGLR and CFGHR reset value: every pin as floating input (0x4 per nibble) */
  WRITE_REG(GPIOx->CFGLR, 0x44444444U);
  WRITE_REG(GPIOx->CFGHR, 0x44444444U);

  /* Output data register reset value */
  WRITE_REG(GPIOx->OUTDR, 0x00000000U);

  return SUCCESS;
}

/**
  * @brief  Initialize the GPIOx pins according to the specified parameters.
  * @param  GPIOx GPIO Port
  * @param  GPIO_InitStruct pointer to a @ref LL_GPIO_InitTypeDef structure
  * @retval An ErrorStatus enumeration value (READY, the CH32 success value)
  */
ErrorStatus LL_GPIO_Init(GPIO_TypeDef *GPIOx, LL_GPIO_InitTypeDef *GPIO_InitStruct)
{
  uint32_t position = 0U;
  uint32_t iocurrent;
  uint32_t config;
  __IO uint32_t *configregister;
  uint32_t registeroffset;

  assert_param(IS_GPIO_ALL_INSTANCE(GPIOx));

  while ((GPIO_InitStruct->Pin >> position) != 0U)
  {
    iocurrent = GPIO_InitStruct->Pin & (1UL << position);

    if (iocurrent != 0U)
    {
      switch (GPIO_InitStruct->Mode)
      {
        case LL_GPIO_MODE_OUTPUT_PP:
          config = LL_GPIO_CONFIG_OUTPUT_PP | GPIO_InitStruct->Speed;
          break;

        case LL_GPIO_MODE_OUTPUT_OD:
          config = LL_GPIO_CONFIG_OUTPUT_OD | GPIO_InitStruct->Speed;
          break;

        case LL_GPIO_MODE_AF_PP:
          config = LL_GPIO_CONFIG_AF_PP | GPIO_InitStruct->Speed;
          break;

        case LL_GPIO_MODE_AF_OD:
          config = LL_GPIO_CONFIG_AF_OD | GPIO_InitStruct->Speed;
          break;

        case LL_GPIO_MODE_ANALOG:
          config = LL_GPIO_CONFIG_INPUT_ANALOG;
          break;

        case LL_GPIO_MODE_INPUT:
        default:
          if (GPIO_InitStruct->Pull == LL_GPIO_PULL_NO)
          {
            config = LL_GPIO_CONFIG_INPUT_FLOAT;
          }
          else
          {
            config = LL_GPIO_CONFIG_INPUT_PULL;

            /* The OUTDR bit selects the pull direction */
            if (GPIO_InitStruct->Pull == LL_GPIO_PULL_UP)
            {
              SET_BIT(GPIOx->BSHR, iocurrent);
            }
            else
            {
              SET_BIT(GPIOx->BCR, iocurrent);
            }
          }
          break;
      }

      /* Pins 0..7 are configured through CFGLR, pins 8..15 through CFGHR */
      configregister = (iocurrent < LL_GPIO_PIN_8) ? &GPIOx->CFGLR : &GPIOx->CFGHR;
      registeroffset = (iocurrent < LL_GPIO_PIN_8) ? (position << 2U) : ((position - 8U) << 2U);

      MODIFY_REG((*configregister),
                 (GPIO_LL_CONFIG_MASK << registeroffset),
                 ((config & 0x0FU) << registeroffset));
    }

    position++;
  }

  return SUCCESS;
}

/**
  * @brief  Set each field of a @ref LL_GPIO_InitTypeDef structure to its default value.
  * @param  GPIO_InitStruct pointer to a @ref LL_GPIO_InitTypeDef structure
  * @retval None
  */
void LL_GPIO_StructInit(LL_GPIO_InitTypeDef *GPIO_InitStruct)
{
  /* Reset GPIO init structure parameters values */
  GPIO_InitStruct->Pin       = LL_GPIO_PIN_ALL;
  GPIO_InitStruct->Mode      = LL_GPIO_MODE_INPUT;
  GPIO_InitStruct->Speed     = LL_GPIO_SPEED_2MHZ;
  GPIO_InitStruct->Pull      = LL_GPIO_PULL_NO;
}

#endif /* defined (GPIOA) || defined (GPIOB) || defined (GPIOC) || defined (GPIOD) || defined (GPIOE) || defined (GPIOF) || defined (GPIOG) || defined (GPIOH) || defined (GPIOI) || defined (GPIOJ) || defined (GPIOK) */

/**
  * @}
  */

#endif /* USE_FULL_LL_DRIVER || CH32V407 */

