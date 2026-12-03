/**
  ******************************************************************************
  * @file    main.c
  * @brief   MAC RAW example: transmit an ARP request and report received frames.
  ******************************************************************************
  *
  * @note
  * The example uses the HAL ETH driver in ring mode. Received frames are
  * released by ETH_DriverPoll(); the callback only prints their length and
  * first byte, so the DMA buffer can be returned immediately.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
#include <stdio.h>
#include <string.h>

#include "../ETH_Driver/eth_driver.h"

/* Private define ------------------------------------------------------------*/
#define APP_ARP_FRAME_LENGTH       64U
#define APP_TX_PERIOD_MS           100U
#define APP_STATUS_REPORT_COUNT    100U
#define APP_ARP_OFFSET_SOURCE_MAC  6U
#define APP_ARP_OFFSET_SENDER_MAC  22U

/* Private variables ---------------------------------------------------------*/
ETH_HandleTypeDef heth;
UART_HandleTypeDef huart1;

static uint8_t g_macAddr[6];
static uint8_t g_arpFrame[APP_ARP_FRAME_LENGTH] =
{
  0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU,   /* Destination: broadcast       */
  0x84U, 0xC2U, 0xE4U, 0x01U, 0x02U, 0x03U,   /* Source: replaced at runtime  */
  0x08U, 0x06U,                               /* EtherType: ARP               */
  0x00U, 0x01U,                               /* Hardware type: Ethernet      */
  0x08U, 0x00U,                               /* Protocol type: IPv4          */
  0x06U, 0x04U,                               /* Hardware/protocol length     */
  0x00U, 0x01U,                               /* Opcode: request              */
  0x84U, 0xC2U, 0xE4U, 0x01U, 0x02U, 0x03U,   /* Sender MAC: replaced         */
  0xC0U, 0xA8U, 0x01U, 0x0FU,                 /* Sender IP: 192.168.1.15      */
  0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,   /* Target MAC: unknown          */
  0xC0U, 0xA8U, 0x01U, 0x64U,                 /* Target IP: 192.168.1.100     */
  0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,   /* Padding to a 64-byte frame   */
  0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,
  0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,
  0x00U, 0x00U, 0x00U, 0x00U
};

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_ETH_Init(void);
static void App_PrintMacAddress(const uint8_t *macAddr);
static void App_HandleRxFrame(const uint8_t *frame, uint16_t length);

/**
  * @brief  Retarget printf() to USART1.
  * @param  ch: character to send.
  * @retval The character sent.
  */
int __io_putchar(int ch)
{
  (void)HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1U, HAL_MAX_DELAY);
  return ch;
}

/**
  * @brief  Print a six-byte MAC address.
  * @param  macAddr: address to print.
  * @retval None
  */
static void App_PrintMacAddress(const uint8_t *macAddr)
{
  uint8_t i;

  (void)printf("mac addr:");
  for (i = 0U; i < 6U; i++)
  {
    (void)printf("%02x ", (unsigned int)macAddr[i]);
  }
  (void)printf("\r\n");
}

/**
  * @brief  Report a frame received by the raw driver.
  * @param  frame: frame bytes.
  * @param  length: frame length.
  * @retval None
  */
static void App_HandleRxFrame(const uint8_t *frame, uint16_t length)
{
  if ((frame == NULL) || (length == 0U))
  {
    return;
  }

  (void)printf("rec data:%u bytes, first:0x%02x\r\n",
               (unsigned int)length, (unsigned int)frame[0]);
}

/**
  * @brief  Application entry point.
  * @retval int
  */
int main(void)
{
  uint32_t lastTxTick;
  uint32_t packetCount = 0U;

  HAL_Init();
  SystemClock_Config();

  MX_GPIO_Init();
  MX_USART1_UART_Init();
  MX_ETH_Init();

  (void)printf("\r\nMAC RAW\r\n");
  (void)printf("SystemClk:%lu\r\n", (unsigned long)SystemCoreClock);
  (void)printf("ChipID:%08lx\r\n", (unsigned long)HAL_GetDEVID());

  ETH_DriverGetMacAddress(g_macAddr);
  App_PrintMacAddress(g_macAddr);

  (void)memcpy(&g_arpFrame[APP_ARP_OFFSET_SOURCE_MAC], g_macAddr, 6U);
  (void)memcpy(&g_arpFrame[APP_ARP_OFFSET_SENDER_MAC], g_macAddr, 6U);

  ETH_DriverSetRxCallback(App_HandleRxFrame);
  ETH_DriverInit(&heth, g_macAddr);
  lastTxTick = HAL_GetTick();

  while (1)
  {
    ETH_DriverPoll(&heth);

    if ((ETH_DriverIsLinkUp() != 0U) &&
        ((HAL_GetTick() - lastTxTick) >= APP_TX_PERIOD_MS))
    {
      lastTxTick = HAL_GetTick();
      if (ETH_DriverTransmit(&heth, g_arpFrame, APP_ARP_FRAME_LENGTH) == ETH_DRIVER_SUCCESS)
      {
        packetCount++;
        if ((packetCount % APP_STATUS_REPORT_COUNT) == 0U)
        {
          (void)printf("PktCnt:%lu\r\n", (unsigned long)packetCount);
        }
      }
    }
  }
}

/**
  * @brief  Configure the system clock and the Ethernet PLL.
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef oscInit = {0};
  RCC_ClkInitTypeDef clkInit = {0};

  /* HSE 25 MHz x 16 = 400 MHz SYSCLK, AHB / 2 = 200 MHz HCLK. */
  oscInit.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  oscInit.HSEState = RCC_HSE_ON;
  oscInit.ETHPLLState = RCC_ETHPLL_ON;
  oscInit.PLL.PLLState = RCC_PLL_ON;
  oscInit.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  oscInit.PLL.PLLMUL = RCC_PLLMUL_16;
  oscInit.SYSPLL.SYSPLLState = RCC_SYSPLL_ON;
  oscInit.SYSPLL.SYSPLLSource = RCC_SYSPLLSOURCE_PLL_DIVMUL;
  oscInit.SYSPLL.SYSPLLDIV = RCC_SYSPLLDIV_NONE;

  if (HAL_RCC_OscConfig(&oscInit) != HAL_OK)
  {
    Error_Handler();
  }

  clkInit.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                      RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  clkInit.SYSCLKSource = RCC_SYSCLKSOURCE_SYSPLLCLK;
  clkInit.AHBCLKDivider = RCC_SYSCLK_DIV2;
  clkInit.APB1CLKDivider = RCC_HCLK_DIV1;
  clkInit.APB2CLKDivider = RCC_HCLK_DIV1;

  /* FLASH_LATENCY_1 selects SCKMODE Div2, matching the 200 MHz HCLK. */
  if (HAL_RCC_ClockConfig(&clkInit, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief  Initialize USART1.
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200U;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;

  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief  Prepare the Ethernet handle for ETH_DriverInit().
  * @retval None
  */
static void MX_ETH_Init(void)
{
  __HAL_ETH_RESET_HANDLE_STATE(&heth);
  heth.Instance = ETHERNET_DMA;
}

/**
  * @brief  Initialize the GPIO clocks used by the example.
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  __HAL_RCC_GPIOA_CLK_ENABLE();
}

/**
  * @brief  Execute in case of application error.
  * @retval None
  */
void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}
