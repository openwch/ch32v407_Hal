/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    ch32v407_it.h
  * @brief   Interrupt handler declarations for PVD_VoltageJudger.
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
  void PVD_IRQHandler(void);

#ifdef __cplusplus
}
#endif

#endif /* CH32V407_IT_H */
