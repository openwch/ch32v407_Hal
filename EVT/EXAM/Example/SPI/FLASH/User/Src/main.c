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
SPI_HandleTypeDef hspi1;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_SPI1_Init(void);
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

/* Winbond SPIFlash ID */
#define W25Q80                   0XEF13
#define W25Q16                   0XEF14
#define W25Q32                   0XEF15
#define W25Q64                   0XEF16
#define W25Q128                  0XEF17

/* Winbond SPIFlash Instruction List */
#define W25X_WriteEnable         0x06
#define W25X_WriteDisable        0x04
#define W25X_ReadStatusReg       0x05
#define W25X_WriteStatusReg      0x01
#define W25X_ReadData            0x03
#define W25X_FastReadData        0x0B
#define W25X_FastReadDual        0x3B
#define W25X_PageProgram         0x02
#define W25X_BlockErase          0xD8
#define W25X_SectorErase         0x20
#define W25X_ChipErase           0xC7
#define W25X_PowerDown           0xB9
#define W25X_ReleasePowerDown    0xAB
#define W25X_DeviceID            0xAB
#define W25X_ManufactDeviceID    0x90
#define W25X_JedecDeviceID       0x9F

/* W25Qxx chip select (PA2) */
#define W25Q_CS_LOW()     HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_RESET)
#define W25Q_CS_HIGH()    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_SET)

uint8_t SPI_FLASH_BUF[4096];
const uint8_t TEXT_Buf[] = {"CH32 SPI FLASH W25Qxx"};
#define SIZE    sizeof(TEXT_Buf)

/**
  * @brief  Read or write one byte through SPI1.
  * @param  TxData: byte to be sent
  * @retval the received byte
  */
uint8_t SPI1_ReadWriteByte(uint8_t TxData)
{
  uint8_t RxData = 0;

  if (HAL_SPI_TransmitReceive(&hspi1, &TxData, &RxData, 1, HAL_MAX_DELAY) != HAL_OK)
  {
    Error_Handler();
  }

  return RxData;
}

/**
  * @brief  Read the W25Qxx status register.
  * @param  None
  * @retval status register value
  */
uint8_t SPI_Flash_ReadSR(void)
{
  uint8_t byte = 0;

  W25Q_CS_LOW();
  SPI1_ReadWriteByte(W25X_ReadStatusReg);
  byte = SPI1_ReadWriteByte(0Xff);
  W25Q_CS_HIGH();

  return byte;
}

/**
  * @brief  Write the W25Qxx status register.
  * @param  sr: status register value
  * @retval None
  */
void SPI_FLASH_Write_SR(uint8_t sr)
{
  W25Q_CS_LOW();
  SPI1_ReadWriteByte(W25X_WriteStatusReg);
  SPI1_ReadWriteByte(sr);
  W25Q_CS_HIGH();
}

/**
  * @brief  Wait until the W25Qxx is not busy.
  * @param  None
  * @retval None
  */
void SPI_Flash_Wait_Busy(void)
{
  while ((SPI_Flash_ReadSR() & 0x01) == 0x01)
  {
  }
}

/**
  * @brief  Enable the W25Qxx write.
  * @param  None
  * @retval None
  */
void SPI_FLASH_Write_Enable(void)
{
  W25Q_CS_LOW();
  SPI1_ReadWriteByte(W25X_WriteEnable);
  W25Q_CS_HIGH();
}

/**
  * @brief  Disable the W25Qxx write.
  * @param  None
  * @retval None
  */
void SPI_FLASH_Write_Disable(void)
{
  W25Q_CS_LOW();
  SPI1_ReadWriteByte(W25X_WriteDisable);
  W25Q_CS_HIGH();
}

/**
  * @brief  Read the W25Qxx device ID.
  * @param  None
  * @retval the device ID
  */
uint16_t SPI_Flash_ReadID(void)
{
  uint16_t Temp = 0;

  W25Q_CS_LOW();
  SPI1_ReadWriteByte(W25X_ManufactDeviceID);
  SPI1_ReadWriteByte(0x00);
  SPI1_ReadWriteByte(0x00);
  SPI1_ReadWriteByte(0x00);
  Temp |= SPI1_ReadWriteByte(0xFF) << 8;
  Temp |= SPI1_ReadWriteByte(0xFF);
  W25Q_CS_HIGH();

  return Temp;
}

