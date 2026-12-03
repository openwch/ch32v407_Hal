/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : bsp_uart.c
  * @brief          : USART2 DMA transport used by the Ethernet-to-UART bridge.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include <string.h>

#include "bsp_uart.h"

/* Private define ------------------------------------------------------------*/
#define UART_RX_DMA_CHANNEL DMA1_Channel6
#define UART_TX_DMA_CHANNEL DMA1_Channel7
#define UART_TCP_SEND_CHUNK 1024U

/* Private variables ---------------------------------------------------------*/
UartDataTypeDef uart_data_t;
DMA_HandleTypeDef hdma_usart2_tx;
DMA_HandleTypeDef hdma_usart2_rx;
UART_HandleTypeDef huart2;

static uint8_t s_uart2RxDmaBuffer[UART_RX_DMA_SIZE];
static uint8_t s_uart2TxDmaBuffer[UART_TX_BUF_NUM][ETH_RECEIVE_SIZE];
static uint16_t s_uart2TxLength[UART_TX_BUF_NUM];

volatile uint32_t g_uartTxQueuedBytes;
volatile uint32_t g_uartTxDmaDoneBytes;
volatile uint32_t g_uartTxDmaDoneCount;
volatile uint32_t g_uartTxStartFailCount;

/* Private function prototypes -----------------------------------------------*/
static void BSP_UartDmaInit(void);
static void BSP_Uart_TxToUartLocked(void);

/**
  * @brief  Initialize USART2 and its DMA channels.
  * @param  baudrate: USART2 baud rate.
  * @retval None
  */
void BSP_Uart_Init(uint32_t baudrate)
{
  uart_data_t.rxBuffer = s_uart2RxDmaBuffer;
  uart_data_t.txBuffer = s_uart2TxDmaBuffer;
  uart_data_t.txDataLength = s_uart2TxLength;
  uart_data_t.rxDataLength = 0U;
  uart_data_t.rxDmaWraps = 0U;
  uart_data_t.rxDmaTotal = 0U;
  uart_data_t.rxDmaConsumed = 0U;
  uart_data_t.txRead = 0U;
  uart_data_t.txWrite = 0U;
  uart_data_t.txRemainBufferNum = UART_TX_BUF_NUM;
  uart_data_t.txDmaState = UART_TX_IDLE;

  huart2.Instance = USART2;
  huart2.Init.BaudRate = baudrate;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;

  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }

  BSP_UartDmaInit();
}

/**
  * @brief  Configure the two USART2 DMA channels.
  * @retval None
  */
static void BSP_UartDmaInit(void)
{
  hdma_usart2_rx.Instance = UART_RX_DMA_CHANNEL;
  hdma_usart2_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
  hdma_usart2_rx.Init.PeriphInc = DMA_PINC_DISABLE;
  hdma_usart2_rx.Init.MemInc = DMA_MINC_ENABLE;
  hdma_usart2_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
  hdma_usart2_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
  hdma_usart2_rx.Init.Mode = DMA_CIRCULAR;
  hdma_usart2_rx.Init.Priority = DMA_PRIORITY_VERY_HIGH;
  if (HAL_DMA_Init(&hdma_usart2_rx) != HAL_OK)
  {
    Error_Handler();
  }
  __HAL_LINKDMA(&huart2, hdmarx, hdma_usart2_rx);

  hdma_usart2_tx.Instance = UART_TX_DMA_CHANNEL;
  hdma_usart2_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
  hdma_usart2_tx.Init.PeriphInc = DMA_PINC_DISABLE;
  hdma_usart2_tx.Init.MemInc = DMA_MINC_ENABLE;
  hdma_usart2_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
  hdma_usart2_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
  hdma_usart2_tx.Init.Mode = DMA_NORMAL;
  hdma_usart2_tx.Init.Priority = DMA_PRIORITY_VERY_HIGH;
  if (HAL_DMA_Init(&hdma_usart2_tx) != HAL_OK)
  {
    Error_Handler();
  }
  __HAL_LINKDMA(&huart2, hdmatx, hdma_usart2_tx);

  if (HAL_DMA_RegisterCallback(&hdma_usart2_tx, HAL_DMA_XFER_CPLT_CB_ID,
                               BSP_Uart_DmaTxCompleteCallback)
      != HAL_OK)
  {
    Error_Handler();
  }

  (void)HAL_DMA_Start(&hdma_usart2_rx, (uint32_t)&USART2->DATAR, (uint32_t)uart_data_t.rxBuffer,
                      UART_RX_DMA_SIZE);
  SET_BIT(USART2->CTLR3, USART_CTLR3_DMAR | USART_CTLR3_DMAT);
  __HAL_UART_CLEAR_IDLEFLAG(&huart2);
}

/**
  * @brief  Queue one buffer for transmission over USART2.
  * @param  buffer: data to send.
  * @param  length: number of bytes to send.
  * @retval None
  */
void BSP_Uart_Transmit(uint8_t *buffer, uint16_t length)
{
  uint8_t writeIndex;


  if ((uart_data_t.txRemainBufferNum == 0U) || (length == 0U) || (length > ETH_RECEIVE_SIZE))
  {
    return;
  }

  __disable_irq();
  writeIndex = uart_data_t.txWrite;
  (void)memcpy(uart_data_t.txBuffer[writeIndex], buffer, length);
  uart_data_t.txDataLength[writeIndex] = length;
  uart_data_t.txWrite = (uint8_t)((writeIndex + 1U) % UART_TX_BUF_NUM);
  uart_data_t.txRemainBufferNum--;
  __enable_irq();

  BSP_Uart_TxToUart();
}

/**
  * @brief  Return the number of free entries in the USART2 transmit ring.
  * @retval Free entries, from 0 to UART_TX_BUF_NUM.
  */
