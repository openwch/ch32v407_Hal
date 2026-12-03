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

#define APP_SUPPLY_VDD 0U
#define APP_SUPPLY_VBAT 1U
#ifndef APP_RETENTION_SUPPLY
#define APP_RETENTION_SUPPLY APP_SUPPLY_VDD
#endif
#ifndef APP_RAM_LOW_VOLTAGE
#define APP_RAM_LOW_VOLTAGE 1U
#endif
#if (APP_RETENTION_SUPPLY != APP_SUPPLY_VDD) && (APP_RETENTION_SUPPLY != APP_SUPPLY_VBAT)
#error Invalid APP_RETENTION_SUPPLY
#endif
#if (APP_RAM_LOW_VOLTAGE != 0U) && (APP_RAM_LOW_VOLTAGE != 1U)
#error Invalid APP_RAM_LOW_VOLTAGE
#endif

#endif /* APP_CONFIG_H */
