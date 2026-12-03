/**
  ******************************************************************************
  * @file    main.c
  * @brief   WCHNET UDP server example for the CH32V407 dual Ethernet ports.
  ******************************************************************************
  * @attention
  *
  * Both ports listen on UDP port 1000 for IPv4 and IPv6 datagrams and send
  * every received payload back to its sender.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>

#include "eth_driver.h"
#include "CH390.h"
#include "wchnet.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define NET_PORT_0                   0U
#define NET_PORT_1                   1U
#define NET_PORT_COUNT               2U
#define UDP_RECE_BUF_LEN             1472U
#define UDP_SERVER_PORT              1000U

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
#define HTONL(x) ((((x) & 0x000000FFUL) << 24) | \
                  (((x) & 0x0000FF00UL) << 8) | \
                  (((x) & 0x00FF0000UL) >> 8) | \
                  (((x) & 0xFF000000UL) >> 24))
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ETH_HandleTypeDef heth;
TIM_HandleTypeDef htim2;
UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
static uint8_t g_macAddr[NET_PORT_COUNT][6];
static uint8_t g_ipAddr[NET_PORT_COUNT][4] = {{192U, 168U, 1U, 10U}, {192U, 168U, 2U, 20U}};
static uint8_t g_gwIpAddr[NET_PORT_COUNT][4] = {{192U, 168U, 1U, 1U}, {192U, 168U, 2U, 1U}};
static uint8_t g_ipMask[NET_PORT_COUNT][4] = {{255U, 255U, 255U, 0U}, {255U, 255U, 255U, 0U}};
static uint8_t g_socketRecvBuf[WCHNET_MAX_SOCKET_NUM][RECE_BUF_LEN];
static uint8_t g_socketId[NET_PORT_COUNT];
static uint8_t g_socketBufIndex;
static struct _WCH_IPv6_Addr g_ipv6Addr[NET_PORT_COUNT];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_ETH_Init(void);
static void MX_TIM2_Init(void);
/* USER CODE BEGIN PFP */
static void App_NetInit(void);
static void App_NetMainTask(void);
void WCHNET_UdpServerRecv(struct _SOCK_INF *socinf, uint32_t *ipaddr, uint8_t ipVersion,
                          uint16_t port, uint8_t *buf, uint32_t len);
static void App_HandleGlobalInt(void);
static void App_HandleSocketInterrupt(uint8_t socketId, uint8_t intStat);
static void App_CreateUdpSocket(uint8_t port);
static void App_CreateUdpSocketIpv6(uint8_t port, uint8_t addrIndex);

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
  * @brief  Print a six-byte MAC address.
  * @param  port: network port index.
  * @param  macAddr: pointer to the six bytes.
  * @retval None
  */
static void App_PrintMacAddress(uint8_t port, const uint8_t *macAddr)
{
  uint8_t i;

  (void)printf("mac%u addr:", (unsigned int)port);
  for (i = 0U; i < 6U; i++)
  {
    (void)printf("%02x ", (unsigned int)macAddr[i]);
  }
  (void)printf("\r\n");
}

/**
  * @brief  UDP server receive callback. Echo the datagram to its sender.
  * @param  socinf: socket information.
  * @param  ipaddr: source address words.
  * @param  ipVersion: IP_V4 or IP_V6.
  * @param  port: source UDP port.
  * @param  buf: received payload.
  * @param  len: received payload length.
  * @retval None
  */
void WCHNET_UdpServerRecv(struct _SOCK_INF *socinf, uint32_t *ipaddr, uint8_t ipVersion,
                          uint16_t port, uint8_t *buf, uint32_t len)
{
  uint32_t ipv4Addr[1];
  uint32_t ipv6Addr[4];
  uint8_t i;

  if (ipVersion == IP_V4)
  {
    ipv4Addr[0] = *ipaddr;
    (void)printf("Remote IP = ");
    for (i = 0U; i < 4U; i++)
    {
      (void)printf("%u ", (unsigned int)((ipv4Addr[0] >> (8U * i)) & 0xFFU));
    }
    (void)printf("srcport = %u len = %lu socketid = %u\r\n", (unsigned int)port,
                 (unsigned long)len, (unsigned int)socinf->SockIndex);

    (void)WCHNET_SocketUdpSendTo(socinf->SockIndex, buf, &len, ipv4Addr, IP_V4, port,
                                 socinf->netindex);
  }
  else if (ipVersion == IP_V6)
  {
    for (i = 0U; i < 4U; i++)
    {
      ipv6Addr[i] = ((ipaddr[i] & 0xFF000000U) >> 24) | ((ipaddr[i] & 0x00FF0000U) >> 8) |
                    ((ipaddr[i] & 0x0000FF00U) << 8) | ((ipaddr[i] & 0x000000FFU) << 24);
    }
    (void)printf("Remote IP = %lx %lx %lx %lx\r\n", (unsigned long)ipv6Addr[0],
                 (unsigned long)ipv6Addr[1], (unsigned long)ipv6Addr[2],
                 (unsigned long)ipv6Addr[3]);
    (void)printf("srcport = %u len = %lu socketid = %u\r\n", (unsigned int)port,
                 (unsigned long)len, (unsigned int)socinf->SockIndex);

    (void)WCHNET_SocketUdpSendTo(socinf->SockIndex, buf, &len, ipv6Addr, IP_V6, port,
                                 socinf->netindex);
  }
  else
  {
    return;
  }
}

