/**
  ******************************************************************************
  * @file    eth_driver.c
  * @brief   WCHNET protocol stack interface for the CH32V407 dual-port Ethernet.
  ******************************************************************************
  * @attention
  *
  * Net port 0 is the on-chip Ethernet MAC, net port 1 is an external CH390
  * attached to SPI1. The WCHNET library is delivered as a precompiled object
  * that walks the four-word CH32V407 DMA descriptors itself, so the MAC keeps
  * a chained list: DESC3 always holds the address of the next descriptor.
  * A chained list cannot carry PTP timestamps, because the DMA would overwrite
  * DESC2/DESC3 with the timestamp of the frame, so PTP stays disabled here.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include <string.h>

#include "eth_driver.h"
#include "CH390.h"

/* Private define ------------------------------------------------------------*/
#if !defined(ETH_RXBUFNB) || !defined(ETH_TXBUFNB) || !defined(ETH_RX_BUF_SZE) || \
    !defined(ETH_TX_BUF_SZE)
#error "Include net_config.h before compiling eth_driver.c"
#endif

#define FEATURE_SIGN                0x1FFFF7D0U  /*!< Feature descriptor word             */
#define FEATURE_LED_ACT_BLINK       0x00000001U  /*!< LED0/1 support activity blink       */
#define ROM_CFG_USERADR_ID          0x1FFFF7E8U  /*!< Factory MAC address, last byte      */
#define ETH_PHY_POLL_PERIOD_MS      100U         /*!< PHY status fallback poll period     */

#define ETH_TX_DESC_OWN             ETH_DMATXDESC_OWN
#define ETH_TX_DESC_IC              ETH_DMATXDESC_IC
#define ETH_TX_DESC_LS              ETH_DMATXDESC_LS
#define ETH_TX_DESC_FS              ETH_DMATXDESC_FS
#define ETH_TX_DESC_TCH             ETH_DMATXDESC_TCH
#define ETH_RX_DESC_OWN             ETH_DMARXDESC_OWN
#define ETH_RX_DESC_RCH             ETH_DMARXDESC_RCH

/* Private variables ---------------------------------------------------------*/
static ETH_HandleTypeDef *s_heth = NULL;
static uint8_t s_ethLinkUp;

static __attribute__((aligned(4))) ETH_DMADescTypeDef s_rxDscrTab[ETH_RXBUFNB];
static __attribute__((aligned(4))) ETH_DMADescTypeDef s_txDscrTab[ETH_TXBUFNB];
static __attribute__((aligned(4))) uint8_t s_rxBuffer[ETH_RXBUFNB * ETH_RX_BUF_SZE];
static __attribute__((aligned(4))) uint8_t s_txBuffer[ETH_TXBUFNB * ETH_TX_BUF_SZE];

__attribute__((aligned(4))) SOCK_INF SocketInf[WCHNET_MAX_SOCKET_NUM];
__attribute__((aligned(4))) uint8_t Memp_Memory[WCHNET_MEMP_SIZE];
__attribute__((aligned(4))) uint8_t Mem_Heap_Memory[WCHNET_RAM_HEAP_SIZE];
__attribute__((aligned(4))) uint8_t Mem_ArpTable[WCHNET_RAM_ARP_TABLE_SIZE];
__attribute__((aligned(4))) uint8_t Mem_nd6_neighbor_cache[WCHNET_ND6_NEIGHBOR_CACHE_TABLE_SIZE];
__attribute__((aligned(4))) uint8_t Mem_nd6_destination_cache[WCHNET_ND6_DESTINATIONS_CACHE_TABLE_SIZE];
__attribute__((aligned(4))) uint8_t Mem_nd6_prefix_list[WCHNET_ND6_PREFIX_LIST_TABLE_SIZE];
__attribute__((aligned(4))) uint8_t Mem_nd6_router_list[WCHNET_ND6_ROUTER_LIST_TABLE_SIZE];

