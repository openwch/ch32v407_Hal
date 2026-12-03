/*
 * app_uart.c
 *
 * USART3 <-> IoCHub bridge. Reception uses HAL DMA in circular mode and
 * accounts for the newly written range on IDLE (and on the transfer-complete
 * wrap) without restarting the DMA. Transmission uses one HAL DMA transfer at
 * a time so that dmatx_buf stays valid until completion.
 */

/* Includes ------------------------------------------------------------------*/
#include <stdio.h>
#include <string.h>

#include "main.h"
#include "app_uart.h"
#include "app_iochub.h"

/* Private define ------------------------------------------------------------*/
#define UART3_INSTANCE USART3

/* Exported variables --------------------------------------------------------*/
DMA_HandleTypeDef hdma_usart3_tx;
DMA_HandleTypeDef hdma_usart3_rx;

/* Private variables ---------------------------------------------------------*/
extern uart_device_t s_uart_dev[COMNUM];

/* Private function prototypes -----------------------------------------------*/
static void App_DmaInit(void);
static void App_UartDmaRxAccount(uint8_t uart_id, uint8_t wrapped);

/* Private functions ---------------------------------------------------------*/
/**
 * @brief  Initialise DMA1 channel 2 (USART3 TX) and channel 3 (USART3 RX).
 * @retval None
 */
static void App_DmaInit(void)
{
  __HAL_RCC_DMA1_CLK_ENABLE();

  hdma_usart3_tx.Instance = DMA1_Channel2;
  hdma_usart3_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
  hdma_usart3_tx.Init.PeriphInc = DMA_PINC_DISABLE;
  hdma_usart3_tx.Init.MemInc = DMA_MINC_ENABLE;
  hdma_usart3_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
  hdma_usart3_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
  hdma_usart3_tx.Init.Mode = DMA_NORMAL;
  hdma_usart3_tx.Init.Priority = DMA_PRIORITY_VERY_HIGH;
  if (HAL_DMA_Init(&hdma_usart3_tx) != HAL_OK)
  {
    Error_Handler();
  }

  hdma_usart3_rx.Instance = DMA1_Channel3;
  hdma_usart3_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
  hdma_usart3_rx.Init.PeriphInc = DMA_PINC_DISABLE;
  hdma_usart3_rx.Init.MemInc = DMA_MINC_ENABLE;
  hdma_usart3_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
  hdma_usart3_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
  hdma_usart3_rx.Init.Mode = DMA_CIRCULAR;
  hdma_usart3_rx.Init.Priority = DMA_PRIORITY_VERY_HIGH;
  if (HAL_DMA_Init(&hdma_usart3_rx) != HAL_OK)
  {
    Error_Handler();
  }

  HAL_NVIC_SetPriority(DMA1_Channel2_IRQn, 2U, 0U);
  HAL_NVIC_EnableIRQ(DMA1_Channel2_IRQn);
  HAL_NVIC_SetPriority(DMA1_Channel3_IRQn, 2U, 0U);
  HAL_NVIC_EnableIRQ(DMA1_Channel3_IRQn);
}

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Initialise USART3 and its DMA channels.
 * @param  baudrate: USART3 baud rate in bit/s.
 * @retval None
 */
void uart3_init(uint32_t baudrate)
{
  huart3.Instance = UART3_INSTANCE;
  huart3.Init.BaudRate = baudrate;
  huart3.Init.WordLength = UART_WORDLENGTH_8B;
  huart3.Init.StopBits = UART_STOPBITS_1;
  huart3.Init.Parity = UART_PARITY_NONE;
  huart3.Init.Mode = UART_MODE_TX_RX;
  huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;

  if (HAL_UART_Init(&huart3) != HAL_OK)
  {
    Error_Handler();
  }

  App_DmaInit();
  __HAL_LINKDMA(&huart3, hdmatx, hdma_usart3_tx);
  __HAL_LINKDMA(&huart3, hdmarx, hdma_usart3_rx);
}

/**
 * @brief  Start a circular DMA reception on USART3.
 * @param  mem_addr: destination buffer.
 * @param  mem_size: buffer size in bytes.
 * @retval None
 */
void uart3_dmarx_config(uint8_t *mem_addr, uint32_t mem_size)
{
  if (HAL_UARTEx_ReceiveToIdle_DMA(&huart3, mem_addr, (uint16_t)mem_size) != HAL_OK)
  {
    Error_Handler();
  }
  __HAL_DMA_DISABLE_IT(&hdma_usart3_rx, DMA_IT_HT);
}

