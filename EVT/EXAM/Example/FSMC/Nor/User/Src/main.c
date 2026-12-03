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
#include "norflash.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* NOR FLASH test parameters, same test window as the official EXAM/FSMC/NORFLASH
 * example (the test overwrites the original data of the block) */
#define NOR_TEST_OFFSET         (0x0020000U)    /* byte offset from the bank base */
#define NOR_TEST_HALFWORDS      (0x400U)        /* test length: 1024 half words   */
#define NOR_TEST_ROUND_MAX      (1000U)         /* maximum number of test rounds  */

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
__attribute__((aligned(4))) static uint16_t g_txBuffer[NOR_TEST_HALFWORDS];
__attribute__((aligned(4))) static uint16_t g_rxBuffer[NOR_TEST_HALFWORDS];

static uint32_t g_roundCount = 0U;
static uint32_t g_randSeed = 0x12345678U;
static uint32_t g_blankErrorCount = 0U;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
static void NOR_Test_Fill(void);
static uint32_t NOR_Test_Compare(void);
static void NOR_Test_DumpDiff(void);
static uint32_t NOR_Test_CheckBlank(void);
static void NOR_Test_ShowInfo(void);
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
  * @brief  Fill the transmit buffer with a pseudo random sequence and clear the
  *         receive buffer
  * @retval None
  */
static void NOR_Test_Fill(void)
{
  uint32_t i;

  for (i = 0U; i < NOR_TEST_HALFWORDS; i++)
  {
    g_randSeed = (g_randSeed * 1103515245U) + 12345U;
    g_txBuffer[i] = (uint16_t)(g_randSeed >> 16);
    g_rxBuffer[i] = 0U;
  }
}

/**
  * @brief  Compare the transmit and receive buffers
  * @retval 0 = identical, non-zero = different
  */
static uint32_t NOR_Test_Compare(void)
{
  uint32_t i;

  for (i = 0U; i < NOR_TEST_HALFWORDS; i++)
  {
    if (g_txBuffer[i] != g_rxBuffer[i])
    {
      return 1U;
    }
  }

  return 0U;
}

/**
  * @brief  Print the first few mismatching half words
  * @retval None
  */
static void NOR_Test_DumpDiff(void)
{
  uint32_t i;
  uint32_t j;
  uint32_t printed = 0U;

  for (i = 0U; (i < NOR_TEST_HALFWORDS) && (printed < 8U); i++)
  {
    if (g_txBuffer[i] != g_rxBuffer[i])
    {
      printf(" TxBuffer[%d]=%04x\r\n", (int)i, (unsigned int)g_txBuffer[i]);

      /* look for the read back value inside the written pattern: a hit means
       * that the data was stored at another address, no hit means that the
       * stored data itself is corrupted */
      for (j = 0U; j < NOR_TEST_HALFWORDS; j++)
      {
        if (g_txBuffer[j] == g_rxBuffer[i])
        {
          break;
        }
      }

      if (j < NOR_TEST_HALFWORDS)
      {
        printf(" RxBuffer[%d]=%04x (= TxBuffer[%d])\r\n", (int)i,
               (unsigned int)g_rxBuffer[i], (int)j);
      }
      else
      {
        printf(" RxBuffer[%d]=%04x (not written anywhere)\r\n", (int)i,
               (unsigned int)g_rxBuffer[i]);
      }

      printed++;
    }
  }
}

/**
  * @brief  Check whether the data read back is in the erased state (all 0xFFFF)
  * @retval number of half words that are not 0xFFFF
  */
static uint32_t NOR_Test_CheckBlank(void)
{
  uint32_t i;
  uint32_t errCount = 0U;

  for (i = 0U; i < NOR_TEST_HALFWORDS; i++)
  {
    if (g_rxBuffer[i] != 0xFFFFU)
    {
      errCount++;
    }
  }

  return errCount;
}

/**
  * @brief  Print the device information (ID / command set / capacity), uses
  *         printf redirection
  * @retval None
  */
