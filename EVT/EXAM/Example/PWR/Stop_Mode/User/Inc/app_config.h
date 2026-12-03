/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_config.h
  * @brief   Build-time choices; defaults match the WCH example.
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
#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#define APP_ENTRY_WFI 0U
#define APP_ENTRY_WFE 1U
#ifndef APP_ENTRY
#define APP_ENTRY APP_ENTRY_WFE
#endif
#if (APP_ENTRY != APP_ENTRY_WFI) && (APP_ENTRY != APP_ENTRY_WFE)
#error Invalid APP_ENTRY
#endif

#define APP_STOP_MAIN 0U
#define APP_STOP_LOW_POWER 1U
#ifndef APP_STOP_REGULATOR
#define APP_STOP_REGULATOR APP_STOP_MAIN
#endif
#if (APP_STOP_REGULATOR != APP_STOP_MAIN) && (APP_STOP_REGULATOR != APP_STOP_LOW_POWER)
#error Invalid APP_STOP_REGULATOR
#endif

#endif /* APP_CONFIG_H */
