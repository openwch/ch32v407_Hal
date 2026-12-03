/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Web server example for the WCHNET library.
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
 * The browser configures the network parameters through the built-in web
 * pages. A long press of PB8 restores the default configuration. The web
 * page, port and login settings are stored in the three last 4 KiB pages of
 * the 576 KiB code flash.
 */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>

#include "eth_driver.h"
#include "wchnet.h"
#include "HTTPS.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define CONFIG_BUTTON_PORT           GPIOB
#define CONFIG_BUTTON_PIN            GPIO_PIN_8
#define CONFIG_BUTTON_DELAY_MS       100U
#define CONFIG_FLASH_PAGES           3U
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
static uint8_t g_ipAddr[4];
static uint8_t g_gwIpAddr[4];
static uint8_t g_ipMask[4];
static uint8_t g_socketId;
static uint8_t g_socketIdForListen;
static uint8_t g_recvBuffer[RECE_BUF_LEN];
static uint8_t g_socketRecvBuf[WCHNET_MAX_SOCKET_NUM][RECE_BUF_LEN];
static uint16_t g_desPort;
static uint16_t g_srcPort;

/* The HTTP module declares this buffer so that the receive callback and the
   web server parser share one storage area. */
uint8_t HTTPDataBuffer[RECE_BUF_LEN];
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
static void App_CreateTcpSocketListen(void);
static void App_CreateCfgSocket(uint8_t mode, const uint8_t *desIp, uint16_t desPort,
                                uint16_t srcPort);
static void App_RestoreDefaults(void);
static void App_InitParameterTable(void);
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

  (void)printf("mac addr: ");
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
  * @brief  Create the listening socket that serves the web pages.
  * @retval None
  */
static void App_CreateTcpSocketListen(void)
{
  SOCK_INF socketInfo;
  uint8_t status;

  (void)memset(&socketInfo, 0, sizeof(socketInfo));
  socketInfo.SourPort = HTTP_SERVER_PORT;
  socketInfo.ProtoType = PROTO_TYPE_TCP;

  status = WCHNET_SocketCreat(&g_socketIdForListen, &socketInfo);
  App_StopIfError(status);
  if (status != WCHNET_ERR_SUCCESS)
  {
    return;
  }

  (void)printf("SocketIdForListen %d\r\n", (int)g_socketIdForListen);
  status = WCHNET_SocketListen(g_socketIdForListen);
  App_StopIfError(status);
}

/**
  * @brief  Create the communication socket selected on the web page.
  * @param  mode: MODE_TCPSERVER or MODE_TCPCLIENT.
  * @param  desIp: destination IPv4 address.
  * @param  desPort: destination port.
  * @param  srcPort: local port.
  * @retval None
  */
static void App_CreateCfgSocket(uint8_t mode, const uint8_t *desIp, uint16_t desPort,
                                uint16_t srcPort)
{
  SOCK_INF socketInfo;
  uint8_t status;

  (void)memset(&socketInfo, 0, sizeof(socketInfo));
  (void)printf("desport: %u, srcport: %u\r\n", (unsigned int)desPort,
               (unsigned int)srcPort);
  (void)printf("desip:%u.%u.%u.%u\r\n", (unsigned int)desIp[0], (unsigned int)desIp[1],
               (unsigned int)desIp[2], (unsigned int)desIp[3]);
  (void)printf("mode %u\r\n", (unsigned int)mode);

  switch (mode)
  {
    case MODE_TCPSERVER:
      socketInfo.ProtoType = PROTO_TYPE_TCP;
      socketInfo.SourPort = srcPort;
      status = WCHNET_SocketCreat(&g_socketId, &socketInfo);
      App_StopIfError(status);
      if (status != WCHNET_ERR_SUCCESS)
      {
        return;
      }
      status = WCHNET_SocketListen(g_socketId);
      App_StopIfError(status);
      break;

    case MODE_TCPCLIENT:
      socketInfo.ProtoType = PROTO_TYPE_TCP;
      (void)memcpy(socketInfo.IPAddr, desIp, 4U);
      socketInfo.SourPort = srcPort;
      socketInfo.DesPort = desPort;
      socketInfo.RecvBufLen = RECE_BUF_LEN;
      status = WCHNET_SocketCreat(&g_socketId, &socketInfo);
      App_StopIfError(status);
      if (status != WCHNET_ERR_SUCCESS)
      {
        return;
      }
      status = WCHNET_SocketConnect(g_socketId);
      App_StopIfError(status);
      break;

    default:
      break;
  }
}

/**
  * @brief  Write the default web, port and login settings and restart.
  * @retval None
  */
static void App_RestoreDefaults(void)
{
  WCHNET_GetMacAddr(&Basic_Default[2]);
  WEB_ERASE(PAGE_WRITE_START_ADDR, FLASH_PAGE_SIZE * CONFIG_FLASH_PAGES);

  if ((WEB_WRITE(BASIC_CFG_ADDR, Basic_Default, BASIC_CFG_LEN) != HAL_OK)
      || (WEB_WRITE(PORT_CFG_ADDR, Port_Default, PORT_CFG_LEN) != HAL_OK)
      || (WEB_WRITE(LOGIN_CFG_ADDR, Login_Default, LOGIN_CFG_LEN) != HAL_OK))
  {
    (void)printf("write default cfg failed\r\n");
    Error_Handler();
  }

  HAL_NVIC_SystemReset();
}

/**
  * @brief  Build the parameter table used to fill the web pages.
  * @retval None
  */
