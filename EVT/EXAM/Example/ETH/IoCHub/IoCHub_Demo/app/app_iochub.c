#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main.h"
#include "app_iochub.h"
#include "app_net.h"
#include "lwrb.h"

extern UART_HandleTypeDef huart1;

uint8_t IocHub_VER[3] = {0};
uint8_t IocHub_DeviceID[8] = {0};
uint8_t IocHub_NATType;
uint8_t IocHub_NETType;

static volatile uint32_t iochubLocalTime = 0;

IoCHubHANDLE sessionHdl;

#if LAN_SCAN_FUNC_ENABLE
uint8_t lanDeviceListMaxNum = IOC_LAN_DEVICE_NUM;
IOCHUB_LAN_DEVICE_INFO lanDeviceInf[IOC_LAN_DEVICE_NUM] = {0};
#endif

uint8_t IoCHubMemBuf[IOCHUB_MEMP_SIZE];
uint8_t buff[IOCHUB_RECV_BUF_SIZE] = {0};

uint8_t localDeviceID[8] = {0};
uint8_t logindeviceSecret[16] = {0};

  uint8_t wchIochubSerIp[4] = {58, 213, 74, 190};
uint16_t wchIochubSerPort = 38089;
uint16_t wchIochubScrPort = 24560;

uint8_t SessionYzCode[8] = {'1', '2', '3', '4', '5', '6', '7', '8'};
uint8_t desDeviceID[8] = {0};

#define LoopbackBuflen 8192
lwrb_t IoCHubLoopbackBuf;
static uint8_t LoopbackBuf[LoopbackBuflen]; /*Serial port ring buffer for caching data sent from the
                                               serial port to the network*/

uint8_t USART_RX_BUF[USART_REC_LEN];
uint8_t USART_TX_BUF[50] = {0};

uint16_t USART_RX_STA = 0;
volatile uint8_t sessionopenflag = 0;

void Uart1Write(char *fmt, ...);
char *AT_GetParam(char *buf, char sep);

void WCHIOCHUB_TimeIsr(void)
{
  iochubLocalTime++;
}

uint32_t WCHIOCHUB_GetTimeIsr(void)
{
  return iochubLocalTime;
}

void WCHIOCHUB_regCallback(uint16_t state)
{
  printf("login state: %u\r\n", state);

  switch (state)
  {
    case IOCHUB_SUCCESS:
    case IOCHUB_REGISTERED:
      WCHIOCHUB_GetLocalID(IocHub_DeviceID);
      printf("DeviceID: %.2x%.2x%.2x%.2x%.2x%.2x%.2x%.2x\r\n", IocHub_DeviceID[0],
             IocHub_DeviceID[1], IocHub_DeviceID[2], IocHub_DeviceID[3], IocHub_DeviceID[4],
             IocHub_DeviceID[5], IocHub_DeviceID[6], IocHub_DeviceID[7]);
      break;

    case IOCHUB_LOGIN_FAIL:
      break;
    default:
      break;
  }
}

uint8_t session_exit_flag = 0;

