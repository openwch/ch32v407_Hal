/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : bsp_uart.h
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __BSP_UART_H
#define __BSP_UART_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "wchnet.h"

/* Exported constants --------------------------------------------------------*/
#define BSP_UART_BAUD_RATE  1000000U
#define UART_RX_DMA_SIZE    RECE_BUF_LEN
#define ETH_RECEIVE_SIZE    RECE_BUF_LEN
#define UART_TX_BUF_NUM     3U

  /* Exported types ------------------------------------------------------------*/
  typedef enum
  {
    UART_TX_IDLE = 0U,
    UART_TX_BUSY = 1U
  } UartTxDmaStateTypeDef;

  typedef struct
  {
    uint8_t (*txBuffer)[ETH_RECEIVE_SIZE];
    uint8_t *rxBuffer;
    uint16_t *txDataLength;
    uint16_t rxDataLength;
    uint32_t rxDmaWraps;
    uint32_t rxDmaTotal;
    uint32_t rxDmaConsumed;
    volatile uint8_t txRead;
    volatile uint8_t txWrite;
    volatile uint8_t txRemainBufferNum;
    volatile UartTxDmaStateTypeDef txDmaState;
  } UartDataTypeDef;

  /* Exported variables --------------------------------------------------------*/
  extern UartDataTypeDef uart_data_t;
  extern DMA_HandleTypeDef hdma_usart2_tx;
  extern DMA_HandleTypeDef hdma_usart2_rx;
  extern UART_HandleTypeDef huart2;
  extern volatile uint32_t g_uartTxQueuedBytes;
  extern volatile uint32_t g_uartTxDmaDoneBytes;
  extern volatile uint32_t g_uartTxDmaDoneCount;
  extern volatile uint32_t g_uartTxStartFailCount;

  /* Exported functions --------------------------------------------------------*/
  void BSP_Uart_Init(uint32_t baudrate);
  void BSP_Uart_Transmit(uint8_t *buffer, uint16_t length);
  uint8_t BSP_Uart_TxAvailable(void);
  void BSP_Uart_ResetTx(void);
  void BSP_Uart_RxToEthernet(uint8_t socketId);
  void BSP_Uart_TxToUart(void);
  void BSP_Uart_DmaTxCompleteCallback(DMA_HandleTypeDef *hdma);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_UART_H */
