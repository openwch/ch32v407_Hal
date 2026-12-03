/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    main.c
  * @brief   Stop_Mode_RTC_WakeUp using the CH32V407 PWR HAL driver.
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
#include "gpio.h"
#include "rtc.h"

/* Private function prototypes -----------------------------------------------*/
static void App_PrintClockInfo(void);

/* Private functions ---------------------------------------------------------*/
/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
  /* USER CODE END 1 */

  /* Initialize the HAL library and configure the millisecond time base. */
  if (HAL_Init() != HAL_OK)
  {
    Error_Handler();
  }

  /* Configure the system clock for the peripherals used by this example. */
  SystemClock_Config();
  HAL_Delay(500U);

  /* Configure the GPIO pins and wakeup input used by this example. */
  MX_GPIO_Init();

  /* Initialize USART1 for the diagnostic console. */
  MX_USART1_UART_Init();
  HAL_Delay(500U);

  /* Display the clock frequencies and device identification. */
  App_PrintClockInfo();

  /* Enable the PWR peripheral clock before accessing its registers. */
  __HAL_RCC_PWR_CLK_ENABLE();
  HAL_Delay(500U);

  /* Disable the VDD18 output as in the original low-power example. */
  HAL_PWR_DisableVDD18();

  /* Enable access to the RTC and backup domain. */
  HAL_PWR_EnableBkUpAccess();

  /* Initialize the RTC clock, counter and alarm wakeup path. */
  MX_RTC_Init();

  /* Infinite loop */
  while (1)
  {
    printf(">>> enter stop mode\r\n");
    HAL_Delay(10U);

    /* Program the next RTC alarm relative to the current counter. */
    RTC_ArmAlarm(5U);
    /* Suspend the HAL tick interrupt before entering the low-power mode. */
    HAL_SuspendTick();

    /* Discard any SysTick request latched before its interrupt was suspended. */
    HAL_NVIC_ClearPendingIRQ(SysTick_IRQn);

#if APP_ENTRY == APP_ENTRY_WFI
    /* Enter Stop mode and wait for the configured wakeup source. */
    HAL_PWR_EnterSTOPMode_RAM_LV(PWR_LOWPOWERREGULATOR_ON, PWR_STOPENTRY_WFI);
#else
    /* Enter Stop mode and wait for the configured wakeup source. */
    HAL_PWR_EnterSTOPMode_RAM_LV(PWR_LOWPOWERREGULATOR_ON, PWR_STOPENTRY_WFE);
#endif
    /* Update the core clock value after returning from Stop mode. */
    SystemCoreClockUpdate();

    /* Enable a correctly scaled tick at the wakeup clock for RCC timeouts. */
    if (HAL_InitTick(TICK_INT_PRIORITY) != HAL_OK)
    {
      Error_Handler();
    }

    /* Restore HSE/PLL and buses. HAL_RCC_ClockConfig also recalibrates SysTick. */
    SystemClock_Config();

#if APP_ENTRY == APP_ENTRY_WFE
    /* Event mode has no IRQ handler to acknowledge the RTC alarm and EXTI17. */
    RTC_ClearAlarm();
#endif
#if APP_ENTRY == APP_ENTRY_WFI
    printf("wake up WFI\r\n\r\n");
#else
    printf("wake up\r\n\r\n");
#endif
    HAL_Delay(2000U);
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
