/**
  ******************************************************************************
  * @file    sdio.h
  * @brief   CH32V407 SD card driver (BSP layer, based on HAL_SD)
  *          The interface follows the official EXAM/SDIO/SDIO_SD example,
  *          and all low-level operations are performed through the HAL library.
  ******************************************************************************
  */

#ifndef __BSP_SDIO_H
#define __BSP_SDIO_H

#ifdef __cplusplus
extern "C" {
#endif

/* ch32v407_hal.h includes ch32v407_hal_conf.h and the enabled module headers
 * (including SD/RCC/GPIO). ch32v407_hal_sd.h is gated by "#if defined(SDIO)",
 * so the aggregate HAL header must be included first. */
#include "ch32v407_hal.h"

/* ----------------------------------------------------------------------------
 * SDIO pin mapping selection (two groups on CH32V407: CK / CMD / D2 / D3 share
 * the same pins, only D0 / D1 differ)
 *   SDIO_PIN_REMAP_OFF -- default group (SDIO_RM = 0):
 *        SDIO_CK : PC12   SDIO_CMD : PD2
 *        SDIO_D0 : PC8    SDIO_D1  : PC9
 *        SDIO_D2 : PC10   SDIO_D3  : PC11
 *   SDIO_PIN_REMAP_ON  -- remapped group (AFIO_PCFR2.SDIO_RM = 1):
 *        SDIO_CK : PC12   SDIO_CMD : PD2
 *        SDIO_D0 : PB14   SDIO_D1  : PB15
 *        SDIO_D2 : PC10   SDIO_D3  : PC11
 *   When using a 1-bit bus only CK / CMD / D0 are required; D1~D3 may be left
 *   unconnected.
 * ---------------------------------------------------------------------------- */
#define SDIO_PIN_REMAP_OFF      (0U)
#define SDIO_PIN_REMAP_ON       (1U)

#define SDIO_PIN_REMAP          SDIO_PIN_REMAP_OFF

#define SDIO_CK_PORT        GPIOC
#define SDIO_CK_PIN         GPIO_PIN_12
#define SDIO_CMD_PORT       GPIOD
#define SDIO_CMD_PIN        GPIO_PIN_2
#define SDIO_D2_PORT        GPIOC
#define SDIO_D2_PIN         GPIO_PIN_10
#define SDIO_D3_PORT        GPIOC
#define SDIO_D3_PIN         GPIO_PIN_11

#if (SDIO_PIN_REMAP == SDIO_PIN_REMAP_ON)
#define SDIO_D0_PORT        GPIOB
#define SDIO_D0_PIN         GPIO_PIN_14
#define SDIO_D1_PORT        GPIOB
#define SDIO_D1_PIN         GPIO_PIN_15
#else
#define SDIO_D0_PORT        GPIOC
#define SDIO_D0_PIN         GPIO_PIN_8
#define SDIO_D1_PORT        GPIOC
#define SDIO_D1_PIN         GPIO_PIN_9
#endif

/* Target data transfer clock (Hz): SDIO_CK = HCLK / (ClockDiv + 2)
 *   The SDIO_CK limit for a 4-bit bus is 80 MHz; 8 MHz is used here.
 *   During card identification the HAL automatically uses the slowest clock
 *   divider (SDIO_INIT_CLK_DIV). */
#define SDIO_TRANSFER_CLK_HZ    (8000000U)

/* Data bus width:
 *   SDIO_BUS_WIDE_1B -- 1-bit bus, only CK / CMD / D0 are needed
 *   SDIO_BUS_WIDE_4B -- 4-bit bus, D0~D3 must all be connected, higher speed
 * If read/write fails in 4-bit mode, verify that D1(DAT1)/D2(DAT2)/D3(DAT3)
 * are connected reliably. */
#define SDIO_BUS_WIDTH          SDIO_BUS_WIDE_4B

/* SD card sector size (fixed at 512 bytes) */
#define SDIO_BLOCK_SIZE         (512U)

/* Timeout for a single read/write operation (ms) */
#define SDIO_TIMEOUT            (5000U)

/**
  * @brief  SDIO initialization: pin/clock configuration, card identification,
  *         switch to 4-bit bus
  * @retval 0 = success, non-zero = failure (1: init failed, 2: get card info failed)
  */
uint8_t SD_Init(void);

/**
  * @brief  Print card information (type, version, capacity, block count, etc.),
  *         requires printf redirection
  * @retval None
  */
void SDIO_ShowCardInfo(void);

/**
  * @brief  Get card capacity
  * @retval Capacity in MB
  */
uint32_t SDIO_GetCapacityMB(void);

/**
  * @brief  Get current card state
  * @retval SD card state (HAL_SD_CardStateTypeDef)
  */
HAL_SD_CardStateTypeDef SDIO_GetCardState(void);

/**
  * @brief  Get SD handle (needed for advanced usage such as IT / DMA)
  * @retval SD_HandleTypeDef pointer
  */
SD_HandleTypeDef *SDIO_GetHandle(void);

/**
  * @brief  Read sectors
  * @param  pbuf  : data buffer
  * @param  sector: start sector number (512 bytes per sector)
  * @param  cnt   : number of sectors
  * @retval 0 = success, non-zero = failure
  */
uint8_t SD_ReadDisk(uint8_t *pbuf, uint32_t sector, uint8_t cnt);

/**
  * @brief  Write sectors
  * @param  pbuf  : data buffer
  * @param  sector: start sector number (512 bytes per sector)
  * @param  cnt   : number of sectors
  * @retval 0 = success, non-zero = failure
  */
uint8_t SD_WriteDisk(uint8_t *pbuf, uint32_t sector, uint8_t cnt);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_SDIO_H */
