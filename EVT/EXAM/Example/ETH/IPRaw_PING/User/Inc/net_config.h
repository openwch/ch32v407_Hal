/**
  ******************************************************************************
  * @file    net_config.h
  * @brief   WCHNET protocol stack configuration for the IPRaw_PING example.
  ******************************************************************************
  * @attention
  *
  * This file defines the memory layout shared by eth_driver.c and the
  * precompiled WCHNET library. The MAC descriptor counts are fixed at the
  * values required by the library: 2 transmit and 7 receive descriptors.
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __NET_CONFIG_H
#define __NET_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

/* Socket configuration ------------------------------------------------------*/
#define WCHNET_NUM_IPRAW              1   /*!< Number of IPRAW connections            */
#define WCHNET_NUM_UDP                0   /*!< Number of UDP connections              */
#define WCHNET_NUM_TCP                0   /*!< Number of TCP connections              */
#define WCHNET_NUM_TCP_LISTEN         0   /*!< Number of TCP listening sockets        */

#define WCHNET_MAX_SOCKET_NUM         (WCHNET_NUM_IPRAW + WCHNET_NUM_UDP + \
                                       WCHNET_NUM_TCP + WCHNET_NUM_TCP_LISTEN)

#define WCHNET_TCP_MSS                1460   /*!< TCP maximum segment size               */
#define WCHNET_NUM_POOL_BUF           (WCHNET_NUM_TCP * 2 + 2) /*!< Receive queues */

/* MAC queue configuration ---------------------------------------------------*/
#define ETH_TXBUFNB                   2U                  /*!< Number of Tx descriptors */
#define ETH_RXBUFNB                   7U                  /*!< Number of Rx descriptors */

/* ch32v407_hal_conf.h dimensions the HAL descriptor arrays; the two files
   must not drift apart because ETH_HandleTypeDef crosses translation units. */
#if defined(ETH_TX_DESC_CNT) && (ETH_TX_DESC_CNT != ETH_TXBUFNB)
#error "ETH_TX_DESC_CNT in ch32v407_hal_conf.h differs from ETH_TXBUFNB"
#endif

#if defined(ETH_RX_DESC_CNT) && (ETH_RX_DESC_CNT != ETH_RXBUFNB)
#error "ETH_RX_DESC_CNT in ch32v407_hal_conf.h differs from ETH_RXBUFNB"
#endif

#ifndef ETH_MAX_PACKET_SIZE
#define ETH_RX_BUF_SZE                1520U               /*!< Rx buffer, multiple of 4 */
#define ETH_TX_BUF_SZE                1520U               /*!< Tx buffer, multiple of 4 */
#else
#define ETH_RX_BUF_SZE                ETH_MAX_PACKET_SIZE
#define ETH_TX_BUF_SZE                ETH_MAX_PACKET_SIZE
#endif

/* Functional configuration --------------------------------------------------*/
#define WCHNET_PING_ENABLE            1   /*!< Respond to ICMP echo requests          */
#define TCP_RETRY_COUNT               20  /*!< Number of TCP retransmissions          */
#define TCP_RETRY_PERIOD              10  /*!< Retransmission period, 50 ms units     */
#define SOCKET_SEND_RETRY             0   /*!< Retry a failed socket send             */
#define HARDWARE_CHECKSUM_CONFIG      0   /*!< Hardware checksum insertion            */
#define FINE_DHCP_PERIOD              8   /*!< Fine DHCP period, 250 ms units         */
#define CFG0_TCP_SEND_COPY            1   /*!< Copy data on TCP send                  */
#define CFG0_TCP_RECV_COPY            1   /*!< Copy data on TCP receive               */
#define CFG0_TCP_OLD_DELETE           0   /*!< Delete the oldest TCP connection       */
#define CFG0_IP_REASS_PBUFS           0   /*!< Number of reassembly PBUFs             */
#define CFG0_TCP_DEALY_ACK_DISABLE    1   /*!< Disable delayed ACK                    */

