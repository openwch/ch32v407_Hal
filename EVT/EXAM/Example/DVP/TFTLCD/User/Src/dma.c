/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    dma.c
  * @brief   DMA2 channel 5 configuration for the LCD data port.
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
#include "dma.h"

DMA_HandleTypeDef hdma_lcd;

void MX_DMA_Init(void)
{
  __HAL_RCC_DMA2_CLK_ENABLE();
  hdma_lcd.Instance = DMA2_Channel5;
  hdma_lcd.Init.Direction = DMA_MEMORY_TO_MEMORY;
  hdma_lcd.Init.PeriphInc = DMA_PINC_ENABLE;
  hdma_lcd.Init.MemInc = DMA_MINC_DISABLE;
  hdma_lcd.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
  hdma_lcd.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
  hdma_lcd.Init.Mode = DMA_NORMAL;
  hdma_lcd.Init.Priority = DMA_PRIORITY_MEDIUM;
  if (HAL_DMA_Init(&hdma_lcd) != HAL_OK)
  {
    Error_Handler();
  }
}