/**
  * @brief  Erase one sector (4 KByte) of the W25Qxx.
  * @param  Dst_Addr: sector number
  * @retval None
  */
void SPI_Flash_Erase_Sector(uint32_t Dst_Addr)
{
  Dst_Addr *= 4096;
  SPI_FLASH_Write_Enable();
  SPI_Flash_Wait_Busy();
  W25Q_CS_LOW();
  SPI1_ReadWriteByte(W25X_SectorErase);
  SPI1_ReadWriteByte((uint8_t)((Dst_Addr) >> 16));
  SPI1_ReadWriteByte((uint8_t)((Dst_Addr) >> 8));
  SPI1_ReadWriteByte((uint8_t)Dst_Addr);
  W25Q_CS_HIGH();
  SPI_Flash_Wait_Busy();
}

/**
  * @brief  Read data from the W25Qxx.
  * @param  pBuffer: destination buffer
  * @param  ReadAddr: start address
  * @param  size: number of bytes
  * @retval None
  */
void SPI_Flash_Read(uint8_t *pBuffer, uint32_t ReadAddr, uint16_t size)
{
  uint16_t i;

  W25Q_CS_LOW();
  SPI1_ReadWriteByte(W25X_ReadData);
  SPI1_ReadWriteByte((uint8_t)((ReadAddr) >> 16));
  SPI1_ReadWriteByte((uint8_t)((ReadAddr) >> 8));
  SPI1_ReadWriteByte((uint8_t)ReadAddr);

  for (i = 0; i < size; i++)
  {
    pBuffer[i] = SPI1_ReadWriteByte(0XFF);
  }

  W25Q_CS_HIGH();
}

/**
  * @brief  Write one page of the W25Qxx.
  * @param  pBuffer: source buffer
  * @param  WriteAddr: start address
  * @param  size: number of bytes
  * @retval None
  */
void SPI_Flash_Write_Page(uint8_t *pBuffer, uint32_t WriteAddr, uint16_t size)
{
  uint16_t i;

  SPI_FLASH_Write_Enable();
  W25Q_CS_LOW();
  SPI1_ReadWriteByte(W25X_PageProgram);
  SPI1_ReadWriteByte((uint8_t)((WriteAddr) >> 16));
  SPI1_ReadWriteByte((uint8_t)((WriteAddr) >> 8));
  SPI1_ReadWriteByte((uint8_t)WriteAddr);

  for (i = 0; i < size; i++)
  {
    SPI1_ReadWriteByte(pBuffer[i]);
  }

  W25Q_CS_HIGH();
  SPI_Flash_Wait_Busy();
}

/**
  * @brief  Write data to the W25Qxx without checking the erased area.
  * @param  pBuffer: source buffer
  * @param  WriteAddr: start address
  * @param  size: number of bytes
  * @retval None
  */
void SPI_Flash_Write_NoCheck(uint8_t *pBuffer, uint32_t WriteAddr, uint16_t size)
{
  uint16_t pageremain;

  pageremain = 256 - WriteAddr % 256;

  if (size <= pageremain)
  {
    pageremain = size;
  }

  while (1)
  {
    SPI_Flash_Write_Page(pBuffer, WriteAddr, pageremain);

    if (size == pageremain)
    {
      break;
    }
    else
    {
      pBuffer += pageremain;
      WriteAddr += pageremain;
      size -= pageremain;

      if (size > 256)
      {
        pageremain = 256;
      }
      else
      {
        pageremain = size;
      }
    }
  }
}

/**
  * @brief  Write data to the W25Qxx (sector erase is done when needed).
  * @param  pBuffer: source buffer
  * @param  WriteAddr: start address
  * @param  size: number of bytes
  * @retval None
  */