/**
  * @brief  Create the UDP server socket on one port (IPv4).
  * @param  port: network port index.
  * @retval None
  */
static void App_CreateUdpSocket(uint8_t port)
{
  SOCK_INF socketInfo;
  uint8_t status;

  (void)memset(&socketInfo, 0, sizeof(socketInfo));
  socketInfo.SourPort = UDP_SERVER_PORT;
  socketInfo.ProtoType = PROTO_TYPE_UDP;
  socketInfo.RecvStartPoint = (uint32_t)g_socketRecvBuf[g_socketBufIndex];
  socketInfo.RecvBufLen = RECE_BUF_LEN;
  socketInfo.netindex = port;
  socketInfo.AppCallBack = WCHNET_UdpServerRecv;
  socketInfo.IPVersion = IP_V4;

  status = WCHNET_SocketCreat(&g_socketId[port], &socketInfo);
  g_socketBufIndex = (uint8_t)((g_socketBufIndex + 1U) % WCHNET_MAX_SOCKET_NUM);
  App_StopIfError(status);
  if (status != WCHNET_ERR_SUCCESS)
  {
    return;
  }

  (void)printf("WCHNET_SocketCreat %u, port %u\r\n", (unsigned int)g_socketId[port],
               (unsigned int)port);
}

/**
  * @brief  Create the UDP server socket on one port (IPv6).
  * @param  port: network port index.
  * @param  addrIndex: source IPv6 address index.
  * @retval None
  */
static void App_CreateUdpSocketIpv6(uint8_t port, uint8_t addrIndex)
{
  SOCK_INF socketInfo;
  uint8_t status;

  (void)memset(&socketInfo, 0, sizeof(socketInfo));
  socketInfo.SourPort = UDP_SERVER_PORT;
  socketInfo.ProtoType = PROTO_TYPE_UDP;
  socketInfo.RecvStartPoint = (uint32_t)g_socketRecvBuf[g_socketBufIndex];
  socketInfo.RecvBufLen = RECE_BUF_LEN;
  socketInfo.netindex = port;
  socketInfo.AppCallBack = WCHNET_UdpServerRecv;
  socketInfo.IPVersion = IP_V6;
  socketInfo.IPv6SrcAddrIndex = addrIndex;

  status = WCHNET_SocketCreat(&g_socketId[port], &socketInfo);
  g_socketBufIndex = (uint8_t)((g_socketBufIndex + 1U) % WCHNET_MAX_SOCKET_NUM);
  App_StopIfError(status);
  if (status != WCHNET_ERR_SUCCESS)
  {
    return;
  }

  (void)printf("WCHNET_SocketCreat %u, port %u\r\n", (unsigned int)g_socketId[port],
               (unsigned int)port);
}

/**
  * @brief  Report a socket event.
  * @param  socketId: socket identifier.
  * @param  intStat: socket event flags.
  * @retval None
  */
static void App_HandleSocketInterrupt(uint8_t socketId, uint8_t intStat)
{
  if ((intStat & SINT_STAT_RECV) != 0U)
  {
    (void)printf("UDP socket %u received data\r\n", (unsigned int)socketId);
  }

  if ((intStat & SINT_STAT_CONNECT) != 0U)
  {
    (void)printf("UDP socket %u ready\r\n", (unsigned int)socketId);
  }

  if ((intStat & SINT_STAT_DISCONNECT) != 0U)
  {
    (void)printf("UDP socket %u disconnected\r\n", (unsigned int)socketId);
  }

  if ((intStat & SINT_STAT_TIM_OUT) != 0U)
  {
    (void)printf("UDP socket %u timed out\r\n", (unsigned int)socketId);
  }
}

/**
  * @brief  Print the stack version and initialise both network ports.
  * @retval None
  */