void WCHIOCHUB_sessionStateCallBackP(IoCHubHANDLE pDev, uint16_t states)
{
  printf("IoCHubHANDLE:%u,states:%u\n", pDev, states);
  switch (states)
  {
    case IOCHUB_SUCCESS:
    {
      static uint16_t transtype = 0xFFFFU;
      uint8_t nodeid[8] = {0};
      uint8_t nodeIP[4] = {0};
      if (transtype != WCHIOCHUB_GetTransferType(pDev))
      {
        transtype = WCHIOCHUB_GetTransferType(pDev);
        WCHIOCHUB_GetNodeID(pDev, nodeid);
        WCHIOCHUB_GetNodeIP(pDev, nodeIP);
        printf("nodeid: %.2x%.2x%.2x%.2x%.2x%.2x%.2x%.2x\r\n", nodeid[0], nodeid[1], nodeid[2],
               nodeid[3], nodeid[4], nodeid[5], nodeid[6], nodeid[7]);
        printf("nodeIP: %d.%d.%d.%d\r\n", nodeIP[0], nodeIP[1], nodeIP[2], nodeIP[3]);
        printf("IoCHub_TransferType: %u\r\n", transtype);
        if (transtype == IOCHUB_SESSION_NOT_EXIT)
        {
          lwrb_reset(&IoCHubLoopbackBuf);
          sessionopenflag &= (~(1 << pDev)) & 0xff;
        }
        else
        {
          if (!(sessionopenflag & (1 << pDev)))
          {
            sessionopenflag |= (1 << pDev);
          }
        }
      }
    }
    break;
    case IOCHUB_SESSION_EXIT:
      if (session_exit_flag < 2)
      {
        session_exit_flag++;
      }
      else
      {
        session_exit_flag = 0;
        WCHIOCHUB_CloseSession(pDev);
        printf("Session has been closed.\r\n");
      }
      break;
    default:
      break;
  }
}

void WCHIOCHUB_DataLoopbackInit(void)
{
  uint8_t sta = 0;

  sta = lwrb_init(&IoCHubLoopbackBuf, LoopbackBuf, LoopbackBuflen);
  printf("lwrb_init sta:%u\r\n", sta);
}

#if 1

void WCHIOCHUB_DataLoopback(void)
{
  lwrb_t *prbuf = &IoCHubLoopbackBuf;
  uint16_t len = 0;
  if (sessionopenflag & (1 << 0))
  {
    len = lwrb_get_free(prbuf);
    if (len)
    {
      if (!WCHIOCHUB_DataRecv(0, buff, &len))
      {
        lwrb_write(prbuf, buff, len);
      }
    }
    len = lwrb_get_full(prbuf);
    if (len)
    {
      lwrb_peek(prbuf, 0, buff, len);
      WCHIOCHUB_DataSend(0, buff, &len);
      lwrb_skip(prbuf, len);
    }
  }
}
#else

void WCHIOCHUB_DataLoopback(void)
{
  uint16_t sendlen = 0;
  uint16_t recvlen = 0;
  uint16_t len = 0;
  if (sessionopenflag & (1 << 0))
  {

    WCHIOCHUB_GetSessionSendableLen(0, &sendlen);
    WCHIOCHUB_GetSessionRecvLen(0, &recvlen);
    if (sendlen >= recvlen)
    {
      len = recvlen;
    }
    else
    {
      len = sendlen;
    }
    if (len > 4096)
    {
      len = 4096;
    }
    if (len)
    {
      WCHIOCHUB_DataRecv(0, buff, &len);
      WCHIOCHUB_DataSend(0, buff, &len);
    }
  }
}
#endif

#if LAN_SCAN_FUNC_ENABLE

void WCHIOCHUB_lanScanCallBackP(uint8_t num, IOCHUB_LAN_DEVICE_INFO *lanDeviceList)
{
  printf("%u >> %02x%02x%02x%02x%02x%02x%02x%02x->%u:%u:%u:%u\r\n", num, lanDeviceList->DevID[0],
         lanDeviceList->DevID[1], lanDeviceList->DevID[2], lanDeviceList->DevID[3],
         lanDeviceList->DevID[4], lanDeviceList->DevID[5], lanDeviceList->DevID[6],
         lanDeviceList->DevID[7], lanDeviceList->LanIP[0], lanDeviceList->LanIP[1],
         lanDeviceList->LanIP[2], lanDeviceList->LanIP[3]);
}
#endif

static uint8_t iochubAbortClose = 0U;

/*
 * A TCP socket that is still in SYN_SENT cannot complete the normal four-way
 * close handshake, so WCHIOCHUB_Stop() leaves it allocated when the server is
 * unreachable.  Force an abandon close while stopping so the socket slot is
 * released and the service can be started again.
 */
