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
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
#include "nand.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* NAND FLASH test parameters (the test overwrites the original data of the block) */
#define NAND_TEST_BLOCK         (0U)        /* block index used by the test */
#define NAND_TEST_PAGE          (0U)        /* start page index inside the block */
#define NAND_TEST_PAGE_CNT      (1U)        /* pages per access (2048 bytes each) */
#define NAND_TEST_ROUND_MAX     (1000U)     /* maximum number of test rounds */

/* System clock: HSE(25MHz) -> main PLL x8 -> system PLL = 200MHz.
 * The complete clock tree (main PLL + system PLL + FLASH access divider) is
 * configured through the HAL RCC driver, no direct RCC/FLASH register access
 * is needed:
 *   HAL_RCC_OscConfig  : HSE on, main PLL on (RCC_PLLMUL_8), system PLL on
 *                        (source = main PLL, SYSPLLDIV = no division)
 *   HAL_RCC_ClockConfig: SYSCLK = SYSPLLCLK, HCLK = SYSCLK, PCLK1 = PCLK2 = HCLK,
 *                        FLatency = 1 -> FLASH access clock = HCLK/2 = 100MHz */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
__attribute__((aligned(4))) static uint8_t g_txBuffer[NAND_TEST_PAGE_CNT * NAND_PAGE_SIZE];
__attribute__((aligned(4))) static uint8_t g_rxBuffer[NAND_TEST_PAGE_CNT * NAND_PAGE_SIZE];

static uint32_t g_roundCount = 0U;
static uint32_t g_randSeed = 0x12345678U;
static uint32_t g_blankErrorCount = 0U;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
static void NAND_Test_Fill(void);
static uint32_t NAND_Test_Compare(void);
static void NAND_Test_DumpDiff(void);
static uint32_t NAND_Test_CheckBlank(void);
static void NAND_Test_ShowInfo(void);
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
  * @brief  Fill the transmit buffer with an incrementing pseudo random sequence
  *         and clear the receive buffer
  * @retval None
  */
static void NAND_Test_Fill(void)
{
  uint32_t i;

  for (i = 0U; i < sizeof(g_txBuffer); i++)
  {
    g_randSeed = (g_randSeed * 1103515245U) + 12345U;
    g_txBuffer[i] = (uint8_t)(g_randSeed >> 24);
    g_rxBuffer[i] = 0U;
  }
}

/**
  * @brief  Compare the transmit and receive buffers
  * @retval 0 = identical, non-zero = different
  */
static uint32_t NAND_Test_Compare(void)
{
  return (memcmp(g_txBuffer, g_rxBuffer, sizeof(g_txBuffer)) == 0) ? 0U : 1U;
}

/**
  * @brief  Print the first few mismatching bytes
  * @retval None
  */
static void NAND_Test_DumpDiff(void)
{
  uint32_t i;
  uint32_t printed = 0U;

  for (i = 0U; (i < sizeof(g_txBuffer)) && (printed < 8U); i++)
  {
    if (g_txBuffer[i] != g_rxBuffer[i])
    {
      printf(" TxBuffer[%d]=%02x\r\n", (int)i, (unsigned int)g_txBuffer[i]);
      printf(" RxBuffer[%d]=%02x\r\n", (int)i, (unsigned int)g_rxBuffer[i]);
      printed++;
    }
  }
}

/**
  * @brief  Check whether the page read back is in the erased state (all 0xFF)
  * @retval number of bytes that are not 0xFF
  */
static uint32_t NAND_Test_CheckBlank(void)
{
  uint32_t i;
  uint32_t errCount = 0U;

  for (i = 0U; i < sizeof(g_rxBuffer); i++)
  {
    if (g_rxBuffer[i] != 0xFFU)
    {
      errCount++;
    }
  }

  return errCount;
}

/**
  * @brief  Print the device information (ID / name / capacity), uses printf redirection
  * @retval None
  */
static void NAND_Test_ShowInfo(void)
{
  printf("NAND ID:0x%08lx (%s)\r\n", (unsigned long)NAND_GetID(), NAND_GetDeviceName());
  printf("NAND Size:%dMB\r\n", (int)NAND_GetCapacityMB());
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
  printf("\r\nSystemClk:%d\r\n", (int)HAL_RCC_GetHCLKFreq());
  printf("NAND FLASH TEST\r\n");

  /* NAND initialization: FSMC/GPIO setup, device configuration and ID read,
   * retry on failure */
  while (NAND_Init() != 0U)
  {
    printf("NAND init fail, retry...\r\n");
    HAL_Delay(1000U);
  }
  printf("NAND init ok\r\n");
  NAND_Test_ShowInfo();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* ---- 1. erase the block ---- */
    printf("Erase block %d\r\n", (int)NAND_TEST_BLOCK);
    if (NAND_EraseBlock(NAND_TEST_BLOCK) != 0U)
    {
      printf("  erase fail\r\n");
      break;
    }
    /* let the erase operation settle before reading back */
    HAL_Delay(2U);

    /* ---- 2. read the page after erase: expected to be all 0xFF ---- */
    memset(g_rxBuffer, 0x00, sizeof(g_rxBuffer));
    if (NAND_ReadPage(NAND_TEST_BLOCK, NAND_TEST_PAGE, g_rxBuffer, sizeof(g_rxBuffer)) != 0U)
    {
      printf("  read fail\r\n");
      break;
    }
    g_blankErrorCount = NAND_Test_CheckBlank();
    printf("Blank check:%s (%d bytes not 0xFF)\r\n",
           (g_blankErrorCount == 0U) ? "ok" : "fail", (int)g_blankErrorCount);

    /* ---- 3. write the page ---- */
    NAND_Test_Fill();
    printf("Write block %d page %d, %d page(s)\r\n", (int)NAND_TEST_BLOCK,
           (int)NAND_TEST_PAGE, (int)NAND_TEST_PAGE_CNT);
    if (NAND_WritePage(NAND_TEST_BLOCK, NAND_TEST_PAGE, g_txBuffer, sizeof(g_txBuffer)) != 0U)
    {
      printf("  write fail\r\n");
      break;
    }

    /* ---- 4. read back and compare ---- */
    memset(g_rxBuffer, 0x00, sizeof(g_rxBuffer));
    if (NAND_ReadPage(NAND_TEST_BLOCK, NAND_TEST_PAGE, g_rxBuffer, sizeof(g_rxBuffer)) != 0U)
    {
      printf("  read fail\r\n");
      break;
    }

    if (NAND_Test_Compare() != 0U)
    {
      printf("  compare fail\r\n");
      NAND_Test_DumpDiff();
      break;
    }

    g_roundCount++;
    printf("sucess times:%d (id:0x%08lx, %dMB)\r\n", (int)g_roundCount,
           (unsigned long)NAND_GetID(), (int)NAND_GetCapacityMB());

    /* stop when the round limit is reached */
    if (g_roundCount >= NAND_TEST_ROUND_MAX)
    {
      break;
    }

    HAL_Delay(1000U);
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
