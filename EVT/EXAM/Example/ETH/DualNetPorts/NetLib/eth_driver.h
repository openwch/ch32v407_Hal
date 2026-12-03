/**
  ******************************************************************************
  * @file    eth_driver.h
  * @brief   WCHNET protocol stack interface for the CH32V407 dual-port Ethernet.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef ETH_DRIVER_H
#define ETH_DRIVER_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

#include "ch32v407_hal.h"
#include "wchnet.h"

/* Exported constants --------------------------------------------------------*/
#define PHY_ADDRESS                 1U          /*!< Built-in PHY MDIO address            */

#ifndef WCHNETTIMERPERIOD
#define WCHNETTIMERPERIOD           10U         /*!< WCHNET tick period, in milliseconds  */
#endif

/* PHY basic registers */
#define ETH_PHY_BCR                 0x00U       /*!< Basic control register               */
#define ETH_PHY_BSR                 0x01U       /*!< Basic status register                */
#define ETH_PHY_ANAR                0x04U       /*!< Auto-negotiation advertisement       */
#define ETH_PHY_ANLPAR              0x05U       /*!< Link partner ability                 */
#define ETH_PHY_PAG_SEL             0x1FU       /*!< Page select                          */
#define ETH_PHY_PAGE0               0x00U       /*!< PHY register page 0                  */
#define ETH_PHY_PAGE7               0x07U       /*!< PHY register page 7                  */

/* WCHNET adapter return codes */
#define ETH_ERROR                   0x00000000U /*!< WCHNET transmit failed               */
#define ETH_SUCCESS                 0x00000001U /*!< WCHNET transmit accepted             */

/* PHY page 0 registers */
#define ETH_PHY_STATUS              0x1AU       /*!< Page 0 link status                   */
#define ETH_PHY_INTERRUPT_IND       0x1EU       /*!< Page 0 interrupt indication          */

/* PHY page 7 registers */
#define ETH_PHY_INTERRUPT_MASK      0x13U       /*!< Page 7 interrupt mask                */
#define ETH_PHY_LED_CTRL            0x15U       /*!< Page 7 LED control                   */

/* PHY register bits */
#define ETH_PHY_BCR_RESET           0x8000U     /*!< BCR bit 15: software reset           */
#define ETH_PHY_BCR_AUTONEG         0x1000U     /*!< BCR bit 12: auto-negotiation enable  */
#define ETH_PHY_BSR_LINK            0x0004U     /*!< BSR bit 2: valid link                */
#define ETH_PHY_BSR_AUTONEG_DONE    0x0020U     /*!< BSR bit 5: auto-negotiation complete */
#define ETH_PHY_STATUS_100M         0x0008U     /*!< Page 0 status bit 3: 100 Mbit/s      */
#define ETH_PHY_STATUS_FULLDUPLEX   0x0002U     /*!< Page 0 status bit 1: full duplex     */

/* PHY_CR bits (MAC block, offset 0x80) */
#define ETH_PHY_CR_RSTN             0x80000000U /*!< bit 31: PHY out of reset             */
#define ETH_PHY_CR_PD               0x40000000U /*!< bit 30: PHY power down               */

/* Exported variables --------------------------------------------------------*/
extern ETH_DMADescTypeDef *DMATxDescToSet;
extern ETH_DMADescTypeDef *pDMARxSet;
extern SOCK_INF SocketInf[WCHNET_MAX_SOCKET_NUM];
extern const uint16_t MemNum[14];
extern const uint16_t MemSize[14];
extern uint8_t Memp_Memory[WCHNET_MEMP_SIZE];
extern uint8_t Mem_Heap_Memory[WCHNET_RAM_HEAP_SIZE];
extern uint8_t Mem_ArpTable[WCHNET_RAM_ARP_TABLE_SIZE];
extern uint8_t Mem_nd6_neighbor_cache[WCHNET_ND6_NEIGHBOR_CACHE_TABLE_SIZE];
extern uint8_t Mem_nd6_destination_cache[WCHNET_ND6_DESTINATIONS_CACHE_TABLE_SIZE];
extern uint8_t Mem_nd6_prefix_list[WCHNET_ND6_PREFIX_LIST_TABLE_SIZE];
extern uint8_t Mem_nd6_router_list[WCHNET_ND6_ROUTER_LIST_TABLE_SIZE];
extern uint16_t gPHYAddress;
extern volatile uint32_t LocalTime;
extern volatile uint8_t PhyWaitNegotiationSuc;
extern uint32_t ChipId;

/* Exported functions --------------------------------------------------------*/
uint8_t ETH_AppInit(ETH_HandleTypeDef *heth, uint8_t *macAddr);
uint8_t ETH_LibInit(ETH_HandleTypeDef *heth, uint8_t ip[][4], uint8_t gwip[][4],
                    uint8_t mask[][4], uint8_t macaddr[][6]);
void ETH_Start(ETH_HandleTypeDef *heth);
void ETH_PhyPoll(void);
void ETH_PHYLink(void);
void ETH_LinkUpConfig(uint16_t phyBsr);
void ETH_LinkDownConfig(uint16_t phyBsr);
void ETH_LedLinkSet(uint8_t mode);
void ETH_LedDataSet(uint8_t mode);
void WCHNET_GetMacAddr(uint8_t *p);
void WCHNET_MainTask(void);
void WCHNET_TimeIsr(uint16_t timperiod);
uint32_t ETH_TxPktChainMode(uint16_t len, uint32_t *pBuff);

#ifdef __cplusplus
}
#endif

#endif /* ETH_DRIVER_H */
