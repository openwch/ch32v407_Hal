/*
 * app_net.c
 *
 * WCHNET glue for the IoCHub demo. The Ethernet MAC/DMA is owned by the HAL
 * driver layer (eth_driver.c); this file only creates sockets and dispatches
 * the events the WCHNET library reports.
 */

/* Includes ------------------------------------------------------------------*/
#include <stdio.h>
#include <string.h>

#include "main.h"
#include "app_iochub.h"
#include "app_net.h"
#include "wchiochub.h"

/* Private define ------------------------------------------------------------*/
#define KEEPLIVE_ENABLE

/* External variables --------------------------------------------------------*/
extern ETH_HandleTypeDef heth;

/* Private variables ---------------------------------------------------------*/
static uint8_t s_macAddr[6];
static uint8_t s_socket[WCHNET_MAX_SOCKET_NUM];
static uint8_t s_socketRecvBuf[WCHNET_MAX_SOCKET_NUM][RECE_BUF_LEN];
static uint8_t s_rxBuf[RECE_BUF_LEN];

uint8_t IPAddr[4] = {192U, 168U, 1U, 10U};
uint8_t GWIPAddr[4] = {192U, 168U, 1U, 1U};
uint8_t IPMask[4] = {255U, 255U, 255U, 0U};
uint8_t DESIP[4] = {192U, 168U, 1U, 100U};

uint8_t dhcpflag;

/* Private function prototypes -----------------------------------------------*/
static void App_StopIfError(uint8_t error);
static void App_PrintMacAddress(const uint8_t *macAddr);
static void App_HandleSocketInt(uint8_t socketId, uint8_t intStat);
static uint8_t App_FindUdpSocket(uint32_t srcport);

/* Private functions ---------------------------------------------------------*/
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
 * @brief  Print the MAC address on one line.
 * @param  macAddr: pointer to the six MAC bytes.
 * @retval None
 */
static void App_PrintMacAddress(const uint8_t *macAddr)
{
  uint8_t i;

  (void)printf("mac addr:");
  for (i = 0U; i < 6U; i++)
  {
    (void)printf("%02X ", (unsigned int)macAddr[i]);
  }
  (void)printf("\r\n");
}

/**
 * @brief  Find an open UDP socket bound to a local port.
 * @param  srcport: local port.
 * @retval socket identifier, or 0xFF when the port is not bound.
 */
static uint8_t App_FindUdpSocket(uint32_t srcport)
{
  uint8_t i;

  for (i = 0U; i < WCHNET_MAX_SOCKET_NUM; i++)
  {
    if ((SocketInf[i].ProtoType == PROTO_TYPE_UDP) && (SocketInf[i].SourPort == srcport) &&
        (SocketInf[i].SockStatus == SOCK_STAT_OPEN))
    {
      return i;
    }
  }

  return 0xFFU;
}

/**
 * @brief  UDP receive callback: remember the peer and hand the payload to
 *         the IoCHub protocol layer.
 * @param  socinf: socket information (unused).
 * @param  ipaddr: source IPv4 address in network byte order.
 * @param  port: source UDP port.
 * @param  buf: received payload.
 * @param  len: payload length.
 * @retval None
 */
static void App_UdpCallback(SOCK_INF *socinf, uint32_t ipaddr, uint16_t port, uint8_t *buf,
                            uint32_t len)
{
  (void)socinf;
  (void)memcpy(udpAddr.addr, &ipaddr, 4U);
  udpAddr.port = port;
  WCHIOCHUB_NetDataToUsrData(buf, len);
}

/**
 * @brief  Dispatch socket events.
 * @param  socketId: socket identifier.
 * @param  intStat: socket event flags.
 * @retval None
 */
static void App_HandleSocketInt(uint8_t socketId, uint8_t intStat)
{
  uint32_t len;

  if ((intStat & SINT_STAT_RECV) != 0U)
  {
    len = WCHNET_SocketRecvLen(socketId, NULL);
    (void)WCHNET_SocketRecv(socketId, s_rxBuf, &len);
    WCHIOCHUB_NetDataToUsrData(s_rxBuf, len);
  }

  if ((intStat & SINT_STAT_CONNECT) != 0U)
  {
#ifdef KEEPLIVE_ENABLE
    (void)WCHNET_SocketSetKeepLive(socketId, 1U);
#endif
    (void)printf("TCP CONNECT SUCCESS, Socketid: %d TCP_SOUR_Port:%u\r\n", (int)socketId,
                 (unsigned int)iochubScrPort);
    (void)WCHNET_ModifyRecvBuf(socketId, (uint32_t)s_socketRecvBuf[socketId], RECE_BUF_LEN);
    if (iochubScrPort == SocketInf[socketId].SourPort)
    {
      SocketIdForSer = socketId;
      socketIsSucc |= 0x01U;
    }
    (void)printf("socketIsSucc: %d\r\n", (int)socketIsSucc);
  }

  if ((intStat & SINT_STAT_DISCONNECT) != 0U)
  {
    (void)printf("TCP Disconnect\r\n");
    socketIsSucc &= (uint8_t)~0x01U;
  }

  if ((intStat & SINT_STAT_TIM_OUT) != 0U)
  {
    (void)printf("TCP Timeout\r\n");
    socketIsSucc &= (uint8_t)~0x01U;
  }
}

