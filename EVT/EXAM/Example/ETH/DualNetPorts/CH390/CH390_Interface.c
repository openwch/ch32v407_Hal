/**
  ******************************************************************************
  * @file    CH390_Interface.c
  * @brief   CH390 SPI and GPIO interface for the CH32V407.
  ******************************************************************************
  * @attention
  *
  * The external CH390 is connected to SPI1:
  *   PA0 INT, PA1 RST, PA4 CS, PA5 SCK, PA6 MISO, PA7 MOSI.
  * SPI1 is configured with the HAL driver. Register and memory transfers follow
  * the CH390 command protocol. Memory transfers use one SPI transaction per
  * packet so that CS stays low for the whole burst.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "CH390.h"
#include "CH390_Interface.h"
#include "ch32v407_ll_dma.h"
#include "ch32v407_ll_spi.h"

#include <string.h>

/* Private define ------------------------------------------------------------*/
#define CH390_INT_PIN               GPIO_PIN_0
#define CH390_RST_PIN               GPIO_PIN_1
#define CH390_CS_PIN                GPIO_PIN_4
#define CH390_SCK_PIN               GPIO_PIN_5
#define CH390_MISO_PIN              GPIO_PIN_6
#define CH390_MOSI_PIN              GPIO_PIN_7

#define CH390_SPI_TIMEOUT           0x000FFFFFU

#define CH390_DMA_TX_CHANNEL        DMA1_Channel3
#define CH390_DMA_RX_CHANNEL        DMA1_Channel2

static SPI_HandleTypeDef hlspi1;

/* Private function prototypes -----------------------------------------------*/
static void CH390_GPIOInit(void);
static void CH390_SPIInit(void);
static void CH390_DMAInit(void);

/* Private user code ---------------------------------------------------------*/
/**
  * @brief  Configure the CH390 control and interrupt GPIOs.
  * @retval None
  */
