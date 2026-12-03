/**
  ******************************************************************************
  * @file    nand.h
  * @brief   CH32V407 NAND FLASH driver (BSP layer, based on HAL_NAND)
  *          Interface follows the official EXAM/FSMC/NANDFLASH example, the
  *          implementation calls the HAL layer only.
  ******************************************************************************
  */

#ifndef __BSP_NAND_H
#define __BSP_NAND_H

#ifdef __cplusplus
extern "C" {
#endif

/* ch32v407_hal.h pulls in ch32v407_hal_conf.h and the enabled module headers
 * (NAND/RCC/GPIO). ch32v407_hal_nand.h is guarded by
 * "#if defined(FMC_Bank3) || defined(FSMC_Bank2) ...", therefore the HAL
 * aggregator header has to be included first. */
#include "ch32v407_hal.h"

/* ----------------------------------------------------------------------------
 * FSMC Bank2 NAND pins (8-bit data bus, same mapping as the official
 * EXAM/FSMC/NANDFLASH example)
 *   FSMC_NOE      -> PD4    NAND RE#
 *   FSMC_NWE      -> PD5    NAND WE#
 *   FSMC_NE1_NCE2 -> PD7    NAND CE#
 *   FSMC_NWAIT    -> PD6    NAND R/B# (pull-up input)
 *   FSMC_A16      -> PD11   NAND CLE
 *   FSMC_A17      -> PD12   NAND ALE
 *   FSMC_D0..D3   -> PD14 / PD15 / PD0 / PD1
 *   FSMC_D4..D7   -> PE7 / PE8 / PE9 / PE10
 * ---------------------------------------------------------------------------- */
#define NAND_CTRL_PORT      GPIOD
#define NAND_CTRL_PINS      (GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_4 | GPIO_PIN_5 | \
                             GPIO_PIN_7 | GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_14 | GPIO_PIN_15)

#define NAND_DATA_PORT      GPIOE
#define NAND_DATA_PINS      (GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10)

#define NAND_RB_PORT        GPIOD
#define NAND_RB_PIN         GPIO_PIN_6

/* ----------------------------------------------------------------------------
 * FSMC timing, unit: HCLK cycles
 *   HCLK = 200MHz (1 cycle = 5ns)
 *     Setup(4) = 20ns >= tCLS / tALS / tDS (12ns)
 *     Wait (9) = 45ns >= tWP / tRP (12ns), tREA (20ns)
 *     Hold (4) = 20ns >= tDH (5ns)
 * ---------------------------------------------------------------------------- */
#define NAND_COM_SETUP_TIME     (4U)
#define NAND_COM_WAIT_TIME      (9U)
#define NAND_COM_HOLD_TIME      (4U)
#define NAND_COM_HIZ_TIME       (3U)

#define NAND_ATT_SETUP_TIME     (4U)
#define NAND_ATT_WAIT_TIME      (9U)
#define NAND_ATT_HOLD_TIME      (4U)
#define NAND_ATT_HIZ_TIME       (3U)

/* CLE low to RE low delay and ALE low to RE low delay (as in the official example) */
#define NAND_TCLR_SETUP_TIME    (0U)
#define NAND_TAR_SETUP_TIME     (1U)

/* ----------------------------------------------------------------------------
 * Device characteristics (W29N01HV: 1Gbit SLC NAND, 128MB)
 *   2048-byte page + 64-byte spare area, 64 pages per block, 1024 blocks
 * Note: the HAL derives the number of row address cycles from
 *       BlockSize * BlockNbr (2 row cycles when the value is <= 65535).
 *       A 1Gbit device uses a 2-byte row address, so the geometry is described
 *       as 2 planes x 512 blocks; the resulting mapping
 *       page + (block + plane * PlaneSize) * BlockSize
 *       is identical to the linear block index.
 * ---------------------------------------------------------------------------- */
#define NAND_PAGE_SIZE          (2048U)
#define NAND_SPARE_SIZE         (64U)
#define NAND_PAGE_PER_BLOCK     (64U)
#define NAND_BLOCK_PER_PLANE    (512U)
#define NAND_PLANE_NUM          (2U)
#define NAND_BLOCK_TOTAL        (NAND_BLOCK_PER_PLANE * NAND_PLANE_NUM)

/* W29N01HV ID as used by the official example (ID string 0xEF 0xF1 0x00 0x95 0x00) */
#define NAND_DEV_ID_W29N01HV    (0xF1009500UL)

/**
  * @brief  Initialize NAND: FSMC clock and pins (MspInit), Bank2 setup,
  *         device configuration and ID read
  * @retval 0 = success, 1 = HAL init failed, 2 = device config failed,
  *         3 = reset failed, 4 = ID read failed
  */
uint8_t NAND_Init(void);

/**
  * @brief  Get the device ID (valid after NAND_Init)
  * @retval ID, same format as the official example (Device_Id | Third_Id | Fourth_Id << 8)
  */
uint32_t NAND_GetID(void);

/**
  * @brief  Get the device name (only W29N01HV is recognized, otherwise "unknown")
  * @retval name string
  */
const char *NAND_GetDeviceName(void);

/**
  * @brief  Get the device capacity
  * @retval capacity in MB
  */
uint32_t NAND_GetCapacityMB(void);

/**
  * @brief  Erase one block
  * @param  blockNum: block index (0 .. NAND_BLOCK_TOTAL-1)
  * @retval 0 = success, non-zero = failure
  */
uint8_t NAND_EraseBlock(uint32_t blockNum);

/**
  * @brief  Write page data
  * @param  blockNum: block index
  * @param  pageNum : page index inside the block (0 .. NAND_PAGE_PER_BLOCK-1)
  * @param  pBuf    : data to write
  * @param  len     : data length in bytes (must be a multiple of the page size)
  * @retval 0 = success, non-zero = failure
  */
uint8_t NAND_WritePage(uint32_t blockNum, uint32_t pageNum, const uint8_t *pBuf, uint32_t len);

/**
  * @brief  Read page data
  * @param  blockNum: block index
  * @param  pageNum : page index inside the block (0 .. NAND_PAGE_PER_BLOCK-1)
  * @param  pBuf    : destination buffer
  * @param  len     : data length in bytes (must be a multiple of the page size)
  * @retval 0 = success, non-zero = failure
  */
uint8_t NAND_ReadPage(uint32_t blockNum, uint32_t pageNum, uint8_t *pBuf, uint32_t len);

/**
  * @brief  Get the NAND handle (for advanced use such as ECC or spare area access)
  * @retval pointer to NAND_HandleTypeDef
  */
NAND_HandleTypeDef *NAND_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_NAND_H */
