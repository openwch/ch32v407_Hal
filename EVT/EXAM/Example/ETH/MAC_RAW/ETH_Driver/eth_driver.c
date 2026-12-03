/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    eth_driver.c
  * @brief   Raw Ethernet frame helper for the MAC_RAW example.
  ******************************************************************************
  * @attention
  *
  * The CH32V407 DMA descriptor is four 32-bit words. DESC2 and DESC3 hold the
  * buffer address and the next descriptor in chained mode. PTP capture would
  * overwrite those words after a frame, so this example must not enable PTP.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include <string.h>

#include "eth_driver.h"

/* Private define ------------------------------------------------------------*/
#define ETH_DRIVER_FRAME_BUFFER_SIZE ETH_MAX_PACKET_SIZE
#define ETH_DRIVER_LINK_POLL_TICKS 100U
#define ETH_DRIVER_RX_DESC_CNT ETH_RX_DESC_CNT
#define ETH_DRIVER_TX_DESC_CNT ETH_TX_DESC_CNT

/* Private variables ---------------------------------------------------------*/
volatile uint8_t g_ethLinkStatus;
static ETH_HandleTypeDef *s_heth;
static __attribute__((aligned(4))) ETH_DMADescTypeDef s_rxDescriptors[ETH_DRIVER_RX_DESC_CNT];
static __attribute__((aligned(4))) ETH_DMADescTypeDef s_txDescriptors[ETH_DRIVER_TX_DESC_CNT];
static __attribute__((
   aligned(4))) uint8_t s_rxBuffers[ETH_DRIVER_RX_DESC_CNT][ETH_DRIVER_FRAME_BUFFER_SIZE];
static __attribute__((
   aligned(4))) uint8_t s_txBuffers[ETH_DRIVER_TX_DESC_CNT][ETH_DRIVER_FRAME_BUFFER_SIZE];
static uint32_t s_rxBufferIndex;
static uint32_t s_txBufferIndex;
static uint8_t s_rxFrame[ETH_DRIVER_FRAME_BUFFER_SIZE];
static uint16_t s_rxFrameLength;
static uint8_t s_rxFrameReady;
static ETH_DriverRxCallbackTypeDef s_rxCallback;
static uint32_t s_rxPacketCount;
static uint32_t s_txPacketCount;
static uint32_t s_lastLinkPoll;
static volatile uint8_t s_linkPollRequested;

/* Private function prototypes -----------------------------------------------*/
static void ETH_DriverMacFilterConfig(ETH_HandleTypeDef *heth);
static void ETH_DriverPhyLedConfig(ETH_HandleTypeDef *heth);
static void ETH_DriverPhyInterruptInit(ETH_HandleTypeDef *heth);
static HAL_StatusTypeDef ETH_DriverPhyInterruptClear(ETH_HandleTypeDef *heth);
static HAL_StatusTypeDef ETH_DriverLinkConfig(ETH_HandleTypeDef *heth);
static void ETH_DriverReceive(ETH_HandleTypeDef *heth);

/* Exported functions --------------------------------------------------------*/

/**
  * @brief  Read the factory-programmed MAC address.
  * @param  macAddress: destination, six bytes.
  * @retval None
  */
void ETH_DriverGetMacAddress(uint8_t *macAddress)
{
  const uint8_t *factoryAddress;
  uint8_t index;

  if (macAddress == NULL)
  {
    return;
  }

  factoryAddress = (const uint8_t *)(ETH_DRIVER_ROM_CFG_USERADR_ID + 5U);
  for (index = 0U; index < 6U; index++)
  {
    macAddress[index] = *factoryAddress;
    factoryAddress--;
  }
}

/**
  * @brief  Initialise the MAC, DMA and the raw frame helper.
  * @param  heth: Ethernet handle.
  * @param  macAddress: six-byte station address.
  * @retval None
  */
