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
#define Len    10
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
/* I2S2 is the master transmitter, I2S3 is the slave receiver */
DMA_HandleTypeDef hdma_spi2_tx;
DMA_HandleTypeDef hdma_spi3_rx;

uint16_t I2S2_Tx[Len];
uint16_t I2S3_Rx[Len];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */
static void MX_DMA_Init(void);
static void I2S2_Init(void);
static void I2S3_Init(void);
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
  MX_DMA_Init();
  I2S2_Init();
  I2S3_Init();
  /* USER CODE BEGIN 2 */
  {
    uint32_t i;

    printf("SystemCoreClk:%d\r\n", (int)SystemCoreClock);

    /* I2S2 (master) transmits 10 samples, I2S3 (slave) receives them */
    for (i = 0; i < Len; i++)
    {
      I2S2_Tx[i] = (uint16_t)((i << 8) | i);
    }

    /* Program the two DMA channels first */
    if (HAL_DMA_Start(&hdma_spi2_tx, (uint32_t)I2S2_Tx, (uint32_t)&SPI2->DATAR, Len) != HAL_OK)
    {
      printf("I2S2 DMA Tx start error\r\n");
    }
    if (HAL_DMA_Start(&hdma_spi3_rx, (uint32_t)&SPI3->DATAR, (uint32_t)I2S3_Rx, Len) != HAL_OK)
    {
      printf("I2S3 DMA Rx start error\r\n");
    }

    /* Enable the I2S DMA requests, then the I2S interfaces.
       The slave is enabled first so that it waits for the master clocks. */
    SET_BIT(SPI3->CTLR2, SPI_CTLR2_RXDMAEN);
    SET_BIT(SPI2->CTLR2, SPI_CTLR2_TXDMAEN);
    SET_BIT(SPI3->SPI_I2S_CFGR, SPI_SPI_I2S_CFGR_I2SE);
    SET_BIT(SPI2->SPI_I2S_CFGR, SPI_SPI_I2S_CFGR_I2SE);

    /* Wait for both DMA transfers to complete */
    while (__HAL_DMA_GET_COUNTER(&hdma_spi2_tx) != 0U)
    {
    }
    while (__HAL_DMA_GET_COUNTER(&hdma_spi3_rx) != 0U)
    {
    }

    CLEAR_BIT(SPI3->SPI_I2S_CFGR, SPI_SPI_I2S_CFGR_I2SE);
    CLEAR_BIT(SPI2->SPI_I2S_CFGR, SPI_SPI_I2S_CFGR_I2SE);
    CLEAR_BIT(SPI2->CTLR2, SPI_CTLR2_TXDMAEN);
    CLEAR_BIT(SPI3->CTLR2, SPI_CTLR2_RXDMAEN);

    printf("Rx data:\r\n");
    for (i = 0; i < Len; i++)
    {
      printf("%04x %04x\r\n", I2S2_Tx[i], I2S3_Rx[i]);
    }
  }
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
  * @brief DMA Initialization Function
  *        I2S2 TX uses DMA1_Channel5, I2S3 RX uses DMA2_Channel1
  * @param None
  * @retval None
  */
static void MX_DMA_Init(void)
{
  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();
  __HAL_RCC_DMA2_CLK_ENABLE();

  /* I2S2_TX DMA Init */
  hdma_spi2_tx.Instance = DMA1_Channel5;
  hdma_spi2_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
  hdma_spi2_tx.Init.PeriphInc = DMA_PINC_DISABLE;
  hdma_spi2_tx.Init.MemInc = DMA_MINC_ENABLE;
  hdma_spi2_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
  hdma_spi2_tx.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
  hdma_spi2_tx.Init.Mode = DMA_NORMAL;
  hdma_spi2_tx.Init.Priority = DMA_PRIORITY_HIGH;
  if (HAL_DMA_Init(&hdma_spi2_tx) != HAL_OK)
  {
    Error_Handler();
  }
  /* hdma_spi2_tx is started directly with HAL_DMA_Start() in this example */

  /* I2S3_RX DMA Init */
  hdma_spi3_rx.Instance = DMA2_Channel1;
  hdma_spi3_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
  hdma_spi3_rx.Init.PeriphInc = DMA_PINC_DISABLE;
  hdma_spi3_rx.Init.MemInc = DMA_MINC_ENABLE;
  hdma_spi3_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;
  hdma_spi3_rx.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;
  hdma_spi3_rx.Init.Mode = DMA_NORMAL;
  hdma_spi3_rx.Init.Priority = DMA_PRIORITY_VERY_HIGH;
  if (HAL_DMA_Init(&hdma_spi3_rx) != HAL_OK)
  {
    Error_Handler();
  }
  /* hdma_spi3_rx is started directly with HAL_DMA_Start() in this example */
}

