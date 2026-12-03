/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    stm32f4xx_it.c
  * @brief   Interrupt Service Routines.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "ch32v407_ll_tim.h"
#include "ch32v407_ll_usart.h"
#include "usbd_composite_km.h"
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
  /* USER CODE BEGIN HardFault_IRQn 1 */
  NVIC_SystemReset();
  while (1)
  {
  }
  /* USER CODE END HardFault_IRQn 1 */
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
/* STM32F4xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32f4xx.s).                    */
/******************************************************************************/

/**
  * @brief This function handles TIM3 global interrupt.
  */
CH32V407_IRQ_ATTR void TIM3_IRQHandler(void)
{
  if (LL_TIM_IsActiveFlag_UPDATE(TIM3) != 0U)
  {
    LL_TIM_ClearFlag_UPDATE(TIM3);

    /* Handle keyboard scan */
    KB_Scan( );

    /* Handle mouse scan */
    MS_Scan( );

    /* Start timing for uploading the key value received from USART4 */
    if( USART_Send_Flag )
    {
      USART_Send_Cnt++;
    }
  }
}

/**
  * @brief This function handles USART4 global interrupt.
  */
CH32V407_IRQ_ATTR void USART4_IRQHandler(void)
{
  if (LL_USART_IsActiveFlag_RXNE(USART4) != 0U)
  {
    /* Reading DATAR clears RXNE */
    USART_Recv_Dat = (uint8_t)(LL_USART_ReceiveData8(USART4) & 0xFFU);
  }
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