static uint8_t IoCHub_SocketClose(uint8_t socketId, uint8_t mode)
{
  if (iochubAbortClose != 0U)
  {
    mode = TCP_CLOSE_ABANDON;
  }

  return WCHNET_SocketClose(socketId, mode);
}

void IoCHub_Init(void)
{
  IOCHUB_CONFIG Cfg = {0};
  uint8_t maxConnNum = MAX_CONNECT_NUM;

  if (maxConnNum > DEFAULT_MAX_CONNECT_NUM)
    maxConnNum = DEFAULT_MAX_CONNECT_NUM;
  Cfg.maxConnNum = maxConnNum;
  Cfg.frameSize = IOCHUB_FRAME_SIZE;
  Cfg.poolBufSize = IOCHUB_POOL_BUF_SIZE;
  Cfg.wndSize = IOCHUB_WND_SIZE;
  Cfg.wndTimeOut = IOCHUB_WND_TIMEOUT;
  Cfg.recvBufSize = IOCHUB_RECV_BUF_SIZE;
  Cfg.IoCHubBuf = IoCHubMemBuf;
  Cfg.pTcpSendF = TCP_Send;
  Cfg.pUdpSendF = UDP_Send;
  Cfg.pIoChubGetTimeIsr = WCHIOCHUB_GetTimeIsr;
  Cfg.pTcpConnectF = WCHNET_CreatTcpSocket;
  Cfg.pUdpConnectF = WCHNET_CreatUdpSocket;
  Cfg.pConnectCloseF = IoCHub_SocketClose;
  Cfg.pSessionStateCB = WCHIOCHUB_sessionStateCallBackP;
  Cfg.chipType = E_CH32V30x_D8C;

  WCHIOCHUB_Init(&Cfg);
  WCHIOCHUB_GetSDKVer(IocHub_VER);
  printf("IOCHUB_VER: V%u.%u.%u\r\n", IocHub_VER[0], IocHub_VER[1], IocHub_VER[2]);

  // WCHIOCHUB_SetAccessMode(1,SessionYzCode);
}

/*
 * GetDeviceSerState() only becomes true after the server login succeeds.  It
 * cannot be used to tell whether the service was started, because without a
 * reachable server it stays false while the sockets are already allocated.
 * Track the local start state so STOP always releases the sockets and a
 * repeated START does not create a second set.
 */
static uint8_t iochubStarted = 0U;

uint8_t IoCHub_IsStarted(void)
{
  return iochubStarted;
}

static void IoCHub_StartService(void)
{
  uint16_t status;

  if (iochubStarted != 0U)
  {
    return;
  }

  /* Mark the service as starting before the call: WCHIOCHUB_Start() creates
   * the TCP socket synchronously through pTcpConnectF. */
  iochubStarted = 1U;
  status = WCHIOCHUB_Start(wchIochubSerIp, wchIochubSerPort, wchIochubScrPort, localDeviceID,
                           logindeviceSecret, 0x00, 0x01, WCHIOCHUB_regCallback);
  if (status != 0U)
  {
    iochubStarted = 0U;
  }
}

static void IoCHub_StopService(void)
{
  if (iochubStarted == 0U)
  {
    return;
  }

  iochubAbortClose = 1U;
  (void)WCHIOCHUB_Stop();
  iochubAbortClose = 0U;
  iochubStarted = 0U;
}

void WCHIOCHUB_StartEn(void)
{
  IoCHub_StartService();
}

uint8_t CmpMemory(uint8_t *ptr1, uint8_t *ptr2, uint8_t cmdlen)
{
  while (cmdlen--)
  {
    if (*ptr1++ != *ptr2++)
    {
      return 0;
    }
  }
  return 1;
}

/*
 * Return the parameter that follows the first `sep` in `buf`, or NULL when the
 * separator is missing or nothing follows it. The AT port is an external
 * interface, so a malformed frame must not be able to walk off the buffer.
 */

