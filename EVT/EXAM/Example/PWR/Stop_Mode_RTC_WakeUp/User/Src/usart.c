/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    usart.c
  * @brief   USART1 configuration for this example.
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
#include "usart.h"

/* Exported variables ---------------------------------------------------------*/
UART_HandleTypeDef huart1;

void MX_USART1_UART_Init(void)
{
  /* Low-power GPIO setup may have changed the TX pin. Re-run the HAL MSP path. */
  if (huart1.gState != HAL_UART_STATE_RESET)
  {
    if (HAL_UART_DeInit(&huart1) != HAL_OK)
    {
      Error_Handler();
    }
  }
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200U;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;

  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief UART MSP initialization: TX pin and peripheral clock.
  * @param handle UART handle.
  * @retval None
  */
void HAL_UART_MspInit(UART_HandleTypeDef *handle)
{
  GPIO_InitTypeDef gpio = {0};
  if (handle->Instance == USART1)
  {
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USART1_CLK_ENABLE();
    gpio.Pin = GPIO_PIN_9;
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &gpio);
  }
}

/* USER CODE BEGIN 1 */
/**
  * @brief  Retarget the template's standard output to the example UART.
  * @param  ch Character to transmit.
  * @retval The transmitted character.
  */
int __io_putchar(int ch)
{
  uint8_t data = (uint8_t)ch;
  if (HAL_UART_Transmit(&huart1, &data, 1U, HAL_MAX_DELAY) != HAL_OK)
  {
    Error_Handler();
  }
  return ch;
}

/* The example configures a transmit-only console. */
int __io_getchar(void)
{
  return -1;
}
/* USER CODE END 1 */
