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
/**
  * @brief  I3C controller example: read temperature from an NXP P3T1755 sensor.
  *
  * Hardware
  *   MCU     : CH32V407
  *   I3C bus : PB10 = I3C_SCL, PB11 = I3C_SDA
  *   Target  : NXP P3T1755 I3C temperature sensor, dynamic address 0x32
  *
  * Test flow
  *   Step 1  RSTDAA (broadcast CCC 0x06): reset the dynamic address of targets.
  *   Step 2  ENTDAA (broadcast CCC 0x07): read PID/BCR/DCR from the target,
  *           assign dynamic address 0x32, then print the received payload.
  *   Step 3  Private write: send the temperature register pointer 0x00 to 0x32.
  *   Step 4  Private read: read 2 bytes of the temperature register from 0x32.
  *   Step 5  Convert: T(C) = (raw >> 4) / 16, printed as xx.xx C.
  */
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
/* Target dynamic address and transfer timeout */
#define TARGET_DAA_ADDR   0x32U
#define I3C_TIMEOUT       5000U
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart1;
I3C_HandleTypeDef hi3c;

/* USER CODE BEGIN PV */
uint8_t trasmit_buf[10] = {0};
uint8_t recive_buf[10] = {0};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_I3C_Init(void);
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

/**
  * @brief  Reset dynamic address assignment (broadcast CCC 0x06).
  * @param  None
  * @retval 1 - error, 0 - success
  */
uint32_t I3C_RSTDAA(void)
{
  I3C_CCCTypeDef ccc = {0};

  ccc.TargetAddr = 0U;
  ccc.CCC = 0x06U;
  ccc.DefiningByteEnable = DISABLE;
  ccc.DefiningByte = 0U;
  ccc.Direction = HAL_I3C_DIRECTION_WRITE;
  ccc.CCCBuf.pBuffer = NULL;
  ccc.CCCBuf.Size = 0U;

  if (HAL_I3C_Ctrl_TransmitCCC(&hi3c, &ccc, I3C_TIMEOUT) != HAL_OK)
  {
    return 1U;
  }

  return 0U;
}

/**
  * @brief  Enter dynamic address assignment (CCC 0x07).
  * @param  tgt_daa: first target dynamic address
  * @retval 1 - error, 0 - success
  */
uint32_t I3C_ENTDAA(uint8_t tgt_daa)
{
  uint64_t payload[1] = {0};
  uint8_t tgt_cnt = 0U;

  if (HAL_I3C_Ctrl_DynAddrAssign(&hi3c, payload, 1U, tgt_daa, I3C_ONLY_ENTDAA,
                                 &tgt_cnt, I3C_TIMEOUT) != HAL_OK)
  {
    return 1U;
  }

  if (tgt_cnt < 1U)
  {
    return 1U;
  }

  printf("payload hidata: %x\r\n", (unsigned int)(payload[0] & 0xFFFFFFFFU));
  printf("payload lodata: %x\r\n", (unsigned int)(payload[0] >> 32));

  return 0U;
}

/**
  * @brief  Transmits data to the target.
  * @param  addr: target dynamic address
  * @param  send_buf: data to be transmitted
  * @param  send_len: length of the data
  * @retval 1 - error, 0 - success
  */
uint32_t I3C_Transmit(uint8_t addr, uint8_t *send_buf, uint16_t send_len)
{
  I3C_PrivateTypeDef desc = {0};

  desc.TargetAddr = addr;
  desc.Direction = HAL_I3C_DIRECTION_WRITE;
  desc.TxBuf.pBuffer = send_buf;
  desc.TxBuf.Size = send_len;

  if (HAL_I3C_Ctrl_Transmit(&hi3c, &desc, I3C_PRIVATE_WITH_ARB_STOP, I3C_TIMEOUT) != HAL_OK)
  {
    return 1U;
  }

  return 0U;
}

/**
  * @brief  Receives data from the target.
  * @param  addr: target dynamic address
  * @param  recv_buf: buffer used to store the received data
  * @param  recv_len: length of the data
  * @retval 1 - error, 0 - success
  */