char *AT_GetParam(char *buf, char sep)
{
  char *p = strchr(buf, sep);

  if (p == NULL)
  {
    return NULL;
  }
  p++;
  if (*p == '\0')
  {
    return NULL;
  }
  return p;
}

static int8_t AT_GetDigit(char *value)
{
  if ((value == NULL) || (value[0] < '0') || (value[0] > '9'))
  {
    return -1;
  }

  return (int8_t)(value[0] - '0');
}

static int8_t AT_GetSessionHandle(char *value)
{
  int8_t sessionId = AT_GetDigit(value);

  if (sessionId < 0)
  {
    return -1;
  }

  if (((uint8_t)sessionId >= MAX_CONNECT_NUM) || ((uint8_t)sessionId >= DEFAULT_MAX_CONNECT_NUM))
  {
    return -1;
  }

  return sessionId;
}

void Uart1Action(uint8_t *buf, uint8_t len)
{
  uint8_t i = 0;

  uint8_t cmd0[] = "IOCAT+SDKVER";
  uint8_t cmd1[] = "IOCAT+NATTYPE";
  uint8_t cmd2[] = "IOCAT+TRANSTYPE=";
  uint8_t cmd3[] = "IOCAT+START";
  uint8_t cmd4[] = "IOCAT+STOP";
  uint8_t cmd5[] = "IOCAT+LOCALID";
  uint8_t cmd6[] = "IOCAT+ACCESSMODE=";
  uint8_t cmd7[] = "IOCAT+ACCESSMODE";
  uint8_t cmd8[] = "IOCAT+Open=";
  uint8_t cmd9[] = "IOCAT+Close=";
  uint8_t cmd10[] = "IOCAT+DATA=";
  uint8_t cmd11[] = "IOCAT+DATA";
#if LAN_SCAN_FUNC_ENABLE
  uint8_t cmd12[] = "IOCAT+SETLANSCAN=";
  uint8_t cmd13[] = "IOCAT+LANSCAN=";
#endif
  uint8_t cmd14[] = "IOCAT+NODEID=";
  uint8_t cmd15[] = "IOCAT+NODEIP=";
  uint8_t cmdLen[16] = {
      [0] = sizeof(cmd0) - 1U,  [1] = sizeof(cmd1) - 1U,  [2] = sizeof(cmd2) - 1U,
      [3] = sizeof(cmd3) - 1U,  [4] = sizeof(cmd4) - 1U,  [5] = sizeof(cmd5) - 1U,
      [6] = sizeof(cmd6) - 1U,  [7] = sizeof(cmd7) - 1U,  [8] = sizeof(cmd8) - 1U,
      [9] = sizeof(cmd9) - 1U,  [10] = sizeof(cmd10) - 1U, [11] = sizeof(cmd11) - 1U,
#if LAN_SCAN_FUNC_ENABLE
      [12] = sizeof(cmd12) - 1U, [13] = sizeof(cmd13) - 1U,
#endif
      [14] = sizeof(cmd14) - 1U, [15] = sizeof(cmd15) - 1U,
  };
  uint8_t *cmdPtr[16] = {0};

  cmdPtr[0] = &cmd0[0];
  cmdPtr[1] = &cmd1[0];
  cmdPtr[2] = &cmd2[0];
  cmdPtr[3] = &cmd3[0];
  cmdPtr[4] = &cmd4[0];
  cmdPtr[5] = &cmd5[0];
  cmdPtr[6] = &cmd6[0];
  cmdPtr[7] = &cmd7[0];
  cmdPtr[8] = &cmd8[0];
  cmdPtr[9] = &cmd9[0];
  cmdPtr[10] = &cmd10[0];
  cmdPtr[11] = &cmd11[0];
#if LAN_SCAN_FUNC_ENABLE
  cmdPtr[12] = &cmd12[0];
  cmdPtr[13] = &cmd13[0];
#endif
  cmdPtr[14] = &cmd14[0];
  cmdPtr[15] = &cmd15[0];
  for (i = 0; i < sizeof(cmdLen); i++)
  {
    if ((cmdPtr[i] != NULL) && (len >= cmdLen[i]))
    {
      if (CmpMemory(buf, cmdPtr[i], cmdLen[i]))
      {
        break;
      }
    }
  }

  switch (i)
  {
    case 0: // IOCAT+SDKVER
      Uart1Write("IOCAT+SDKVER_OK\r\n");
      WCHIOCHUB_GetSDKVer(IocHub_VER);
      Uart1Write("SDKVER: V%u.%u.%u\r\n", IocHub_VER[0], IocHub_VER[1], IocHub_VER[2]);

      break;
    case 1: // IOCAT+NATTYPE
      Uart1Write("IOCAT+NATTYPE_OK\r\n");
      printf("NATTYPE: %x\r\n", WCHIOCHUB_GetNATType());

      break;
    case 2: // IOCAT+TRANSTYPE=0
    {
      char *pDev = AT_GetParam((char *)buf, '=');
      int8_t sessionId = AT_GetSessionHandle(pDev);
      if (sessionId < 0)
      {
        Uart1Write("IOCAT+PARAM_ERR\r\n");
        break;
      }
      Uart1Write("IOCAT+TRANSTYPE_OK\r\n");
      Uart1Write("sessionHdl:%c,TransferType: %u\r\n", *pDev,
                 WCHIOCHUB_GetTransferType((uint8_t)sessionId));
    }
    break;
    case 3: // IOCAT+START
    {
      Uart1Write("IOCAT+START_OK\r\n");
      IoCHub_StartService();
    }
    break;
    case 4: // IOCAT+STOP
    {
      Uart1Write("IOCAT+STOP_OK\r\n");
      IoCHub_StopService();
    }
    break;
    case 5: // IOCAT+LOCALID
    {
      uint8_t nodeID[8] = {0};
      Uart1Write("IOCAT+LOCALID_OK\r\n");
      WCHIOCHUB_GetLocalID(nodeID);
      Uart1Write("nodeID = %02x%02x%02x%02x%02x%02x%02x%02x\r\n", nodeID[0], nodeID[1], nodeID[2],
                 nodeID[3], nodeID[4], nodeID[5], nodeID[6], nodeID[7]);
    }
    break;
    case 6: // IOCAT+ACCESSMODE=1,a2345678
    {
      char *accessMode = AT_GetParam((char *)buf, '=');
      char *YzCode = AT_GetParam((char *)buf, ',');
      int8_t accessModeValue = AT_GetDigit(accessMode);
      /* The library always copies eight key bytes, so a shorter parameter
       * would make it read past the end of the AT frame. */
      if ((accessModeValue < 1) || (accessModeValue > 2) || (YzCode == NULL) ||
          (strlen(YzCode) < 8U))
      {
        Uart1Write("IOCAT+PARAM_ERR\r\n");
        break;
      }
      Uart1Write("IOCAT+ACCESSMODE=_OK\r\n");
      WCHIOCHUB_SetAccessMode((uint8_t)accessModeValue, (uint8_t *)YzCode);
    }
    break;
    case 7: // IOCAT+ACCESSMODE
    {
      Uart1Write("IOCAT+ACCESSMODE_OK\r\n");
      uint8_t accessMode;
      uint8_t YzCode[9] = {0};
      WCHIOCHUB_GetAccessMode(&accessMode, YzCode);
      Uart1Write("accessMode = %u\r\n", accessMode);
      Uart1Write("YzCode = %s\r\n", YzCode);
    }
    break;
    case 8: // IOCAT+Open=72725dd1070ed332,12345678
    {
      uint8_t hNodeid[8] = {0};
      IoCHubHANDLE pDev;
      char *aNodeid = AT_GetParam((char *)buf, '=');
      char *YzCode = AT_GetParam((char *)buf, ',');
      if ((aNodeid == NULL) || (YzCode == NULL))
      {
        Uart1Write("IOCAT+PARAM_ERR\r\n");
        break;
      }
      /*iochub_ascii2Hex reads 16 characters, they all have to sit in front
       *of the comma so that the read stays inside the AT buffer.*/
      if ((YzCode - aNodeid) < 17)
      {
        Uart1Write("IOCAT+PARAM_ERR\r\n");
        break;
      }
      /* WCHIOCHUB_OpenSession always copies eight key bytes. */
      if (strlen(YzCode) < 8U)
      {
        Uart1Write("IOCAT+PARAM_ERR\r\n");
        break;
      }
      Uart1Write("IOCAT+Open=OK\r\n");
      iochub_ascii2Hex((uint8_t *)aNodeid, 16, hNodeid);
      WCHIOCHUB_OpenSession(&pDev, hNodeid, (uint8_t *)YzCode);
      Uart1Write("sessionHdl = %u\r\n", pDev);
    }
    break;
    case 9: // IOCAT+Close=
    {
      char *pDev = AT_GetParam((char *)buf, '=');
      int8_t sessionId = AT_GetSessionHandle(pDev);
      if (sessionId < 0)
      {
        Uart1Write("IOCAT+PARAM_ERR\r\n");
        break;
      }
      Uart1Write("IOCAT+Close=OK\r\n");
      Uart1Write("pDev:%d\r\n", sessionId);
      WCHIOCHUB_CloseSession((IoCHubHANDLE)sessionId);
    }
    break;
    case 10: // IOCAT+DATA=
    {
      char *pDev = AT_GetParam((char *)buf, '=');
      char *sendData = AT_GetParam((char *)buf, ',');
      int8_t sessionId = AT_GetSessionHandle(pDev);
      uint16_t len;
      if ((sessionId < 0) || (sendData == NULL))
      {
        Uart1Write("IOCAT+PARAM_ERR\r\n");
        break;
      }
      len = strlen(sendData);
      Uart1Write("IOCAT+DATA=_OK\r\n");
      WCHIOCHUB_DataSend((IoCHubHANDLE)sessionId, (uint8_t *)sendData, &len);
    }
    break;
    case 11: // IOCAT+DATA
    {
      Uart1Write("IOCAT+DATA_OK\r\n");
    }
    break;
#if LAN_SCAN_FUNC_ENABLE
    case 12: // IOCAT+SETLANSCAN=1;
    {
      char *pValue = AT_GetParam((char *)buf, '=');
      int8_t scanEnable = AT_GetDigit(pValue);
      if ((scanEnable < 0) || (scanEnable > 1))
      {
        Uart1Write("IOCAT+PARAM_ERR\r\n");
        break;
      }
      Uart1Write("IOCAT+SETLANSCAN=_OK\r\n");
      WCHIOCHUB_SetLanScan(WCHIOCHUB_lanScanCallBackP, lanDeviceInf, lanDeviceListMaxNum,
                           (uint8_t)scanEnable);
    }
    break;
    case 13: // IOCAT+LANSCAN=10;
    {
      char *scantime = AT_GetParam((char *)buf, '=');
      if (scantime == NULL)
      {
        Uart1Write("IOCAT+PARAM_ERR\r\n");
        break;
      }
      uint8_t scanSeconds = (uint8_t)atoi(scantime);
      Uart1Write("IOCAT+LANSCAN=_OK\r\n");
      WCHIOCHUB_LanScan(scanSeconds);
    }
    break;
#endif
    case 14: // IOCAT+NODEID=0
    {
      uint8_t nodeID[8] = {0};
      char *pDev = AT_GetParam((char *)buf, '=');
      int8_t sessionId = AT_GetSessionHandle(pDev);
      if (sessionId < 0)
      {
        Uart1Write("IOCAT+PARAM_ERR\r\n");
        break;
      }
      Uart1Write("IOCAT+NODEID_OK\r\n");
      WCHIOCHUB_GetNodeID((IoCHubHANDLE)sessionId, nodeID);
      Uart1Write("nodeID = %02x%02x%02x%02x%02x%02x%02x%02x\r\n", nodeID[0], nodeID[1], nodeID[2],
                 nodeID[3], nodeID[4], nodeID[5], nodeID[6], nodeID[7]);
    }
    break;

    case 15: // IOCAT+NODEIP=0
    {
      uint8_t nodeIP[4] = {0};
      char *pDev = AT_GetParam((char *)buf, '=');
      int8_t sessionId = AT_GetSessionHandle(pDev);
      if (sessionId < 0)
      {
        Uart1Write("IOCAT+PARAM_ERR\r\n");
        break;
      }
      Uart1Write("IOCAT+NODEIP_OK\r\n");
      WCHIOCHUB_GetNodeIP((IoCHubHANDLE)sessionId, nodeIP);
      Uart1Write("nodeIP =  %d.%d.%d.%d\r\n", nodeIP[0], nodeIP[1], nodeIP[2], nodeIP[3]);
    }
    break;
    default:
      break;
  }
}

