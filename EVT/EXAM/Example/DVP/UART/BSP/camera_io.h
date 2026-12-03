/**
  ******************************************************************************
  * @file    camera_io.h
  * @brief   Camera SCCB GPIO and microsecond timing interface.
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

#ifndef CAMERA_IO_H
#define CAMERA_IO_H

#ifdef __cplusplus
extern "C" {
#endif

#include "ch32v407_hal.h"

void Camera_GPIO_Mode(uint16_t Pin, uint32_t Output);
void Camera_DelayUs(uint32_t Microseconds);

#ifdef __cplusplus
}
#endif

#endif /* CAMERA_IO_H */