/**
 * @brief  Handle the global events raised by the WCHNET library.
 * @retval None
 */
void WCHNET_HandleGlobalInt(void)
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
    if ((phyStatus & PHY_LINK_SUCCESS) != 0U)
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
        App_HandleSocketInt(i, socketInt);
      }
    }
  }
}

/**
 * @brief  UDP send helper used by the IoCHub protocol layer.
 * @param  socketid: socket identifier.
 * @param  buf: payload to send.
 * @param  slen: payload length.
 * @param  dstIP: destination IPv4 address.
 * @param  port: destination UDP port.
 * @retval WCHNET error code.
 */
uint8_t UDP_Send(uint8_t socketid, uint8_t *buf, uint32_t slen, uint8_t *dstIP, uint16_t port)
{
  uint32_t sendlen = slen;

  return WCHNET_SocketUdpSendTo(socketid, buf, &sendlen, dstIP, port);
}

/**
 * @brief  TCP send helper used by the IoCHub protocol layer.
 * @param  socketid: socket identifier.
 * @param  buf: payload to send.
 * @param  len: payload length.
 * @retval WCHNET error code.
 */
uint8_t TCP_Send(uint8_t socketid, uint8_t *buf, uint32_t len)
{
  uint32_t sendlen = len;

  return WCHNET_SocketSend(socketid, buf, &sendlen);
}

/**
 * @brief  Create and connect a TCP socket.
 * @param  srcport: local port.
 * @param  desport: remote port.
 * @param  desIP: remote IPv4 address.
 * @param  socketId: output socket identifier.
 * @retval None
 */
void WCHNET_CreatTcpSocket(uint32_t srcport, uint32_t desport, uint8_t *desIP, uint8_t *socketId)
{
  SOCK_INF socketInfo;
  uint8_t status;

  /* WCHIOCHUB_Stop() cannot cancel the library's automatic reconnect timer.
   * Refuse the reconnect attempt once the service has been stopped so the TCP
   * slot stays free for the next IOCAT+START. */
  if (IoCHub_IsStarted() == 0U)
  {
    *socketId = 0xFFU;
    return;
  }

  (void)memset(&socketInfo, 0, sizeof(socketInfo));
  (void)memcpy(socketInfo.IPAddr, desIP, 4U);
  socketInfo.DesPort = desport;
  socketInfo.SourPort = srcport;
  socketInfo.ProtoType = PROTO_TYPE_TCP;
  socketInfo.RecvBufLen = RECE_BUF_LEN;

  status = WCHNET_SocketCreat(socketId, &socketInfo);
  App_StopIfError(status);
  if (status != WCHNET_ERR_SUCCESS)
  {
    return;
  }

  status = WCHNET_SocketConnect(*socketId);
  App_StopIfError(status);
}

/**
 * @brief  Create a UDP socket and attach the IoCHub receive callback.
 * @param  srcport: local port.
 * @param  socketId: output socket identifier.
 * @retval None
 */
void WCHNET_CreatUdpSocket(uint32_t srcport, uint8_t *socketId)
{
  SOCK_INF socketInfo;
  uint8_t status;
  uint8_t existingSocket;

  /* WCHIOCHUB_Init() creates the LAN discovery socket (port 10000) and
   * WCHIOCHUB_Start() asks for the same port again. Creating it a second time
   * fails with "address in use" and leaves the UDP memory pool unavailable for
   * the P2P socket, so reuse the existing binding instead. */
  existingSocket = App_FindUdpSocket(srcport);
  if (existingSocket != 0xFFU)
  {
    *socketId = existingSocket;
    return;
  }

  (void)memset(&socketInfo, 0, sizeof(socketInfo));
  socketInfo.SourPort = srcport;
  socketInfo.ProtoType = PROTO_TYPE_UDP;
  socketInfo.RecvBufLen = RECE_BUF_LEN;
  socketInfo.AppCallBack = App_UdpCallback;

  status = WCHNET_SocketCreat(socketId, &socketInfo);
  App_StopIfError(status);
  if (status != WCHNET_ERR_SUCCESS)
  {
    return;
  }

  (void)WCHNET_ModifyRecvBuf(*socketId, (uint32_t)s_socketRecvBuf[*socketId], RECE_BUF_LEN);
}