void ETH_DriverInit(ETH_HandleTypeDef *heth, uint8_t *macAddress)
{
  uint32_t phyValue;

  if ((heth == NULL) || (macAddress == NULL))
  {
    return;
  }

  s_heth = heth;
  g_ethLinkStatus = 0U;
  s_rxPacketCount = 0U;
  s_txPacketCount = 0U;
  s_rxFrameLength = 0U;
  s_rxFrameReady = 0U;
  s_linkPollRequested = 0U;

  heth->Instance = ETHERNET_DMA;
  heth->Init.DescMode = ETH_DESC_MODE_RING;
  heth->Init.RxBuffLen = ETH_DRIVER_FRAME_BUFFER_SIZE;
  heth->Init.RxDesc = &s_rxDescriptors[0];
  heth->Init.TxDesc = &s_txDescriptors[0];
  (void)memcpy(heth->Init.MACAddr, macAddress, 6U);
  s_rxBufferIndex = 0U;
  s_txBufferIndex = 0U;

  if (HAL_ETH_Init(heth) != HAL_OK)
  {
    Error_Handler();
  }

  ETH_DriverMacFilterConfig(heth);

  (void)HAL_ETH_WritePHYRegister(heth, ETH_DRIVER_PHY_ADDRESS, ETH_DRIVER_PHY_BCR,
                                 ETH_DRIVER_PHY_BCR_RESET);
  HAL_Delay(2U);
  (void)HAL_ETH_WritePHYRegister(heth, ETH_DRIVER_PHY_ADDRESS, ETH_DRIVER_PHY_PAGE_SELECT,
                                 ETH_DRIVER_PHY_PAGE0);
  ETH_DriverPhyInterruptInit(heth);
  ETH_DriverPhyLedConfig(heth);
  if (HAL_ETH_ReadPHYRegister(heth, ETH_DRIVER_PHY_ADDRESS, ETH_DRIVER_PHY_BSR, &phyValue)
      == HAL_OK)
  {
    if ((phyValue & ETH_DRIVER_PHY_BSR_LINK) != 0U)
    {
      if (ETH_DriverLinkConfig(heth) == HAL_OK)
      {
        g_ethLinkStatus = 1U;
      }
    }
  }

  s_lastLinkPoll = HAL_GetTick();
  (void)HAL_ETH_Start_IT(heth);
  /* The PHY-link interrupt enable is write-only and reads back as zero. */
  __HAL_ETH_DMA_ENABLE_IT(heth, ETH_DMAIER_PHYLINK_IER);
}

/**
  * @brief  Mirror the negotiated speed and duplex mode into the MAC.
  * @param  heth: Ethernet handle.
  * @retval HAL status
  */
static HAL_StatusTypeDef ETH_DriverLinkConfig(ETH_HandleTypeDef *heth)
{
  uint32_t macControl;
  uint32_t updatedControl;
  uint32_t phyStatus;

  (void)HAL_ETH_WritePHYRegister(heth, ETH_DRIVER_PHY_ADDRESS, ETH_DRIVER_PHY_PAGE_SELECT,
                                 ETH_DRIVER_PHY_PAGE0);
  if (HAL_ETH_ReadPHYRegister(heth, ETH_DRIVER_PHY_ADDRESS, ETH_DRIVER_PHY_STATUS, &phyStatus)
      != HAL_OK)
  {
    return HAL_ERROR;
  }

  macControl = (heth->MAC)->MACCR;
  updatedControl = macControl;
  if ((phyStatus & ETH_DRIVER_PHY_STATUS_FULLDUPLEX) != 0U)
  {
    updatedControl |= ETH_MACCR_DM;
  }
  else
  {
    updatedControl &= ~ETH_MACCR_DM;
  }

  if ((phyStatus & ETH_DRIVER_PHY_STATUS_100M) != 0U)
  {
    updatedControl |= ETH_MACCR_FES;
  }
  else
  {
    updatedControl &= ~ETH_MACCR_FES;
  }

  if (updatedControl != macControl)
  {
    (heth->MAC)->MACCR = updatedControl;
  }

  return HAL_OK;
}

/**
  * @brief  Poll the PHY link state and process received frames.
  * @param  heth: Ethernet handle.
  * @retval None
  */
