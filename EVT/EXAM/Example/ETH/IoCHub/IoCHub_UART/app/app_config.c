/*
 * app_config.c
 *
 * Ring buffers that connect the USART3 DMA path with the IoCHub session.
 */

/* Includes ------------------------------------------------------------------*/
#include <string.h>

#include "main.h"
#include "app_config.h"
#include "app_iochub.h"

/* Exported variables --------------------------------------------------------*/
lwrb_t pRbUartToIoCHub[COMNUM];
uart_device_t s_uart_dev[COMNUM] = {0};

/* Private variables ---------------------------------------------------------*/
static uint8_t s_uart_tx_buf[UART_TX_BUF_SIZE];
static uint8_t s_uart_rx_buf[COMNUM][UART_RX_BUF_SIZE];
static uint8_t s_uart_dmarx_buf[COMNUM][UART_DMA_RX_BUF_SIZE];
static uint8_t s_uart_dmatx_buf[COMNUM][UART_DMA_TX_BUF_SIZE];

/* Private function prototypes -----------------------------------------------*/
static void App_RingBufferInit(void);

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Initialise USART3 and the associated ring buffers.
 * @retval None
 */
void uart_Init(void)
{
  uart3_init(DEFAULT_BAUDRATE_3);
  App_RingBufferInit();
}

/**
 * @brief  Hand bytes received from IoCHub to the USART3 DMA transmitter.
 * @param  pdev: IoCHub session handle.
 * @param  com: UART index.
 * @retval None
 */
void IoCHubToComTransData(uint8_t pdev, uint8_t com)
{
  uint16_t len = s_uart_dev[com].dmatx_buf_size;

  if (s_uart_dev[com].status == 0x01U)
  {
    return;
  }

  if (WCHIOCHUB_DataRecv(pdev, s_uart_dev[com].dmatx_buf, &len) == 0U)
  {
    if (len != 0U)
    {
      s_uart_dev[com].status = 0x01U;
      uart3_dmatx_send(s_uart_dev[com].dmatx_buf, len);
    }
  }
}

/**
 * @brief  Forward bytes received on USART3 to the IoCHub session.
 * @param  pdev: IoCHub session handle.
 * @param  com: UART index.
 * @retval None
 */
void ComToIoCHubTransData(uint8_t pdev, uint8_t com)
{
  lwrb_t *prbuf = s_uart_dev[com].rx_fifo;
  uint16_t peeklen;
  uint8_t *buff = s_uart_tx_buf;

  peeklen = (uint16_t)lwrb_peek(prbuf, 0U, buff, UART_TX_BUF_SIZE);
  if (peeklen != 0U)
  {
    /* WCHIOCHUB_DataSend writes back the accepted length. */
    WCHIOCHUB_DataSend(pdev, buff, &peeklen);
    (void)lwrb_skip(prbuf, peeklen);
  }
}

/* Private functions ---------------------------------------------------------*/
/**
 * @brief  Initialise the software ring buffers and start DMA reception.
 * @retval None
 */
static void App_RingBufferInit(void)
{
  (void)lwrb_init(&pRbUartToIoCHub[0], s_uart_rx_buf[0], UART_RX_BUF_SIZE);
  pRbUartToIoCHub[0].lock_fn = NULL;
  pRbUartToIoCHub[0].unlock_fn = NULL;

  s_uart_dev[0].tx_fifo = NULL;
  s_uart_dev[0].rx_fifo = &pRbUartToIoCHub[0];
  s_uart_dev[0].dmarx_buf = s_uart_dmarx_buf[0];
  s_uart_dev[0].dmarx_buf_size = UART_DMA_RX_BUF_SIZE;
  s_uart_dev[0].dmatx_buf = s_uart_dmatx_buf[0];
  s_uart_dev[0].dmatx_buf_size = UART_DMA_TX_BUF_SIZE;

  uart3_dmarx_config(s_uart_dev[0].dmarx_buf, UART_DMA_RX_BUF_SIZE);
  uart3_dmatx_config(s_uart_dev[0].dmatx_buf, UART_DMA_TX_BUF_SIZE);
  s_uart_dev[0].status = 0U;
}
