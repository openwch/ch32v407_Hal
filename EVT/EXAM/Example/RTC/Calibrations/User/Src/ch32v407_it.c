/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    ch32v407_it.c
  * @brief   Interrupt Service Routines.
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

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "ch32v407_it.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN TD */

/* USER CODE END TD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define CH32V407_IRQ_ATTR   __attribute__((interrupt("WCH-Interrupt-fast")))
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* External variables --------------------------------------------------------*/

/* USER CODE BEGIN EV */
extern RTC_HandleTypeDef hrtc;
extern TIM_HandleTypeDef htim1;
extern volatile uint8_t  CalibrationFlag;
extern volatile uint8_t  Calibration_STA;
extern volatile uint32_t CalibrationTIMCir;
extern volatile uint32_t CalibrationVal;
/* USER CODE END EV */

/******************************************************************************/
/* RISC-V Core Exception Handlers                                             */
/******************************************************************************/
/**
  * @brief This function handles Non maskable interrupt.
  */
CH32V407_IRQ_ATTR void NMI_Handler(void)
{
  /* USER CODE BEGIN NonMaskableInt_IRQn 0 */

  /* USER CODE END NonMaskableInt_IRQn 0 */
  /* USER CODE BEGIN NonMaskableInt_IRQn 1 */
   while (1)
  {
  }
  /* USER CODE END NonMaskableInt_IRQn 1 */
}

/**
  * @brief This function handles Hard fault interrupt.
  */
CH32V407_IRQ_ATTR void HardFault_Handler(void)
{
  /* USER CODE BEGIN HardFault_IRQn 0 */

  /* USER CODE END HardFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_HardFault_IRQn 0 */
    /* USER CODE END W1_HardFault_IRQn 0 */
  }
}

/**
  * @brief This function handles System tick timer.
  */
CH32V407_IRQ_ATTR void SysTick_Handler(void)
{
  /* USER CODE BEGIN SysTick_IRQn 0 */

  /* USER CODE END SysTick_IRQn 0 */
/* Clear the CH32V407 counter compare flag */
  SysTick->SR = 0U;
  HAL_IncTick();
  /* USER CODE BEGIN SysTick_IRQn 1 */

  /* USER CODE END SysTick_IRQn 1 */
}

/******************************************************************************/
/* CH32V407 Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_ch32v4x7.s).                    */
/******************************************************************************/

/* USER CODE BEGIN 1 */
/**
  * @brief  This function handles RTC global interrupt request.
  * @retval None
  */
CH32V407_IRQ_ATTR void RTC_IRQHandler(void)
{
  if (CalibrationFlag)
  {
    if (__HAL_RTC_SECOND_GET_FLAG(&hrtc, RTC_FLAG_SEC) != RESET) /* Seconds interrupt */
    {
      __HAL_RTC_SECOND_CLEAR_FLAG(&hrtc, RTC_FLAG_SEC);
    }
    if (__HAL_RTC_ALARM_GET_FLAG(&hrtc, RTC_FLAG_ALRAF) != RESET) /* Alarm clock interrupt */
    {
      __HAL_RTC_ALARM_CLEAR_FLAG(&hrtc, RTC_FLAG_ALRAF);
    }
  }
  else
  {
    if (__HAL_RTC_SECOND_GET_FLAG(&hrtc, RTC_FLAG_SEC) != RESET)
    {
      if (Calibration_STA == 0)
      {
        CalibrationTIMCir = 0;
        __HAL_TIM_SET_COUNTER(&htim1, 0);
        __HAL_TIM_CLEAR_FLAG(&htim1, TIM_FLAG_UPDATE);
        HAL_TIM_Base_Start_IT(&htim1);
        Calibration_STA = 1;
      }
      else if (Calibration_STA == 1)
      {
        HAL_TIM_Base_Stop_IT(&htim1);
        CalibrationVal = __HAL_TIM_GET_COUNTER(&htim1) + CalibrationTIMCir * 65536;

        __HAL_TIM_SET_COUNTER(&htim1, 0);
        Calibration_STA = 0;
        CalibrationFlag = 1;
      }
    }
  }
  __HAL_RTC_SECOND_CLEAR_FLAG(&hrtc, RTC_FLAG_SEC | RTC_FLAG_OW);
}

/**
  * @brief  This function handles TIM1 update interrupt request.
  * @retval None
  */
CH32V407_IRQ_ATTR void TIM1_UP_IRQHandler(void)
{
  HAL_TIM_IRQHandler(&htim1);
}
/* USER CODE END 1 */
