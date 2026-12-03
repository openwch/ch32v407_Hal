/**
  ******************************************************************************
  * @file    camera_io.c
  * @brief   Camera SCCB GPIO and timing using the existing HAL time base.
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
  * Adapted from the WCH peripheral examples for the CH32V407 HAL.
  * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
  * This software (modified or not) and binary are used for microcontrollers
  * manufactured by Nanjing Qinheng Microelectronics.
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "camera_io.h"
#include "main.h"

/**
  * @brief  Select the direction of an SCCB pin on GPIOE.
  * @param  Pin GPIO_PIN_2 (SCL) or GPIO_PIN_3 (SDA).
  * @param  Output Nonzero for push-pull output; zero for input with pull-up.
  * @retval None
  */
void Camera_GPIO_Mode(uint16_t Pin, uint32_t Output)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  GPIO_InitStruct.Pin = Pin;
  GPIO_InitStruct.Mode = Output ? GPIO_MODE_OUTPUT_PP : GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = Output ? GPIO_NOPULL : GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);
}

/**
  * @brief  Wait at least the requested number of microseconds.
  * @note   Reads the up-counting SysTick configured by the current HAL. It does
  *         not stop/reprogram SysTick or disturb the HAL millisecond time base.
  * @note   Call from thread context after clock configuration. Interrupts may
  *         extend the delay. Do not change the clock during this function.
  * @param  Microseconds Delay duration in microseconds.
  * @retval None
  */
void Camera_DelayUs(uint32_t Microseconds)
{
  const uint32_t required = SysTick_CTLR_STE_Msk | SysTick_CTLR_STCLK_Msk | SysTick_CTLR_STRE_Msk;
  uint32_t period = (uint32_t)SysTick->CMP + 1U;
  uint32_t cycles = (SystemCoreClock + 999999U) / 1000000U;
  if (Microseconds == 0U)
  {
    return;
  }
  if (((SysTick->CTLR & required) != required) || (period == 0U) || (cycles == 0U))
  {
    Error_Handler();
  }
  while (Microseconds != 0U)
  {
    uint32_t chunk = (Microseconds > 1000U) ? 1000U : Microseconds;
    uint32_t remaining = chunk * cycles + 1U;
    uint32_t previous = (uint32_t)SysTick->CNT;
    while (remaining != 0U)
    {
      uint32_t current = (uint32_t)SysTick->CNT;
      uint32_t elapsed =
          (current >= previous) ? (current - previous) : (period - previous + current);
      if (elapsed >= remaining)
      {
        break;
      }
      remaining -= elapsed;
      previous = current;
    }
    Microseconds -= chunk;
  }
}
