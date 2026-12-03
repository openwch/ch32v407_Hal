/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    system_ch32v407.h
  * @brief   CH32V407 HAL system_ch32v407 implementation for the PWR/DVP examples.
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
  * CH32V407 adaptation based on the WCH reference manual and peripheral library.
  * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
  * For use with microcontrollers manufactured by Nanjing Qinheng Microelectronics.
  ******************************************************************************
  */
/* USER CODE END Header */
#ifndef SYSTEM_CH32V407_H
#define SYSTEM_CH32V407_H
#include <stdint.h>
extern uint32_t SystemCoreClock;
extern uint32_t SystemClock;
void SystemInit(void);
void SystemCoreClockUpdate(void);
#endif