static void App_InitParameterTable(void)
{
  Init_Para_Tab();
}

/**
  * @brief  Dispatch one socket event.
  * @param  socketId: socket identifier.
  * @param  intStat: socket event flags.
  * @retval None
  */
static void App_HandleSocketInterrupt(uint8_t socketId, uint8_t intStat)
{
  uint32_t length;

  if ((intStat & SINT_STAT_RECV) != 0U)
  {
    length = WCHNET_SocketRecvLen(socketId, NULL);
    if (SocketInf[socketId].SourPort == HTTP_SERVER_PORT)
    {
      socket = socketId;
      (void)WCHNET_SocketRecv(socketId, HTTPDataBuffer, &length);
      if (length >= RECE_BUF_LEN)
      {
        length = RECE_BUF_LEN - 1U;
      }
      HTTPDataBuffer[length] = '\0';
      Web_Server();
    }
    else
    {
      (void)WCHNET_SocketRecv(socketId, g_recvBuffer, &length);
    }
    (void)printf("socketid:%u Received data length:%lu\r\n", (unsigned int)socketId,
                 (unsigned long)length);
  }

  if ((intStat & SINT_STAT_CONNECT) != 0U)
  {
    (void)WCHNET_ModifyRecvBuf(socketId, (uint32_t)g_socketRecvBuf[socketId], RECE_BUF_LEN);
    (void)printf("TCP Connect Success\r\n");
  }

  if ((intStat & SINT_STAT_DISCONNECT) != 0U)
  {
    (void)printf("TCP Disconnect\r\n");
    if (SocketInf[socketId].SourPort == HTTP_SERVER_PORT)
    {
      App_CreateTcpSocketListen();
    }
  }

  if ((intStat & SINT_STAT_TIM_OUT) != 0U)
  {
    (void)printf("TCP Timeout\r\n");
    App_CreateCfgSocket(Port_CfgBuf.mode, Port_CfgBuf.des_ip, g_desPort, g_srcPort);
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
  uint8_t i;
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
  (void)printf("Web Server\r\n");
  (void)printf("SystemClk:%lu\r\n", (unsigned long)SystemCoreClock);
  (void)printf("ChipID:%08lx\r\n", (unsigned long)HAL_GetDEVID());
  (void)printf("net version:%x\r\n", (unsigned int)WCHNET_GetVer());
  if (WCHNET_LIB_VER != WCHNET_GetVer())
  {
    (void)printf("version error.\r\n");
  }

  /* A long press of PB8 restores the web, port and login defaults. */
  if (HAL_GPIO_ReadPin(CONFIG_BUTTON_PORT, CONFIG_BUTTON_PIN) == GPIO_PIN_RESET)
  {
    HAL_Delay(CONFIG_BUTTON_DELAY_MS);
    if (HAL_GPIO_ReadPin(CONFIG_BUTTON_PORT, CONFIG_BUTTON_PIN) == GPIO_PIN_RESET)
    {
      while (HAL_GPIO_ReadPin(CONFIG_BUTTON_PORT, CONFIG_BUTTON_PIN) == GPIO_PIN_RESET)
      {
      }
      App_RestoreDefaults();
    }
  }

  WEB_READ(BASIC_CFG_ADDR, (uint8_t *)&Basic_CfgBuf, BASIC_CFG_LEN);
  WEB_READ(PORT_CFG_ADDR, (uint8_t *)&Port_CfgBuf, PORT_CFG_LEN);
  WEB_READ(LOGIN_CFG_ADDR, (uint8_t *)&Login_CfgBuf, LOGIN_CFG_LEN);

  if (((Basic_CfgBuf.flag[0] != 0x57U) || (Basic_CfgBuf.flag[1] != 0xABU))
      || ((Port_CfgBuf.flag[0] != 0x57U) || (Port_CfgBuf.flag[1] != 0xABU))
      || ((Login_CfgBuf.flag[0] != 0x57U) || (Login_CfgBuf.flag[1] != 0xABU)))
  {
    App_RestoreDefaults();
  }

  (void)memcpy(g_macAddr, Basic_CfgBuf.mac, 6U);
  (void)memcpy(g_ipAddr, Basic_CfgBuf.ip, 4U);
  (void)memcpy(g_ipMask, Basic_CfgBuf.mask, 4U);
  (void)memcpy(g_gwIpAddr, Basic_CfgBuf.gateway, 4U);

  (void)printf("ip: ");
  for (i = 0U; i < 4U; i++)
  {
    (void)printf("%u.", (unsigned int)g_ipAddr[i]);
  }
  (void)printf("\r\n");
  App_PrintMacAddress(g_macAddr);

  status = ETH_LibInit(&heth, g_ipAddr, g_gwIpAddr, g_ipMask, g_macAddr);
  App_StopIfError(status);
  if (status != WCHNET_ERR_SUCCESS)
  {
    (void)printf("WCHNET_LibInit failed, halted\r\n");
    Error_Handler();
  }
  (void)printf("WCHNET_LibInit Success\r\n");

  App_CreateTcpSocketListen();
  g_desPort = ((uint16_t)Port_CfgBuf.des_port[0] << 8) | Port_CfgBuf.des_port[1];
  g_srcPort = ((uint16_t)Port_CfgBuf.src_port[0] << 8) | Port_CfgBuf.src_port[1];
  App_CreateCfgSocket(Port_CfgBuf.mode, Port_CfgBuf.des_ip, g_desPort, g_srcPort);
  App_InitParameterTable();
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

