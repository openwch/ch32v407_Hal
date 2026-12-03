/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_config.h
  * @brief   Camera application configuration.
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
#ifndef APP_CONFIG_H
#define APP_CONFIG_H
#define OV2640_Module 0
#define OV5640_Module 1
#ifndef CAMERA_SELECT
#define CAMERA_SELECT OV5640_Module
#endif
#if CAMERA_SELECT == OV2640_Module
#define CAMERA_WIDTH 320U
#define CAMERA_HEIGHT 240U
#elif CAMERA_SELECT == OV5640_Module
#define CAMERA_WIDTH 320U
#define CAMERA_HEIGHT 240U
#else
#error Unsupported camera
#endif
#endif
