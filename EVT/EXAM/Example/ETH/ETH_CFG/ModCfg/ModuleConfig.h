/********************************** (C) COPYRIGHT *******************************
 * File Name          : ModuleConfig.h
 * Author             : WCH
 * Version            : V1.0.0
 * Date               : 2026/09/15
 * Description        : Module configuration related command codes
 *                      and configuration structures.
 *********************************************************************************
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/
#ifndef __MODULECONFIG_H__
#define __MODULECONFIG_H__

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "ch32v407_hal_flash.h"

/* Configuration page -------------------------------------------------------*/
#define PAGE_WRITE_START_ADDR    ((uint32_t)0x0807F000U) /* Last 4 KB page below the 512 KB mark */
#define PAGE_WRITE_END_ADDR      ((uint32_t)0x08080000U) /* Exclusive end of the reserved page */

#define NET_MODULE_DATA_LENGTH   60U /* Maximum length of the data area */
#define MODULE_CFG_LEN           44U /* Length of the configuration buffer */

/* Communication command codes ----------------------------------------------*/
#define NET_MODULE_CMD_SET       0x01U /* Configure module parameters */
#define NET_MODULE_CMD_GET       0x02U /* Get module configuration */
#define NET_MODULE_CMD_RESET     0x03U /* Reset module */
#define NET_MODULE_CMD_SEARCH    0x04U /* Search module */

/* Acknowledge command codes ------------------------------------------------*/
#define NET_MODULE_ACK_SET       0x81U /* Answer to a configuration command */
#define NET_MODULE_ACK_GET       0x82U /* Answer to a get-configuration command */
#define NET_MODULE_ACK_RESET     0x83U /* Answer to a reset command */
#define NET_MODULE_ACK_SEARCH    0x84U /* Answer to a search command */

#define NET_MODULE_FLAG          "WCHNET_MODULE" /* Host-tool protocol identifier */
#define CHECK_CODE_1             0x11U           /* Valid-configuration marker */
#define CHECK_CODE_2             0x22U

/* Exported types -----------------------------------------------------------*/
typedef struct
{
  uint8_t flag[16];                         /* Communication identifier */
  uint8_t cmd;                              /* Command header */
  uint8_t id[6];                            /* WCHNET MAC address */
  uint8_t len;                              /* Data length */
  uint8_t dat[NET_MODULE_DATA_LENGTH];      /* Data buffer */
} NET_COMM_TypeDef;

typedef NET_COMM_TypeDef *pNET_COMM_TypeDef;

typedef struct
{
  uint8_t module_name[21];                  /* Module name */
  uint8_t type;                             /* Active mode, NET_MODULE_TYPE_xxx */
  uint8_t src_ip[4];                        /* Module IP address */
  uint8_t mask[4];                          /* Module subnet mask */
  uint8_t getway[4];                        /* Module gateway address */
  uint8_t src_port[2];                      /* Module source port */
  uint8_t dest_ip[4];                       /* Destination IP address */
  uint8_t dest_port[2];                     /* Destination port */
  uint8_t cfg_flag[2];                      /* Configuration check code */
} MODULE_CFG_TypeDef;

typedef MODULE_CFG_TypeDef *pMODULE_CFG_TypeDef;

/* Exported constants -------------------------------------------------------*/
#define NET_MODULE_TYPE_TCP_SERVER   0x00U /* TCP server */
#define NET_MODULE_TYPE_TCP_CLIENT   0x01U /* TCP client */
#define NET_MODULE_TYPE_UDP_SERVER   0x02U /* UDP server */
#define NET_MODULE_TYPE_UDP_CLIENT   0x03U /* UDP client */
#define NET_MODULE_TYPE_NONE         0x04U /* No mode is enabled */

/* Exported variables -------------------------------------------------------*/
extern uint8_t MACAddr[6];
extern uint8_t brocastIp[4];
extern uint16_t brocastPort;
extern uint8_t Configbuf[MODULE_CFG_LEN];
extern uint8_t Default_cfg[MODULE_CFG_LEN];
extern pMODULE_CFG_TypeDef CFG;

/* Exported functions -------------------------------------------------------*/
uint8_t ParseConfigbuf(uint8_t *buf, uint32_t buflen, uint8_t sockid);
void CFG_ERASE(uint32_t Page_Address, uint32_t Length);
void CFG_READ(uint32_t StartAddr, uint8_t *Buffer, uint32_t Length);
HAL_StatusTypeDef CFG_WRITE(uint32_t StartAddr, const uint8_t *Buffer, uint32_t Length);

#endif /* __MODULECONFIG_H__ */
