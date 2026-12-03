/**
  ******************************************************************************
  * @file    app_uart.h
  * @brief   USART3 DMA bridge between the serial port and IoCHub.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef APP_UART_H
#define APP_UART_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

#include "main.h"
#include "lwrb.h"

/* Exported types ------------------------------------------------------------*/
typedef struct
{
  uint8_t status;                /*!< 1 while a DMA transmission is pending  */
  lwrb_t *tx_fifo;               /*!< Optional transmit ring buffer          */
  lwrb_t *rx_fifo;               /*!< Receive ring buffer                    */
  uint8_t *dmarx_buf;            /*!< DMA receive buffer                     */
  uint16_t dmarx_buf_size;       /*!< DMA receive buffer size                */
  uint8_t *dmatx_buf;            /*!< DMA transmit buffer                    */
  uint16_t dmatx_buf_size;       /*!< DMA transmit buffer size               */
  uint16_t last_dmarx_size;      /*!< Last reported DMA receive position     */
} uart_device_t;

/* Exported constants --------------------------------------------------------*/
#define COMNUM                        1U
#define DEV_UART3                     0U

#define DEFAULT_BAUDRATE_3            921600U

#define UART_TX_BUF_SIZE              (8U * 1024U)
#define UART_RX_BUF_SIZE              (8U * 1024U)
#define UART_DMA_RX_BUF_SIZE          2048U
#define UART_DMA_TX_BUF_SIZE          2048U

#define UART3_CFG_EN                  1U

/* Exported variables --------------------------------------------------------*/
extern UART_HandleTypeDef huart3;
extern DMA_HandleTypeDef hdma_usart3_tx;
extern DMA_HandleTypeDef hdma_usart3_rx;

/* Exported functions --------------------------------------------------------*/
void uart3_init(uint32_t baudrate);
void uart3_dmatx_config(uint8_t *mem_addr, uint32_t mem_size);
void uart3_dmatx_send(uint8_t *mem_addr, uint32_t mem_size);
void uart3_dmarx_config(uint8_t *mem_addr, uint32_t mem_size);
uint16_t uart_get_dmarx_buf_remain_size(uint8_t uart_id);
void uart_dmarx_idle_isr(uint8_t uart_id);

#ifdef __cplusplus
}
#endif

#endif /* APP_UART_H */