void ETH_DriverPoll(ETH_HandleTypeDef *heth)
{
  uint32_t phyValue;
  uint8_t previousStatus;
  uint8_t linkStatus;
  uint8_t linkEvent;

  if ((heth == NULL) || (heth != s_heth))
  {
    return;
  }

  previousStatus = g_ethLinkStatus;
  linkStatus = previousStatus;
  linkEvent = s_linkPollRequested;
  s_linkPollRequested = 0U;

  if ((linkEvent != 0U) || ((HAL_GetTick() - s_lastLinkPoll) >= ETH_DRIVER_LINK_POLL_TICKS))
  {
    s_lastLinkPoll = HAL_GetTick();
    if (HAL_ETH_ReadPHYRegister(heth, ETH_DRIVER_PHY_ADDRESS, ETH_DRIVER_PHY_BSR, &phyValue)
        == HAL_OK)
    {
      linkStatus = ((phyValue & ETH_DRIVER_PHY_BSR_LINK) != 0U) ? 1U : 0U;
      if ((linkStatus != 0U) && (ETH_DriverLinkConfig(heth) != HAL_OK))
      {
        linkStatus = previousStatus;
      }
    }

    if ((linkEvent != 0U) && (ETH_DriverPhyInterruptClear(heth) != HAL_OK))
    {
      s_linkPollRequested = 1U;
    }
  }

  g_ethLinkStatus = linkStatus;
  ETH_DriverReceive(heth);
}

/**
  * @brief  Send one complete Ethernet frame.
  * @param  heth: Ethernet handle.
  * @param  buffer: frame bytes.
  * @param  length: frame length.
  * @retval ETH_DRIVER_SUCCESS or ETH_DRIVER_ERROR.
  */
uint32_t ETH_DriverTransmit(ETH_HandleTypeDef *heth, uint8_t *buffer, uint16_t length)
{
  ETH_TxPacketConfigTypeDef txConfig = {0};
  ETH_BufferTypeDef txBuffer = {0};
  HAL_StatusTypeDef status;

  if ((heth == NULL) || (buffer == NULL) || (length == 0U) || (length > ETH_MAX_PACKET_SIZE))
  {
    return ETH_DRIVER_ERROR;
  }

  if (g_ethLinkStatus == 0U)
  {
    return ETH_DRIVER_ERROR;
  }

  /* Copy the frame so the caller may reuse its buffer immediately. */
  (void)memcpy(s_txBuffers[s_txBufferIndex], buffer, length);

  txBuffer.buffer = s_txBuffers[s_txBufferIndex];
  txBuffer.len = length;
  txBuffer.next = NULL;

  txConfig.Attributes = ETH_TX_PACKETS_FEATURES_CRCPAD;
  txConfig.Length = length;
  txConfig.TxBuffer = &txBuffer;
  txConfig.pData = s_txBuffers[s_txBufferIndex];
  txConfig.CRCPadCtrl = ETH_CRC_PAD_INSERT;
  txConfig.ChecksumCtrl = ETH_CHECKSUM_DISABLE;

  status = HAL_ETH_Transmit(heth, &txConfig, 100U);
  if (status != HAL_OK)
  {
    return ETH_DRIVER_ERROR;
  }

  /* A blocking transmit still needs its packet bookkeeping released. */
  (void)HAL_ETH_ReleaseTxPacket(heth);

  s_txBufferIndex = (s_txBufferIndex + 1U) % ETH_DRIVER_TX_DESC_CNT;
  s_txPacketCount++;
  return ETH_DRIVER_SUCCESS;
}

/**
  * @brief  Handle a link change reported through the DMA interrupt.
  * @param  heth: Ethernet handle.
  * @retval None
  */
void ETH_DriverLinkHandler(ETH_HandleTypeDef *heth)
{
  if (heth == NULL)
  {
    return;
  }

  s_linkPollRequested = 1U;
}

/**
  * @brief  Clear the Ethernet interrupt flags and service the link event.
  * @param  heth: Ethernet handle.
  * @retval None
  */
void ETH_DriverEthIsr(ETH_HandleTypeDef *heth)
{
  if (heth == NULL)
  {
    return;
  }

  HAL_ETH_IRQHandler(heth);
}

/**
  * @brief  Relay the HAL link-change callback to the raw-frame driver.
  * @param  heth: Ethernet handle.
  * @retval None
  */
void HAL_ETH_PMTCallback(ETH_HandleTypeDef *heth)
{
  ETH_DriverLinkHandler(heth);
}

/**
  * @brief  Return the current link state.
  * @retval 1 when the PHY reports a valid link, 0 otherwise.
  */
uint8_t ETH_DriverIsLinkUp(void)
{
  return g_ethLinkStatus;
}

/**
  * @brief  Return the number of transmitted frames.
  * @retval Transmitted frame count.
  */
uint32_t ETH_DriverGetTxPacketCount(void)
{
  return s_txPacketCount;
}

