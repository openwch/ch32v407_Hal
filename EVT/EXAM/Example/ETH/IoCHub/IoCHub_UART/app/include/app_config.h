/**
  ******************************************************************************
  * @file    app_config.h
  * @brief   IoCHub <-> USART3 data path.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

#include "app_uart.h"
#include "lwrb.h"

/* Exported functions --------------------------------------------------------*/
void uart_Init(void);
void ComToIoCHubTransData(uint8_t pdev, uint8_t com);
void IoCHubToComTransData(uint8_t pdev, uint8_t com);

#ifdef __cplusplus
}
#endif

#endif /* APP_CONFIG_H */
