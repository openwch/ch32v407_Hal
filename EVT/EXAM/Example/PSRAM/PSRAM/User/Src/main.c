/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
#include "psram.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* PSRAM mapping base address */
#define PSRAM_ADDR              (0x80000000UL)
/* Test buffer size (in 32-bit words, i.e. 4KB) */
#define PSRAM_TEST_SIZE         (1024U)

/* RCC_CFGR2 bit fields (see reference manual 3.4.12)
 *   [15:13] SYSPLLSRC : 110 = PLL_CLK (through PLL)
 *   [12]    SYSPLL_GATE
 *   [10:8]  SYSPLLDIV : 000 = no divider
 */
#define PSRAM_CFGR2_SYSPLLSRC_Msk   (0x7UL << 13)
#define PSRAM_CFGR2_SYSPLLDIV_Msk   (0x7UL << 8)
#define PSRAM_CFGR2_SYSPLLSRC_PLL   (0x6UL << 13)
#define PSRAM_CFGR2_SYSPLLDIV_1     (0x0UL << 8)
#define PSRAM_CFGR2_SYSPLL_GATE     (0x1UL << 12)

/* FLASH_CTLR.SCKMOD[26:25]: FLASH clock divider, configured to 100MHz */
#define PSRAM_FLASH_SCKMOD_Msk      (0x3UL << 25)
#define PSRAM_FLASH_SCKMOD_DIV2     (0x1UL << 25)
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
__attribute__((aligned(4))) static uint32_t g_txBuffer[PSRAM_TEST_SIZE];
__attribute__((aligned(4))) static uint32_t g_rxBuffer[PSRAM_TEST_SIZE];

static uint32_t g_passCount = 0U;
static uint32_t g_randSeed = 0x12345678U;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
static void PSRAM_Test_Init(void);
static void PSRAM_Test_Fill(void);
static uint32_t PSRAM_Test_Compare(void);
static void PSRAM_Test_DumpDiff(void);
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

/**
  * @brief  PSRAM initialization, following the official PSRAM example flow,
  *         with the 200MHz latency level
  * @retval None
  */
static void PSRAM_Test_Init(void)
{
  /* VDD18 = 1.9V. The official flow calls
     PWR_VDD18LevelConfig(PWR_VDD18_Level1),
     which maps to the LDO18_ADJ bit (bit12) of EXTEN_CTR */
  SET_BIT(EXTEND->CTR, EXTEND_CTR_LDO18_ADJ);

  /* BSP layer init: clock / reset / CTLR / TIMING / stability wait / 200MHz latency level */
  PSRAM_Init();
}

/**
  * @brief  Fill the TX buffer with pseudo-random data and clear the RX buffer
  * @retval None
  */
static void PSRAM_Test_Fill(void)
{
  uint32_t i;

  for (i = 0U; i < PSRAM_TEST_SIZE; i++)
  {
    g_randSeed = (g_randSeed * 1103515245U) + 12345U;
    g_txBuffer[i] = g_randSeed;
    g_rxBuffer[i] = 0U;
  }
}

/**
  * @brief  Compare the TX and RX buffers
  * @retval 0 means identical, non-zero means mismatch
  */
static uint32_t PSRAM_Test_Compare(void)
{
  return (memcmp(g_txBuffer, g_rxBuffer, PSRAM_TEST_SIZE * sizeof(uint32_t)) == 0) ? 0U : 1U;
}

/**
  * @brief  Print the first few mismatching buffer indices
  * @retval None
  */
static void PSRAM_Test_DumpDiff(void)
{
  uint32_t i;
  uint32_t printed = 0U;

  for (i = 0U; (i < PSRAM_TEST_SIZE) && (printed < 8U); i++)
  {
    if (g_txBuffer[i] != g_rxBuffer[i])
    {
      printf(" TxBuffer[%d]=%x\r\n", (int)i, (unsigned int)g_txBuffer[i]);
      printf(" RxBuffer[%d]=%x\r\n", (int)i, (unsigned int)g_rxBuffer[i]);
      printed++;
    }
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
  uint32_t i;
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
//   MX_GPIO_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  printf("\r\nSystemClk:%d\r\n", (int)HAL_RCC_GetHCLKFreq());
  printf("PSRAM TEST\r\n");

  PSRAM_Test_Init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* ---- 1. CPU write / CPU read ---- */
    PSRAM_Test_Fill();
    printf("CPU Write data\r\n");
    for (i = 0U; i < PSRAM_TEST_SIZE; i++)
    {
      *(volatile uint32_t *)(PSRAM_ADDR + 4U * i) = g_txBuffer[i];
    }

    printf("CPU Read data\r\n");
    for (i = 0U; i < PSRAM_TEST_SIZE; i++)
    {
      g_rxBuffer[i] = *(volatile uint32_t *)(PSRAM_ADDR + 4U * i);
    }

    if (PSRAM_Test_Compare() != 0U)
    {
      printf("  fail\r\n");
      PSRAM_Test_DumpDiff();
      break;
    }
    g_passCount++;
    printf("sucess times:%d\r\n", (int)g_passCount);

    /* ---- 2. DMA write / DMA read ---- */
    PSRAM_Test_Fill();
    printf("DMA Write data\r\n");
    PSRAMDMAWrite(g_txBuffer, PSRAM_ADDR, PSRAM_TEST_SIZE,
                  PSRAM_MEMORYSIZE_32bit, DMA_BRST_NUM2, DMA_PAUSE_TIM0);

    printf("DMA Read data\r\n");
    PSRAMDMARead(g_rxBuffer, PSRAM_ADDR, PSRAM_TEST_SIZE,
                 PSRAM_MEMORYSIZE_32bit, DMA_BRST_NUM2, DMA_PAUSE_TIM0);

    if (PSRAM_Test_Compare() != 0U)
    {
      printf("  fail\r\n");
      PSRAM_Test_DumpDiff();
      break;
    }
    g_passCount++;
    printf("sucess times:%d\r\n", (int)g_passCount);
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
  osc.PLL.PLLMUL = RCC_PLLMUL_8;
  if (HAL_RCC_OscConfig(&osc) != HAL_OK)
  {
    Error_Handler();
  }
  clk.ClockType =
      RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  clk.SYSCLKSource = RCC_SYSCLKSOURCE_SYSPLLCLK;
  clk.AHBCLKDivider = RCC_SYSCLK_DIV1;
  clk.APB1CLKDivider = RCC_HCLK_DIV1;
  clk.APB2CLKDivider = RCC_HCLK_DIV1;
  /* CH32V407 SCKMOD encoding 1: Flash clock = HCLK / 2 = 100 MHz. */
  if (HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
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
