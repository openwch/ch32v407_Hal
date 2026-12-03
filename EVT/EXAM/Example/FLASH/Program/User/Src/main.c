/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
#ifdef __GNUC__
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif

PUTCHAR_PROTOTYPE
{
  HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
  return ch;
}

/* Flash test status */
typedef enum
{
  FAILED = 0,
  PASSED = !FAILED
} TestStatus;

/* Standard erase/program test area: 60K - 63K */
/* Note: FLASH_PAGE_SIZE (0x1000, 4 KB) is already provided by ch32v407_hal_flash_ex.h */
#define PAGE_WRITE_START_ADDR   ((uint32_t)0x0800F000)
#define PAGE_WRITE_END_ADDR     ((uint32_t)0x08010000)

/* Fast erase/program test area */
#define FAST_FLASH_PROGRAM_START_ADDR   ((uint32_t)0x08010000)
#define FAST_FLASH_PROGRAM_END_ADDR     ((uint32_t)0x08020000)
#define FAST_FLASH_SIZE                 (64U * 1024U)

#define FADR    ((uint32_t)0x08020000)
#define FSIZE   (256U * 4U)
uint32_t buf[FSIZE];

/**
  * @brief  Flash standard erase/program/verify test.
  * @param  None
  * @retval None
  */
static void Flash_Test(void)
{
  FLASH_EraseInitTypeDef EraseInitStruct = {0};
  uint32_t PageError = 0;
  uint32_t Address = 0;
  TestStatus MemoryProgramStatus = PASSED;

  printf("FLASH Test\n");

  HAL_FLASH_Unlock();

  EraseInitStruct.TypeErase   = FLASH_TYPEERASE_SECTORS;
  EraseInitStruct.PageAddress = PAGE_WRITE_START_ADDR;
  EraseInitStruct.NbPages     = (PAGE_WRITE_END_ADDR - PAGE_WRITE_START_ADDR) / FLASH_SECTOR_SIZE;

  if (HAL_FLASHEx_Erase(&EraseInitStruct, &PageError) != HAL_OK)
  {
    printf("FLASH Erase Fail\r\n");
    HAL_FLASH_Lock();
    return;
  }
  printf("FLASH Erase Suc\r\n");

  Address = PAGE_WRITE_START_ADDR;
  printf("Programing...\r\n");
  while (Address < PAGE_WRITE_END_ADDR)
  {
    if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, Address, (uint64_t)0xAAAAU) != HAL_OK)
    {
      printf("FLASH Program Fail\r\n");
      HAL_FLASH_Lock();
      return;
    }
    Address += 2U;
  }

  Address = PAGE_WRITE_START_ADDR;
  printf("Program Cheking...\r\n");
  while (Address < PAGE_WRITE_END_ADDR)
  {
    if ((*(__IO uint16_t *)Address) != (uint16_t)0xAAAAU)
    {
      MemoryProgramStatus = FAILED;
      break;
    }
    Address += 2U;
  }

  if (MemoryProgramStatus == FAILED)
  {
    printf("Memory Program FAIL!\r\n");
  }
  else
  {
    printf("Memory Program PASS!\r\n");
  }

  HAL_FLASH_Lock();
}

/**
  * @brief  Flash fast erase/program/verify test.
  * @param  None
  * @retval None
  */
static void Flash_Test_Fast(void)
{
  uint32_t i = 0;
  uint8_t Verify_Flag = 0;

  for (i = 0; i < FSIZE; i++)
  {
    buf[i] = i;
  }

  if (HAL_FLASH_ROM_ERASE(FADR, FSIZE * 4U) != HAL_OK)
  {
    printf("check FLASH_ADR_RANGE_ERROR FLASH_ALIGN_ERROR or FLASH_OP_RANGE_ERROR\r\n");
    return;
  }
  printf("Erase flash\r\n");

  if (HAL_FLASH_ROM_WRITE(FADR, buf, FSIZE * 4U) != HAL_OK)
  {
    printf("check FLASH_ADR_RANGE_ERROR FLASH_ALIGN_ERROR or FLASH_OP_RANGE_ERROR\r\n");
    return;
  }
  printf("Write flash\r\n");

  for (i = 0; i < FSIZE; i++)
  {
    if (buf[i] != *(uint32_t *)(FADR + 4U * i))
    {
      Verify_Flag = 1;
      break;
    }
  }

  if (Verify_Flag)
  {
    printf("%d Byte Verify Fail\r\n", (int)(FSIZE * 4U));
  }
  else
  {
    printf("%d Byte Verify Suc\r\n", (int)(FSIZE * 4U));
  }
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  printf("SystemCoreClk:%d\r\n", (int)SystemCoreClock);
  printf("ChipID:%08x\r\n", (unsigned int)HAL_GetDEVID());
  printf("Flash Program Test\r\n");

  Flash_Test();
  Flash_Test_Fast();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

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

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);

  /*Configure GPIO pin : PA4 */
  GPIO_InitStruct.Pin = GPIO_PIN_4;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
