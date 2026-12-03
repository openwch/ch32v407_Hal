/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : PING.c
  * @brief          : ICMP echo request and reply support for IPRAW sockets.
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

/* Includes ------------------------------------------------------------------*/
#include "PING.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define PING_PAYLOAD_SEQUENCE_BASE 'a'
#define PING_ALPHABET_LENGTH 26U
#define PING_TIMEOUT_TICKS 100U
#define PING_RETRY_TICKS 250U
#define PING_MAX_SEND_ERRORS 10U
#define PING_MESSAGE_LENGTH ((uint32_t)sizeof(IcmpHeader))
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
uint8_t sendErrCnt;
uint8_t unreachCnt;
uint8_t timeoutCnt;
uint8_t sucRecCnt;
uint8_t reqBuf[100];
uint8_t rspBuf[100];
uint8_t ICMPCnt;
uint8_t ICMPSeq;
uint8_t ICMPSuc;
uint8_t ICMPTmpVal;
volatile uint32_t timeCnt;
extern uint8_t SocketId;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */
static uint16_t PING_Checksum(const uint8_t *data, uint32_t length);
static uint16_t PING_ToNetworkOrder(uint16_t value);
static void PING_SendRequest(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/**
  * @brief  Convert a 16-bit ICMP field to network byte order.
  * @param  value: host-order value.
  * @retval value in network byte order.
  */
static uint16_t PING_ToNetworkOrder(uint16_t value)
{
  return (uint16_t)((value << 8U) | (value >> 8U));
}

/**
  * @brief  Calculate the one's complement sum used by ICMP.
  * @param  data: message bytes.
  * @param  length: number of bytes.
  * @retval 16-bit one's complement checksum.
  */
static uint16_t PING_Checksum(const uint8_t *data, uint32_t length)
{
  uint32_t sum = 0U;
  uint32_t index;

  for (index = 0U; (index + 1U) < length; index += 2U)
  {
    sum += ((uint32_t)data[index] << 8U) | data[index + 1U];
  }

  if ((length & 1U) != 0U)
  {
    sum += (uint32_t)data[length - 1U] << 8U;
  }

  while ((sum >> 16U) != 0U)
  {
    sum = (sum & 0xFFFFU) + (sum >> 16U);
  }

  return (uint16_t)(~sum);
}
/* USER CODE END 0 */

/* Exported functions --------------------------------------------------------*/

/**
  * @brief  Reset the Ping statistics.
  * @retval None
  */
void InitParameter(void)
{
  unreachCnt = 0U;
  timeoutCnt = 0U;
  sucRecCnt = 0U;
  sendErrCnt = 0U;
  ICMPSuc = ICMP_KEEP_NO;
}

/**
  * @brief  Advance the Ping timeout counter from the stack time base.
  * @param  timperiod: elapsed milliseconds.
  * @retval None
  */
void WCHNET_PINGTimeIsr(void)
{
  if ((ICMPSuc == ICMP_SEND_SUCCESS) || (ICMPSuc == ICMP_SEND_ERROR))
  {
    timeCnt++;
  }
}

/**
  * @brief  Build the next ICMP echo request in reqBuf.
  * @retval None
  */
void InitPING(void)
{
  IcmpHeader header;
  uint8_t index;

  ICMPCnt++;
  ICMPSeq++;
  (void)memset(&header, 0, sizeof(header));
  header.i_type = ICMP_ECHO_REQUEST;
  header.i_code = ICMP_CODE_ZERO;
  header.i_id = PING_ToNetworkOrder(ICMP_IDENTIFIER);
  header.i_seq = PING_ToNetworkOrder((uint16_t)(ICMP_SEQUENCE_BASE + ICMPSeq));

  for (index = 0U; index < ICMP_DATA_BYTES; index++)
  {
    uint8_t letter = (uint8_t)(index % PING_ALPHABET_LENGTH);

    header.i_data[index] = (uint8_t)(PING_PAYLOAD_SEQUENCE_BASE + letter);
  }

  header.i_cksum = PING_ToNetworkOrder(PING_Checksum((const uint8_t *)&header, sizeof(header)));
  (void)memset(reqBuf, 0, sizeof(reqBuf));
  (void)memcpy(reqBuf, &header, sizeof(header));
}

/**
  * @brief  Build an ICMP echo reply in rspBuf from a received request.
  * @param  data: received ICMP message.
  * @param  length: received message length.
  * @retval None
  */
void Respond_PING(uint8_t *data, uint32_t length)
{
  IcmpHeader header;

  if ((data == NULL) || (length < PING_MESSAGE_LENGTH))
  {
    return;
  }

  (void)memset(&header, 0, sizeof(header));
  header.i_type = ICMP_ECHO_REPLY;
  header.i_code = data[1];
  header.i_id = PING_ToNetworkOrder((uint16_t)(((uint16_t)data[4] << 8U) | data[5]));
  header.i_seq = PING_ToNetworkOrder((uint16_t)(((uint16_t)data[6] << 8U) | data[7]));
  (void)memcpy(header.i_data, &data[8], ICMP_DATA_BYTES);
  header.i_cksum = PING_ToNetworkOrder(PING_Checksum((const uint8_t *)&header, sizeof(header)));

  (void)memset(rspBuf, 0, sizeof(rspBuf));
  (void)memcpy(rspBuf, &header, sizeof(header));
}

/**
  * @brief  Parse a received ICMP message and update the Ping state machine.
  * @param  length: received message length.
  * @param  data: received message.
  * @retval None
  */
void WCHNET_ICMPRecvData(uint32_t length, uint8_t *data)
{
  uint16_t identifier;
  uint16_t sequence;

  if ((data == NULL) || (length < 8U))
  {
    return;
  }

  ICMPTmpVal = ICMPSuc;
  ICMPSuc = ICMP_RECEIVE_ERROR;

  if (length == PING_MESSAGE_LENGTH)
  {
    if ((data[0] == ICMP_ECHO_REPLY) && (data[1] == ICMP_CODE_ZERO))
    {
      identifier = (uint16_t)(((uint16_t)data[4] << 8U) | data[5]);
      sequence = (uint16_t)(((uint16_t)data[6] << 8U) | data[7]);
      if ((identifier == ICMP_IDENTIFIER) && (sequence == (uint16_t)(ICMP_SEQUENCE_BASE + ICMPSeq)))
      {
        ICMPSuc = ICMP_RECEIVE_SUCCESS;
      }
    }
    else if ((data[0] == ICMP_ECHO_REQUEST) && (data[1] == ICMP_CODE_ZERO))
    {
      Respond_PING(data, length);
      ICMPSuc = ICMP_REPLY_PENDING;
    }
    else
    {
    }
  }
  else if ((data[0] == 3U) && (data[1] == 1U))
  {
    ICMPSuc = ICMP_UNREACHABLE;
  }
  else
  {
  }
}

/**
  * @brief  Send a complete ICMP message through an IPRAW socket.
  * @param  data: message bytes.
  * @param  length: message length.
  * @param  socketId: IPRAW socket identifier.
  * @retval WCHNET error code, or WCHNET_ERR_BUF after four rejected attempts.
  */
uint8_t WCHNET_PINGSendData(uint8_t *data, uint32_t length, uint8_t socketId)
{
  uint32_t sent;
  uint32_t remaining;
  uint8_t attempts = 0U;
  uint8_t status;
  uint8_t *pointer = data;

  remaining = length;
  while (remaining != 0U)
  {
    sent = remaining;
    status = WCHNET_SocketSend(socketId, pointer, &sent);
    if (status != WCHNET_ERR_SUCCESS)
    {
      return status;
    }

    if (sent == 0U)
    {
      attempts++;
      if (attempts > 3U)
      {
        return WCHNET_ERR_BUF;
      }
    }
    else
    {
      pointer += sent;
      remaining -= sent;
    }
  }

  return WCHNET_ERR_SUCCESS;
}

/**
  * @brief  Report a WCHNET error code.
  * @param  error: WCHNET error code.
  * @retval None
  */
void mStopIfError(uint8_t error)
{
  if (error != WCHNET_ERR_SUCCESS)
  {
    (void)printf("Error: %02X\r\n", (unsigned int)error);
  }
}

/**
  * @brief  Compatibility wrapper kept for applications that poll the old API.
  * @retval None
  */
void WCHNET_PINGInit(void)
{
  InitParameter();
  InitPING();
}

/**
  * @brief  Compatibility wrapper kept for applications that poll the old API.
  * @param  receiveBuffer: receive buffer.
  * @param  checkType: expected type.
  * @param  socketId: socket identifier.
  * @retval None
  */
void WCHNET_ProcessReceDat(char *receiveBuffer, uint8_t checkType, uint8_t socketId)
{
  (void)checkType;
  (void)socketId;
  WCHNET_ICMPRecvData(8U, (uint8_t *)receiveBuffer);
}

/**
  * @brief  Send the pending echo request and select the next state.
  * @retval None
  */
static void PING_SendRequest(void)
{
  timeCnt = 0U;
  if (WCHNET_PINGSendData(reqBuf, PING_MESSAGE_LENGTH, SocketId) == WCHNET_ERR_SUCCESS)
  {
    ICMPSuc = ICMP_SEND_SUCCESS;
  }
  else
  {
    ICMPSuc = ICMP_SEND_ERROR;
  }
}

/**
  * @brief  Run the Ping state machine.
  * @retval None
  */
void WCHNET_PINGCmd(void)
{
  if (ICMPSuc > ICMP_REPLY_SUCCESS)
  {
    return;
  }

  switch (ICMPSuc)
  {
    case ICMP_SOCKET_CONNECTED:
      PING_SendRequest();
      (void)printf("Ping %u.%u.%u.%u with %u bytes of data.\r\n", (unsigned int)DESIP[0],
                   (unsigned int)DESIP[1], (unsigned int)DESIP[2], (unsigned int)DESIP[3],
                   (unsigned int)ICMP_DATA_BYTES);
      break;

    case ICMP_SEND_ERROR:
      if (sendErrCnt > PING_MAX_SEND_ERRORS)
      {
        ICMPSuc = ICMP_KEEP_NO;
        sendErrCnt = 0U;
      }
      else if (timeCnt > PING_RETRY_TICKS)
      {
        (void)printf("send data fail!\r\n");
        sendErrCnt++;
        PING_SendRequest();
      }
      else
      {
      }
      break;

    case ICMP_SEND_SUCCESS:
      if (timeCnt > PING_TIMEOUT_TICKS)
      {
        (void)printf("Request timeout.\r\n");
        timeoutCnt++;
        if (ICMPCnt < PING_SEND_COUNT)
        {
          InitPING();
          PING_SendRequest();
        }
        else
        {
          (void)printf("PING end!\r\n");
          (void)printf("send = %u Received = %u\r\n", (unsigned int)PING_SEND_COUNT,
                       (unsigned int)sucRecCnt);
          ICMPSuc = ICMP_KEEP_NO;
        }
      }
      break;

    case ICMP_RECEIVE_ERROR:
      (void)printf("receive unknown data.\r\n");
      ICMPSuc = ICMP_KEEP_NO;
      break;

    case ICMP_RECEIVE_SUCCESS:
      (void)printf("Reply from %u.%u.%u.%u: bytes=%u time<4ms\r\n", (unsigned int)DESIP[0],
                   (unsigned int)DESIP[1], (unsigned int)DESIP[2], (unsigned int)DESIP[3],
                   (unsigned int)ICMP_DATA_BYTES);
      sucRecCnt++;
      if (ICMPCnt < PING_SEND_COUNT)
      {
        InitPING();
        PING_SendRequest();
      }
      else
      {
        (void)printf("Ping statistics for %u.%u.%u.%u:\r\n", (unsigned int)DESIP[0],
                     (unsigned int)DESIP[1], (unsigned int)DESIP[2], (unsigned int)DESIP[3]);
        (void)printf("Packets: Sent = %u, Received = %u, Lost = %u <%u%% loss>.\r\n",
                     (unsigned int)PING_SEND_COUNT, (unsigned int)sucRecCnt,
                     (unsigned int)(PING_SEND_COUNT - sucRecCnt),
                     (unsigned int)((PING_SEND_COUNT - sucRecCnt) * 100U / PING_SEND_COUNT));
        ICMPSuc = ICMP_KEEP_NO;
      }
      break;

    case ICMP_UNREACHABLE:
      (void)printf("Reply from %u.%u.%u.%u: Destination host unreachable.\r\n",
                   (unsigned int)DESIP[0], (unsigned int)DESIP[1], (unsigned int)DESIP[2],
                   (unsigned int)DESIP[3]);
      unreachCnt++;
      if (ICMPCnt < PING_SEND_COUNT)
      {
        InitPING();
        PING_SendRequest();
      }
      else
      {
        (void)printf("PING end!\r\n");
        (void)printf("send = %u Received = %u\r\n", (unsigned int)PING_SEND_COUNT,
                     (unsigned int)sucRecCnt);
        ICMPSuc = ICMP_KEEP_NO;
      }
      break;

    case ICMP_REPLY_PENDING:
      if (WCHNET_PINGSendData(rspBuf, PING_MESSAGE_LENGTH, SocketId) == WCHNET_ERR_SUCCESS)
      {
        ICMPSuc = ICMP_REPLY_SUCCESS;
      }
      else
      {
        ICMPSuc = ICMPTmpVal;
      }
      break;

    case ICMP_REPLY_SUCCESS:
      (void)printf("Reply ping.\r\n");
      ICMPSuc = ICMPTmpVal;
      break;

    default:
      break;
  }
}

/*********************************** endfile **********************************/
