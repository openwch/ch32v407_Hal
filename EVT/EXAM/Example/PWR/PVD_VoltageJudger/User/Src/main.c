/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    main.c
  * @brief   PVD_VoltageJudger using the CH32V407 PWR HAL driver.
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
#include "main.h"
#include "usart.h"
#include <stdio.h>
#include "pwr.h"

/* Private function prototypes -----------------------------------------------*/
static void App_PrintClockInfo(void);

/* Private variables ---------------------------------------------------------*/
static volatile uint32_t PvdEventCount;

/* Private functions ---------------------------------------------------------*/

/** @brief Handle a PVD event after HAL has acknowledged EXTI16. */
void HAL_PWR_PVDCallback(void)
{
  PvdEventCount++;
}

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
  /* USER CODE END 1 */

  uint32_t reported_events = 0U;
  /* Initialize the HAL library and configure the millisecond time base. */
  if (HAL_Init() != HAL_OK)
  {
    Error_Handler();
  }

  /* Configure the system clock for the peripherals used by this example. */
  SystemClock_Config();

  /* Initialize USART1 for the diagnostic console. */
  MX_USART1_UART_Init();
  HAL_Delay(100U);

  /* Display the clock frequencies and device identification. */
  App_PrintClockInfo();

  printf("Voltage judger TEST\r\n");

  /* Configure the PVD threshold, EXTI trigger and interrupt. */
  MX_PWR_Init();

  /* Infinite loop */
  while (1)
  {
    uint32_t events;
    uint32_t voltage_low;
    HAL_Delay(250U);
    /* Read the current PVD output independently of interrupt delivery. */
    voltage_low = __HAL_PWR_GET_FLAG(PWR_FLAG_PVDO);
    /* Report PVD events from the main loop. */
    events = PvdEventCount;
    if (events != reported_events)
    {
      reported_events = events;
      printf("Run at EXTI\r\n");
    }
    printf((voltage_low == 0U) ? "**Voltage is higher than rising edge threshold\r\n"
                              : "##Voltage is lower than falling edge threshold\r\n");
  }
}

/* USER CODE BEGIN 4 */

/** @brief Stop execution after an application or HAL configuration error. */
void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}

#ifdef USE_FULL_ASSERT
/** @brief Report a HAL parameter assertion failure. */
void assert_failed(uint8_t *file, uint32_t line)
{
  (void)file;
  (void)line;
  Error_Handler();
}
#endif

/** @brief HSE25 x16 -> SYSCLK400, HCLK/APB200, Flash100 MHz, as in WCH examples. */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef osc = {0};
  RCC_ClkInitTypeDef clk = {0};
  osc.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  osc.HSEState = RCC_HSE_ON;
  osc.PLL.PLLState = RCC_PLL_ON;
  osc.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  osc.SYSPLL.SYSPLLState = RCC_SYSPLL_ON;
  osc.SYSPLL.SYSPLLSource = RCC_SYSPLLSOURCE_PLL_DIVMUL;
  osc.SYSPLL.SYSPLLDIV = RCC_SYSPLLDIV_NONE;
  osc.PLL.PLLMUL = RCC_PLLMUL_16;
  if (HAL_RCC_OscConfig(&osc) != HAL_OK)
  {
    Error_Handler();
  }
  clk.ClockType =
      RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  clk.SYSCLKSource = RCC_SYSCLKSOURCE_SYSPLLCLK;
  clk.AHBCLKDivider = RCC_SYSCLK_DIV2;
  clk.APB1CLKDivider = RCC_HCLK_DIV1;
  clk.APB2CLKDivider = RCC_HCLK_DIV1;
  /* CH32V407 SCKMOD encoding 1: Flash clock = HCLK / 2 = 100 MHz. */
  if (HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

static void App_PrintClockInfo(void)
{
  printf("SystemClk:%lu\r\n", (unsigned long)HAL_RCC_GetSysClockFreq());
  printf("SystemCoreClk:%lu\r\n", (unsigned long)SystemCoreClock);
  printf("ChipID:%08lx\r\n", (unsigned long)((HAL_GetDEVID() << 16U) | HAL_GetREVID()));
}

/* USER CODE END 4 */
