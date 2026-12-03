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
#include "app_iochub.h"

extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart3;
extern DMA_HandleTypeDef hdma_usart3_tx;
extern DMA_HandleTypeDef hdma_usart3_rx;
extern void uart1_isr(void);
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
  * @brief This function handles USART1 global interrupt (AT channel).
  */
CH32V407_IRQ_ATTR void USART1_IRQHandler(void)
{
  uart1_isr();
}

/**
  * @brief This function handles USART3 global interrupt (DMA bridge).
  */
CH32V407_IRQ_ATTR void USART3_IRQHandler(void)
{
  HAL_UART_IRQHandler(&huart3);
}

/**
  * @brief This function handles DMA1 channel 2 (USART3 TX) interrupt.
  */
CH32V407_IRQ_ATTR void DMA1_Channel2_IRQHandler(void)
{
  HAL_DMA_IRQHandler(&hdma_usart3_tx);
}

/**
  * @brief This function handles DMA1 channel 3 (USART3 RX) interrupt.
  */
CH32V407_IRQ_ATTR void DMA1_Channel3_IRQHandler(void)
{
  HAL_DMA_IRQHandler(&hdma_usart3_rx);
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
