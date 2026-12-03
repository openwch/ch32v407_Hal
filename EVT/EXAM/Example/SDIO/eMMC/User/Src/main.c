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
#include "sdio.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* eMMC ���Բ��� */
#define EMMC_TEST_SECTOR        (1U)        /* ��ʼ�����ţ����ԻḲ�Ǹ�����ԭ�����ݣ� */
#define EMMC_TEST_SECTOR_CNT    (10U)       /* ���ζ�д��������ÿ���� 512 �ֽڣ� */
#define EMMC_TEST_ROUND_MAX     (1000U)     /* ѭ�������������� */

/* RCC_CFGR2 λ�򣨲ο��ֲ� 3.4.12����
 *   [15:13] SYSPLLSRC : 110 = PLL_CLK���� PLL��
 *   [12]    SYSPLL_GATE
 *   [10:8]  SYSPLLDIV : 000 = ����Ƶ
 */
#define SYSCLK_CFGR2_SYSPLLSRC_Msk  (0x7UL << 13)
#define SYSCLK_CFGR2_SYSPLLDIV_Msk  (0x7UL << 8)
#define SYSCLK_CFGR2_SYSPLLSRC_PLL  (0x6UL << 13)
#define SYSCLK_CFGR2_SYSPLLDIV_1    (0x0UL << 8)
#define SYSCLK_CFGR2_SYSPLL_GATE    (0x1UL << 12)

/* FLASH_CTLR.SCKMOD[26:25]��FLASH ����ʱ�ӷ�Ƶ������ 100MHz */
#define SYSCLK_FLASH_SCKMOD_Msk     (0x3UL << 25)
#define SYSCLK_FLASH_SCKMOD_DIV2    (0x1UL << 25)
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
__attribute__((aligned(4))) static uint8_t g_txBuffer[EMMC_TEST_SECTOR_CNT * EMMC_BLOCK_SIZE];
__attribute__((aligned(4))) static uint8_t g_rxBuffer[EMMC_TEST_SECTOR_CNT * EMMC_BLOCK_SIZE];

static uint32_t g_roundCount = 0U;
static uint32_t g_randSeed = 0x12345678U;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
static void EMMC_Test_Fill(void);
static uint32_t EMMC_Test_Compare(void);
static void EMMC_Test_DumpDiff(void);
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
  * @brief  �õ������������䷢�ͻ�����������ս��ջ�����
  * @retval None
  */
static void EMMC_Test_Fill(void)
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
  * @brief  �Ƚ��շ�������
  * @retval 0 ��ʾһ�£��� 0 ��ʾ��һ��
  */
static uint32_t EMMC_Test_Compare(void)
{
  return (memcmp(g_txBuffer, g_rxBuffer, sizeof(g_txBuffer)) == 0) ? 0U : 1U;
}

/**
  * @brief  ��ӡǰ�����鲻һ�µ�����
  * @retval None
  */
static void EMMC_Test_DumpDiff(void)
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
  printf("eMMC TEST\r\n");

  /* eMMC ��ʼ����ʶ�𿨲�ʹ�� 8 λ���ߣ�ʧ��ʱ���ԣ������ϵ���ٽӿ��� */
  while (EMMC_Init() != 0U)
  {
    printf("eMMC init fail, retry...\r\n");
    HAL_Delay(1000U);
  }
  printf("eMMC init ok\r\n");
  EMMC_ShowCardInfo();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* ---- 1. д���� ---- */
    EMMC_Test_Fill();
    printf("Write sector %d, cnt %d\r\n", (int)EMMC_TEST_SECTOR, (int)EMMC_TEST_SECTOR_CNT);
    if (EMMC_WriteDisk(g_txBuffer, EMMC_TEST_SECTOR, (uint8_t)EMMC_TEST_SECTOR_CNT) != 0U)
    {
      printf("  write fail\r\n");
      break;
    }

    /* ---- 2. ���������ȶ� ---- */
    printf("Read sector %d, cnt %d\r\n", (int)EMMC_TEST_SECTOR, (int)EMMC_TEST_SECTOR_CNT);
    if (EMMC_ReadDisk(g_rxBuffer, EMMC_TEST_SECTOR, (uint8_t)EMMC_TEST_SECTOR_CNT) != 0U)
    {
      printf("  read fail\r\n");
      break;
    }

    if (EMMC_Test_Compare() != 0U)
    {
      printf("  compare fail\r\n");
      EMMC_Test_DumpDiff();
      break;
    }

    g_roundCount++;
    printf("sucess times:%d (state:%d, card:%dMB)\r\n", (int)g_roundCount,
           (int)EMMC_GetCardState(), (int)EMMC_GetCapacityMB());

    /* �ﵽ�������޺�ֹͣ */
    if (g_roundCount >= EMMC_TEST_ROUND_MAX)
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