/* The dual-port build enables ND6, so the memory-pool tables must keep the
   order and the count expected by the library: 14 entries. */
const uint16_t MemNum[14] =
{
  WCHNET_NUM_IPRAW,
  WCHNET_NUM_UDP,
  WCHNET_NUM_TCP,
  WCHNET_NUM_TCP_LISTEN,
  WCHNET_NUM_TCP_SEG,
  WCHNET_NUM_IP_REASSDATA,
  WCHNET_NUM_PBUF_CUSTOM_REF,
  WCHNET_NUM_IGMP_GROUP,
  WCHNET_NUM_SYS_TIMEOUT,
  WCHNET_NUM_ND6_QUEUE,
  WCHNET_NUM_IP6_REASSDATA,
  WCHNET_NUM_MLD6_GROUP,
  WCHNET_NUM_PBUF,
  WCHNET_NUM_POOL_BUF
};

const uint16_t MemSize[14] =
{
  WCHNET_MEM_ALIGN_SIZE(WCHNET_SIZE_IPRAW_PCB),
  WCHNET_MEM_ALIGN_SIZE(WCHNET_SIZE_UDP_PCB),
  WCHNET_MEM_ALIGN_SIZE(WCHNET_SIZE_TCP_PCB),
  WCHNET_MEM_ALIGN_SIZE(WCHNET_SIZE_TCP_PCB_LISTEN),
  WCHNET_MEM_ALIGN_SIZE(WCHNET_SIZE_TCP_SEG),
  WCHNET_MEM_ALIGN_SIZE(WCHNET_SIZE_IP_REASSDATA),
  WCHNET_MEM_ALIGN_SIZE(WCHNET_SIZE_PBUF_CUSTOM_REF),
  WCHNET_MEM_ALIGN_SIZE(WCHNET_SIZE_IGMP_GROUP),
  WCHNET_MEM_ALIGN_SIZE(WCHNET_SIZE_SYS_TIMEOUT),
  WCHNET_MEM_ALIGN_SIZE(WCHNET_SIZE_ND6_QUEUE),
  WCHNET_MEM_ALIGN_SIZE(WCHNET_SIZE_IP6_REASSDATA),
  WCHNET_MEM_ALIGN_SIZE(WCHNET_SIZE_MLD6_GROUP),
  WCHNET_MEM_ALIGN_SIZE(WCHNET_SIZE_PBUF),
  WCHNET_MEM_ALIGN_SIZE(WCHNET_SIZE_PBUF) + WCHNET_MEM_ALIGN_SIZE(WCHNET_SIZE_POOL_BUF)
};

ETH_DMADescTypeDef *DMATxDescToSet;
ETH_DMADescTypeDef *pDMARxSet;

uint16_t gPHYAddress = PHY_ADDRESS;
volatile uint32_t LocalTime;
volatile uint8_t PhyWaitNegotiationSuc;
uint32_t ChipId;

/* Private function prototypes -----------------------------------------------*/
static void ETH_PhyLedConfig(ETH_HandleTypeDef *heth);
static void ETH_PhyInterruptInit(ETH_HandleTypeDef *heth);
static void ETH_PhyReset(ETH_HandleTypeDef *heth);
static void ETH_DmaDescChainInit(ETH_HandleTypeDef *heth);

/* Private user code ---------------------------------------------------------*/
/**
  * @brief  Read the factory-programmed MAC address from the system area.
  * @param  p: destination buffer, 6 bytes.
  * @retval None
  */
void WCHNET_GetMacAddr(uint8_t *p)
{
  const uint8_t *macaddr = (const uint8_t *)(ROM_CFG_USERADR_ID + 5U);
  uint8_t i;

  for (i = 0U; i < 6U; i++)
  {
    *p = *macaddr;
    p++;
    macaddr--;
  }
}