static void NOR_Test_ShowInfo(void)
{
  const NORFLASH_InfoTypeDef *info = NORFLASH_GetInfo();

  printf("NOR ID: mfr=0x%04x dev1=0x%04x dev2=0x%04x dev3=0x%04x\r\n",
         (unsigned int)info->manufacturer, (unsigned int)info->device1,
         (unsigned int)info->device2, (unsigned int)info->device3);
  printf("NOR command set:%s, size:%dMB, block:%dKB\r\n", NORFLASH_GetCommandSetName(),
         (int)(info->capacityBytes / (1024UL * 1024UL)), (int)(info->blockSize / 1024UL));
  if (info->commandSet == 0U)
  {
    printf("NOR diag: init=%d mux=%d halSet=0x%04x\r\n", (int)info->initStatus,
           (int)info->muxUsed, (unsigned int)info->halCommandSet);
    printf("NOR diag: CFI cold/warm Q=0x%04x/0x%04x R=0x%04x Y=0x%04x set=0x%04x\r\n",
           (unsigned int)info->cfiFirst, (unsigned int)info->cfiQ,
           (unsigned int)info->cfiR, (unsigned int)info->cfiY,
           (unsigned int)info->cfiCommandSet);
    printf("NOR diag: raw autoselect mfr=0x%04x dev=0x%04x\r\n",
           (unsigned int)info->rawManufacturer, (unsigned int)info->rawDevice);
    printf("NOR diag: data pin check pullup=0x%04x pulldown=0x%04x\r\n",
           (unsigned int)info->busPullUp, (unsigned int)info->busPullDown);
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
  uint8_t norStatus;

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
  printf("NOR FLASH TEST\r\n");

  /* NOR initialization: FSMC/GPIO setup, Bank1 configuration, command set
   * detection and ID read, retry on failure */
  norStatus = NORFLASH_Init();
  if (norStatus != 0U)
  {
    printf("NOR init fail (code %d)\r\n", (int)norStatus);
    NOR_Test_ShowInfo();
  }
  while (norStatus != 0U)
  {
    HAL_Delay(1000U);
    norStatus = NORFLASH_Init();
    if (norStatus != 0U)
    {
      printf("NOR init fail (code %d)\r\n", (int)norStatus);
    }
  }
  printf("NOR init ok\r\n");
  NOR_Test_ShowInfo();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* ---- 1. erase the block that contains the test address ---- */
    printf("Erase block @0x%05x\r\n", (unsigned int)NOR_TEST_OFFSET);
    if (NORFLASH_EraseBlock(NOR_TEST_OFFSET) != 0U)
    {
      printf("  erase fail\r\n");
      break;
    }

    /* ---- 2. read back after erase: expected to be all 0xFFFF ---- */
    if (NORFLASH_ReadHalfWords(NOR_TEST_OFFSET, g_rxBuffer, NOR_TEST_HALFWORDS) != 0U)
    {
      printf("  read fail\r\n");
      break;
    }
    g_blankErrorCount = NOR_Test_CheckBlank();
    printf("Blank check:%s (%d half words not 0xFFFF)\r\n",
           (g_blankErrorCount == 0U) ? "ok" : "fail", (int)g_blankErrorCount);

    /* ---- 3. write the test pattern ---- */
    NOR_Test_Fill();
    printf("Write 0x%x half words\r\n", (unsigned int)NOR_TEST_HALFWORDS);
    if (NORFLASH_WriteHalfWords(NOR_TEST_OFFSET, g_txBuffer, NOR_TEST_HALFWORDS) != 0U)
    {
      printf("  write fail\r\n");
      break;
    }

    /* ---- 4. read back and compare ---- */
    if (NORFLASH_ReadHalfWords(NOR_TEST_OFFSET, g_rxBuffer, NOR_TEST_HALFWORDS) != 0U)
    {
      printf("  read fail\r\n");
      break;
    }

    if (NOR_Test_Compare() != 0U)
    {
      printf("  compare fail\r\n");
      NOR_Test_DumpDiff();
      break;
    }

    g_roundCount++;
    printf("sucess times:%d (mfr=0x%04x, dev1=0x%04x, ready:%d)\r\n", (int)g_roundCount,
           (unsigned int)NORFLASH_GetInfo()->manufacturer,
           (unsigned int)NORFLASH_GetInfo()->device1, (int)NORFLASH_IsReady());

    /* stop when the round limit is reached */
    if (g_roundCount >= NOR_TEST_ROUND_MAX)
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
