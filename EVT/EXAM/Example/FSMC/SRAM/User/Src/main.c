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
#include "sram.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* SRAM test parameters (IS62WV25616BLL, 256K x 16 = 512KByte).
 * The whole device is verified chunk by chunk, the MCU RAM only holds the
 * 1024 half word transmit and receive buffers. */
#define SRAM_TEST_CHUNK_WORDS   (0x400U)        /* buffer length: 1024 half words */
#define SRAM_TEST_PATTERN_ADDR  (0U)            /* address unique pattern         */
#define SRAM_TEST_PATTERN_RAND  (1U)            /* pseudo random pattern          */

/* System clock: same as the official EXAM/FSMC/SRAM example, which runs on the
 * internal HSI oscillator without any PLL:
 *   HAL_RCC_OscConfig  : HSI on
 *   HAL_RCC_ClockConfig: SYSCLK = HSI (20MHz), HCLK = SYSCLK,
 *                        PCLK1 = PCLK2 = HCLK
 * Keeping this low HCLK is mandatory for a SRAM wired with flying leads: the
 * FSMC timing values are expressed in HCLK cycles, so a high HCLK shortens the
 * absolute bus timing far below what such a wiring can carry. */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
__attribute__((aligned(4))) static uint16_t g_txBuffer[SRAM_TEST_CHUNK_WORDS];
__attribute__((aligned(4))) static uint16_t g_rxBuffer[SRAM_TEST_CHUNK_WORDS];

static uint32_t g_roundCount = 0U;
static uint32_t g_matchCount = 0U;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
static void SRAM_Test_ShowInfo(void);
static uint16_t SRAM_Test_Pattern(uint32_t index, uint32_t pattern);
static uint8_t SRAM_Test_Chunks(uint32_t pattern);
static uint32_t SRAM_Test_DirectAccess(void);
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
  * @brief  Build the test pattern of one half word
  * @param  index: half word index counted from the bank base address
  * @param  pattern: SRAM_TEST_PATTERN_ADDR / SRAM_TEST_PATTERN_RAND
  * @retval half word value to be written
  */
static uint16_t SRAM_Test_Pattern(uint32_t index, uint32_t pattern)
{
  uint32_t value;

  if (pattern == SRAM_TEST_PATTERN_ADDR)
  {
    /* address unique pattern: also folds A16..A18 into the low half word so
     * that a stuck or swapped upper address line can not be masked by the
     * repetition of the pattern */
    value = index ^ (index >> 16);
  }
  else
  {
    /* pseudo random pattern: detects data lines stuck at 0 / 1 and shorts */
    value = (index * 1103515245U) + 12345U;
    value ^= (value >> 16);
  }

  return (uint16_t)(value & 0xFFFFU);
}

/**
  * @brief  Write and read back the whole SRAM, chunk by chunk
  * @param  pattern: SRAM_TEST_PATTERN_ADDR / SRAM_TEST_PATTERN_RAND
  * @retval 0 = success, 2 = HAL transfer failed, 3 = data mismatch
  */
static uint8_t SRAM_Test_Chunks(uint32_t pattern)
{
  const uint32_t chunkBytes = SRAM_TEST_CHUNK_WORDS * 2U;
  const uint32_t chunkCount = SRAM_SIZE_BYTES / chunkBytes;
  uint32_t chunk;
  uint32_t i;
  uint32_t errors = 0U;

  for (chunk = 0U; chunk < chunkCount; chunk++)
  {
    uint32_t offset = chunk * chunkBytes;

    for (i = 0U; i < SRAM_TEST_CHUNK_WORDS; i++)
    {
      g_txBuffer[i] = SRAM_Test_Pattern((offset / 2U) + i, pattern);
      g_rxBuffer[i] = 0U;
    }

    if (SRAM_WriteHalfWords(offset, g_txBuffer, SRAM_TEST_CHUNK_WORDS) != 0U)
    {
      printf("  write fail @0x%06x\r\n", (unsigned int)offset);
      return 2U;
    }

    if (SRAM_ReadHalfWords(offset, g_rxBuffer, SRAM_TEST_CHUNK_WORDS) != 0U)
    {
      printf("  read fail @0x%06x\r\n", (unsigned int)offset);
      return 2U;
    }

    for (i = 0U; i < SRAM_TEST_CHUNK_WORDS; i++)
    {
      if (g_txBuffer[i] != g_rxBuffer[i])
      {
        if (errors < 8U)
        {
          printf("  mismatch @0x%06x: tx=%04x rx=%04x\r\n",
                 (unsigned int)(offset + (2U * i)),
                 (unsigned int)g_txBuffer[i], (unsigned int)g_rxBuffer[i]);
        }
        errors++;
      }
    }
  }

  if (errors != 0U)
  {
    printf("  %d half words mismatch\r\n", (int)errors);
    return 3U;
  }

  g_matchCount += SRAM_SIZE_HALFWORDS;
  return 0U;
}

