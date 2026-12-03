/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Network configuration example for the WCHNET library.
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
 * A UDP server on port 50000 exchanges configuration commands with the host
 * tool in 1_Tool_Doc. The module configuration is kept in the last 4 KiB page
 * below the 512 KiB mark. Holding PB6 for five seconds reloads the defaults.
 */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>

#include "eth_driver.h"
#include "wchnet.h"
#include "ModuleConfig.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define CONFIG_BUTTON_PORT           GPIOB
#define CONFIG_BUTTON_PIN            GPIO_PIN_6
#define CONFIG_BUTTON_DELAY_MS       100U
#define CONFIG_BUTTON_HOLD_MS        5000U
#define HOST_BROADCAST_PORT          60000U
#define HOST_LOCAL_PORT              50000U
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ETH_HandleTypeDef heth;
TIM_HandleTypeDef htim2;
UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
__attribute__((aligned(4))) uint8_t Default_cfg[MODULE_CFG_LEN] =
{
  'W', 'C', 'H', 'N', 'E', 'T', 'M', 'O', 'D', 'U', 'L', 'E', 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
  NET_MODULE_TYPE_NONE,
  192U, 168U, 1U, 10U,
  255U, 255U, 255U, 0U,
  192U, 168U, 1U, 1U,
  1000U % 256U, 1000U / 256U,
  192U, 168U, 1U, 100U,
  1000U % 256U, 1000U / 256U,
  CHECK_CODE_1, CHECK_CODE_2
};

__attribute__((aligned(4))) uint8_t Configbuf[MODULE_CFG_LEN];
pMODULE_CFG_TypeDef CFG = (pMODULE_CFG_TypeDef)Configbuf;

uint8_t MACAddr[6];
uint8_t brocastIp[4] = {255U, 255U, 255U, 255U};
uint16_t brocastPort = HOST_BROADCAST_PORT;

static uint8_t g_ipAddr[4];
static uint8_t g_gwIpAddr[4];
static uint8_t g_ipMask[4];
static uint8_t g_socketId;
static uint8_t g_socketRecvBuf[WCHNET_MAX_SOCKET_NUM][RECE_BUF_LEN];
static uint8_t g_sockFlag;
static volatile uint8_t g_cfgResetPending;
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
static void App_LoadDefaultConfig(void);
static void App_UdpConfigReceive(struct _SOCK_INF *socinf, uint32_t ipaddr, uint16_t port,
                                 uint8_t *buf, uint32_t len);
static void App_UdpEchoReceive(struct _SOCK_INF *socinf, uint32_t ipaddr, uint16_t port,
                               uint8_t *buf, uint32_t len);
static void App_CreateCommunicationSocket(void);
static void App_CreateUdpSocket(void);
static void App_DataLoopback(uint8_t socketId);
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
  * @brief  Store the factory default configuration in flash.
  * @retval None
  */
static void App_LoadDefaultConfig(void)
{
  CFG_ERASE(PAGE_WRITE_START_ADDR, FLASH_SECTOR_SIZE);
  if (CFG_WRITE(PAGE_WRITE_START_ADDR, Default_cfg, MODULE_CFG_LEN) != HAL_OK)
  {
    (void)printf("write default cfg failed\r\n");
  }
}

/**
  * @brief  Process a command received by the configuration UDP socket.
  * @param  socinf: socket information.
  * @param  ipaddr: source IPv4 address.
  * @param  port: source port.
  * @param  buf: received datagram.
  * @param  len: datagram length.
  * @retval None
  */
static void App_UdpConfigReceive(struct _SOCK_INF *socinf, uint32_t ipaddr, uint16_t port,
                                 uint8_t *buf, uint32_t len)
{
  (void)ipaddr;
  (void)port;

  if (ParseConfigbuf(buf, len, (uint8_t)socinf->SockIndex) != 0U)
  {
    g_cfgResetPending = 1U;
  }
}

/**
  * @brief  Echo a datagram received on the host-configured UDP socket.
  * @param  socinf: socket information.
  * @param  ipaddr: source IPv4 address.
  * @param  port: source port.
  * @param  buf: received datagram.
  * @param  len: datagram length.
  * @retval None
  */
static void App_UdpEchoReceive(struct _SOCK_INF *socinf, uint32_t ipaddr, uint16_t port,
                               uint8_t *buf, uint32_t len)
{
  uint8_t ipAddr[4];
  uint8_t i;
  uint32_t address = ipaddr;
  uint32_t sendLength = len;

  (void)printf("ip:");
  for (i = 0U; i < 4U; i++)
  {
    ipAddr[i] = (uint8_t)(address & 0xFFU);
    (void)printf("%-4u", (unsigned int)ipAddr[i]);
    address >>= 8U;
  }

  (void)printf("port=%-8u  len=%-8lu  sockeid=%-4lu\r\n", (unsigned int)port,
               (unsigned long)len, (unsigned long)socinf->SockIndex);
  if (WCHNET_SocketUdpSendTo(socinf->SockIndex, buf, &sendLength, ipAddr, port)
      != WCHNET_ERR_SUCCESS)
  {
    (void)printf("udp echo failed\r\n");
  }
}

