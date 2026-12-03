/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : MQTT publish and subscribe example for the WCHNET stack.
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
 * The TCP connection is made to the MQTT broker at MQTT_SERVER_IP:1883.
 * MQTT_SERVER_IP is zero by default and must be configured in main.h before
 * running the example. The application publishes to topic/1 every 20 seconds.
 */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>

#include "eth_driver.h"
#include "wchnet.h"
#include "MQTTPacket.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define MQTT_SERVER_PORT              1883U
#define MQTT_SOURCE_PORT              4200U
#define MQTT_PACKET_ID_INITIAL        5U
#define MQTT_KEEPALIVE_INTERVAL       2000U
#define MQTT_PUBLISH_PERIOD_MS        20000U
#define MQTT_TIMER_PERIOD_MS          10U
#define MQTT_LOG_MAX_LENGTH           128
#define MQTT_STREAM_BUF_LENGTH        (RECE_BUF_LEN * 2U)
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
#define MQTT_ARRAY_SIZE(array)        (sizeof(array) / sizeof((array)[0]))
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ETH_HandleTypeDef heth;
TIM_HandleTypeDef htim2;
UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
static uint8_t g_macAddr[6];
static uint8_t g_ipAddr[4] = {192U, 168U, 1U, 10U};
static uint8_t g_gwIpAddr[4] = {192U, 168U, 1U, 1U};
static uint8_t g_ipMask[4] = {255U, 255U, 255U, 0U};
static uint8_t g_serverIpAddr[4] = {0U, 0U, 0U, 0U};
static uint8_t g_socketId;
static uint8_t g_socketRecvBuf[RECE_BUF_LEN];
static uint8_t g_mqttRxBuffer[MQTT_STREAM_BUF_LENGTH];
static uint32_t g_mqttRxLength;
static uint8_t g_connectFlag;
static uint8_t g_subscribeFlag;
static uint16_t g_packetId = MQTT_PACKET_ID_INITIAL;
static volatile uint8_t g_publishValid;
static volatile uint32_t g_publishTimeCount;

static const char *const g_userName = "user1";
static const char *const g_password = "user1";
static const char *const g_subscribeTopic = "topic/1";
static const char *const g_publishTopic = "topic/1";
static const char *const g_payload = "WCHNET MQTT";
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
static void App_TransportOpen(void);
void App_TransportClose(void);
static void App_TransportSendPacket(uint8_t *buffer, uint32_t length);
static void App_MqttConnect(const char *userName, const char *password);
static void App_MqttSubscribe(const char *topic, int qos);
void App_MqttUnsubscribe(const char *topic);
static void App_MqttPublish(const char *topic, int qos, const char *data);
void App_MqttPingRequest(void);
void App_MqttDisconnect(void);
static void App_PrintPayload(const uint8_t *message, int length);
static uint8_t App_MqttDecodeRemainingLength(const uint8_t *buffer, uint32_t length,
                                             uint32_t *headerLength,
                                             uint32_t *remainingLength);
static void App_MqttProcessPacket(const uint8_t *packet, uint32_t length);
static void App_MqttConsumePacket(uint32_t length);
static void App_MqttReceive(uint8_t socketId);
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
  * @brief  Advance the MQTT publish timer from the TIM2 interrupt.
  * @retval None
  */