static void CH390_GPIOInit(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();
  HAL_GPIO_WritePin(GPIOA, CH390_CS_PIN | CH390_RST_PIN, GPIO_PIN_SET);

  GPIO_InitStruct.Pin = CH390_CS_PIN | CH390_RST_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = CH390_INT_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

/**
  * @brief  Configure SPI1 in master mode for the CH390.
  * @retval None
  */
static void CH390_SPIInit(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_SPI1_CLK_ENABLE();

  GPIO_InitStruct.Pin = CH390_SCK_PIN | CH390_MOSI_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = CH390_MISO_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  hlspi1.Instance = SPI1;
  hlspi1.Init.Mode = SPI_MODE_MASTER;
  hlspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hlspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hlspi1.Init.CLKPolarity = SPI_POLARITY_HIGH;
  hlspi1.Init.CLKPhase = SPI_PHASE_2EDGE;
  hlspi1.Init.NSS = SPI_NSS_SOFT;
  hlspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4;
  hlspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hlspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hlspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hlspi1.Init.CRCPolynomial = 7U;

  if (HAL_SPI_Init(&hlspi1) != HAL_OK)
  {
    Error_Handler();
  }

  LL_SPI_Enable(SPI1);
}

/**
  * @brief  Configure DMA1 Channel 3 (SPI1 TX) and Channel 2 (SPI1 RX).
  * @retval None
  */
static void CH390_DMAInit(void)
{
  __HAL_RCC_DMA1_CLK_ENABLE();

  LL_DMA_DisableChannel(CH390_DMA_TX_CHANNEL);
  LL_DMA_SetDataTransferDirection(CH390_DMA_TX_CHANNEL, LL_DMA_DIRECTION_MEMORY_TO_PERIPH);
  LL_DMA_SetMode(CH390_DMA_TX_CHANNEL, LL_DMA_MODE_NORMAL);
  LL_DMA_SetPeriphIncMode(CH390_DMA_TX_CHANNEL, LL_DMA_PERIPH_NOINCREMENT);
  LL_DMA_SetMemoryIncMode(CH390_DMA_TX_CHANNEL, LL_DMA_MEMORY_INCREMENT);
  LL_DMA_SetPeriphDataAlignment(CH390_DMA_TX_CHANNEL, LL_DMA_PDATAALIGN_BYTE);
  LL_DMA_SetMemoryDataAlignment(CH390_DMA_TX_CHANNEL, LL_DMA_MDATAALIGN_BYTE);
  LL_DMA_SetPriority(CH390_DMA_TX_CHANNEL, LL_DMA_PRIORITY_VERYHIGH);
  LL_DMA_SetMemoryToMemoryMode(CH390_DMA_TX_CHANNEL, 0U);
  LL_DMA_SetPeriphAddress(CH390_DMA_TX_CHANNEL, (uint32_t)&SPI1->DATAR);

  LL_DMA_DisableChannel(CH390_DMA_RX_CHANNEL);
  LL_DMA_SetDataTransferDirection(CH390_DMA_RX_CHANNEL, LL_DMA_DIRECTION_PERIPH_TO_MEMORY);
  LL_DMA_SetMode(CH390_DMA_RX_CHANNEL, LL_DMA_MODE_NORMAL);
  LL_DMA_SetPeriphIncMode(CH390_DMA_RX_CHANNEL, LL_DMA_PERIPH_NOINCREMENT);
  LL_DMA_SetMemoryIncMode(CH390_DMA_RX_CHANNEL, LL_DMA_MEMORY_INCREMENT);
  LL_DMA_SetPeriphDataAlignment(CH390_DMA_RX_CHANNEL, LL_DMA_PDATAALIGN_BYTE);
  LL_DMA_SetMemoryDataAlignment(CH390_DMA_RX_CHANNEL, LL_DMA_MDATAALIGN_BYTE);
  LL_DMA_SetPriority(CH390_DMA_RX_CHANNEL, LL_DMA_PRIORITY_HIGH);
  LL_DMA_SetMemoryToMemoryMode(CH390_DMA_RX_CHANNEL, 0U);
  LL_DMA_SetPeriphAddress(CH390_DMA_RX_CHANNEL, (uint32_t)&SPI1->DATAR);

  LL_DMA_ClearFlag(DMA1, DMA_INTFCR_CTCIF2 | DMA_INTFCR_CTCIF3);
}

/**
  * @brief  Initialize all CH390 interface GPIOs and SPI1.
  * @retval None
  */
void ch390_gpio_init(void)
{
  CH390_GPIOInit();
}

/**
  * @brief  Initialize the CH390 SPI interface.
  * @retval None
  */
void ch390_spi_init(void)
{
  CH390_SPIInit();
  CH390_DMAInit();
}

/**
  * @brief  Read the CH390 interrupt pin level.
  * @retval Non-zero when the interrupt pin is high.
  */
uint16_t ch390_get_int_pin(void)
{
  return (uint16_t)HAL_GPIO_ReadPin(GPIOA, CH390_INT_PIN);
}

/**
  * @brief  Short busy-wait delay used by the CH390 reset sequence.
  * @param  time: approximate delay in microseconds.
  * @retval None
  */
void ch390_delay_us(uint32_t time)
{
  volatile uint32_t count = time * (SystemCoreClock / 4000000U);

  while (count > 0U)
  {
    count--;
  }
}

/**
  * @brief  Reset the CH390 by pulling RSTB low.
  * @retval None
  */
void ch390_hardware_reset(void)
{
  HAL_GPIO_WritePin(GPIOA, CH390_RST_PIN, GPIO_PIN_RESET);
  ch390_delay_us(10U);
  HAL_GPIO_WritePin(GPIOA, CH390_RST_PIN, GPIO_PIN_SET);
  ch390_delay_us(10000U);
}

#define ch390_cs(value)             HAL_GPIO_WritePin(GPIOA, CH390_CS_PIN, ((value) != 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define ch390_rst(value)            HAL_GPIO_WritePin(GPIOA, CH390_RST_PIN, ((value) != 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET)

/**
  * @brief  Clock one byte through SPI1 in full-duplex mode.
  * @param  byte: byte to transmit.
  * @retval Byte received while transmitting.
  */
static uint8_t CH390_SPIExchangeByte(uint8_t byte)
{
  while (LL_SPI_IsActiveFlag_TXE(SPI1) == 0U)
  {
  }
  LL_SPI_TransmitData8(SPI1, byte);
  while (LL_SPI_IsActiveFlag_RXNE(SPI1) == 0U)
  {
  }
  return LL_SPI_ReceiveData8(SPI1);
}

/**
  * @brief  Read one CH390 register.
  * @param  reg: register address.
  * @retval Register value.
  */
uint8_t ch390_read_reg(uint8_t reg)
{
  uint8_t value;

  ch390_cs(0U);
  (void)CH390_SPIExchangeByte((uint8_t)(reg | OPC_REG_R));
  value = CH390_SPIExchangeByte(0U);
  ch390_cs(1U);
  return value;
}

/**
  * @brief  Write one CH390 register.
  * @param  reg: register address.
  * @param  value: value to write.
  * @retval None
  */
void ch390_write_reg(uint8_t reg, uint8_t value)
{
  ch390_cs(0U);
  (void)CH390_SPIExchangeByte((uint8_t)(reg | OPC_REG_W));
  (void)CH390_SPIExchangeByte(value);
  ch390_cs(1U);
}

/**
  * @brief  Read data from CH390 RX SRAM.
  * @param  data: destination buffer.
  * @param  length: number of bytes to read.
  * @retval None
  */
void ch390_read_mem(uint8_t *data, int length)
{
  uint32_t count = (uint32_t)length;

  if ((data == NULL) || (length <= 0))
  {
    return;
  }

  if (count > CH390_PKT_MAX)
  {
    count = CH390_PKT_MAX;
  }

  ch390_cs(0U);
  while (LL_SPI_IsActiveFlag_TXE(SPI1) == 0U)
  {
  }
  LL_SPI_TransmitData8(SPI1, OPC_MEM_READ);
  while (LL_SPI_IsActiveFlag_RXNE(SPI1) == 0U)
  {
  }
  (void)LL_SPI_ReceiveData8(SPI1);

  LL_DMA_SetDataLength(CH390_DMA_TX_CHANNEL, count);
  LL_DMA_SetMemoryAddress(CH390_DMA_TX_CHANNEL, (uint32_t)data);
  LL_DMA_SetDataLength(CH390_DMA_RX_CHANNEL, count);
  LL_DMA_SetMemoryAddress(CH390_DMA_RX_CHANNEL, (uint32_t)data);
  LL_SPI_EnableDMAReq_TX(SPI1);
  LL_SPI_EnableDMAReq_RX(SPI1);
  LL_DMA_EnableChannel(CH390_DMA_TX_CHANNEL);
  LL_DMA_EnableChannel(CH390_DMA_RX_CHANNEL);
  while ((LL_DMA_IsActiveFlag(DMA1, DMA_INTFR_TCIF2) == 0U) ||
         (LL_DMA_IsActiveFlag(DMA1, DMA_INTFR_TCIF3) == 0U))
  {
  }
  while (LL_SPI_IsActiveFlag_BSY(SPI1) != 0U)
  {
  }
  ch390_cs(1U);

  LL_DMA_ClearFlag(DMA1, DMA_INTFCR_CTCIF3);
  LL_DMA_ClearFlag(DMA1, DMA_INTFCR_CTCIF2);
  LL_SPI_DisableDMAReq_TX(SPI1);
  LL_SPI_DisableDMAReq_RX(SPI1);
  LL_DMA_DisableChannel(CH390_DMA_TX_CHANNEL);
  LL_DMA_DisableChannel(CH390_DMA_RX_CHANNEL);
}

/**
  * @brief  Write data to CH390 TX SRAM.
  * @param  data: source buffer.
  * @param  length: number of bytes to write.
  * @retval None
  */
void ch390_write_mem(uint8_t *data, int length)
{
  uint32_t count = (uint32_t)length;

  if ((data == NULL) || (length <= 0))
  {
    return;
  }

  if (count > CH390_PKT_MAX)
  {
    count = CH390_PKT_MAX;
  }

  ch390_cs(0U);
  while (LL_SPI_IsActiveFlag_TXE(SPI1) == 0U)
  {
  }
  LL_SPI_TransmitData8(SPI1, OPC_MEM_WRITE);
  while (LL_SPI_IsActiveFlag_RXNE(SPI1) == 0U)
  {
  }
  (void)LL_SPI_ReceiveData8(SPI1);

  LL_DMA_SetDataLength(CH390_DMA_TX_CHANNEL, count);
  LL_DMA_SetMemoryAddress(CH390_DMA_TX_CHANNEL, (uint32_t)data);
  LL_SPI_EnableDMAReq_TX(SPI1);
  LL_DMA_EnableChannel(CH390_DMA_TX_CHANNEL);
  while (LL_DMA_IsActiveFlag(DMA1, DMA_INTFR_TCIF3) == 0U)
  {
  }
  while (LL_SPI_IsActiveFlag_BSY(SPI1) != 0U)
  {
  }
  ch390_cs(1U);

  LL_DMA_ClearFlag(DMA1, DMA_INTFCR_CTCIF3);
  LL_SPI_DisableDMAReq_TX(SPI1);
  LL_DMA_DisableChannel(CH390_DMA_TX_CHANNEL);
  (void)LL_SPI_ReceiveData8(SPI1);
}
