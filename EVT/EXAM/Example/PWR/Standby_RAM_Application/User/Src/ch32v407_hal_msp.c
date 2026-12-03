/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    ch32v407_hal_msp.c
  * @brief   Global MSP initialization for this CH32V407 example.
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
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/** @brief Preserve the original package-dependent unused-pin pull-down policy. */
void HAL_MspInit(void)
{
  /* Enable the alternate-function and power interface clocks. */
  __HAL_RCC_AFIO_CLK_ENABLE();
  __HAL_RCC_PWR_CLK_ENABLE();

  /* USER CODE BEGIN MspInit 1 */
  GPIO_InitTypeDef gpio = {0};
  uint32_t chip = ((HAL_GetDEVID() << 16U) | HAL_GetREVID()) & ~0xF0U;
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
  gpio.Mode = GPIO_MODE_INPUT;
  gpio.Pull = GPIO_PULLDOWN;
  if ((chip == 0x46720002U) || (chip == 0x46710001U))
  {
    if (chip == 0x46720002U)
    {
      gpio.Pin = GPIO_PIN_2;
      HAL_GPIO_Init(GPIOB, &gpio);
    }
    gpio.Pin = GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9;
    HAL_GPIO_Init(GPIOC, &gpio);
    gpio.Pin = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 |
               GPIO_PIN_7 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13;
    if (chip == 0x46710001U)
    {
      gpio.Pin |= GPIO_PIN_14 | GPIO_PIN_15;
    }
    HAL_GPIO_Init(GPIOD, &gpio);
    gpio.Pin = (chip == 0x46720002U) ? 0x1FFFU : 0x00FCU;
    HAL_GPIO_Init(GPIOE, &gpio);
  }
  /* USER CODE END MspInit 1 */
}