/**
  * @brief CH32V407 I2S configuration
  *
  */
#define I2S_PRESCALER(SPIx)    (*(volatile uint32_t *)((uint32_t)(SPIx) + 0x20U))

/* I2SCFG values */
#define I2S_CFG_SLAVE_TX       0U
#define I2S_CFG_SLAVE_RX       1U
#define I2S_CFG_MASTER_TX      2U
#define I2S_CFG_MASTER_RX      3U

/* I2SSTD values */
#define I2S_STD_PHILLIPS       0U

/* CHLEN/DATLEN values */
#define I2S_DF_16B             0U

#define I2S_CKPOL_HIGH         SPI_SPI_I2S_CFGR_CKPOL

/**
  * @brief Programs the SPIx I2S registers according to the requested format
  * @param SPIx: SPI2 or SPI3
  * @param cfg: I2SCFG value (master/slave, Tx/Rx)
  * @param standard: I2SSTD value
  * @param dataformat: CHLEN/DATLEN value
  * @param mclkoutput: 0 = MCLK output disabled
  * @param audiofreq: audio frequency in Hz
  * @param cpol: SPI_SPI_I2S_CFGR_CKPOL when the idle clock is high
  * @retval None
  */
static void I2S_Config(SPI_TypeDef *SPIx, uint32_t cfg, uint32_t standard, uint32_t dataformat,
                       uint32_t mclkoutput, uint32_t audiofreq, uint32_t cpol)
{
  uint32_t sourceclock = HAL_RCC_GetSysClockFreq();
  uint32_t packetlength = (dataformat == I2S_DF_16B) ? 1U : 2U;
  uint32_t tmp = 0U;
  uint32_t i2sdiv = 2U;
  uint32_t i2sodd = 0U;

  I2S_PRESCALER(SPIx) = 0x0002U;

  if (audiofreq != 0U)
  {
    if (mclkoutput != 0U)
    {
      tmp = (uint32_t)((((sourceclock / 256U) * 10U) / audiofreq) + 5U);
    }
    else
    {
      tmp = (uint32_t)(((((sourceclock / (32U * packetlength)) * 10U) / audiofreq)) + 5U);
    }

    tmp = tmp / 10U;
    i2sodd = tmp & 0x0001U;
    i2sdiv = (tmp - i2sodd) / 2U;
    i2sodd = i2sodd << 8U;
  }

  if ((i2sdiv < 2U) || (i2sdiv > 0xFFU))
  {
    i2sdiv = 2U;
    i2sodd = 0U;
  }

  I2S_PRESCALER(SPIx) = i2sdiv | i2sodd | mclkoutput;

  SPIx->SPI_I2S_CFGR = SPI_SPI_I2S_CFGR_I2SMOD |
                       (cfg << SPI_SPI_I2S_CFGR_I2SCFG_Pos) |
                       (standard << SPI_SPI_I2S_CFGR_I2SSTD_Pos) |
                       dataformat | cpol;
}

/* Implemented in ch32v407_hal_msp.c */
void I2S_MspInit(void);

/**
  * @brief I2S2 Initialization Function (I2S master transmitter)
  * @param None
  * @retval None
  */
static void I2S2_Init(void)
{
  I2S_MspInit();

  I2S_Config(SPI2, I2S_CFG_MASTER_TX, I2S_STD_PHILLIPS, I2S_DF_16B, 0U, 48000U, I2S_CKPOL_HIGH);
}

/**
  * @brief I2S3 Initialization Function (I2S slave receiver)
  * @param None
  * @retval None
  */
static void I2S3_Init(void)
{
  I2S_Config(SPI3, I2S_CFG_SLAVE_RX, I2S_STD_PHILLIPS, I2S_DF_16B, 0U, 48000U, I2S_CKPOL_HIGH);

  /* Same as the EVT I2S_SlaveSyncWS(SPI2, ENABLE) call */
  SET_BIT(SPI2->HSCR, SPI_HSCR_I2S_WS_SYNC);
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