uint32_t I3C_Recive(uint8_t addr, uint8_t *recv_buf, uint16_t recv_len)
{
  I3C_PrivateTypeDef desc = {0};

  desc.TargetAddr = addr;
  desc.Direction = HAL_I3C_DIRECTION_READ;
  desc.RxBuf.pBuffer = recv_buf;
  desc.RxBuf.Size = recv_len;

  if (HAL_I3C_Ctrl_Receive(&hi3c, &desc, I3C_PRIVATE_WITH_ARB_STOP, I3C_TIMEOUT) != HAL_OK)
  {
    return 1U;
  }

  return 0U;
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
  uint16_t raw = 0U;
  uint32_t t100 = 0U;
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
  MX_I3C_Init();
  /* USER CODE BEGIN 2 */
  printf("SystemClk:%d\r\n", (int)SystemCoreClock);
  printf("I3C TEST\r\n");

  /* Register pointer to be written: 0x00 = temperature result register */
  trasmit_buf[0] = 0x00U;

  HAL_Delay(50);

  /* Step 1: RSTDAA, broadcast CCC 0x06, reset the target dynamic address */
  if (I3C_RSTDAA() == 0U)
  {
    printf("I3C RSTDAA Success\r\n");
  }
  else
  {
    printf("I3C RSTDAA Fail\r\n");
  }

  /* Step 2: ENTDAA, broadcast CCC 0x07, assign dynamic address 0x32 */
  if (I3C_ENTDAA(TARGET_DAA_ADDR) == 0U)
  {
    printf("I3C ENTDAA Success\r\n");
  }
  else
  {
    printf("I3C ENTDAA Fail\r\n");
  }

  HAL_Delay(10);

  /* Step 3: private write, send temperature register pointer 0x00 to 0x32 */
  if (I3C_Transmit(TARGET_DAA_ADDR, trasmit_buf, 1U) == 0U)
  {
    printf("I3C Transmit Success\r\n");
  }
  else
  {
    printf("I3C Transmit Fail\r\n");
  }

  HAL_Delay(10);

  /* Step 4: private read, read 2 bytes of temperature register from 0x32 */
  if (I3C_Recive(TARGET_DAA_ADDR, recive_buf, 2U) == 0U)
  {
    printf("I3C Recive Success\r\n");
  }
  else
  {
    printf("I3C Recive Fail\r\n");
  }

  /* Step 5: convert, bits [15:4] hold the temperature, 1/16 C per LSB */
  raw = (uint16_t)(((uint16_t)recive_buf[0] << 8) | (uint16_t)recive_buf[1]);
  t100 = ((uint32_t)(raw >> 4) * 100U) / 16U;
  printf("TEMP raw=0x%04X\r\n", (unsigned int)raw);
  printf("TEMP %lu.%02lu C\r\n", (unsigned long)(t100 / 100U),
         (unsigned long)(t100 % 100U));
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    HAL_Delay(1000);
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
  * @brief I3C Initialization Function
  * @param None
  * @retval None
  */
static void MX_I3C_Init(void)
{

  I3C_FifoConfTypeDef sFifoConf = {0};

  /* USER CODE BEGIN I3C_Init 0 */

  /* USER CODE END I3C_Init 0 */

  /* USER CODE BEGIN I3C_Init 1 */

  /* USER CODE END I3C_Init 1 */
  hi3c.Instance = I3C;
  hi3c.Init.CtrlBusCharacteristic.SDAHoldTime = HAL_I3C_SDA_HOLD_TIME_1_5;
  hi3c.Init.CtrlBusCharacteristic.WaitTime = HAL_I3C_OWN_ACTIVITY_STATE_2;
  hi3c.Init.CtrlBusCharacteristic.SCLPPLowDuration = 0x89;
  hi3c.Init.CtrlBusCharacteristic.SCLI3CHighDuration = 0x88;
  hi3c.Init.CtrlBusCharacteristic.SCLODLowDuration = 0x88;
  hi3c.Init.CtrlBusCharacteristic.SCLI2CHighDuration = 0x88;
  hi3c.Init.CtrlBusCharacteristic.BusFreeDuration = 0x77;
  hi3c.Init.CtrlBusCharacteristic.BusIdleDuration = 0x8e;
  hi3c.Init.CtrlConf.DynamicAddr = 0x22;
  hi3c.Init.CtrlConf.StallTime = 0x10;
  hi3c.Init.CtrlConf.PullUpSDA = ENABLE;
  hi3c.Init.CtrlConf.HotJoinAllowed = DISABLE;
  hi3c.Init.CtrlConf.ACKStallState = DISABLE;
  hi3c.Init.CtrlConf.CCCStallState = DISABLE;
  hi3c.Init.CtrlConf.TxStallState = DISABLE;
  hi3c.Init.CtrlConf.RxStallState = DISABLE;
  if (HAL_I3C_Init(&hi3c) != HAL_OK)
  {
    Error_Handler();
  }

  sFifoConf.RxFifoThreshold = HAL_I3C_RXFIFO_THRESHOLD_1_4;
  sFifoConf.TxFifoThreshold = HAL_I3C_TXFIFO_THRESHOLD_1_4;
  sFifoConf.ControlFifo = HAL_I3C_CONTROLFIFO_DISABLE;
  if (HAL_I3C_SetConfigFifo(&hi3c, &sFifoConf) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I3C_Init 2 */

  /* USER CODE END I3C_Init 2 */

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
