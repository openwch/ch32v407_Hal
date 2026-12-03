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
/* I2C Mode Definition */
#define HOST_MODE     0
#define SLAVE_MODE    1

/* I2C Communication Mode Selection */
// #define I2C_MODE   HOST_MODE
#define I2C_MODE   SLAVE_MODE
#define Size          7
#define RxAddress     0x02
#define TxAddress     0x02
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart1;
I2C_HandleTypeDef hi2c1;

/* USER CODE BEGIN PV */
uint8_t TxData[Size] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06};
uint8_t RxData[Size];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_I2C1_Init(void);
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
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */
  printf("SystemCoreClk:%d\r\n", (int)SystemCoreClock);

#if (I2C_MODE == HOST_MODE)
  uint8_t i = 0;

  printf("IIC Host mode\r\n");

  /* @note CH32V407-PORT: the HAL I2C driver provides no PEC API, so the PEC
     transfer is driven through the register interface, with the same sequence
     as the EVT example which uses I2C_TransmitPEC / I2C_CalculatePEC. */
  while (READ_BIT(hi2c1.Instance->STAR2, I2C_STAR2_BUSY) != RESET)
  {
  }
  SET_BIT(hi2c1.Instance->CTLR1, I2C_CTLR1_START);
  while (READ_BIT(hi2c1.Instance->STAR1, I2C_STAR1_SB) == RESET)
  {
  }

  /* Send the 7 bit slave address with the write direction */
  hi2c1.Instance->DATAR = (uint32_t)(TxAddress & (uint8_t)(~0x01U));
  while (READ_BIT(hi2c1.Instance->STAR1, I2C_STAR1_ADDR) == RESET)
  {
  }
  /* Clear the ADDR flag (read STAR1 then STAR2) */
  (void)hi2c1.Instance->STAR1;
  (void)hi2c1.Instance->STAR2;

  while (i < 6)
  {
    if (READ_BIT(hi2c1.Instance->STAR1, I2C_STAR1_TxE) != RESET)
    {
      hi2c1.Instance->DATAR = TxData[i];
      i++;
    }
  }

  /* Request the PEC byte transmission (SPL: I2C_TransmitPEC) */
  while (READ_BIT(hi2c1.Instance->STAR1, I2C_STAR1_TxE) == RESET)
  {
  }
  SET_BIT(hi2c1.Instance->CTLR1, I2C_CTLR1_PEC);

  /* Wait for the end of the transfer, then generate STOP */
  while (READ_BIT(hi2c1.Instance->STAR1, I2C_STAR1_BTF) == RESET)
  {
  }
  SET_BIT(hi2c1.Instance->CTLR1, I2C_CTLR1_STOP);

#elif (I2C_MODE == SLAVE_MODE)
  uint8_t i = 0;
  uint8_t pecValue = 0;

  printf("IIC Slave mode\r\n");

  /* Wait for the 7 bit address phase */
  while (READ_BIT(hi2c1.Instance->STAR1, I2C_STAR1_ADDR) == RESET)
  {
  }
  (void)hi2c1.Instance->STAR1;
  (void)hi2c1.Instance->STAR2;

  /* Receive 5 data bytes */
  while (i < 5)
  {
    if (READ_BIT(hi2c1.Instance->STAR1, I2C_STAR1_RxNE) != RESET)
    {
      RxData[i] = (uint8_t)(hi2c1.Instance->DATAR & 0xFFU);
      i++;
    }
  }

  /* Computed PEC value of the received bytes (SPL: I2C_GetPEC) */
  pecValue = (uint8_t)((hi2c1.Instance->STAR2 & I2C_STAR2_PEC) >> 8);

  /* 6th received data byte */
  while (READ_BIT(hi2c1.Instance->STAR1, I2C_STAR1_RxNE) == RESET)
  {
  }
  RxData[i] = (uint8_t)(hi2c1.Instance->DATAR & 0xFFU);
  i++;

  /* Request the PEC comparison (SPL: I2C_TransmitPEC) */
  SET_BIT(hi2c1.Instance->CTLR1, I2C_CTLR1_PEC);

  /* Received PEC byte */
  while (READ_BIT(hi2c1.Instance->STAR1, I2C_STAR1_RxNE) == RESET)
  {
  }
  RxData[i] = (uint8_t)(hi2c1.Instance->DATAR & 0xFFU);

  printf("pecValue:%02x\r\n", pecValue);
  printf("RxData:\r\n");
  for (i = 0; i < Size; i++)
  {
    printf("%02x\r\n", RxData[i]);
  }
#endif
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_4);
    HAL_Delay(50);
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
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C;
  hi2c1.Init.ClockSpeed = 80000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_16_9;
  hi2c1.Init.OwnAddress1 = RxAddress;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */
  /* @note CH32V407-PORT: the HAL I2C driver provides no PEC API, PEC is enabled
     through the register interface (SPL: I2C_CalculatePEC). */
  SET_BIT(hi2c1.Instance->CTLR1, I2C_CTLR1_ENPEC);

  /* @note CH32V407-PORT: HAL_I2C_Init() does not set the ACK bit (the SPL version
     used I2C_Ack_Enable in I2C_Init), the raw register transfer needs it to
     answer the address phase. */
  SET_BIT(hi2c1.Instance->CTLR1, I2C_CTLR1_ACK);

#if (I2C_MODE == SLAVE_MODE)
  /* Enable the PEC error interrupt */
  __HAL_I2C_ENABLE_IT(&hi2c1, I2C_IT_ERR);
  HAL_NVIC_SetPriority(I2C1_ER_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(I2C1_ER_IRQn);
#endif
  /* USER CODE END I2C1_Init 2 */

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