void ClearUSART_RX_BUF(void)
{
  uint8_t i = 0;
  for (i = 0; i < USART_REC_LEN; i++)
  {
    USART_RX_BUF[i] = 0;
  }
}

void Uart1Write(char *fmt, ...)
{
  va_list ap;
  uint16_t length;

  va_start(ap, fmt);
  /*vsnprintf instead of vsprintf: an over long log line must be
   * truncated, never allowed to run past USART_TX_BUF.*/
  length = (uint16_t)vsnprintf((char *)USART_TX_BUF, sizeof(USART_TX_BUF), fmt, ap);
  va_end(ap);
  if (length > (sizeof(USART_TX_BUF) - 1U))
  {
    length = sizeof(USART_TX_BUF) - 1U;
  }

  (void)HAL_UART_Transmit(&huart1, USART_TX_BUF, length, HAL_MAX_DELAY);
}

uint8_t Uart1Read(uint8_t *buf, uint8_t len)
{
  uint8_t i;
  uint16_t cntRxd = 0;

  USART_RX_STA &= 0x3FFF;
  cntRxd = USART_RX_STA;
  if (len > (uint8_t)cntRxd)
  {
    len = (uint8_t)cntRxd;
  }

  for (i = 0; i < len; i++)
  {
    buf[i] = USART_RX_BUF[i];
  }

  return (len);
}