/**
  * @brief  Create the socket whose parameters were set by the host tool.
  * @retval None
  */
static void App_CreateCommunicationSocket(void)
{
  SOCK_INF socketInfo;
  uint8_t status;

  (void)memset(&socketInfo, 0, sizeof(socketInfo));
  (void)memcpy(socketInfo.IPAddr, CFG->dest_ip, 4U);
  socketInfo.DesPort = ((uint16_t)CFG->dest_port[0] + ((uint16_t)CFG->dest_port[1] << 8U));
  socketInfo.SourPort = ((uint16_t)CFG->src_port[0] + ((uint16_t)CFG->src_port[1] << 8U));

  switch (CFG->type)
  {
    case NET_MODULE_TYPE_TCP_SERVER:
      socketInfo.ProtoType = PROTO_TYPE_TCP;
      g_sockFlag = NET_MODULE_TYPE_TCP_SERVER;
      break;

    case NET_MODULE_TYPE_TCP_CLIENT:
      socketInfo.ProtoType = PROTO_TYPE_TCP;
      g_sockFlag = NET_MODULE_TYPE_TCP_CLIENT;
      break;

    case NET_MODULE_TYPE_UDP_SERVER:
      socketInfo.ProtoType = PROTO_TYPE_UDP;
      socketInfo.AppCallBack = App_UdpEchoReceive;
      g_sockFlag = NET_MODULE_TYPE_UDP_SERVER;
      break;

    case NET_MODULE_TYPE_UDP_CLIENT:
      socketInfo.ProtoType = PROTO_TYPE_UDP;
      g_sockFlag = NET_MODULE_TYPE_UDP_CLIENT;
      break;

    default:
      return;
  }

  socketInfo.RecvBufLen = RECE_BUF_LEN;
  status = WCHNET_SocketCreat(&g_socketId, &socketInfo);
  App_StopIfError(status);
  if ((status != WCHNET_ERR_SUCCESS) || (g_socketId >= WCHNET_MAX_SOCKET_NUM))
  {
    (void)printf("communication socket not created\r\n");
    return;
  }

  (void)printf("WCHNET_SocketCreat %u\r\n", (unsigned int)g_socketId);
  (void)WCHNET_ModifyRecvBuf(g_socketId, (uint32_t)g_socketRecvBuf[g_socketId], RECE_BUF_LEN);

  if (CFG->type == NET_MODULE_TYPE_TCP_SERVER)
  {
    (void)WCHNET_SocketListen(g_socketId);
    (void)printf("listening\r\n");
  }
  else if (CFG->type == NET_MODULE_TYPE_TCP_CLIENT)
  {
    (void)WCHNET_SocketConnect(g_socketId);
    (void)printf("connecting\r\n");
  }
  else
  {
  }
}

/**
  * @brief  Create the UDP socket that receives configuration commands.
  * @retval None
  */
static void App_CreateUdpSocket(void)
{
  SOCK_INF socketInfo;
  uint8_t status;

  (void)memset(&socketInfo, 0, sizeof(socketInfo));
  socketInfo.SourPort = HOST_LOCAL_PORT;
  socketInfo.ProtoType = PROTO_TYPE_UDP;
  socketInfo.RecvBufLen = RECE_BUF_LEN;
  socketInfo.AppCallBack = App_UdpConfigReceive;

  status = WCHNET_SocketCreat(&g_socketId, &socketInfo);
  App_StopIfError(status);
  if ((status != WCHNET_ERR_SUCCESS) || (g_socketId >= WCHNET_MAX_SOCKET_NUM))
  {
    (void)printf("config socket not created\r\n");
    return;
  }

  (void)printf("WCHNET_SocketCreat %u\r\n", (unsigned int)g_socketId);
  (void)WCHNET_ModifyRecvBuf(g_socketId, (uint32_t)g_socketRecvBuf[g_socketId], RECE_BUF_LEN);
}

/**
  * @brief  Send the pending receive data of a socket back to its peer.
  * @param  socketId: socket identifier.
  * @retval None
  */
