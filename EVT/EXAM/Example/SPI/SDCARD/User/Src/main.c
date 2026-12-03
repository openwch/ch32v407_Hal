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
#include "sd_card.h"
#include "FatFs/ff.h"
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
static void SD_FatFs_Test(void);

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
  printf("SystemClk:%d\r\n", (int)HAL_RCC_GetSysClockFreq());
  printf("SD card FatFs test\r\n");

  /* Mount the filesystem, list the root directory, then write and read back
     a test file */
  SD_FatFs_Test();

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
/**
  * @brief Mount the SD card FAT filesystem, list the root directory and then
  *        create, write and read back a test file.
  * @param None
  * @retval None
  */
static void SD_FatFs_Test(void)
{
  FATFS     fs;
  FIL       fnew;
  DIR       dir;
  FILINFO   fno;
  UINT      bw, br;
  FRESULT   fres;
  BYTE      work[FF_MAX_SS];
  uint8_t   write_buf[] = {"Hello FatFs!\r\nHello FatFs!"};
  uint8_t   read_buf[32];
  MKFS_PARM opt = {FM_ANY, 1, 0, 0, 0};
  uint16_t  i;

  /* init SPI and GPIO */
  SD_Init();

  /* mount volume "0:" */
  fres = f_mount(&fs, "0:", 1);
  if (fres == FR_NO_FILESYSTEM)
  {
    printf("No filesystem, formatting...\r\n");
    fres = f_mkfs("0:", &opt, work, sizeof(work));
    if (fres != FR_OK)
    {
      printf("f_mkfs failed! res=%d\r\n", fres);
      return;
    }
    fres = f_mount(&fs, "0:", 1);
  }
  if (fres != FR_OK)
  {
    printf("f_mount failed! res=%d\r\n", fres);
    return;
  }
  printf("Disk mounted OK\r\n");

  /* list files and folders in the root directory */
  fres = f_opendir(&dir, "0:/");
  if (fres == FR_OK)
  {
    printf("Root directory:\r\n");
    while (1)
    {
      fres = f_readdir(&dir, &fno);
      if (fres != FR_OK || fno.fname[0] == 0)
      {
        break;
      }
      if (fno.fattrib & AM_DIR)
      {
        printf("  [DIR ] %s\r\n", (char *)fno.fname);
      }
      else
      {
        printf("  [FILE] %s  %d bytes\r\n", (char *)fno.fname, (int)fno.fsize);
      }
    }
    f_closedir(&dir);
  }
  else
  {
    printf("f_opendir failed! res=%d\r\n", fres);
  }

  /* create a file and write data */
  fres = f_open(&fnew, "0:/test.txt", FA_CREATE_ALWAYS | FA_WRITE);
  if (fres != FR_OK)
  {
    printf("f_open(write) failed! res=%d\r\n", fres);
    return;
  }

  fres = f_write(&fnew, write_buf, sizeof(write_buf) - 1, &bw);
  if (fres != FR_OK || bw != sizeof(write_buf) - 1)
  {
    printf("f_write failed! res=%d\r\n", fres);
    f_close(&fnew);
    return;
  }
  f_close(&fnew);
  printf("Write file OK: %s\r\n", (char *)write_buf);

  /* open the file and read data back */
  fres = f_open(&fnew, "0:/test.txt", FA_OPEN_EXISTING | FA_READ);
  if (fres != FR_OK)
  {
    printf("f_open(read) failed! res=%d\r\n", fres);
    return;
  }

  for (i = 0; i < sizeof(read_buf); i++)
  {
    read_buf[i] = 0;
  }

  fres = f_read(&fnew, read_buf, sizeof(write_buf) - 1, &br);
  if (fres != FR_OK)
  {
    printf("f_read failed! res=%d\r\n", fres);
    f_close(&fnew);
    return;
  }
  f_close(&fnew);

  printf("Read file OK (%d bytes): %s\r\n", (int)br, (char *)read_buf);
  printf("FatFs test finished\r\n");
}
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
