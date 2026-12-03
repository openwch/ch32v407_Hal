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
