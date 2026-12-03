/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : PING.h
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __PING_H
#define __PING_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

#include "wchnet.h"

/* Exported constants --------------------------------------------------------*/
#define ICMP_SOCKET_CONNECTED  0U
#define ICMP_SEND_ERROR        1U
#define ICMP_SEND_SUCCESS      2U
#define ICMP_RECEIVE_ERROR     3U
#define ICMP_RECEIVE_SUCCESS   4U
#define ICMP_UNREACHABLE       5U
#define ICMP_REPLY_PENDING     6U
#define ICMP_REPLY_SUCCESS     7U
#define ICMP_KEEP_NO           10U

#define ICMP_ECHO_REQUEST      8U
#define ICMP_ECHO_REPLY        0U
#define ICMP_CODE_ZERO         0U
#define ICMP_IDENTIFIER        512U
#define ICMP_SEQUENCE_BASE     100U
#define ICMP_DATA_BYTES        32U
#define PING_SEND_COUNT        5U

  /* Exported types ------------------------------------------------------------*/
  typedef struct
  {
    uint8_t i_type;
    uint8_t i_code;
    uint16_t i_cksum;
    uint16_t i_id;
    uint16_t i_seq;
    uint8_t i_data[ICMP_DATA_BYTES];
  } IcmpHeader;

  /* Exported variables --------------------------------------------------------*/
  extern uint8_t DESIP[4];
  extern uint8_t ICMPSuc;

  /* Exported functions --------------------------------------------------------*/
  void InitPING(void);
  void InitParameter(void);
  void WCHNET_PINGTimeIsr(void);
  void WCHNET_PINGCmd(void);
  void WCHNET_PINGInit(void);
  void mStopIfError(uint8_t error);
  void Respond_PING(uint8_t *data, uint32_t length);
  void WCHNET_ICMPRecvData(uint32_t length, uint8_t *data);
  uint8_t WCHNET_PINGSendData(uint8_t *data, uint32_t length, uint8_t socketId);
  void WCHNET_ProcessReceDat(char *receiveBuffer, uint8_t checkType, uint8_t socketId);
  void WCHNET_HandleSockInt(uint8_t socketId, uint8_t intStat);
  void WCHNET_HandleGlobalInt(void);

#ifdef __cplusplus
}
#endif

#endif /* __PING_H */
