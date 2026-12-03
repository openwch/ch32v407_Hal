/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    dma.h
  * @brief   LCD DMA configuration interface.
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

#ifndef DMA_H
#define DMA_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

  /* Exported types and functions ----------------------------------------------*/
  extern DMA_HandleTypeDef hdma_lcd;
  void MX_DMA_Init(void);

#ifdef __cplusplus
}
#endif

#endif /* DMA_H */
