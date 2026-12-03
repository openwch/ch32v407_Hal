/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    eth_driver.h
  * @brief   Raw Ethernet frame helper for the MAC_RAW example.
  ******************************************************************************
  * @attention
  *
  * The CH32V407 descriptor is a fixed four-word structure. This example uses
  * ring mode so that a PTP timestamp can never overwrite a next-descriptor
  * pointer; do not enable PTP together with a chained list.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __ETH_DRIVER_H
#define __ETH_DRIVER_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Exported constants --------------------------------------------------------*/
#define ETH_DRIVER_PHY_ADDRESS         1U
#define ETH_DRIVER_ROM_CFG_USERADR_ID  0x1FFFF7E8U
#define ETH_DRIVER_SUCCESS             1U
#define ETH_DRIVER_ERROR               0U
#define ETH_DRIVER_PHY_BCR             0x00U
#define ETH_DRIVER_PHY_BSR             0x01U
#define ETH_DRIVER_PHY_PAGE_SELECT     0x1FU
#define ETH_DRIVER_PHY_PAGE0           0x00U
#define ETH_DRIVER_PHY_PAGE7           0x07U
#define ETH_DRIVER_PHY_INTERRUPT_MASK  0x13U
#define ETH_DRIVER_PHY_LED_CTRL        0x15U
#define ETH_DRIVER_PHY_STATUS          0x1AU
#define ETH_DRIVER_PHY_INTERRUPT_IND   0x1EU
#define ETH_DRIVER_PHY_LINK_INTERRUPT  (1U << 13U)
#define ETH_DRIVER_PHY_LED_MODE        (3U << 5U)
#define ETH_DRIVER_PHY_LED_ACT_ENABLE  (1U << 9U)
#define ETH_DRIVER_PHY_LED_ACT_DISABLE (1U << 5U)
#define ETH_DRIVER_PHY_BSR_LINK        0x0004U
#define ETH_DRIVER_PHY_STATUS_100M     0x0008U
#define ETH_DRIVER_PHY_STATUS_FULLDUPLEX 0x0002U
#define ETH_DRIVER_PHY_CR_RSTN         0x80000000U
#define ETH_DRIVER_PHY_BCR_RESET       0x8000U
#define ETH_DRIVER_FEATURE_SIGN        0x1FFFF7D0U
#define ETH_DRIVER_FEATURE_LED_ACT_BLINK 0x00000001U

/* Exported types ------------------------------------------------------------*/
/**
* @brief  Called for every frame received by ETH_DriverPoll().
* @param  frame: received bytes.
* @param  length: received length.
* @retval None
*/
typedef void (*ETH_DriverRxCallbackTypeDef)(const uint8_t *frame, uint16_t length);

/* Exported variables --------------------------------------------------------*/
extern volatile uint8_t g_ethLinkStatus;

/* Exported functions --------------------------------------------------------*/
void ETH_DriverGetMacAddress(uint8_t *macAddress);
void ETH_DriverInit(ETH_HandleTypeDef *heth, uint8_t *macAddress);
void ETH_DriverPoll(ETH_HandleTypeDef *heth);
uint32_t ETH_DriverTransmit(ETH_HandleTypeDef *heth, uint8_t *buffer, uint16_t length);
void ETH_DriverLinkHandler(ETH_HandleTypeDef *heth);
void ETH_DriverEthIsr(ETH_HandleTypeDef *heth);
void ETH_DriverSetRxCallback(ETH_DriverRxCallbackTypeDef callback);
uint8_t ETH_DriverIsLinkUp(void);
uint32_t ETH_DriverGetTxPacketCount(void);
uint32_t ETH_DriverGetRxPacketCount(void);

#ifdef __cplusplus
}
#endif

#endif /* __ETH_DRIVER_H */
