/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    pwr.c
  * @brief   PVD threshold and interrupt configuration for PVD_Wakeup.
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
#include "pwr.h"

/** @brief Configure the original PVD level and interrupt edges through HAL. */
void MX_PWR_Init(void)
{
  PWR_PVDTypeDef config = {0};

  /* Enable the interfaces before configuring PVD and EXTI16. */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_RCC_AFIO_CLK_ENABLE();

  config.PVDLevel = PWR_PVD_LEVEL_2;
  /* A rising PVDO edge indicates that VDD fell below the PVD threshold. */
  config.Mode = PWR_PVD_MODE_IT_RISING_FALLING;
  HAL_PWR_ConfigPVD(&config);
  __HAL_PWR_PVD_EXTI_CLEAR_FLAG();
  HAL_NVIC_ClearPendingIRQ(PVD_IRQn);
  HAL_NVIC_SetPriority(PVD_IRQn, 1U, 0U);
  HAL_NVIC_EnableIRQ(PVD_IRQn);
  HAL_PWR_EnablePVD();
}