/**
 * @brief  DHCP callback. The IoCHub service is started once a lease is
 *         available.
 * @param  status: DHCP status (0 = success).
 * @param  arg: DHCP option payload.
 * @retval 0 on success, 1 on failure.
 */
uint8_t WCHNET_DHCPCallBack(uint8_t status, void *arg)
{
  uint8_t *options = (uint8_t *)arg;

  dhcpflag = 1U;
  if (status != 0U)
  {
    (void)printf("DHCP Fail %02x\r\n", (unsigned int)status);
    (void)printf("IPAddr   = %u.%u.%u.%u\r\n", (unsigned int)IPAddr[0], (unsigned int)IPAddr[1],
                 (unsigned int)IPAddr[2], (unsigned int)IPAddr[3]);
    (void)WCHNET_DHCPStop();
    (void)memcpy(localIP, IPAddr, 4U);
    /* Fall back to the static address and still let main() start IoCHub:
     * dhcpflag == 2 is the only value the main loop reacts to, leaving it at
     * 1 here kept the service disabled after a failed lease. */
    dhcpflag = 2U;
    return 1U;
  }

  (void)printf("DHCP Success\r\n");
  (void)memcpy(IPAddr, options, 4U);
  (void)memcpy(GWIPAddr, &options[4], 4U);
  (void)memcpy(IPMask, &options[8], 4U);
  (void)printf("IPAddr   = %u.%u.%u.%u\r\n", (unsigned int)IPAddr[0], (unsigned int)IPAddr[1],
               (unsigned int)IPAddr[2], (unsigned int)IPAddr[3]);
  (void)printf("GWIPAddr = %u.%u.%u.%u\r\n", (unsigned int)GWIPAddr[0], (unsigned int)GWIPAddr[1],
               (unsigned int)GWIPAddr[2], (unsigned int)GWIPAddr[3]);
  (void)printf("IPMask   = %u.%u.%u.%u\r\n", (unsigned int)IPMask[0], (unsigned int)IPMask[1],
               (unsigned int)IPMask[2], (unsigned int)IPMask[3]);
  (void)printf("DNS1     = %u.%u.%u.%u\r\n", (unsigned int)options[12], (unsigned int)options[13],
               (unsigned int)options[14], (unsigned int)options[15]);
  (void)printf("DNS2     = %u.%u.%u.%u\r\n", (unsigned int)options[16], (unsigned int)options[17],
               (unsigned int)options[18], (unsigned int)options[19]);

  (void)WCHNET_DHCPStop();
  dhcpflag = 2U;
  (void)memcpy(localIP, IPAddr, 4U);
  return 0U;
}

/* Exported functions --------------------------------------------------------*/
/**
 * @brief  Start the Ethernet library and the DHCP client.
 * @retval None
 */
void NET_Init(void)
{
  uint8_t status;
  uint8_t i;

  (void)printf("net version:%x\r\n", (unsigned int)WCHNET_GetVer());
  if (WCHNET_LIB_VER != WCHNET_GetVer())
  {
    (void)printf("version error.\r\n");
  }

  WCHNET_GetMacAddr(s_macAddr);
  App_PrintMacAddress(s_macAddr);

  status = ETH_LibInit(&heth, IPAddr, GWIPAddr, IPMask, s_macAddr);
  App_StopIfError(status);
  if (status != WCHNET_ERR_SUCCESS)
  {
    (void)printf("WCHNET_LibInit failed, halted\r\n");
    Error_Handler();
  }
  (void)printf("WCHNET_LibInit Success\r\n");

#ifdef KEEPLIVE_ENABLE
  {
    struct _KEEP_CFG cfg;

    cfg.KLIdle = 20000U;
    cfg.KLIntvl = 15000U;
    cfg.KLCount = 9U;
    WCHNET_ConfigKeepLive(&cfg);
  }
#endif

  for (i = 0U; i < WCHNET_MAX_SOCKET_NUM; i++)
  {
    s_socket[i] = 0xFFU;
  }

  status = WCHNET_DHCPStart(WCHNET_DHCPCallBack);
  App_StopIfError(status);
}