static void App_NetInit(void)
{
  uint8_t status;

  (void)printf("net version:%x\r\n", (unsigned int)WCHNET_GetVer());
  if (WCHNET_LIB_VER != WCHNET_GetVer())
  {
    (void)printf("version error.\r\n");
  }

  WCHNET_GetMacAddr(g_macAddr[NET_PORT_0]);
  App_PrintMacAddress(NET_PORT_0, g_macAddr[NET_PORT_0]);

  CH390TaskInit(g_macAddr[NET_PORT_1]);
  App_PrintMacAddress(NET_PORT_1, g_macAddr[NET_PORT_1]);

  status = ETH_LibInit(&heth, g_ipAddr, g_gwIpAddr, g_ipMask, g_macAddr);
  App_StopIfError(status);
  if (status != WCHNET_ERR_SUCCESS)
  {
    (void)printf("WCHNET_LibInit failed, halted\r\n");
    Error_Handler();
  }
  (void)printf("WCHNET_LibInit Success\r\n");
}

/**
  * @brief  Run the stack main task and dispatch the global events of both ports.
  * @retval None
  */
static void App_NetMainTask(void)
{
  WCHNET_MainTask();

  if ((WCHNET_QueryGlobalInt(NET_PORT_0) != 0U) || (WCHNET_QueryGlobalInt(NET_PORT_1) != 0U))
  {
    App_HandleGlobalInt();
  }

  CH390Task();
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* MCU Configuration--------------------------------------------------------*/
  HAL_Init();
  SystemClock_Config();

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART1_UART_Init();
  MX_TIM2_Init();
  MX_ETH_Init();

  /* USER CODE BEGIN 2 */
  (void)printf("UDPServer Test\r\n");
  (void)printf("SystemClk:%lu\r\n", (unsigned long)SystemCoreClock);
  (void)printf("ChipID:%08lx\r\n", (unsigned long)HAL_GetDEVID());
  App_NetInit();

  g_ipv6Addr[0].IPv6Addr[0] = 0xFE800000U;
  g_ipv6Addr[0].IPv6Addr[2] = 0x3A3B26FFU;
  g_ipv6Addr[0].IPv6Addr[3] = 0xFE3E6DE1U;
  g_ipv6Addr[1].IPv6Addr[0] = 0xFE800000U;
  g_ipv6Addr[1].IPv6Addr[2] = 0x3A3B26FFU;
  g_ipv6Addr[1].IPv6Addr[3] = 0xFE3E6DE3U;

  App_StopIfError(WCHNET_AddIPV6Addr(&g_ipv6Addr[NET_PORT_0], NET_PORT_0));
  App_StopIfError(WCHNET_AddIPV6Addr(&g_ipv6Addr[NET_PORT_1], NET_PORT_1));

  App_CreateUdpSocket(NET_PORT_0);
  App_CreateUdpSocketIpv6(NET_PORT_0, g_ipv6Addr[NET_PORT_0].index);
  App_CreateUdpSocket(NET_PORT_1);
  App_CreateUdpSocketIpv6(NET_PORT_1, g_ipv6Addr[NET_PORT_1].index);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  for (;;)
  {
    App_NetMainTask();
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief  System Clock Configuration.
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
  * @brief  USART1 Initialization Function.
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
  * @brief  TIM2 Initialization Function. The update event is the WCHNET tick.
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
  * @brief  GPIO Initialization Function.
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
}

/* USER CODE BEGIN 4 */
/**
  * @brief  Dispatch the global events reported by both network ports.
  * @retval None
  */
static void App_HandleGlobalInt(void)
{
  uint8_t intStat;
  uint8_t socketInt;
  uint8_t phyStatus;
  uint8_t port;
  uint8_t i;

  for (port = 0U; port < NET_PORT_COUNT; port++)
  {
    intStat = WCHNET_GetGlobalInt(port);

    if ((intStat & GINT_STAT_UNREACH) != 0U)
    {
      (void)printf("GINT_STAT_UNREACH, port %u\r\n", (unsigned int)port);
    }

    if ((intStat & GINT_STAT_IP_CONFLI) != 0U)
    {
      (void)printf("GINT_STAT_IP_CONFLI, port %u\r\n", (unsigned int)port);
    }

    if ((intStat & GINT_STAT_PHY_CHANGE) != 0U)
    {
      phyStatus = WCHNET_GetPHYStatus(port);
      if ((phyStatus & PHY_LINK_SUCCESS) != 0U)
      {
        (void)printf("PHY Link Success, port %u\r\n", (unsigned int)port);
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
}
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
