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

#include "main.h"
#include "ch32v407_hal_flash.h"

/* The module configuration page lies in the BACKUP region and is erased
   together with that region during an IAP update. */
#define PAGE_WRITE_START_ADDR     ((uint32_t)0x0807E000U) /* 4KB before IAP flag @0x0807F000 */
#define PAGE_WRITE_END_ADDR       ((uint32_t)0x0807F000U)

#define NET_MODULE_DATA_LENGTH    60                     /* Maximum length of the data area */
#define MODULE_CFG_LEN            44                     /* The length of configuration buff */

/* Communication command code */
#define NET_MODULE_CMD_SET        0x01U                  /* Configure module parameters */
#define NET_MODULE_CMD_GET        0x02U                  /* Get module configuration */
#define NET_MODULE_CMD_RESET      0x03U                  /* reset module */
#define NET_MODULE_CMD_SEARCH     0x04U                  /* search module */

/* ACK command code */
#define NET_MODULE_ACK_SET        0x81U                  /* Respond to configuration command */
#define NET_MODULE_ACK_GET        0x82U                  /* Response to get configure command */
#define NET_MODULE_ACK_RESET      0x83U                  /* Respond to reset command */
#define NET_MODULE_ACK_SEARCH     0x84U                  /* Respond to search commands */

#define NET_MODULE_FLAG           "WCHNET_MODULE"        /* identify the host computer communication */
#define checkcode1                0x11U                  /* Identity configuration information */
#define checkcode2                0x22U

/* communication structure */
typedef struct NET_COMM
{
  /* The communication identifier, because they are all communicated
     by broadcasting, a fixed value is added here. */
  unsigned char flag[16];
  unsigned char cmd;                                     /* command header */
  unsigned char id[6];                                   /* ID, WCHNET MAC address */
  unsigned char len;                                     /* data length */
  unsigned char dat[NET_MODULE_DATA_LENGTH];             /* data buffer */
} net_comm, *pnet_comm;

/* Module Communication Mode Identification */
#define NET_MODULE_TYPE_TCP_S     0x00U                  /* TCP SERVER */
#define NET_MODULE_TYPE_TCP_C     0x01U                  /* TCP CLIENT */
#define NET_MODULE_TYPE_UDP_S     0x02U                  /* UDP SERVER */
#define NET_MODULE_TYPE_UDP_C     0x03U                  /* UDP CLIENT */
#define NET_MODULE_TYPE_NONE      0x04U                  /* no mode is enabled */

/* Configuration structure */
typedef struct MODULE_CFG
{
  unsigned char module_name[21];       /* module name */
  unsigned char type;                  /* default mode (no mode enabled) */
  unsigned char src_ip[4];             /* IP address of the module */
  unsigned char mask[4];               /* subnet mask of the module */
  unsigned char getway[4];             /* gateway address of the module */
  unsigned char src_port[2];           /* module source port */
  unsigned char dest_ip[4];            /* destination IP address */
  unsigned char dest_port[2];          /* destination port */
  unsigned char cfg_flag[2];           /* verification code */
} module_cfg, *pmodule_cfg;

extern uint8_t MACAddr[6];
extern uint8_t brocastIp[4];
extern uint8_t Configbuf[MODULE_CFG_LEN];
extern uint8_t Default_cfg[MODULE_CFG_LEN];
extern uint16_t brocastPort;

extern pmodule_cfg CFG;

extern uint8_t ParseConfigbuf(uint8_t *buf, uint32_t buflen, uint8_t sockid);
extern void CFG_ERASE(uint32_t Page_Address, uint32_t Length);
extern void CFG_READ(uint32_t StartAddr, uint8_t *Buffer, uint32_t Length);
extern HAL_StatusTypeDef CFG_WRITE(uint32_t StartAddr, const uint8_t *Buffer, uint32_t Length);

#endif /* __MODULECONFIG_H__ */