void App_MqttTimerTick(void)
{
  if (g_publishValid == 0U)
  {
    g_publishTimeCount += MQTT_TIMER_PERIOD_MS;
    if (g_publishTimeCount >= MQTT_PUBLISH_PERIOD_MS)
    {
      g_publishValid = 1U;
      g_publishTimeCount = 0U;
    }
  }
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
  * @brief  Open the TCP connection to the MQTT broker.
  * @retval None
  */
static void App_TransportOpen(void)
{
  SOCK_INF socketInfo;
  uint8_t status;

  (void)memset(&socketInfo, 0, sizeof(socketInfo));
  (void)memcpy(socketInfo.IPAddr, g_serverIpAddr, sizeof(g_serverIpAddr));
  socketInfo.DesPort = MQTT_SERVER_PORT;
  socketInfo.SourPort = MQTT_SOURCE_PORT;
  socketInfo.ProtoType = PROTO_TYPE_TCP;
  socketInfo.RecvBufLen = RECE_BUF_LEN;

  status = WCHNET_SocketCreat(&g_socketId, &socketInfo);
  App_StopIfError(status);
  if (status != WCHNET_ERR_SUCCESS)
  {
    return;
  }

  (void)printf("SocketId %d\r\n", (int)g_socketId);
  status = WCHNET_SocketConnect(g_socketId);
  App_StopIfError(status);
}

/**
  * @brief  Close the MQTT TCP connection.
  * @retval None
  */
void App_TransportClose(void)
{
  uint8_t status;

  status = WCHNET_SocketClose(g_socketId, TCP_CLOSE_NORMAL);
  App_StopIfError(status);
}

/**
  * @brief  Send a serialized MQTT packet through the TCP socket.
  * @param  buffer: packet bytes.
  * @param  length: number of bytes to send.
  * @retval None
  */
static void App_TransportSendPacket(uint8_t *buffer, uint32_t length)
{
  uint32_t sent;
  uint32_t remaining;
  uint8_t *pointer;

  remaining = length;
  pointer = buffer;

  while (remaining != 0U)
  {
    sent = remaining;
    if (WCHNET_SocketSend(g_socketId, pointer, &sent) != WCHNET_ERR_SUCCESS)
    {
      (void)printf("Transport send failed, %lu bytes left\r\n",
                   (unsigned long)remaining);
      return;
    }

    if (sent == 0U)
    {
      (void)printf("Transport send stopped, %lu bytes left\r\n",
                   (unsigned long)remaining);
      return;
    }

    pointer += sent;
    remaining -= sent;
  }

  (void)printf("%lu bytes uploaded!\r\n", (unsigned long)length);
}

/**
  * @brief  Serialize and send an MQTT CONNECT packet.
  * @param  userName: broker user name.
  * @param  password: broker password.
  * @retval None
  */
static void App_MqttConnect(const char *userName, const char *password)
{
  MQTTPacket_connectData connectData = MQTTPacket_connectData_initializer;
  uint8_t packet[200];
  int length;

  connectData.clientID.cstring = "admin1";
  connectData.keepAliveInterval = MQTT_KEEPALIVE_INTERVAL;
  connectData.cleansession = 1U;
  connectData.username.cstring = (char *)userName;
  connectData.password.cstring = (char *)password;

  length = MQTTSerialize_connect(packet, sizeof(packet), &connectData);
  if (length <= 0)
  {
    (void)printf("MQTT connect packet serialize failed: %d\r\n", length);
    return;
  }

  App_TransportSendPacket(packet, (uint32_t)length);
}

/**
  * @brief  Serialize and send an MQTT SUBSCRIBE packet.
  * @param  topic: topic to subscribe to.
  * @param  qos: requested quality of service.
  * @retval None
  */
static void App_MqttSubscribe(const char *topic, int qos)
{
  MQTTString topicString = MQTTString_initializer;
  uint8_t packet[200];
  uint32_t messageId = 1U;
  int length;

  topicString.cstring = (char *)topic;
  length = MQTTSerialize_subscribe(packet, sizeof(packet), 0U, messageId, 1,
                                   &topicString, &qos);
  if (length <= 0)
  {
    (void)printf("MQTT subscribe packet serialize failed: %d\r\n", length);
    return;
  }

  App_TransportSendPacket(packet, (uint32_t)length);
}

/**
  * @brief  Serialize and send an MQTT UNSUBSCRIBE packet.
  * @param  topic: topic to unsubscribe from.
  * @retval None
  */
void App_MqttUnsubscribe(const char *topic)
{
  MQTTString topicString = MQTTString_initializer;
  uint8_t packet[200];
  uint32_t messageId = 1U;
  int length;

  topicString.cstring = (char *)topic;
  length = MQTTSerialize_unsubscribe(packet, sizeof(packet), 0U, messageId,
                                     1, &topicString);
  if (length <= 0)
  {
    (void)printf("MQTT unsubscribe packet serialize failed: %d\r\n", length);
    return;
  }

  App_TransportSendPacket(packet, (uint32_t)length);
}

/**
  * @brief  Serialize and send an MQTT PUBLISH packet.
  * @param  topic: publish topic.
  * @param  qos: publish quality of service.
  * @param  data: payload text.
  * @retval None
  */
static void App_MqttPublish(const char *topic, int qos, const char *data)
{
  MQTTString topicString = MQTTString_initializer;
  uint32_t payloadLength;
  static uint8_t packet[1024];
  int length;

  topicString.cstring = (char *)topic;
  payloadLength = (uint32_t)strlen(data);
  length = MQTTSerialize_publish(packet, sizeof(packet), 0U, qos, 0U,
                                 g_packetId, topicString,
                                 (unsigned char *)data, payloadLength);
  g_packetId++;
  if (length <= 0)
  {
    (void)printf("MQTT publish packet serialize failed: %d\r\n", length);
    return;
  }

  App_TransportSendPacket(packet, (uint32_t)length);
}

/**
  * @brief  Serialize and send an MQTT PINGREQ packet.
  * @retval None
  */
void App_MqttPingRequest(void)
{
  uint8_t packet[200];
  int length;

  length = MQTTSerialize_pingreq(packet, sizeof(packet));
  if (length <= 0)
  {
    (void)printf("MQTT pingreq packet serialize failed: %d\r\n", length);
    return;
  }

  App_TransportSendPacket(packet, (uint32_t)length);
}

/**
  * @brief  Serialize and send an MQTT DISCONNECT packet.
  * @retval None
  */
void App_MqttDisconnect(void)
{
  uint8_t packet[200];
  int length;

  length = MQTTSerialize_disconnect(packet, sizeof(packet));
  if (length <= 0)
  {
    (void)printf("MQTT disconnect packet serialize failed: %d\r\n", length);
    return;
  }

  App_TransportSendPacket(packet, (uint32_t)length);
}

/**
  * @brief  Print the received MQTT payload with a bounded line length.
  * @param  message: payload bytes.
  * @param  length: payload length.
  * @retval None
  */
static void App_PrintPayload(const uint8_t *message, int length)
{
  int printLength;

  if ((message == NULL) || (length < 0) || (length > (int)sizeof(g_mqttRxBuffer)))
  {
    (void)printf("invalid payload buffer or length: %d\r\n", length);
    return;
  }

  (void)printf("payload len = %d\r\n", length);
  printLength = (length > MQTT_LOG_MAX_LENGTH) ? MQTT_LOG_MAX_LENGTH : length;
  if (printLength > 0)
  {
    (void)printf("payload: %.*s\r\n", printLength, (const char *)message);
  }

  if (length > printLength)
  {
    (void)printf("...(%d more bytes not printed)\r\n", length - printLength);
  }
}

/**
  * @brief  Decode the MQTT remaining-length field with bounds checking.
  * @param  buffer: start of one MQTT packet.
  * @param  length: bytes available from buffer.
  * @param  headerLength: fixed header bytes, including the length field.
  * @param  remainingLength: decoded remaining length.
  * @retval 0 incomplete, 1 complete, 2 malformed.
  */
static uint8_t App_MqttDecodeRemainingLength(const uint8_t *buffer, uint32_t length,
                                             uint32_t *headerLength,
                                             uint32_t *remainingLength)
{
  uint32_t index = 1U;
  uint32_t multiplier = 1U;
  uint32_t value = 0U;
  uint8_t encoded;

  while (index <= 4U)
  {
    if (index >= length)
    {
      return 0U;
    }

    encoded = buffer[index++];
    value += (uint32_t)(encoded & 0x7FU) * multiplier;
    if ((encoded & 0x80U) == 0U)
    {
      *headerLength = index;
      *remainingLength = value;
      return 1U;
    }
    multiplier *= 128U;
  }

  return 2U;
}

/**
  * @brief  Process one complete MQTT packet.
  * @param  packet: start of the packet, including its fixed header.
  * @param  length: total packet length.
  * @retval None
  */
static void App_MqttProcessPacket(const uint8_t *packet, uint32_t length)
{
  int qos;
  int payloadLength;
  MQTTString topicName;
  unsigned short messageId;
  unsigned char retained;
  unsigned char duplicate;
  unsigned char *payload = NULL;

  if (length == 0U)
  {
    return;
  }

  switch (packet[0] >> 4)
  {
    case CONNACK:
      (void)printf("CONNACK\r\n");
      g_connectFlag = 1U;
      App_MqttSubscribe(g_subscribeTopic, 0);
      break;

    case PUBLISH:
      if (MQTTDeserialize_publish(&duplicate, &qos, &retained, &messageId,
                                  &topicName, &payload, &payloadLength,
                                  (unsigned char *)packet, (int)length) == 1)
      {
        App_PrintPayload(payload, payloadLength);
      }
      else
      {
        (void)printf("MQTT publish packet parse failed\r\n");
      }
      break;

    case SUBACK:
      g_subscribeFlag = 1U;
      (void)printf("SUBACK\r\n");
      break;

    default:
      break;
  }
}

/**
  * @brief  Remove one processed packet from the front of the receive stream.
  * @param  length: number of bytes consumed.
  * @retval None
  */
static void App_MqttConsumePacket(uint32_t length)
{
  uint32_t remaining;

  if (length >= g_mqttRxLength)
  {
    return;
  }
  remaining = g_mqttRxLength - length;
  (void)memmove(g_mqttRxBuffer, &g_mqttRxBuffer[length], remaining);
}

/**
  * @brief  Reassemble the TCP byte stream and process every complete packet.
  * @param  socketId: socket identifier.
  * @retval None
  */
static void App_MqttReceive(uint8_t socketId)
{
  uint32_t available;
  uint32_t receiveLength;
  uint32_t headerLength;
  uint32_t remainingLength;
  uint32_t totalLength;
  uint8_t decodeStatus;

  available = WCHNET_SocketRecvLen(socketId, NULL);
  if (available == 0U)
  {
    return;
  }
  if (available > (sizeof(g_mqttRxBuffer) - g_mqttRxLength))
  {
    (void)printf("MQTT receive buffer overflow\r\n");
    g_mqttRxLength = 0U;
    (void)WCHNET_SocketClose(socketId, TCP_CLOSE_NORMAL);
    return;
  }

  receiveLength = available;
  if (WCHNET_SocketRecv(socketId, &g_mqttRxBuffer[g_mqttRxLength],
                        &receiveLength) != WCHNET_ERR_SUCCESS)
  {
    (void)printf("WCHNET_SocketRecv failed\r\n");
    return;
  }
  g_mqttRxLength += receiveLength;

  while (g_mqttRxLength >= 2U)
  {
    decodeStatus = App_MqttDecodeRemainingLength(g_mqttRxBuffer,
                                                 g_mqttRxLength,
                                                 &headerLength,
                                                 &remainingLength);
    if (decodeStatus == 0U)
    {
      break;
    }
    if (decodeStatus != 1U)
    {
      (void)printf("MQTT remaining length is malformed\r\n");
      g_mqttRxLength = 0U;
      (void)WCHNET_SocketClose(socketId, TCP_CLOSE_NORMAL);
      return;
    }

    totalLength = headerLength + remainingLength;
    if (totalLength > sizeof(g_mqttRxBuffer))
    {
      (void)printf("MQTT packet is too large: %lu bytes\r\n",
                   (unsigned long)totalLength);
      g_mqttRxLength = 0U;
      (void)WCHNET_SocketClose(socketId, TCP_CLOSE_NORMAL);
      return;
    }
    if (g_mqttRxLength < totalLength)
    {
      break;
    }

    App_MqttProcessPacket(g_mqttRxBuffer, totalLength);
    App_MqttConsumePacket(totalLength);
    g_mqttRxLength -= totalLength;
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
    App_MqttReceive(socketId);
  }

  if ((intStat & SINT_STAT_CONNECT) != 0U)
  {
    g_mqttRxLength = 0U;
    (void)WCHNET_ModifyRecvBuf(socketId, (uint32_t)g_socketRecvBuf, RECE_BUF_LEN);
    App_MqttConnect(g_userName, g_password);
    (void)printf("TCP Connect Success\r\n");
  }

  if ((intStat & SINT_STAT_DISCONNECT) != 0U)
  {
    g_mqttRxLength = 0U;
    g_connectFlag = 0U;
    (void)printf("TCP Disconnect\r\n");
    App_TransportOpen();
  }

  if ((intStat & SINT_STAT_TIM_OUT) != 0U)
  {
    g_mqttRxLength = 0U;
    g_connectFlag = 0U;
    (void)printf("TCP Timeout\r\n");
    App_TransportOpen();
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
    if ((phyStatus & ETH_PHY_BSR_LINK) != 0U)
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
  (void)printf("MQTT Test\r\n");
  (void)printf("SystemClk:%lu\r\n", (unsigned long)SystemCoreClock);
  (void)printf("ChipID:%08lx\r\n", (unsigned long)HAL_GetDEVID());
  (void)printf("net version:%x\r\n", (unsigned int)WCHNET_GetVer());
  if (WCHNET_LIB_VER != WCHNET_GetVer())
  {
    (void)printf("version error.\r\n");
  }

  WCHNET_GetMacAddr(g_macAddr);
  App_PrintMacAddress(g_macAddr);

  status = ETH_LibInit(&heth, g_ipAddr, g_gwIpAddr, g_ipMask, g_macAddr);
  App_StopIfError(status);
  if (status != WCHNET_ERR_SUCCESS)
  {
    (void)printf("WCHNET_LibInit failed, halted\r\n");
    Error_Handler();
  }
  (void)printf("WCHNET_LibInit Success\r\n");

  if ((g_serverIpAddr[0] == 0U) && (g_serverIpAddr[1] == 0U) &&
      (g_serverIpAddr[2] == 0U) && (g_serverIpAddr[3] == 0U))
  {
    (void)printf("WARNING: MQTT server IP is not configured, set it first\r\n");
  }

  App_TransportOpen();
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

    if (g_publishValid != 0U)
    {
      g_publishValid = 0U;
      if (g_connectFlag != 0U)
      {
        App_MqttPublish(g_publishTopic, 0, g_payload);
      }
    }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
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