uint8_t BSP_Uart_TxAvailable(void)
{
  return uart_data_t.txRemainBufferNum;
}

/**
  * @brief  Abort any DMA transfer and discard queued USART2 transmit data.
  * @retval None
  */
void BSP_Uart_ResetTx(void)
{
  __disable_irq();
  __HAL_DMA_DISABLE_IT(&hdma_usart2_tx, DMA_IT_TC);
  if (uart_data_t.txDmaState == UART_TX_BUSY)
  {
    (void)HAL_DMA_Abort(&hdma_usart2_tx);
  }
  NVIC_ClearPendingIRQ(DMA1_Channel7_IRQn);
  __HAL_DMA_CLEAR_FLAG(&hdma_usart2_tx, DMA_FLAG_GL7 | DMA_FLAG_TC7 | DMA_FLAG_HT7 | DMA_FLAG_TE7);
  uart_data_t.txRead = 0U;
  uart_data_t.txWrite = 0U;
  uart_data_t.txRemainBufferNum = UART_TX_BUF_NUM;
  uart_data_t.txDmaState = UART_TX_IDLE;
  __enable_irq();
}

/**
  * @brief  Forward data received on USART2 to the Ethernet socket.
  * @param  socketId: socket identifier.
  * @retval None
  */
void BSP_Uart_RxToEthernet(uint8_t socketId)
{
  uint8_t *buffer;
  uint32_t length;
  uint32_t readIndex;
  uint32_t dmaCount;
  uint32_t pending;
  uint8_t status;

  if (__HAL_DMA_GET_FLAG(&hdma_usart2_rx, DMA_FLAG_TC6) != RESET)
  {
    __HAL_DMA_CLEAR_FLAG(&hdma_usart2_rx, DMA_FLAG_TC6);
    uart_data_t.rxDmaWraps++;
  }

  dmaCount = __HAL_DMA_GET_COUNTER(&hdma_usart2_rx);
  if (dmaCount > UART_RX_DMA_SIZE)
  {
    dmaCount = UART_RX_DMA_SIZE;
  }
  uart_data_t.rxDmaTotal = (uart_data_t.rxDmaWraps * UART_RX_DMA_SIZE)
                           + ((dmaCount == 0U) ? 0U : (UART_RX_DMA_SIZE - dmaCount));

  if (uart_data_t.rxDmaTotal < uart_data_t.rxDmaConsumed)
  {
    return;
  }

  pending = uart_data_t.rxDmaTotal - uart_data_t.rxDmaConsumed;
  if (pending > UART_RX_DMA_SIZE)
  {
    uart_data_t.rxDmaConsumed = uart_data_t.rxDmaTotal - UART_RX_DMA_SIZE;
    pending = UART_RX_DMA_SIZE;
  }

  while (pending > 0U)
  {
    readIndex = uart_data_t.rxDmaConsumed % UART_RX_DMA_SIZE;
    length = pending;
    if (length > UART_TCP_SEND_CHUNK)
    {
      length = UART_TCP_SEND_CHUNK;
    }
    if (length > (UART_RX_DMA_SIZE - readIndex))
    {
      length = UART_RX_DMA_SIZE - readIndex;
    }

    buffer = &uart_data_t.rxBuffer[readIndex];
    status = WCHNET_SocketSend(socketId, buffer, &length);
    if ((status != WCHNET_ERR_SUCCESS) || (length == 0U))
    {
      return;
    }
    if (length > pending)
    {
      length = pending;
    }
    uart_data_t.rxDmaConsumed += length;
    pending -= length;
  }
}

/**
  * @brief  Start the next queued USART2 transmission.
  * @retval None
  */
void BSP_Uart_TxToUart(void)
{
  __disable_irq();
  BSP_Uart_TxToUartLocked();
  __enable_irq();
}

/**
  * @brief  Start the next queued transmission with interrupts already masked.
  * @retval None
  */
static void BSP_Uart_TxToUartLocked(void)
{
  uint8_t index;
  uint16_t length;

  if (uart_data_t.txDmaState != UART_TX_IDLE)
  {
    return;
  }

  if (uart_data_t.txRemainBufferNum >= UART_TX_BUF_NUM)
  {
    return;
  }

  index = uart_data_t.txRead;
  length = s_uart2TxLength[index];
  if (length == 0U)
  {
    uart_data_t.txRead = (uint8_t)((uart_data_t.txRead + 1U) % UART_TX_BUF_NUM);
    uart_data_t.txRemainBufferNum++;
    return;
  }

  uart_data_t.txDmaState = UART_TX_BUSY;
  if (HAL_DMA_Start_IT(&hdma_usart2_tx, (uint32_t)s_uart2TxDmaBuffer[index],
                       (uint32_t)&USART2->DATAR, length)
      != HAL_OK)
  {
    uart_data_t.txDmaState = UART_TX_IDLE;
    g_uartTxStartFailCount++;
  }
}

/**
  * @brief  Complete one queued USART2 transmission from the DMA callback.
  * @param  hdma: DMA handle.
  * @retval None
  */
void BSP_Uart_DmaTxCompleteCallback(DMA_HandleTypeDef *hdma)
{
  if ((hdma->Instance == UART_TX_DMA_CHANNEL)
      && (uart_data_t.txDmaState == UART_TX_BUSY))
  {
    g_uartTxDmaDoneBytes += s_uart2TxLength[uart_data_t.txRead];
    g_uartTxDmaDoneCount++;
    uart_data_t.txRead = (uint8_t)((uart_data_t.txRead + 1U) % UART_TX_BUF_NUM);
    uart_data_t.txRemainBufferNum++;
    uart_data_t.txDmaState = UART_TX_IDLE;
    BSP_Uart_TxToUartLocked();
  }
}
