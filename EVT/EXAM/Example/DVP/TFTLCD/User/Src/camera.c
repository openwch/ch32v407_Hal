/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    camera.c
  * @brief   Configure the selected RGB565 camera using the BSP component.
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
#include "camera.h"
#include <stdio.h>
#if CAMERA_SELECT == OV2640_Module
#include "ov2640.h"
#else
#include "ov5640.h"
#endif

/**
  * @brief  Initialize the selected camera and its original RGB565 video mode.
  * @note   The module wiring and external XCLK source match the WCH example.
  * @retval None
  */
void Camera_Init(void)
{
#if CAMERA_SELECT == OV2640_Module
  while (OV2640_Init() != 0U)
  {
    printf("Camera Initialize failed.\r\n");
    HAL_Delay(1000U);
  }
  printf("Camera Initialize Success.\r\n");
  HAL_Delay(1000U);
  OV2640_RGB565_Mode_Init();
  HAL_Delay(1000U);
#else
  while (OV5640_Init() != 0U)
  {
    printf("Camera Initialize failed.\r\n");
    HAL_Delay(1000U);
  }
  printf("Camera Initialize Success.\r\n");
  OV5640_RGB565_Mode_Init();
  HAL_Delay(500U);
#endif
  printf("RGB565 Mode...\r\n");
}
