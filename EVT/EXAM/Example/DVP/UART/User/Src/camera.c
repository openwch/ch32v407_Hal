/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    camera.c
  * @brief   Camera selection and JPEG initialization.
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
#include "camera.h"
#include <stdio.h>
#include "app_config.h"
#if CAMERA_SELECT == OV2640_Module
#include "ov2640.h"
#else
#include "ov5640.h"
#if JPEG_BLOCK_BYTES != OV5640_JPEG_TRANSFER_BYTES
#error OV5640_JPEG_transfer_width_must_match_the_DVP_DMA_block_size
#endif
#endif

/**
  * @brief  Initialize the selected sensor and configure JPEG output.
  * @retval None
  */
void Camera_Init(void)
{
#if CAMERA_SELECT == OV2640_Module
  while ((OV2640_Init() != 0U) ||
         (OV2640_JPEG_Mode_Init(CAMERA_JPEG_WIDTH, CAMERA_JPEG_HEIGHT,
                               CAMERA_JPEG_QUALITY) != 0U))
  {
    HAL_Delay(1000U);
  }
  HAL_Delay(1000U);
#else
  while ((OV5640_Init() != OV5640_SUCCESS) ||
         (OV5640_JPEG_Mode_Init(CAMERA_JPEG_WIDTH, CAMERA_JPEG_HEIGHT,
                               CAMERA_JPEG_QUALITY) != OV5640_SUCCESS))
  {
    HAL_Delay(1000U);
  }
#endif
  printf("JPEG %lu x %lu; USART2 TX PA2, 921600 baud.\r\n",
         (unsigned long)CAMERA_JPEG_WIDTH, (unsigned long)CAMERA_JPEG_HEIGHT);
}
