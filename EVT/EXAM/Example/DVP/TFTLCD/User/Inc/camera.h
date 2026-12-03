/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    camera.h
  * @brief   Camera sensor and software SCCB application interface.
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

#ifndef CAMERA_H
#define CAMERA_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

  /* Exported types and functions ----------------------------------------------*/
  void Camera_Init(void);

#ifdef __cplusplus
}
#endif

#endif /* CAMERA_H */
