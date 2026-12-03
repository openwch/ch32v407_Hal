/**
  ******************************************************************************
  * @file    app_net.h
  * @brief   WCHNET socket helpers for the IoCHub demo.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef APP_NET_H
#define APP_NET_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

#include "wchnet.h"
#include "eth_driver.h"

/* Exported variables --------------------------------------------------------*/
extern uint8_t IPAddr[4];
extern uint8_t GWIPAddr[4];
extern uint8_t IPMask[4];
extern uint8_t DESIP[4];
extern uint8_t dhcpflag;

/* Exported functions --------------------------------------------------------*/
void NET_Init(void);
void WCHNET_HandleGlobalInt(void);
void WCHNET_CreatTcpSocket(uint32_t srcport, uint32_t desport, uint8_t *desIP,
                           uint8_t *socketId);
void WCHNET_CreatUdpSocket(uint32_t srcport, uint8_t *socketId);
uint8_t TCP_Send(uint8_t socketid, uint8_t *buf, uint32_t len);
uint8_t UDP_Send(uint8_t socketid, uint8_t *buf, uint32_t slen, uint8_t *dstIP,
                 uint16_t port);

/**
  * @brief  Run one iteration of the WCHNET main task and dispatch pending
  *         global events.
  * @retval None
  */
static inline void NET_Process(void)
{
  WCHNET_MainTask();
  if (WCHNET_QueryGlobalInt() != 0U)
  {
    WCHNET_HandleGlobalInt();
  }
}

#ifdef __cplusplus
}
#endif

#endif /* APP_NET_H */