/**
 * @brief  Configure the USART3 TX DMA channel.
 * @param  mem_addr: source buffer.
 * @param  mem_size: buffer size in bytes.
 * @retval None
 */
void uart3_dmatx_config(uint8_t *mem_addr, uint32_t mem_size)
{
  (void)mem_addr;
  (void)mem_size;
  hdma_usart3_tx.Init.Mode = DMA_NORMAL;
  if (HAL_DMA_Init(&hdma_usart3_tx) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
 * @brief  Send a block through USART3 DMA.
 * @param  mem_addr: source buffer.
 * @param  mem_size: number of bytes.
 * @retval None
 */
void uart3_dmatx_send(uint8_t *mem_addr, uint32_t mem_size)
{
  if (HAL_UART_Transmit_DMA(&huart3, mem_addr, (uint16_t)mem_size) != HAL_OK)
  {
    s_uart_dev[DEV_UART3].status = 0U;
  }
}

/**
 * @brief  Remaining DMA receive count.
 * @param  uart_id: UART index.
 * @retval DMA counter value.
 */
uint16_t uart_get_dmarx_buf_remain_size(uint8_t uart_id)
{
  if (uart_id != DEV_UART3)
  {
    return 0U;
  }
  return (uint16_t)__HAL_DMA_GET_COUNTER(&hdma_usart3_rx);
}

/**
 * @brief  Push the newly received DMA bytes into the software ring buffer.
 * @param  uart_id: UART index.
 * @param  wrapped: non-zero when the circular DMA pointer wrapped to the
 *                  buffer start before this call.
 * @retval None
 */
static void App_UartDmaRxAccount(uint8_t uart_id, uint8_t wrapped)
{
  uart_device_t *dev = &s_uart_dev[uart_id];
  uint16_t pos;
  uint16_t last = dev->last_dmarx_size;
  lwrb_sz_t wsize = 0;

  /* On a transfer-complete event the DMA counter has already reloaded, so the
   * bytes between the previous position and the end of the buffer must be
   * flushed before looking at the new position. */
  if (wrapped != 0U)
  {
    if (last < dev->dmarx_buf_size)
    {
      (void)lwrb_write_ex(dev->rx_fifo, &dev->dmarx_buf[last],
                          (lwrb_sz_t)(dev->dmarx_buf_size - last), &wsize, 0U);
    }
    last = 0U;
  }

  pos = (uint16_t)(dev->dmarx_buf_size - uart_get_dmarx_buf_remain_size(uart_id));

  if (pos > last)
  {
    (void)lwrb_write_ex(dev->rx_fifo, &dev->dmarx_buf[last], (lwrb_sz_t)(pos - last), &wsize,
                        0U);
  }
  else if (pos < last)
  {
    /* Safety net for a wrap that was not reported as a TC event. */
    (void)lwrb_write_ex(dev->rx_fifo, &dev->dmarx_buf[last],
                        (lwrb_sz_t)(dev->dmarx_buf_size - last), &wsize, 0U);
    (void)lwrb_write_ex(dev->rx_fifo, dev->dmarx_buf, (lwrb_sz_t)pos, &wsize, 0U);
  }

  dev->last_dmarx_size = pos;
}

/**
 * @brief  Push the newly received DMA bytes into the software ring buffer.
 * @param  uart_id: UART index.
 * @retval None
 */
void uart_dmarx_idle_isr(uint8_t uart_id)
{
  App_UartDmaRxAccount(uart_id, 0U);
}

/**
 * @brief  HAL UART RX event callback (IDLE and transfer-complete).
 * @param  huart: UART handle.
 * @param  Size: unused; the DMA counter is used instead.
 * @retval None
 */
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
  (void)Size;

  if (huart->Instance != UART3_INSTANCE)
  {
    return;
  }

  /* In circular mode HAL keeps the DMA running, so it must not be restarted
   * here: a restart returns HAL_BUSY and stops the bridge. */
  App_UartDmaRxAccount(DEV_UART3, (huart->RxEventType == HAL_UART_RXEVENT_TC) ? 1U : 0U);
}

/**
 * @brief  HAL UART TX complete callback.
 * @param  huart: UART handle.
 * @retval None
 */
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart->Instance == UART3_INSTANCE)
  {
    s_uart_dev[DEV_UART3].status = 0U;
  }
}