void AT_Process(void)
{
  uint8_t buf[41] = {0}; /*one byte is kept for the terminator*/
  uint8_t len = 0;

  /*The RX interrupt is masked while the frame is taken over:
   * uart1_isr updates USART_RX_STA/USART_RX_BUF and must not clear
   * them mid-frame.*/
  __HAL_UART_DISABLE_IT(&huart1, UART_IT_RXNE);
  if ((USART_RX_STA & 0x8000))
  {
    len = Uart1Read(buf, sizeof(buf) - 1);
    ClearUSART_RX_BUF();
    USART_RX_STA = 0;
  }
  __HAL_UART_ENABLE_IT(&huart1, UART_IT_RXNE);

  if (len)
  {
    Uart1Action(buf, len);
  }
}

void uart1_isr(void)
{
  uint8_t data;
  if (__HAL_UART_GET_FLAG(&huart1, UART_FLAG_RXNE) != RESET)
  {
    data = (uint8_t)huart1.Instance->DATAR;

    if ((USART_RX_STA & 0x8000) == 0)
    {
      if (USART_RX_STA & 0x4000)
      {
        if (data != 0x0AU)
          USART_RX_STA = 0;
        else
          USART_RX_STA |= 0x8000;
      }
      else
      {
        if (data == 0x0DU)
          USART_RX_STA |= 0x4000;
        else
        {
          USART_RX_BUF[USART_RX_STA & 0x3FFFU] = data;
          USART_RX_STA++;
          if (USART_RX_STA > (USART_REC_LEN - 1))
            USART_RX_STA = 0;
        }
      }
    }
  }
}
