/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Ethernet-to-UART bridge for the WCHNET library.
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
/*
 * @note
 * USART2 uses DMA1 channel 6 for reception and channel 7 for transmission.
 * The serial port runs at 1 Mbit/s (see bsp_uart.h); PA2 is TX and PA3 is RX.
 */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>

#include "eth_driver.h"
#include "wchnet.h"
#include "bsp_uart.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define TCP_SERVER_PORT              1000U
#define TCP_CLIENT_PORT              1000U
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ETH_HandleTypeDef heth;
TIM_HandleTypeDef htim2;
UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
static uint8_t g_macAddr[6];
static uint8_t g_ipAddr[4] = {192, 168, 1, 10};
static uint8_t g_gwIpAddr[4] = {192, 168, 1, 1};
static uint8_t g_ipMask[4] = {255U, 255U, 255U, 0U};
static uint8_t g_desIpAddr[4] = {192, 168, 1, 100};
static uint8_t g_socketId;
static uint8_t g_socketRecvBuf[RECE_BUF_LEN];
static uint8_t g_ethToUartStage[ETH_RECEIVE_SIZE];
static uint8_t g_tcpConnected;
static uint32_t g_ethRxDropCount;
volatile uint32_t g_ethRxBytes;
volatile uint32_t g_ethBackpressureCount;
static uint16_t g_localPort = TCP_CLIENT_PORT;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_ETH_Init(void);
static void MX_TIM2_Init(void);
/* USER CODE BEGIN PFP */
static void App_PrintMacAddress(const uint8_t *macAddr);
static void App_StopIfError(uint8_t error);
static void App_CreateTcpSocket(void);
static uint8_t App_EthernetReceive(uint8_t socketId);
static void App_HandleSocketInterrupt(uint8_t socketId, uint8_t intStat);
static void App_HandleGlobalInterrupt(void);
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
  (void)HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1U, HAL_MAX_DELAY);
  return ch;
}

/**
  * @brief  Print the six bytes of a MAC address on one line.
  * @param  macAddr: pointer to the six bytes.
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
  * @brief  Report a WCHNET error code.
  * @param  error: WCHNET error code.
  * @retval None
  */
static void App_StopIfError(uint8_t error)
{
  if (error != WCHNET_ERR_SUCCESS)
  {
    (void)printf("Error: %02X\r\n", (unsigned int)error);
  }
}

/**
  * @brief  Create the TCP client socket connected to the configured peer.
  * @retval None
  */
static void App_CreateTcpSocket(void)
{
  SOCK_INF socketInfo;
  uint8_t status;

  (void)memset(&socketInfo, 0, sizeof(socketInfo));
  (void)memcpy(socketInfo.IPAddr, g_desIpAddr, 4U);
  socketInfo.DesPort = TCP_SERVER_PORT;
  socketInfo.SourPort = g_localPort++;
  socketInfo.ProtoType = PROTO_TYPE_TCP;
  socketInfo.RecvBufLen = RECE_BUF_LEN;

  status = WCHNET_SocketCreat(&g_socketId, &socketInfo);
  App_StopIfError(status);
  if (status != WCHNET_ERR_SUCCESS)
  {
    return;
  }

  (void)printf("WCHNET_SocketCreat %u\r\n", (unsigned int)g_socketId);
  status = WCHNET_SocketConnect(g_socketId);
  App_StopIfError(status);
}

/**
  * @brief  Move one Ethernet frame into the UART transmit ring.
  * @param  socketId: socket identifier.
  * @retval 1 if one frame was queued, 0 if the UART ring is full or the stack
  *         has no data.  Data is deliberately left in the socket when the ring
  *         is full so that WCHNET applies TCP backpressure instead of losing it.
  */
static uint8_t App_EthernetReceive(uint8_t socketId)
{
  uint32_t length;
  uint8_t status;
  uint8_t writeIndex;

  if (BSP_Uart_TxAvailable() == 0U)
  {
    g_ethBackpressureCount++;
    return 0U;
  }

  length = WCHNET_SocketRecvLen(socketId, NULL);
  if (length == 0U)
  {
    return 0U;
  }
  if (length > ETH_RECEIVE_SIZE)
  {
    length = ETH_RECEIVE_SIZE;
  }

  status = WCHNET_SocketRecv(socketId, g_ethToUartStage, &length);
  if ((status != WCHNET_ERR_SUCCESS) || (length == 0U))
  {
    if (status != WCHNET_ERR_SUCCESS)
    {
      g_ethRxDropCount++;
    }
    return 0U;
  }

  __disable_irq();
  writeIndex = uart_data_t.txWrite;
  (void)memcpy(uart_data_t.txBuffer[writeIndex], g_ethToUartStage, length);
  uart_data_t.txDataLength[writeIndex] = (uint16_t)length;
  uart_data_t.txWrite = (uint8_t)((writeIndex + 1U) % UART_TX_BUF_NUM);
  uart_data_t.txRemainBufferNum--;
  g_ethRxBytes += length;
  g_uartTxQueuedBytes += length;
  __enable_irq();

  BSP_Uart_TxToUart();
  return 1U;
}

/**
  * @brief  Dispatch one socket event.
  * @param  socketId: socket identifier.
  * @param  intStat: socket event flags.
  * @retval None
  */
