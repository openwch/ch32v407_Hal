/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    ch32v407_it.h
  * @brief   Interrupt handler declarations for Stop_Mode_RTC_WakeUp.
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
/* USER CODE END Header */

#ifndef CH32V407_IT_H
#define CH32V407_IT_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

  /* Exported types and functions ----------------------------------------------*/
  void NMI_Handler(void);
  void HardFault_Handler(void);
  void SysTick_Handler(void);
#if APP_ENTRY == APP_ENTRY_WFI
  void RTCAlarm_IRQHandler(void);
#endif

#ifdef __cplusplus
}
#endif

#endif /* CH32V407_IT_H */