/**
  * @brief  Return the number of received frames.
  * @retval Received frame count.
  */
uint32_t ETH_DriverGetRxPacketCount(void)
{
  return s_rxPacketCount;
}

/**
  * @brief  Register the callback invoked for every received frame.
  * @param  callback: function receiving a copy of the frame, or NULL.
  * @retval None
  */
void ETH_DriverSetRxCallback(ETH_DriverRxCallbackTypeDef callback)
{
  s_rxCallback = callback;
}

/* HAL callbacks -------------------------------------------------------------*/

/**
  * @brief  Supply the HAL descriptor builder with aligned receive buffers.
  * @param  buff: set to the next free receive buffer.
  * @retval None
  */
void HAL_ETH_RxAllocateCallback(uint8_t **buff)
{
  *buff = s_rxBuffers[s_rxBufferIndex];
  s_rxBufferIndex = (s_rxBufferIndex + 1U) % ETH_DRIVER_RX_DESC_CNT;
}

/**
  * @brief  Keep the frame pointer chain meaningful for a single-buffer frame.
  * @param  pStart: packet start pointer.
  * @param  pEnd: packet end pointer.
  * @param  buff: received frame data.
  * @param  length: received frame length.
  * @retval None
  */
void HAL_ETH_RxLinkCallback(void **pStart, void **pEnd, uint8_t *buff, uint16_t length)
{
  uint16_t copyLength = length;

  if (copyLength > ETH_DRIVER_FRAME_BUFFER_SIZE)
  {
    copyLength = ETH_DRIVER_FRAME_BUFFER_SIZE;
  }
  if ((buff != NULL) && (copyLength != 0U))
  {
    (void)memcpy(s_rxFrame, buff, copyLength);
  }
  s_rxFrameLength = copyLength;
  s_rxFrameReady = 1U;

  if (*pStart == NULL)
  {
    *pStart = s_rxFrame;
  }
  *pEnd = s_rxFrame;
}

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Configure the PHY LED pins and activity indication.
  * @param  heth: Ethernet handle.
  * @retval None
  */
static void ETH_DriverPhyLedConfig(ETH_HandleTypeDef *heth)
{
  GPIO_InitTypeDef gpioInit = {0};
  GPIO_TypeDef *port;
  uint16_t pins;
  uint32_t chipId;
  uint32_t registerValue;

  if ((READ_REG(*(const volatile uint32_t *)ETH_DRIVER_FEATURE_SIGN) &
       ETH_DRIVER_FEATURE_LED_ACT_BLINK) == 0U)
  {
    return;
  }

  chipId = HAL_GetDEVID() & 0x0FU;
  if ((chipId == 2U) || (chipId == 5U))
  {
    port = GPIOD;
    pins = GPIO_PIN_14 | GPIO_PIN_15;
    __HAL_RCC_GPIOD_CLK_ENABLE();
    __HAL_RCC_AFIO_CLK_ENABLE();
    __HAL_AFIO_REMAP_ETHLED_ENABLE();
  }
  else
  {
    port = GPIOE;
    pins = GPIO_PIN_8 | GPIO_PIN_9;
    __HAL_RCC_GPIOE_CLK_ENABLE();
    __HAL_RCC_AFIO_CLK_ENABLE();
  }

  gpioInit.Pin = pins;
  gpioInit.Mode = GPIO_MODE_AF_PP;
  gpioInit.Pull = GPIO_NOPULL;
  gpioInit.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(port, &gpioInit);
  HAL_GPIO_WritePin(port, pins, GPIO_PIN_RESET);

  (void)HAL_ETH_WritePHYRegister(heth, ETH_DRIVER_PHY_ADDRESS, ETH_DRIVER_PHY_PAGE_SELECT,
                                 ETH_DRIVER_PHY_PAGE7);
  if (HAL_ETH_ReadPHYRegister(heth, ETH_DRIVER_PHY_ADDRESS, ETH_DRIVER_PHY_LED_CTRL,
                              &registerValue) == HAL_OK)
  {
    registerValue |= ETH_DRIVER_PHY_LED_MODE;
    (void)HAL_ETH_WritePHYRegister(heth, ETH_DRIVER_PHY_ADDRESS, ETH_DRIVER_PHY_LED_CTRL,
                                   registerValue);
  }

  if (HAL_ETH_ReadPHYRegister(heth, ETH_DRIVER_PHY_ADDRESS, ETH_DRIVER_PHY_INTERRUPT_MASK,
                              &registerValue) == HAL_OK)
  {
    registerValue &= ~ETH_DRIVER_PHY_LED_ACT_DISABLE;
    registerValue |= ETH_DRIVER_PHY_LED_ACT_ENABLE;
    (void)HAL_ETH_WritePHYRegister(heth, ETH_DRIVER_PHY_ADDRESS, ETH_DRIVER_PHY_INTERRUPT_MASK,
                                   registerValue);
  }

  (void)HAL_ETH_WritePHYRegister(heth, ETH_DRIVER_PHY_ADDRESS, ETH_DRIVER_PHY_PAGE_SELECT,
                                 ETH_DRIVER_PHY_PAGE0);
}