/**
  * @brief  Advance the WCHNET millisecond time base.
  * @param  timperiod: elapsed milliseconds.
  * @retval None
  */
void WCHNET_TimeIsr(uint16_t timperiod)
{
  LocalTime += (uint32_t)timperiod;
}

/**
  * @brief  Run one iteration of the WCHNET protocol stack for both ports.
  * @retval None
  */
void WCHNET_MainTask(void)
{
  WCHNET_NetInput(NETIF_INDEX);
  WCHNET_PeriodicHandle();
  ETH_PhyPoll();
}

/**
 * @brief  Periodically query the built-in PHY.
 * @note   The first poll is needed because the PHY link interrupt is not
 *         guaranteed to fire before the MAC/DMA have been started.
  * @retval None
  */
void ETH_PhyPoll(void)
{
  static uint32_t pollTick;
  static uint8_t pollPending = 1U;
  uint32_t now = HAL_GetTick();

  if ((pollPending != 0U) || (PhyWaitNegotiationSuc != 0U) ||
      ((now - pollTick) >= ETH_PHY_POLL_PERIOD_MS))
  {
    pollPending = 0U;
    pollTick = now;
    ETH_PHYLink();
  }
}

/**
  * @brief  Start the MAC and DMA in interrupt mode.
  * @param  heth: pointer to the ETH handle.
  * @retval None
  */
void ETH_Start(ETH_HandleTypeDef *heth)
{
  if (heth->gState == HAL_ETH_STATE_READY)
  {
    (void)HAL_ETH_Start_IT(heth);
  }
}

/**
  * @brief  Mirror the negotiated speed and duplex mode into the MAC.
  * @param  heth: pointer to the ETH handle.
  * @retval None
  */
static void ETH_SetLinkDuplex(ETH_HandleTypeDef *heth)
{
  uint32_t phyStatus;

  (void)HAL_ETH_WritePHYRegister(heth, gPHYAddress, ETH_PHY_PAG_SEL, ETH_PHY_PAGE0);
  if (HAL_ETH_ReadPHYRegister(heth, gPHYAddress, ETH_PHY_STATUS, &phyStatus) != HAL_OK)
  {
    return;
  }

  if ((phyStatus & ETH_PHY_STATUS_FULLDUPLEX) != 0U)
  {
    SET_BIT((heth->MAC)->MACCR, ETH_MACCR_DM);
  }
  else
  {
    CLEAR_BIT((heth->MAC)->MACCR, ETH_MACCR_DM);
  }

  if ((phyStatus & ETH_PHY_STATUS_100M) != 0U)
  {
    SET_BIT((heth->MAC)->MACCR, ETH_MACCR_FES);
  }
  else
  {
    CLEAR_BIT((heth->MAC)->MACCR, ETH_MACCR_FES);
  }
}

/**
  * @brief  Configure the MAC parameters after the PHY link is established.
  * @param  phyBsr: value read from the PHY basic status register.
  * @retval None
  */
void ETH_LinkUpConfig(uint16_t phyBsr)
{
  PhyWaitNegotiationSuc = 0U;

  if (s_heth == NULL)
  {
    return;
  }

  if (s_ethLinkUp != 0U)
  {
    ETH_SetLinkDuplex(s_heth);
    return;
  }

  ETH_Start(s_heth);
  WCHNET_PhyStatus(phyBsr, NETIF_INDEX);
  ETH_SetLinkDuplex(s_heth);
  s_ethLinkUp = 1U;
}

/**
  * @brief  Report a lost link to WCHNET.
  * @param  phyBsr: value read from the PHY basic status register.
  * @retval None
  */
void ETH_LinkDownConfig(uint16_t phyBsr)
{
  PhyWaitNegotiationSuc = 0U;

  if (s_ethLinkUp == 0U)
  {
    return;
  }

  WCHNET_PhyStatus(phyBsr, NETIF_INDEX);
  s_ethLinkUp = 0U;
}

