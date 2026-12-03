/**
  ******************************************************************************
  * @file    app_iochub.h
  * @brief   IoCHub protocol layer interface.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef APP_IOCHUB_H
#define APP_IOCHUB_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

#include "wchiochub.h"
#include "iochub_config.h"

/* Exported constants --------------------------------------------------------*/
#define USART_REC_LEN                 128U

/* Exported variables --------------------------------------------------------*/
extern uint8_t localDeviceID[8];
extern uint8_t logindeviceSecret[16];
extern uint8_t wchIochubSerIp[4];
extern uint16_t wchIochubSerPort;
extern uint16_t wchIochubScrPort;

extern uint8_t IocHub_VER[3];
extern uint8_t IocHub_DeviceID[8];
extern uint8_t IocHub_NATType;
extern uint8_t IocHub_NETType;
extern volatile uint8_t sessionopenflag;

/* Exported functions --------------------------------------------------------*/
#if LAN_SCAN_FUNC_ENABLE
void WCHIOCHUB_lanScanCallBackP(uint8_t num,
                                IOCHUB_LAN_DEVICE_INFO *lanDeviceList);
#endif

void WCHIOCHUB_regCallback(uint16_t state);
void AT_Process(void);
void WCHIOCHUB_TimeIsr(void);
void IoCHub_Init(void);
uint8_t IoCHub_IsStarted(void);
void WCHIOCHUB_StartEn(void);
void WCHIOCHUB_DataLoopbackInit(void);
void WCHIOCHUB_DataLoopback(void);

#ifdef __cplusplus
}
#endif

#endif /* APP_IOCHUB_H */