/* Memory configuration ------------------------------------------------------*/
#define RECE_BUF_LEN                  (WCHNET_TCP_MSS * 2) /*!< Socket receive buffer */

#define WCHNET_NUM_PBUF               WCHNET_NUM_POOL_BUF
#define WCHNET_NUM_TCP_SEG            (WCHNET_NUM_TCP * 2)

#define WCHNET_MEM_HEAP_SIZE          (((WCHNET_TCP_MSS + 0x10 + 54 + 8) * WCHNET_NUM_TCP_SEG) + \
                                       ETH_TX_BUF_SZE + 64 + (2 * 0x18))

#define WCHNET_NUM_ARP_TABLE          50   /*!< Number of ARP entries                  */
#define WCHNET_MEM_ALIGNMENT          4U   /*!< 4-byte alignment                       */
#define WCHNETTIMERPERIOD            10U  /*!< Stack time base, in ms                 */

#if CFG0_IP_REASS_PBUFS
#define WCHNET_NUM_IP_REASSDATA       2
#define WCHNET_SIZE_POOL_BUF          (((1500 + 14 + 4) + 3) & ~3)
#else
#define WCHNET_NUM_IP_REASSDATA       0
#define WCHNET_SIZE_POOL_BUF          (((WCHNET_TCP_MSS + 40 + 14 + 4) + 3) & ~3)
#endif

/* Consistency checks --------------------------------------------------------*/
#if (WCHNET_NUM_POOL_BUF * WCHNET_SIZE_POOL_BUF) < ETH_RX_BUF_SZE
#error "WCHNET_NUM_POOL_BUF or WCHNET_TCP_MSS too small for ETH_RX_BUF_SZE"
#endif

#if WCHNET_NUM_TCP_LISTEN && !WCHNET_NUM_TCP
#error "WCHNET_NUM_TCP must be at least 1 when a listening socket exists"
#endif

#if ((WCHNET_MEM_ALIGNMENT % 4U) != 0U) || (WCHNET_MEM_ALIGNMENT == 0U)
#error "WCHNET_MEM_ALIGNMENT must be a non-zero multiple of 4"
#endif

#if (WCHNET_TCP_MSS > 1460U) || (WCHNET_TCP_MSS < 60U)
#error "WCHNET_TCP_MSS must be in the 60..1460 range"
#endif

#if (WCHNET_NUM_ARP_TABLE > 0x7FU) || (WCHNET_NUM_ARP_TABLE < 1U)
#error "WCHNET_NUM_ARP_TABLE must be in the 1..127 range"
#endif

#if (WCHNETTIMERPERIOD > 50U)
#error "WCHNETTIMERPERIOD must be lower than 50 ms"
#endif

/* Stack configuration words. The bit positions are fixed by libwchnet.a. */
#define WCHNET_MISC_CONFIG0           (((CFG0_TCP_SEND_COPY) << 0) | \
                                       ((CFG0_TCP_RECV_COPY) << 1) | \
                                       ((CFG0_TCP_OLD_DELETE) << 2) | \
                                       ((CFG0_IP_REASS_PBUFS) << 3) | \
                                       ((CFG0_TCP_DEALY_ACK_DISABLE) << 8))

#define WCHNET_MISC_CONFIG1           (((WCHNET_MAX_SOCKET_NUM) << 0) | \
                                       ((WCHNET_PING_ENABLE) << 13) | \
                                       ((TCP_RETRY_COUNT) << 14) | \
                                       ((TCP_RETRY_PERIOD) << 19) | \
                                       ((SOCKET_SEND_RETRY) << 25) | \
                                       ((HARDWARE_CHECKSUM_CONFIG) << 26) | \
                                       ((FINE_DHCP_PERIOD) << 27))

#ifdef __cplusplus
}
#endif

#endif /* __NET_CONFIG_H */
