/********************************** (C) COPYRIGHT *******************************
 * File Name          : HTTPS.h
 * Author             : WCH
 * Version            : V1.0.0
 * Date               : 2025/12/01
 * Description        : HTTP related parameters.
 *********************************************************************************
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/

#ifndef __HTTPS_H__
#define __HTTPS_H__
#include "main.h"
#include "wchnet.h"
#include "ch32v407_hal_flash.h"

/*Address where configuration
 * information is stored*/
#define PAGE_WRITE_START_ADDR ((uint32_t)0x08090000U - 0x3000U) /* 12 KB below the 576 KB end */
#define PAGE_WRITE_END_ADDR   ((uint32_t)0x08090000U)           /* End of 576 KB code flash */
#define FLASH_PAGE_SIZE       4096U

#define BASIC_CFG_ADDR        ((uint32_t)0x08090000U - 0x3000U)
#define PORT_CFG_ADDR         ((uint32_t)0x08090000U - 0x2000U)
#define LOGIN_CFG_ADDR        ((uint32_t)0x08090000U - 0x1000U)
#define BASIC_CFG_LEN         (sizeof(Basic_Cfg_t))
#define PORT_CFG_LEN          (sizeof(Port_Cfg_t))
#define LOGIN_CFG_LEN         (sizeof(Login_Cfg_t))

#define MAX_URL_SIZE          32
#define HTTP_SERVER_PORT      80

/* HTTP request method*/
#define METHOD_ERR  0
#define METHOD_GET  1
#define METHOD_HEAD 2
#define METHOD_POST 3

/* HTTP request URL */
#define PTYPE_ERR  0
#define PTYPE_HTML 1
#define PTYPE_PNG  2
#define PTYPE_CSS  3
#define PTYPE_GIF  4

/*WCHNET communication Mode*/
#define MODE_TCPSERVER 0
#define MODE_TCPCLIENT 1

/* HTML Doc. for ERROR */
#define RES_HTMLHEAD_OK "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length:"

#define RES_PNGHEAD_OK  "HTTP/1.1 200 OK\r\nContent-Type: image/png\r\nContent-Length:"

#define RES_CSSHEAD_OK  "HTTP/1.1 200 OK\r\nContent-Type: text/css\r\nContent-Length:"

#define RES_GIFHEAD_OK  "HTTP/1.1 200 OK\r\nContent-Type: image/gif\r\nContent-Length:"

/*Response sent when the requested resource type cannot be determined.*/
#define RES_HTMLHEAD_ERR "HTTP/1.1 400 Bad Request\r\nContent-Type: text/html\r\nContent-Length:"

#define RES_END          "\r\n\r\n"

typedef struct Basic_Cfg // Basic configuration parameters
{
  uint8_t flag[2]; // Configuration information verification code: 0x57,0xab
  uint8_t mac[6];
  uint8_t ip[4];
  uint8_t mask[4];
  uint8_t gateway[4];
} Basic_Cfg_t;

typedef struct Port_Cfg // Port configuration parameters
{
  uint8_t flag[2]; // Configuration information verification code: 0x57,0xab
  uint8_t mode;
  uint8_t src_port[2];
  uint8_t des_ip[4];
  uint8_t des_port[2];
  uint8_t reserved; // keeps sizeof() a multiple of 4, see the assertion below
} Port_Cfg_t;

typedef struct Login_Cfg // Login configuration parameters
{
  uint8_t flag[2]; // Configuration information verification code: 0x57,0xab
  char user[11];
  char pass[11];
} Login_Cfg_t;

/*WEB_READ/WEB_WRITE move the configuration in and out of the flash in words,
 *so the size of every stored structure has to be a multiple of 4.*/
_Static_assert((sizeof(Basic_Cfg_t) % 4) == 0, "Basic_Cfg_t size must be a multiple of 4");
_Static_assert((sizeof(Port_Cfg_t) % 4) == 0, "Port_Cfg_t size must be a multiple of 4");
_Static_assert((sizeof(Login_Cfg_t) % 4) == 0, "Login_Cfg_t size must be a multiple of 4");

typedef struct _st_http_request // Browser request information
{
  char METHOD;
  char TYPE;
  char URL[MAX_URL_SIZE];
} st_http_request;

typedef struct Para_Tab // Configuration information parameter table
{
  char *para;     // Configuration item name
  char value[30]; // Configuration item value
} Parameter;

/*Word aligned because WEB_READ/WEB_WRITE move them in words.*/
extern __attribute__((aligned(4))) Basic_Cfg_t Basic_CfgBuf;

extern __attribute__((aligned(4))) Login_Cfg_t Login_CfgBuf;

extern __attribute__((aligned(4))) Port_Cfg_t Port_CfgBuf;

extern st_http_request http_request;

extern __attribute__((aligned(4))) uint8_t Basic_Default[BASIC_CFG_LEN];

extern __attribute__((aligned(4))) uint8_t Login_Default[LOGIN_CFG_LEN];

extern __attribute__((aligned(4))) uint8_t Port_Default[PORT_CFG_LEN];

extern char httpweb[200];

extern uint8_t HTTPDataBuffer[];

extern uint8_t socket;

extern void ParseHttpRequest(st_http_request *, char *);

extern void ParseURLType(char *, char *);

void MakeHttpResponse(char *buf, char type, uint32_t len);

extern char *DataLocate(char *buf, char *name);

extern void copy_flash(const char *html, uint32_t len);

extern void Init_Para_Tab(void);

extern void Web_Server(void);

extern void WEB_ERASE(uint32_t Page_Address, uint32_t Length);

extern HAL_StatusTypeDef WEB_WRITE(uint32_t StartAddr, const uint8_t *Buffer, uint32_t Length);

extern void WEB_READ(uint32_t StartAddr, uint8_t *Buffer, uint32_t Length);

#endif