/**
  * @brief  Read the PHY, start the MAC when the link is up and refresh WCHNET.
  * @retval None
  */
void ETH_PHYLink(void)
{
  uint32_t phyBsr;
  uint32_t phyAnlpar;
  uint32_t phyBcr;

  if (s_heth == NULL)
  {
    return;
  }

  if (HAL_ETH_ReadPHYRegister(s_heth, gPHYAddress, ETH_PHY_BSR, &phyBsr) != HAL_OK)
  {
    return;
  }
  if (HAL_ETH_ReadPHYRegister(s_heth, gPHYAddress, ETH_PHY_ANLPAR, &phyAnlpar) != HAL_OK)
  {
    return;
  }
  if (HAL_ETH_ReadPHYRegister(s_heth, gPHYAddress, ETH_PHY_BCR, &phyBcr) != HAL_OK)
  {
    return;
  }

  if ((phyBsr & ETH_PHY_BSR_LINK) != 0U)
  {
    if ((phyBcr & ETH_PHY_BCR_AUTONEG) != 0U)
    {
      if ((phyAnlpar == 0U) || ((phyBsr & ETH_PHY_BSR_AUTONEG_DONE) != 0U))
      {
        ETH_LinkUpConfig((uint16_t)phyBsr);
      }
      else
      {
        PhyWaitNegotiationSuc = 1U;
      }
    }
    else
    {
      ETH_LinkUpConfig((uint16_t)phyBsr);
    }
  }
  else
  {
    ETH_LinkDownConfig((uint16_t)phyBsr);
  }

  (void)HAL_ETH_WritePHYRegister(s_heth, gPHYAddress, ETH_PHY_PAG_SEL, ETH_PHY_PAGE0);
  (void)HAL_ETH_ReadPHYRegister(s_heth, gPHYAddress, ETH_PHY_INTERRUPT_IND, &phyBsr);
}

/**
  * @brief  Write the link LED.
  * @param  mode: LED_ON or LED_OFF.
  * @retval None
  */