/**
  * @brief  Memory mapped access test, same access style as the official example
  *         (16-bit and 32-bit accesses through a volatile pointer)
  * @retval 0 = success, non-zero = index of the first failing half word
  */
static uint32_t SRAM_Test_DirectAccess(void)
{
  volatile uint16_t *base16 = (volatile uint16_t *)SRAM_BASE_ADDR;
  volatile uint32_t *base32 = (volatile uint32_t *)SRAM_BASE_ADDR;
  uint32_t i;

  for (i = 0U; i < 256U; i++)
  {
    base16[i] = (uint16_t)((i ^ 0x5A5AU) & 0xFFFFU);
  }

  for (i = 0U; i < 256U; i++)
  {
    if (base16[i] != (uint16_t)((i ^ 0x5A5AU) & 0xFFFFU))
    {
      printf("  direct 16b mismatch @0x%06x: tx=%04x rx=%04x\r\n",
             (unsigned int)(2U * i), (unsigned int)((i ^ 0x5A5AU) & 0xFFFFU),
             (unsigned int)base16[i]);
      return i + 1U;
    }
  }

  for (i = 0U; i < 128U; i++)
  {
    base32[i] = 0xA5A50000U | i;
  }

  for (i = 0U; i < 128U; i++)
  {
    if (base32[i] != (0xA5A50000U | i))
    {
      printf("  direct 32b mismatch @0x%06x: tx=%08x rx=%08x\r\n",
             (unsigned int)(4U * i), (unsigned int)(0xA5A50000U | i),
             (unsigned int)base32[i]);
      return i + 1U;
    }
  }

  return 0U;
}

/**
  * @brief  Print the SRAM configuration, uses printf redirection
  * @retval None
  */
static void SRAM_Test_ShowInfo(void)
{
  printf("SRAM base:0x%08x, size:%dKB, HAL state:%d\r\n",
         (unsigned int)SRAM_BASE_ADDR, (int)(SRAM_SIZE_BYTES / 1024UL),
         (int)SRAM_GetState());
  printf("SRAM timing: read %d/%d/%d BUSTURN=%d, write %d/%d/%d BUSTURN=%d\r\n",
         (int)SRAM_READ_ADDR_SETUP_TIME, (int)SRAM_READ_ADDR_HOLD_TIME,
         (int)SRAM_READ_DATA_SETUP_TIME, (int)SRAM_READ_BUS_TURNAROUND,
         (int)SRAM_WRITE_ADDR_SETUP_TIME, (int)SRAM_WRITE_ADDR_HOLD_TIME,
         (int)SRAM_WRITE_DATA_SETUP_TIME, (int)SRAM_WRITE_BUS_TURNAROUND);
  printf("HCLK:%dHz\r\n", (int)HAL_RCC_GetHCLKFreq());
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
  printf("SRAM TEST (IS62WV25616BLL 256Kx16, FSMC Bank1 NE1)\r\n");

  /* SRAM initialization: FSMC/GPIO setup and Bank1 configuration */
  if (SRAM_Init() != 0U)
  {
    printf("SRAM init fail\r\n");
    Error_Handler();
  }
  printf("SRAM init ok\r\n");
  SRAM_Test_ShowInfo();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    uint8_t roundPass = 1U;

    printf("---- round %d ----\r\n", (int)(g_roundCount + 1U));

    /* ---- 1. memory mapped access (16-bit / 32-bit pointer) ---- */
    if (SRAM_Test_DirectAccess() != 0U)
    {
      printf("direct access test fail\r\n");
      roundPass = 0U;
    }
    else
    {
      printf("direct access: ok\r\n");
    }

    /* ---- 2. whole device, address unique pattern ---- */
    if (SRAM_Test_Chunks(SRAM_TEST_PATTERN_ADDR) != 0U)
    {
      printf("address pattern test fail\r\n");
      roundPass = 0U;
    }
    else
    {
      printf("address pattern: ok\r\n");
    }

    /* ---- 3. whole device, pseudo random pattern ---- */
    if (SRAM_Test_Chunks(SRAM_TEST_PATTERN_RAND) != 0U)
    {
      printf("random pattern test fail\r\n");
      roundPass = 0U;
    }
    else
    {
      printf("random pattern: ok\r\n");
    }

    g_roundCount++;
    printf("round %d %s (%d half words checked)\r\n", (int)g_roundCount,
           (roundPass != 0U) ? "PASS" : "FAIL", (int)g_matchCount);

    HAL_Delay(1000U);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /* The official EXAM/FSMC/SRAM example runs on the internal HSI oscillator
   * without any PLL (none of the SYSCLK_xxx macros in its system_ch32v4x7.c is
   * defined, so SetSYSCLK_HCLK_HSI() is selected):
   *   SYSCLK = HSI = 20MHz, HCLK = SYSCLK, PCLK1 = PCLK2 = HCLK
   * The FSMC timing values of the example are expressed in HCLK cycles, so the
   * same HCLK is required to reproduce its absolute bus timing. */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, 0U) != HAL_OK)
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
