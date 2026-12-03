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
#include "eth_driver.h"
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
extern TIM_HandleTypeDef htim2;
extern UART_HandleTypeDef huart2;
extern DMA_HandleTypeDef hdma_usart2_tx;
extern DMA_HandleTypeDef hdma_usart2_rx;

/* USER CODE BEGIN EV */

/* USER CODE END EV */

/******************************************************************************/
/* RISC-V Core Exception Handlers                                             */
/******************************************************************************/
/**
  * @brief This function handles non-maskable interrupt.
  */
CH32V407_IRQ_ATTR void NMI_Handler(void)
{
  while (1)
  {
  }
}

/**
  * @brief This function handles hard fault interrupt.
  */
CH32V407_IRQ_ATTR void HardFault_Handler(void)
{
  NVIC_SystemReset();
  while (1)
  {
  }
}

/******************************************************************************/
/* CH32V407 Peripheral Interrupt Handlers                                     */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_ch32v407.S).                     */
/******************************************************************************/

/**
  * @brief This function handles TIM2 global interrupt.
  */
CH32V407_IRQ_ATTR void TIM2_IRQHandler(void)
{
  WCHNET_TimeIsr((uint16_t)WCHNETTIMERPERIOD);
  HAL_TIM_IRQHandler(&htim2);
}

/**
  * @brief This function handles Ethernet global interrupt.
  */
CH32V407_IRQ_ATTR void ETH_IRQHandler(void)
{
  WCHNET_ETHIsr();
}

/**
  * @brief This function handles USART2 global interrupt.
  */
CH32V407_IRQ_ATTR void USART2_IRQHandler(void)
{
  HAL_UART_IRQHandler(&huart2);
}

/**
  * @brief This function handles DMA1 channel 7 (USART2 Tx) interrupt.
  */
CH32V407_IRQ_ATTR void DMA1_Channel7_IRQHandler(void)
{
  HAL_DMA_IRQHandler(&hdma_usart2_tx);
}

/**
  * @brief This function handles DMA1 channel 6 (USART2 Rx) interrupt.
  */
CH32V407_IRQ_ATTR void DMA1_Channel6_IRQHandler(void)
{
  HAL_DMA_IRQHandler(&hdma_usart2_rx);
}

/**
  * @brief  Clear the SysTick compare flag and advance the HAL time base.
  * @retval None
  */
CH32V407_IRQ_ATTR void SysTick_Handler(void)
{
  SysTick->SR = 0U;
  HAL_IncTick();
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
