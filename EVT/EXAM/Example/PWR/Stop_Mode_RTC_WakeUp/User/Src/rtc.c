/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    rtc.c
  * @brief   RTC alarm and EXTI17 configuration for Stop_Mode_RTC_WakeUp.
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

/* Includes ------------------------------------------------------------------*/
#include "rtc.h"

RTC_HandleTypeDef hrtc;

/** @brief Reset the backup domain and use the original LSI /32768 RTC clock. */
void MX_RTC_Init(void)
{
  RCC_OscInitTypeDef osc = {0};
  RCC_PeriphCLKInitTypeDef clock = {0};
  RTC_TimeTypeDef time = {0};
  __HAL_RCC_BKP_CLK_ENABLE();
  __HAL_RCC_BACKUPRESET_FORCE();
  __HAL_RCC_BACKUPRESET_RELEASE();
  osc.OscillatorType = RCC_OSCILLATORTYPE_LSI;
  osc.LSIState = RCC_LSI_ON;
  if (HAL_RCC_OscConfig(&osc) != HAL_OK)
  {
    Error_Handler();
  }
  clock.PeriphClockSelection = RCC_PERIPHCLK_RTC;
  clock.RTCClockSelection = RCC_RTCCLKSOURCE_LSI;
  if (HAL_RCCEx_PeriphCLKConfig(&clock) != HAL_OK)
  {
    Error_Handler();
  }
  __HAL_RCC_RTC_ENABLE();
  hrtc.Instance = RTC;
  hrtc.Init.AsynchPrediv = 32767U;
  hrtc.Init.OutPut = RTC_OUTPUTSOURCE_NONE;
  if ((HAL_RTC_Init(&hrtc) != HAL_OK) || (HAL_RTC_SetTime(&hrtc, &time, RTC_FORMAT_BIN) != HAL_OK))
  {
    Error_Handler();
  }
  /* RTC_ArmAlarm configures EXTI17 when the alarm is armed. */
  if (APP_ENTRY == APP_ENTRY_WFI)
  {
    HAL_NVIC_ClearPendingIRQ(RTCAlarm_IRQn);
    HAL_NVIC_SetPriority(RTCAlarm_IRQn, 1U, 0U);
    HAL_NVIC_EnableIRQ(RTCAlarm_IRQn);
  }
}

/** @brief Acknowledge the RTC alarm before clearing its EXTI pending flag. */
void RTC_ClearAlarm(void)
{
  __HAL_RTC_ALARM_CLEAR_FLAG(&hrtc, RTC_FLAG_ALRAF);
  __HAL_RTC_ALARM_EXTI_CLEAR_FLAG();
}

/** @brief Program an alarm relative to the current RTC time, including midnight. */
void RTC_ArmAlarm(uint32_t seconds)
{
  RTC_TimeTypeDef now;
  RTC_AlarmTypeDef alarm = {0};
  uint32_t target;
  if ((seconds == 0U) || (seconds >= 86400U) ||
      (HAL_RTC_GetTime(&hrtc, &now, RTC_FORMAT_BIN) != HAL_OK))
  {
    Error_Handler();
  }
  target =
      ((uint32_t)now.Hours * 3600U + (uint32_t)now.Minutes * 60U + now.Seconds + seconds) % 86400U;
  alarm.Alarm = RTC_ALARM_A;
  alarm.AlarmTime.Hours = (uint8_t)(target / 3600U);
  alarm.AlarmTime.Minutes = (uint8_t)((target % 3600U) / 60U);
  alarm.AlarmTime.Seconds = (uint8_t)(target % 60U);
  RTC_ClearAlarm();
  if (HAL_RTC_SetAlarm_IT(&hrtc, &alarm, RTC_FORMAT_BIN) != HAL_OK)
  {
    Error_Handler();
  }
  /* SetAlarm_IT enables interrupt mode. Restore the requested WFE event path. */
#if APP_ENTRY == APP_ENTRY_WFE
  __HAL_RTC_ALARM_EXTI_DISABLE_IT();
  __HAL_RTC_ALARM_EXTI_ENABLE_EVENT();
#endif
  __HAL_RTC_ALARM_EXTI_ENABLE_RISING_FALLING_EDGE();
}