/**
  * @brief  Clear the PHY interrupt indication latch.
  * @param  heth: Ethernet handle.
  * @retval HAL status
  */
static HAL_StatusTypeDef ETH_DriverPhyInterruptClear(ETH_HandleTypeDef *heth)
{
  uint32_t interruptStatus;

  (void)HAL_ETH_WritePHYRegister(heth, ETH_DRIVER_PHY_ADDRESS, ETH_DRIVER_PHY_PAGE_SELECT,
                                 ETH_DRIVER_PHY_PAGE0);
  return HAL_ETH_ReadPHYRegister(heth, ETH_DRIVER_PHY_ADDRESS, ETH_DRIVER_PHY_INTERRUPT_IND,
                                 &interruptStatus);
}

/**
  * @brief  Enable the link-change event on the built-in PHY.
  * @param  heth: Ethernet handle.
  * @retval None
  */
static void ETH_DriverPhyInterruptInit(ETH_HandleTypeDef *heth)
{
  uint32_t interruptMask;

  (void)HAL_ETH_WritePHYRegister(heth, ETH_DRIVER_PHY_ADDRESS, ETH_DRIVER_PHY_PAGE_SELECT,
                                 ETH_DRIVER_PHY_PAGE7);
  if (HAL_ETH_ReadPHYRegister(heth, ETH_DRIVER_PHY_ADDRESS, ETH_DRIVER_PHY_INTERRUPT_MASK,
                              &interruptMask) == HAL_OK)
  {
    interruptMask |= ETH_DRIVER_PHY_LINK_INTERRUPT;
    (void)HAL_ETH_WritePHYRegister(heth, ETH_DRIVER_PHY_ADDRESS, ETH_DRIVER_PHY_INTERRUPT_MASK,
                                   interruptMask);
  }
  (void)ETH_DriverPhyInterruptClear(heth);
}

/**
  * @brief  Apply the MAC and address-filter settings of the raw example.
  * @param  heth: Ethernet handle.
  * @retval None
  */
static void ETH_DriverMacFilterConfig(ETH_HandleTypeDef *heth)
{
  ETH_MACConfigTypeDef macConfig = {0};
  ETH_MACFilterConfigTypeDef filterConfig = {0};

  macConfig.Watchdog = ENABLE;
  macConfig.Jabber = ENABLE;
  macConfig.InterPacketGapVal = ETH_INTERFRAMEGAP_96BIT;
  macConfig.ChecksumOffload = DISABLE;
  macConfig.AutomaticPadCRCStrip = DISABLE;
  macConfig.LoopbackMode = DISABLE;
  macConfig.DuplexMode = ETH_FULLDUPLEX_MODE;
  macConfig.Speed = ETH_SPEED_100M;
  macConfig.RetryTransmission = ENABLE;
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
}

/**
  * @brief  Release every received frame back to the DMA.
  * @param  heth: Ethernet handle.
  * @retval None
  */
static void ETH_DriverReceive(ETH_HandleTypeDef *heth)
{
  void *receivedFrame = NULL;
  uint32_t status;

  while (HAL_ETH_ReadData(heth, &receivedFrame) == HAL_OK)
  {
    if ((s_rxFrameReady != 0U) && (s_rxCallback != NULL))
    {
      s_rxCallback(s_rxFrame, s_rxFrameLength);
    }
    s_rxFrameReady = 0U;
    s_rxPacketCount++;
  }

  status = heth->Instance->DMASR;
  if ((status & ETH_DMASR_RBUS) != 0U)
  {
    heth->Instance->DMASR = ETH_DMASR_RBUS;
  }
}
