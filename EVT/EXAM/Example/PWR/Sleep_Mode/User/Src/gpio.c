/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.c
  * @brief   GPIO low-power and wakeup configuration for Sleep_Mode.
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
#include "gpio.h"

/** @brief Configure unused GPIO pins as inputs with pull-down resistors. */
void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef gpio = {0};
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_AFIO_CLK_ENABLE();
  __HAL_AFIO_REMAP_SWJ_DISABLE();
  gpio.Pin = GPIO_PIN_All;
  gpio.Mode = GPIO_MODE_INPUT;
  gpio.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOA, &gpio);
  HAL_GPIO_Init(GPIOB, &gpio);
  HAL_GPIO_Init(GPIOC, &gpio);
  HAL_GPIO_Init(GPIOD, &gpio);
  HAL_GPIO_Init(GPIOE, &gpio);

  /* PB0 is the wakeup source: rising-edge interrupt or event. */
  gpio.Pin = GPIO_PIN_0;
  gpio.Mode = (APP_ENTRY == APP_ENTRY_WFE) ? GPIO_MODE_EVT_RISING : GPIO_MODE_IT_RISING;
  gpio.Pull = GPIO_PULLDOWN;
  __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_0);
  HAL_GPIO_Init(GPIOB, &gpio);
  if (APP_ENTRY == APP_ENTRY_WFI)
  {
    HAL_NVIC_ClearPendingIRQ(EXTI0_IRQn);
    HAL_NVIC_SetPriority(EXTI0_IRQn, 1U, 0U);
    HAL_NVIC_EnableIRQ(EXTI0_IRQn);
  }
}
