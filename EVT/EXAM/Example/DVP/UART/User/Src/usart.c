/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    usart.c
  * @brief   USART2 configuration for this example.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2017 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "usart.h"

/* Exported variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;

void MX_USART2_UART_Init(void)
{
  /* Reinitialize the peripheral if this configuration is applied again. */
  if (huart2.gState != HAL_UART_STATE_RESET)
  {
    if (HAL_UART_DeInit(&huart2) != HAL_OK)
    {
      Error_Handler();
    }
  }
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 921600U;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;

  if (HAL_UART_Init(&huart2) != HAL_OK)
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
  if (handle->Instance == USART2)
  {
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_USART2_CLK_ENABLE();
    gpio.Pin = GPIO_PIN_2;
    gpio.Mode = GPIO_MODE_AF_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &gpio);
  }
}

/** @brief Send a JPEG frame in bounded HAL UART chunks. */
void UART_SendFrame(const uint8_t *data, uint32_t count)
{
  while (count != 0U)
  {
    uint16_t chunk = (count > 1024U) ? 1024U : (uint16_t)count;
    if (HAL_UART_Transmit(&huart2, data, chunk, 1000U) != HAL_OK)
    {
      Error_Handler();
    }
    count -= chunk;
    data += chunk;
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
  if (HAL_UART_Transmit(&huart2, &data, 1U, HAL_MAX_DELAY) != HAL_OK)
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