static void App_HandleSocketInterrupt(uint8_t socketId, uint8_t intStat)
{
  if ((intStat & SINT_STAT_RECV) != 0U)
  {
    (void)App_EthernetReceive(socketId);
  }

  if ((intStat & SINT_STAT_CONNECT) != 0U)
  {
    BSP_Uart_ResetTx();
    g_tcpConnected = 1U;
    (void)WCHNET_ModifyRecvBuf(socketId, (uint32_t)g_socketRecvBuf, RECE_BUF_LEN);
    (void)printf("TCP Connect Success\r\n");
  }

  if ((intStat & SINT_STAT_DISCONNECT) != 0U)
  {
    g_tcpConnected = 0U;
    BSP_Uart_ResetTx();
    (void)printf("TCP Disconnect, rx_drop=%lu\r\n",
                 (unsigned long)g_ethRxDropCount);
    App_CreateTcpSocket();
  }

  if ((intStat & SINT_STAT_TIM_OUT) != 0U)
  {
    g_tcpConnected = 0U;
    BSP_Uart_ResetTx();
    (void)printf("TCP Timeout\r\n");
    App_CreateTcpSocket();
  }
}

/**
  * @brief  Dispatch the global events reported by the stack.
  * @retval None
  */
static void App_HandleGlobalInterrupt(void)
{
  uint8_t intStat;
  uint8_t socketInt;
  uint8_t phyStatus;
  uint8_t i;

  intStat = WCHNET_GetGlobalInt();

  if ((intStat & GINT_STAT_UNREACH) != 0U)
  {
    (void)printf("GINT_STAT_UNREACH\r\n");
  }

  if ((intStat & GINT_STAT_IP_CONFLI) != 0U)
  {
    (void)printf("GINT_STAT_IP_CONFLI\r\n");
  }

  if ((intStat & GINT_STAT_PHY_CHANGE) != 0U)
  {
    phyStatus = WCHNET_GetPHYStatus();
    if ((phyStatus & PHY_LINK_SUCCESS) != 0U)
    {
      (void)printf("PHY Link Success\r\n");
    }
  }

  if ((intStat & GINT_STAT_SOCKET) != 0U)
  {
    for (i = 0U; i < WCHNET_MAX_SOCKET_NUM; i++)
    {
      socketInt = WCHNET_GetSocketInt(i);
      if (socketInt != 0U)
      {
        App_HandleSocketInterrupt(i, socketInt);
      }
    }
  }
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  uint8_t status;

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  MX_GPIO_Init();
  MX_USART1_UART_Init();
  MX_TIM2_Init();
  MX_ETH_Init();

  /* USER CODE BEGIN 2 */
  (void)printf("ETH_UART\r\n");
  (void)printf("SystemClk:%lu\r\n", (unsigned long)SystemCoreClock);
  (void)printf("ChipID:%08lx\r\n", (unsigned long)HAL_GetDEVID());
  (void)printf("net version:%x\r\n", (unsigned int)WCHNET_GetVer());
  if (WCHNET_LIB_VER != WCHNET_GetVer())
  {
    (void)printf("version error.\r\n");
  }

  WCHNET_GetMacAddr(g_macAddr);
  App_PrintMacAddress(g_macAddr);
  BSP_Uart_Init(BSP_UART_BAUD_RATE);

  status = ETH_LibInit(&heth, g_ipAddr, g_gwIpAddr, g_ipMask, g_macAddr);
  App_StopIfError(status);
  if (status != WCHNET_ERR_SUCCESS)
  {
    (void)printf("WCHNET_LibInit failed, halted\r\n");
    Error_Handler();
  }
  (void)printf("WCHNET_LibInit Success\r\n");

  App_CreateTcpSocket();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    WCHNET_MainTask();

    if (WCHNET_QueryGlobalInt() != 0U)
    {
      App_HandleGlobalInterrupt();
    }

    if (g_tcpConnected != 0U)
    {
      BSP_Uart_TxToUart();
      while ((BSP_Uart_TxAvailable() > 0U) &&
             (WCHNET_SocketRecvLen(g_socketId, NULL) > 0U))
      {
        if (App_EthernetReceive(g_socketId) == 0U)
        {
          break;
        }
      }
      BSP_Uart_RxToEthernet(g_socketId);
    }

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief  System Clock Configuration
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
  * @brief USART1 Initialization Function
  * @param None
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
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{
  TIM_ClockConfigTypeDef clockConfig = {0};
  TIM_MasterConfigTypeDef masterConfig = {0};

  htim2.Instance = TIM2;
  htim2.Init.Prescaler = (WCHNETTIMERPERIOD * 1000U) - 1U;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = ETH_TIMER_TICKS_PER_PERIOD;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }

  clockConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &clockConfig) != HAL_OK)
  {
    Error_Handler();
  }

  masterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  masterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &masterConfig) != HAL_OK)
  {
    Error_Handler();
  }

  if (HAL_TIM_Base_Start_IT(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief  Prepare the Ethernet handle; HAL_ETH_Init() runs in ETH_AppInit().
  * @retval None
  */
static void MX_ETH_Init(void)
{
  heth.Instance = ETHERNET_DMA;
  heth.Init.DescMode = ETH_DESC_MODE_CHAIN;
  heth.Init.RxBuffLen = ETH_RX_BUF_SZE;
  heth.Init.RxDesc = NULL;
  heth.Init.TxDesc = NULL;
  heth.Init.MACAddr[0] = MAC_ADDR0;
  heth.Init.MACAddr[1] = MAC_ADDR1;
  heth.Init.MACAddr[2] = MAC_ADDR2;
  heth.Init.MACAddr[3] = MAC_ADDR3;
  heth.Init.MACAddr[4] = MAC_ADDR4;
  heth.Init.MACAddr[5] = MAC_ADDR5;
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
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
  (void)file;
  (void)line;
}
#endif /* USE_FULL_ASSERT */