static void App_DataLoopback(uint8_t socketId)
{
  uint32_t length;
  uint32_t endAddress;
  uint8_t status;

  endAddress = SocketInf[socketId].RecvStartPoint + SocketInf[socketId].RecvBufLen;
  if ((SocketInf[socketId].RecvReadPoint + SocketInf[socketId].RecvRemLen) > endAddress)
  {
    length = endAddress - SocketInf[socketId].RecvReadPoint;
  }
  else
  {
    length = SocketInf[socketId].RecvRemLen;
  }

  if (length == 0U)
  {
    return;
  }

  status = WCHNET_SocketSend(socketId, (uint8_t *)SocketInf[socketId].RecvReadPoint, &length);
  if (status == WCHNET_ERR_SUCCESS)
  {
    (void)WCHNET_SocketRecv(socketId, NULL, &length);
  }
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
    App_DataLoopback(socketId);
  }

  if ((intStat & SINT_STAT_CONNECT) != 0U)
  {
    if (g_sockFlag == NET_MODULE_TYPE_TCP_SERVER)
    {
      (void)WCHNET_ModifyRecvBuf(socketId, (uint32_t)g_socketRecvBuf[socketId], RECE_BUF_LEN);
    }
    (void)printf("TCP Connect Success\r\n");
  }

  if ((intStat & SINT_STAT_DISCONNECT) != 0U)
  {
    (void)printf("TCP Disconnect\r\n");
    App_CreateCommunicationSocket();
  }

  if ((intStat & SINT_STAT_TIM_OUT) != 0U)
  {
    (void)printf("TCP Timeout\r\n");
    App_CreateCommunicationSocket();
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
  uint32_t buttonStart;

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
  (void)printf("ETH CFG Test\r\n");
  (void)printf("SystemClk:%lu\r\n", (unsigned long)SystemCoreClock);
  (void)printf("ChipID:%08lx\r\n", (unsigned long)HAL_GetDEVID());
  (void)printf("net version:%x\r\n", (unsigned int)WCHNET_GetVer());
  if (WCHNET_LIB_VER != WCHNET_GetVer())
  {
    (void)printf("version error.\r\n");
  }

  /* Holding PB6 low for CONFIG_BUTTON_HOLD_MS restores the factory defaults. */
  if (HAL_GPIO_ReadPin(CONFIG_BUTTON_PORT, CONFIG_BUTTON_PIN) == GPIO_PIN_RESET)
  {
    HAL_Delay(CONFIG_BUTTON_DELAY_MS);
    if (HAL_GPIO_ReadPin(CONFIG_BUTTON_PORT, CONFIG_BUTTON_PIN) == GPIO_PIN_RESET)
    {
      buttonStart = HAL_GetTick();
      while ((HAL_GPIO_ReadPin(CONFIG_BUTTON_PORT, CONFIG_BUTTON_PIN) == GPIO_PIN_RESET)
             && ((HAL_GetTick() - buttonStart) < CONFIG_BUTTON_HOLD_MS))
      {
        HAL_Delay(1U);
      }

      if ((HAL_GetTick() - buttonStart) >= CONFIG_BUTTON_HOLD_MS)
      {
        App_LoadDefaultConfig();
        HAL_NVIC_SystemReset();
      }
    }
  }

  CFG_READ(PAGE_WRITE_START_ADDR, Configbuf, MODULE_CFG_LEN);
  if ((CFG->cfg_flag[0] != CHECK_CODE_1) || (CFG->cfg_flag[1] != CHECK_CODE_2))
  {
    App_LoadDefaultConfig();
    HAL_NVIC_SystemReset();
  }

  WCHNET_GetMacAddr(MACAddr);
  App_PrintMacAddress(MACAddr);

  (void)memcpy(g_ipAddr, CFG->src_ip, sizeof(CFG->src_ip));
  (void)memcpy(g_gwIpAddr, CFG->getway, sizeof(CFG->getway));
  (void)memcpy(g_ipMask, CFG->mask, sizeof(CFG->mask));

  status = ETH_LibInit(&heth, g_ipAddr, g_gwIpAddr, g_ipMask, MACAddr);
  App_StopIfError(status);
  if (status != WCHNET_ERR_SUCCESS)
  {
    (void)printf("WCHNET_LibInit failed, halted\r\n");
    Error_Handler();
  }
  (void)printf("WCHNET_LibInit Success\r\n");

  App_CreateUdpSocket();
  if (CFG->type != NET_MODULE_TYPE_NONE)
  {
    App_CreateCommunicationSocket();
  }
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

    if (g_cfgResetPending != 0U)
    {
      g_cfgResetPending = 0U;
      (void)printf("resetting with new configuration\r\n");
      HAL_Delay(CONFIG_BUTTON_DELAY_MS);
      HAL_NVIC_SystemReset();
    }
    /* USER CODE END WHILE */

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
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();

  /* PB6 is the active-low configuration-reset input. Enable the internal
     pull-up so the pin stays inactive when the key is not pressed. */
  GPIO_InitStruct.Pin = CONFIG_BUTTON_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(CONFIG_BUTTON_PORT, &GPIO_InitStruct);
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

