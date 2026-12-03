/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    dvp.c
  * @brief   DVP capture configuration and MSP initialization.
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
#include "dvp.h"

DVP_HandleTypeDef hdvp;

/** @brief Configure capture timing, format and geometry through HAL. */
void MX_DVP_Init(void)
{
  hdvp.Instance = DVP;
  hdvp.Init.PCKPolarity = DVP_PCKPOLARITY_RISING;
  hdvp.Init.HSPolarity = DVP_HSPOLARITY_HIGH;
  hdvp.Init.VSPolarity = DVP_VSPOLARITY_HIGH;
  hdvp.Init.ExtendedDataMode = DVP_EXTEND_DATA_8B;
  hdvp.Init.JPEGMode = DVP_JPEG_ENABLE;
#if CAMERA_SELECT == OV5640_Module
  /* Reception is already paused during UART transmission. Accept the next
     available frame instead of adding a four-frame sampling interval. */
  hdvp.Init.CaptureRate = DVP_CR_ALL_FRAME;
#else
  /* Preserve the original OV2640 capture-rate setting. */
  hdvp.Init.CaptureRate = DVP_CR_ALL_FRAME;
#endif
  hdvp.Init.RowNumber = 0U;
  /* JPEG DMA block size in bytes; independent of the sensor pixel width. */
  hdvp.Init.ColumnNumber = JPEG_BLOCK_BYTES;
  if (HAL_DVP_Init(&hdvp) != HAL_OK)
  {
    Error_Handler();
  }
}

/** @brief Enable the peripheral after Camera_Init has configured sensor pins. */
void HAL_DVP_MspInit(DVP_HandleTypeDef *handle)
{
  if (handle->Instance == DVP)
  {
    __HAL_RCC_DVP_CLK_ENABLE();
    __HAL_RCC_DVP_FORCE_RESET();
    __HAL_RCC_DVP_RELEASE_RESET();
    HAL_NVIC_SetPriority(DVP_IRQn, 1U, 0U);
    HAL_NVIC_EnableIRQ(DVP_IRQn);
  }
}

/** @brief Release the board DVP interrupt and peripheral clock. */
void HAL_DVP_MspDeInit(DVP_HandleTypeDef *handle)
{
  if (handle->Instance == DVP)
  {
    HAL_NVIC_DisableIRQ(DVP_IRQn);
    __HAL_RCC_DVP_CLK_DISABLE();
  }
}
