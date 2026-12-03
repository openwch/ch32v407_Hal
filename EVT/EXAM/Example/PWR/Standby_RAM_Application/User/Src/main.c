/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    main.c
  * @brief   Standby_RAM_Application using the CH32V407 PWR HAL driver.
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

/* Private function prototypes -----------------------------------------------*/
static void App_PrintClockInfo(void);

/* Private variables ---------------------------------------------------------*/
#define RETAINED_WORDS 512U
#define RETAINED_PATTERN 0x5678ABCDUL
static volatile uint32_t DataBuf[RETAINED_WORDS] __attribute__((section(".keep_ram"), aligned(4)));

/* Private functions ---------------------------------------------------------*/
/** @brief Display retained contents before writing the next test pattern. */
static void Retention_Read(void)
{
  printf("Read retained RAM:\r\n");
  for (uint32_t i = 0U; i < RETAINED_WORDS; i++)
  {
    printf("0x%08lx=0x%08lx\r\n", (unsigned long)&DataBuf[i], (unsigned long)DataBuf[i]);
  }
}

/** @brief Write and verify every word of the original retention test area. */
static void Retention_Write(void)
{
  for (uint32_t i = 0U; i < RETAINED_WORDS; i++)
  {
    DataBuf[i] = RETAINED_PATTERN;
  }
  for (uint32_t i = 0U; i < RETAINED_WORDS; i++)
  {
    if (DataBuf[i] != RETAINED_PATTERN)
    {
      printf("Write retained RAM Error!\r\n");
      Error_Handler();
    }
  }
  printf("Write retained RAM Successfully!\r\n");
}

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

  /* Initialize USART1 for the diagnostic console. */
  MX_USART1_UART_Init();
  HAL_Delay(500U);

  /* Display the clock frequencies and device identification. */
  App_PrintClockInfo();

  /* Enable the PWR peripheral clock before accessing its registers. */
  __HAL_RCC_PWR_CLK_ENABLE();

  /* Read the retained SRAM before writing the test pattern. */
  Retention_Read();

  /* Write and verify the test pattern in the reserved NOLOAD region. */
  Retention_Write();

  /* Enable the dedicated wakeup pin before entering Standby mode. */
  HAL_PWR_EnableWakeUpPin(PWR_WAKEUP_PIN1);
  printf("Start standby RAM data hold\r\n");

  /* Configure the GPIO pins and wakeup input used by this example. */
  MX_GPIO_Init();
  HAL_Delay(500U);
  /* Suspend the HAL tick interrupt before entering the low-power mode. */
  HAL_SuspendTick();

  /* Discard any SysTick request latched before its interrupt was suspended. */
  HAL_NVIC_ClearPendingIRQ(SysTick_IRQn);

#if APP_RETENTION_SUPPLY == APP_SUPPLY_VDD
#if APP_RAM_LOW_VOLTAGE
  /* Enter Standby with low-voltage SRAM retention supplied from VDD. */
  HAL_PWR_EnterSTANDBYMode_RAM_LV();
#else
  /* Enter Standby with SRAM retention supplied from VDD. */
  HAL_PWR_EnterSTANDBYMode_RAM();
#endif
#else
#if APP_RAM_LOW_VOLTAGE
  /* Enter Standby with low-voltage SRAM retention supplied from VBAT. */
  HAL_PWR_EnterSTANDBYMode_RAM_LV_VBAT_EN();
#else
  /* Enter Standby with SRAM retention supplied from VBAT. */
  HAL_PWR_EnterSTANDBYMode_RAM_VBAT_EN();
#endif
#endif
  /* Infinite loop */
  while (1)
  {
  }
}

/* USER CODE BEGIN 4 */

/** @brief Stop on a configuration or retention verification failure. */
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