void ETH_LedLinkSet(uint8_t mode)
{
  GPIO_TypeDef *port = ((ChipId == 2U) || (ChipId == 5U)) ? GPIOD : GPIOE;
  uint16_t pin = ((ChipId == 2U) || (ChipId == 5U)) ? GPIO_PIN_15 : GPIO_PIN_9;

  HAL_GPIO_WritePin(port, pin, (mode == LED_OFF) ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

/**
  * @brief  Write the activity LED.
  * @param  mode: LED_ON or LED_OFF.
  * @retval None
  */
void ETH_LedDataSet(uint8_t mode)
{
  GPIO_TypeDef *port = ((ChipId == 2U) || (ChipId == 5U)) ? GPIOD : GPIOE;
  uint16_t pin = ((ChipId == 2U) || (ChipId == 5U)) ? GPIO_PIN_14 : GPIO_PIN_8;

  HAL_GPIO_WritePin(port, pin, (mode == LED_OFF) ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

/**
  * @brief  Configure the two PHY LED pins.
  * @param  heth: pointer to the ETH handle.
  * @retval None
  */
static void ETH_PhyLedConfig(ETH_HandleTypeDef *heth)
{
  GPIO_InitTypeDef gpioInit = {0};
  GPIO_TypeDef *port;
  uint16_t pins;
  uint32_t regValue;
  uint8_t autoBlink;

  autoBlink = ((READ_REG(*(const volatile uint32_t *)FEATURE_SIGN) &
                FEATURE_LED_ACT_BLINK) != 0U) ? 1U : 0U;

  if ((ChipId == 2U) || (ChipId == 5U))
  {
    port = GPIOD;
    pins = GPIO_PIN_14 | GPIO_PIN_15;
    __HAL_RCC_GPIOD_CLK_ENABLE();
  }
  else
  {
    port = GPIOE;
    pins = GPIO_PIN_8 | GPIO_PIN_9;
    __HAL_RCC_GPIOE_CLK_ENABLE();
  }

  gpioInit.Pin = pins;
  gpioInit.Mode = (autoBlink != 0U) ? GPIO_MODE_AF_PP : GPIO_MODE_OUTPUT_PP;
  gpioInit.Pull = GPIO_NOPULL;
  gpioInit.Speed = GPIO_SPEED_FREQ_HIGH;

  if (autoBlink != 0U)
  {
    __HAL_RCC_AFIO_CLK_ENABLE();
    if ((ChipId == 2U) || (ChipId == 5U))
    {
      __HAL_AFIO_REMAP_ETHLED_ENABLE();
    }
  }

  HAL_GPIO_Init(port, &gpioInit);
  HAL_GPIO_WritePin(port, pins, GPIO_PIN_RESET);

  if (autoBlink != 0U)
  {
    (void)HAL_ETH_WritePHYRegister(heth, gPHYAddress, ETH_PHY_PAG_SEL, ETH_PHY_PAGE7);

    if (HAL_ETH_ReadPHYRegister(heth, gPHYAddress, ETH_PHY_LED_CTRL, &regValue) == HAL_OK)
    {
      regValue |= 3U << 5U;
      (void)HAL_ETH_WritePHYRegister(heth, gPHYAddress, ETH_PHY_LED_CTRL, regValue);
    }

    if (HAL_ETH_ReadPHYRegister(heth, gPHYAddress, ETH_PHY_INTERRUPT_MASK, &regValue) == HAL_OK)
    {
      regValue &= ~(1U << 5U);
      regValue |= 1U << 9U;
      (void)HAL_ETH_WritePHYRegister(heth, gPHYAddress, ETH_PHY_INTERRUPT_MASK, regValue);
    }
  }
}

/**
  * @brief  Enable the PHY link-change interrupt.
  * @param  heth: pointer to the ETH handle.
  * @retval None
  */
static void ETH_PhyInterruptInit(ETH_HandleTypeDef *heth)
{
  uint32_t regValue = 0U;

  (void)HAL_ETH_WritePHYRegister(heth, gPHYAddress, ETH_PHY_PAG_SEL, ETH_PHY_PAGE7);
  if (HAL_ETH_ReadPHYRegister(heth, gPHYAddress, ETH_PHY_INTERRUPT_MASK, &regValue) == HAL_OK)
  {
    regValue |= 1U << 13U;
    (void)HAL_ETH_WritePHYRegister(heth, gPHYAddress, ETH_PHY_INTERRUPT_MASK, regValue);
  }
  (void)HAL_ETH_WritePHYRegister(heth, gPHYAddress, ETH_PHY_PAG_SEL, ETH_PHY_PAGE0);
  (void)HAL_ETH_ReadPHYRegister(heth, gPHYAddress, ETH_PHY_INTERRUPT_IND, &regValue);
}

/**
  * @brief  Release the built-in PHY from reset and power-down.
  * @param  heth: pointer to the ETH handle.
  * @retval None
  */
static void ETH_PhyReset(ETH_HandleTypeDef *heth)
{
  uint32_t phyControl;

  /* PHY_CR.RSTN is active high (1 = running) and PHY_CR.PD is active high
     (1 = power down, reset value 1). Write RSTN = 1 and PD = 0 before
     accessing the PHY over MDIO. Keep the other PHY address bits. */
  phyControl = (heth->MAC)->PHY_CR;
  phyControl &= ~ETH_PHY_CR_PD;
  phyControl |= ETH_PHY_CR_RSTN;
  (heth->MAC)->PHY_CR = phyControl;
  HAL_Delay(2U);
}

/**
  * @brief  Provide the receive buffers expected by the HAL descriptor builder.
  * @param  buff: set to the next 4-byte aligned receive buffer.
  * @retval None
  */
void HAL_ETH_RxAllocateCallback(uint8_t **buff)
{
  static uint32_t index = 0U;

  *buff = &s_rxBuffer[index * ETH_RX_BUF_SZE];
  index = (index + 1U) % ETH_RXBUFNB;
}

/**
  * @brief  Build the chained descriptors required by WCHNET.
  * @param  heth: pointer to the ETH handle.
  * @retval None
  */
static void ETH_DmaDescChainInit(ETH_HandleTypeDef *heth)
{
  uint32_t i;
  ETH_DMADescTypeDef *desc;

  for (i = 0U; i < ETH_TXBUFNB; i++)
  {
    desc = (ETH_DMADescTypeDef *)heth->TxDescList.TxDesc[i];
    desc->DESC0 = ETH_TX_DESC_TCH | ETH_TX_DESC_IC;
    desc->DESC1 = 0U;
    desc->DESC2 = (uint32_t)&s_txBuffer[i * ETH_TX_BUF_SZE];
    desc->DESC3 = (uint32_t)&s_txDscrTab[(i + 1U) % ETH_TXBUFNB];
  }
  DMATxDescToSet = &s_txDscrTab[0];

  for (i = 0U; i < ETH_RXBUFNB; i++)
  {
    desc = (ETH_DMADescTypeDef *)heth->RxDescList.RxDesc[i];
    desc->DESC0 = ETH_RX_DESC_OWN;
    desc->DESC1 = ETH_RX_DESC_RCH | ETH_RX_BUF_SZE;
    desc->DESC2 = (uint32_t)&s_rxBuffer[i * ETH_RX_BUF_SZE];
    desc->DESC3 = (uint32_t)&s_rxDscrTab[(i + 1U) % ETH_RXBUFNB];

    heth->RxDescList.RxBufferAddr[i] = (uint32_t *)desc->DESC2;
  }
  pDMARxSet = &s_rxDscrTab[0];
}

/**
  * @brief  Reset the PHY, configure MAC/DMA and install the chained lists.
  * @param  heth: pointer to the ETH handle.
  * @param  macAddr: 6-byte MAC address.
  * @retval 0 on success, non-zero on failure.
  */
uint8_t ETH_AppInit(ETH_HandleTypeDef *heth, uint8_t *macAddr)
{
  ETH_MACConfigTypeDef macConfig = {0};
  ETH_MACFilterConfigTypeDef filterConfig = {0};
  ETH_DMAConfigTypeDef dmaConfig;

  if ((heth == NULL) || (macAddr == NULL))
  {
    return 1U;
  }

  s_heth = heth;
  ChipId = HAL_GetDEVID() & 0x0FU;

  /* Fill the HAL handle with the buffers owned by this file so that the
     precompiled stack and the HAL see exactly the same memory. */
  heth->Init.DescMode = ETH_DESC_MODE_CHAIN;
  heth->Init.RxBuffLen = ETH_RX_BUF_SZE;
  heth->Init.TxDesc = &s_txDscrTab[0];
  heth->Init.RxDesc = &s_rxDscrTab[0];
  (void)memcpy(heth->Init.MACAddr, macAddr, 6U);

  heth->gState = HAL_ETH_STATE_RESET;
  if (HAL_ETH_Init(heth) != HAL_OK)
  {
    return 2U;
  }

  ETH_PhyReset(heth);

  macConfig.Watchdog = ENABLE;
  macConfig.Jabber = ENABLE;
  macConfig.InterPacketGapVal = ETH_INTERFRAMEGAP_96BIT;
  macConfig.ChecksumOffload = DISABLE;
  macConfig.AutomaticPadCRCStrip = DISABLE;
  macConfig.LoopbackMode = DISABLE;
  macConfig.RetryTransmission = ENABLE;
  macConfig.DuplexMode = ETH_FULLDUPLEX_MODE;
  macConfig.Speed = ETH_SPEED_100M;
  macConfig.BackOffLimit = ETH_BACKOFFLIMIT_10;
  (void)HAL_ETH_SetMACConfig(heth, &macConfig);

  filterConfig.PromiscuousMode = DISABLE;
  filterConfig.ReceiveAllMode = DISABLE;
  filterConfig.HachOrPerfectFilter = DISABLE;
  filterConfig.HashUnicast = DISABLE;
  filterConfig.HashMulticast = DISABLE;
  filterConfig.PassAllMulticast = DISABLE;
  filterConfig.SrcAddrFiltering = DISABLE;
  filterConfig.SrcAddrInverseFiltering = DISABLE;
  filterConfig.DestAddrInverseFiltering = DISABLE;
  filterConfig.BroadcastFilter = ENABLE;
  filterConfig.ControlPacketsFilter = ETH_PASSCONTROLFRAMES_BLOCKALL;
  (void)HAL_ETH_SetMACFilterConfig(heth, &filterConfig);

  /* Read-modify-write: the HAL merges the pending DMAOMR bits, but every
     other member must still carry the value currently programmed. */
  (void)HAL_ETH_GetDMAConfig(heth, &dmaConfig);
  dmaConfig.DropTCPIPChecksumErrorFrame = ENABLE;
  dmaConfig.TransmitStoreForward = ENABLE;
  dmaConfig.ForwardErrorFrames = ENABLE;
  dmaConfig.ForwardUndersizedGoodFrames = ENABLE;
  (void)HAL_ETH_SetDMAConfig(heth, &dmaConfig);

  /* HAL_ETH_Init() built ring-style lists; WCHNET walks DESC3, so rebuild
     them as chains and publish the start addresses to the library. */
  ETH_DmaDescChainInit(heth);
  ETHERNET_DMA->DMATDLAR = (uint32_t)&s_txDscrTab[0];
  ETHERNET_DMA->DMARDLAR = (uint32_t)&s_rxDscrTab[0];

  /* The PHY-link interrupt enable is write-only and reads back as zero. */
  __HAL_ETH_DMA_ENABLE_IT(heth, ETH_DMAIER_PHYLINK_IER);

  (void)HAL_ETH_WritePHYRegister(heth, gPHYAddress, ETH_PHY_BCR, ETH_PHY_BCR_RESET);
  HAL_Delay(2U);

  ETH_PhyLedConfig(heth);
  ETH_PhyInterruptInit(heth);

  return 0U;
}

/**
  * @brief  Initialise the WCHNET library and both Ethernet ports.
  * @param  heth: pointer to the ETH handle of net port 0.
  * @param  ip: local IPv4 addresses, one row per net port.
  * @param  gwip: gateway IPv4 addresses, one row per net port.
  * @param  mask: subnet masks, one row per net port.
  * @param  macaddr: MAC addresses, one row per net port.
  * @retval WCHNET error code (0 on success).
  */
uint8_t ETH_LibInit(ETH_HandleTypeDef *heth, uint8_t ip[][4], uint8_t gwip[][4],
                    uint8_t mask[][4], uint8_t macaddr[][6])
{
  uint8_t status;
  struct _WCH_CFG cfg;

  (void)memset(&cfg, 0, sizeof(cfg));
  cfg.TxBufSize = ETH_TX_BUF_SZE;
  cfg.TCPMss = WCHNET_TCP_MSS;
  cfg.HeapSize = WCHNET_MEM_HEAP_SIZE;
  cfg.ARPTableNum = WCHNET_NUM_ARP_TABLE;
  cfg.ND6DestinationCacheNum = WCHNET_NUM_ND6_DESTINATIONS_CACHE;
  cfg.ND6NeighborCacheNum = WCHNET_NUM_ND6_NEIGHBOR_CACHE;
  cfg.ND6PrefixListNum = WCHNET_NUM_ND6_PREFIX_LIST;
  cfg.ND6RouterListNum = WCHNET_NUM_ND6_ROUTER_LIST;
  cfg.MiscConfig0 = WCHNET_MISC_CONFIG0;
  cfg.MiscConfig1 = WCHNET_MISC_CONFIG1;
  if ((READ_REG(*(const volatile uint32_t *)FEATURE_SIGN) & FEATURE_LED_ACT_BLINK) == 0U)
  {
    cfg.led_link = ETH_LedLinkSet;
    cfg.led_data = ETH_LedDataSet;
  }
  cfg.net_send[0] = ETH_TxPktChainMode;
  cfg.net_send[1] = CH390TxData;
  cfg.CheckValid = WCHNET_CFG_VALID;

  status = WCHNET_ConfigLIB(&cfg);
  if (status != WCHNET_ERR_SUCCESS)
  {
    return status;
  }

  status = WCHNET_Init(ip[0], gwip[0], mask[0], macaddr[0], NETIF_INDEX);
  if (status != WCHNET_ERR_SUCCESS)
  {
    return status;
  }

  status = WCHNET_Init(ip[1], gwip[1], mask[1], macaddr[1], NETIF1_INDEX);
  if (status != WCHNET_ERR_SUCCESS)
  {
    return status;
  }

  return ETH_AppInit(heth, macaddr[0]);
}

/**
  * @brief  Transmit one frame through the chained Tx descriptor list.
  * @param  len: frame length in bytes.
  * @param  pBuff: frame buffer.
  * @retval ETH_SUCCESS or ETH_ERROR.
  */
uint32_t ETH_TxPktChainMode(uint16_t len, uint32_t *pBuff)
{
  ETH_DMADescTypeDef *desc = DMATxDescToSet;

  if (desc == NULL)
  {
    return ETH_ERROR;
  }

  if ((desc->DESC0 & ETH_TX_DESC_OWN) != 0U)
  {
    return ETH_ERROR;
  }

  desc->DESC1 = (uint32_t)len & ETH_DMATXDESC_TBS1;
  desc->DESC2 = (uint32_t)pBuff;
  desc->DESC0 |= ETH_TX_DESC_LS | ETH_TX_DESC_FS;
  __asm volatile ("fence" ::: "memory");
  desc->DESC0 |= ETH_TX_DESC_OWN;

  /* Clear the transmit-buffer-unavailable flag and wake the DMA. */
  ETHERNET_DMA->DMASR = ETH_DMASR_TBUS;
  ETHERNET_DMA->DMATPDR = 0U;

  DMATxDescToSet = (ETH_DMADescTypeDef *)desc->DESC3;
  return ETH_SUCCESS;
}

/**
  * @brief  Ethernet interrupt entry point expected by WCHNET.
  * @retval None
  */
void WCHNET_ETHIsr(void)
{
  uint32_t status = ETHERNET_DMA->DMASR;

  if ((status & ETH_DMASR_AIS) != 0U)
  {
    if ((status & ETH_DMASR_RBUS) != 0U)
    {
      ETHERNET_DMA->DMASR = ETH_DMASR_RBUS;
    }
    ETHERNET_DMA->DMASR = ETH_DMASR_AIS;
  }

  if ((status & ETH_DMASR_NIS) != 0U)
  {
    if ((status & ETH_DMASR_RS) != 0U)
    {
      ETHERNET_DMA->DMASR = ETH_DMASR_RS;
    }
    if ((status & ETH_DMASR_TS) != 0U)
    {
      ETHERNET_DMA->DMASR = ETH_DMASR_TS;
    }
    if ((status & ETH_DMASR_PHYLINK_SR) != 0U)
    {
      ETH_PHYLink();
      ETHERNET_DMA->DMASR = ETH_DMASR_PHYLINK_SR;
    }
    ETHERNET_DMA->DMASR = ETH_DMASR_NIS;
  }
}

/******************************** endfile @ eth_driver ******************************/