void SPI_Flash_Write(uint8_t *pBuffer, uint32_t WriteAddr, uint16_t size)
{
  uint32_t secpos;
  uint16_t secoff;
  uint16_t secremain;
  uint16_t i;

  secpos = WriteAddr / 4096;
  secoff = WriteAddr % 4096;
  secremain = 4096 - secoff;

  if (size <= secremain)
  {
    secremain = size;
  }

  while (1)
  {
    SPI_Flash_Read(SPI_FLASH_BUF, secpos * 4096, 4096);

    for (i = 0; i < secremain; i++)
    {
      if (SPI_FLASH_BUF[secoff + i] != 0XFF)
      {
        break;
      }
    }

    if (i < secremain)
    {
      SPI_Flash_Erase_Sector(secpos);

      for (i = 0; i < secremain; i++)
      {
        SPI_FLASH_BUF[i + secoff] = pBuffer[i];
      }

      SPI_Flash_Write_NoCheck(SPI_FLASH_BUF, secpos * 4096, 4096);
    }
    else
    {
      SPI_Flash_Write_NoCheck(pBuffer, WriteAddr, secremain);
    }

    if (size == secremain)
    {
      break;
    }
    else
    {
      secpos++;
      secoff = 0;

      pBuffer += secremain;
      WriteAddr += secremain;
      size -= secremain;

      if (size > 4096)
      {
        secremain = 4096;
      }
      else
      {
        secremain = size;
      }
    }
  }
}

/**
  * @brief  Erase the whole W25Qxx chip.
  * @param  None
  * @retval None
  */
void SPI_Flash_Erase_Chip(void)
{
  SPI_FLASH_Write_Enable();
  SPI_Flash_Wait_Busy();
  W25Q_CS_LOW();
  SPI1_ReadWriteByte(W25X_ChipErase);
  W25Q_CS_HIGH();
  SPI_Flash_Wait_Busy();
}

/**
  * @brief  Put the W25Qxx into power down mode.
  * @param  None
  * @retval None
  */
void SPI_Flash_PowerDown(void)
{
  W25Q_CS_LOW();
  SPI1_ReadWriteByte(W25X_PowerDown);
  W25Q_CS_HIGH();
  /* tRES1 >= 3 us, HAL_Delay() gives a safe longer delay */
  HAL_Delay(1);
}

/**
  * @brief  Wake the W25Qxx up from power down mode.
  * @param  None
  * @retval None
  */
void SPI_Flash_WAKEUP(void)
{
  W25Q_CS_LOW();
  SPI1_ReadWriteByte(W25X_ReleasePowerDown);
  W25Q_CS_HIGH();
  HAL_Delay(1);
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
  MX_SPI1_Init();
  /* USER CODE BEGIN 2 */
  printf("SystemCoreClk:%d\r\n", (int)SystemCoreClock);
  printf("ChipID:%08x\r\n", (unsigned int)HAL_GetDEVID());

  {
    uint8_t datap[SIZE];
    uint16_t Flash_Model = SPI_Flash_ReadID();
    printf("Flash_Model %#x\r\n",Flash_Model);
    switch (Flash_Model)
    {
      case W25Q80:
        printf("W25Q80 OK!\r\n");
        break;

      case W25Q16:
        printf("W25Q16 OK!\r\n");
        break;

      case W25Q32:
        printf("W25Q32 OK!\r\n");
        break;

      case W25Q64:
        printf("W25Q64 OK!\r\n");
        break;

      case W25Q128:
        printf("W25Q128 OK!\r\n");
        break;

      default:
        printf("Fail!\r\n");
        break;
    }

    printf("Start Erase W25Qxx....\r\n");
    SPI_Flash_Erase_Sector(0);
    printf("W25Qxx Erase Finished!\r\n");

    HAL_Delay(500);
    printf("Start Read W25Qxx....\r\n");
    SPI_Flash_Read(datap, 0x0, SIZE);
    printf("%s\r\n", datap);

    HAL_Delay(500);
    printf("Start Write W25Qxx....\r\n");
    SPI_Flash_Write((uint8_t *)TEXT_Buf, 0, SIZE);
    printf("W25Qxx Write Finished!\r\n");

    HAL_Delay(500);
    printf("Start Read W25Qxx....\r\n");
    SPI_Flash_Read(datap, 0x0, SIZE);
    printf("%s\r\n", datap);
  }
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
  * @brief SPI1 Initialization Function (host, 8 bit, for W25Qxx)
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_HIGH;
  hspi1.Init.CLKPhase = SPI_PHASE_2EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 7;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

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
