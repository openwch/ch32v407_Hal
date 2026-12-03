/**
  ******************************************************************************
  * @file    sram.h
  * @brief   CH32V407 external SRAM driver (BSP layer, based on HAL_SRAM)
  *          Interface follows the official EXAM/FSMC/SRAM example, the
  *          implementation calls the HAL layer only.
  *
  *          Device : IS62WV25616BLL, 256K x 16 (512KByte), 55ns
  *          Bus    : FSMC Bank1 NOR/SRAM sub bank 1 (NE1, base 0x60000000),
  *                   16-bit data bus with multiplexed address/data lines
  *                   (A0..A15 driven on AD0..AD15 and latched by FSMC_NADV),
  *                   A16..A17 on dedicated address pins
  ******************************************************************************
  */

#ifndef __BSP_SRAM_H
#define __BSP_SRAM_H

#ifdef __cplusplus
extern "C" {
#endif

/* ch32v407_hal.h pulls in ch32v407_hal_conf.h and the enabled module headers.
 * HAL_SRAM_MODULE_ENABLED must be defined in ch32v407_hal_conf.h, the SRAM
 * header is guarded by "#if defined(FMC_Bank1) || defined(FSMC_Bank1)". */
#include "ch32v407_hal.h"

/* ----------------------------------------------------------------------------
 * Memory mapping
 * ---------------------------------------------------------------------------- */
#define SRAM_BASE_ADDR              (0x60000000UL)          /* FSMC bank1 NE1      */
#define SRAM_SIZE_BYTES             (512UL * 1024UL)        /* 256K x 16 = 512KByte */
#define SRAM_SIZE_HALFWORDS         (SRAM_SIZE_BYTES / 2UL)

/* ----------------------------------------------------------------------------
 * FSMC timing, unit: HCLK cycles.
 * The values are copied unchanged from the official EXAM/FSMC/SRAM example,
 * which runs the device at HCLK = HSI = 20MHz (1 cycle = 50ns):
 *   read  : AddressSetup 3 (200ns) AddressHold 2 (150ns) DataSetup 15 (800ns)
 *           BusTurnAround 1 (100ns)
 *   write : AddressSetup 3 (200ns) AddressHold 2 (150ns) DataSetup 30 (1550ns)
 *           BusTurnAround 1 (100ns)
 *   AccessMode A, asynchronous SRAM access with separate read/write timing
 *   (FSMC extended mode enabled), as in the official example.
 *   CLKDivision / DataLatency are only used by synchronous burst accesses; the
 *   LL layer programs (value - 1) and (value - 2), so the minimum valid values
 *   are used here instead of the 0 values of the official SPL example.
 * ---------------------------------------------------------------------------- */
#define SRAM_READ_ADDR_SETUP_TIME   (3U)
#define SRAM_READ_ADDR_HOLD_TIME    (2U)
#define SRAM_READ_DATA_SETUP_TIME   (15U)
#define SRAM_READ_BUS_TURNAROUND    (1U)
#define SRAM_WRITE_ADDR_SETUP_TIME  (3U)
#define SRAM_WRITE_ADDR_HOLD_TIME   (2U)
#define SRAM_WRITE_DATA_SETUP_TIME  (30U)
#define SRAM_WRITE_BUS_TURNAROUND   (1U)
#define SRAM_CLK_DIVISION           (2U)
#define SRAM_DATA_LATENCY           (2U)

/* ----------------------------------------------------------------------------
 * API
 * ---------------------------------------------------------------------------- */

/**
  * @brief  Initialize the external SRAM: FSMC clock and bus pins (MspInit),
  *         Bank1 setup through HAL_SRAM_Init
  * @retval 0 = success, 1 = HAL_SRAM_Init failed
  */
uint8_t SRAM_Init(void);

/**
  * @brief  Write half words to the SRAM
  * @param  offset: byte offset from the bank base address, must be 4-byte aligned
  * @param  pBuf  : source buffer, half words
  * @param  count : number of half words to write
  * @retval 0 = success, 1 = parameter error, 2 = HAL transfer failed
  */
uint8_t SRAM_WriteHalfWords(uint32_t offset, const uint16_t *pBuf, uint32_t count);

/**
  * @brief  Read half words from the SRAM
  * @param  offset: byte offset from the bank base address, must be 4-byte aligned
  * @param  pBuf  : destination buffer, half words
  * @param  count : number of half words to read
  * @retval 0 = success, 1 = parameter error, 2 = HAL transfer failed
  */
uint8_t SRAM_ReadHalfWords(uint32_t offset, uint16_t *pBuf, uint32_t count);

/**
  * @brief  Get the HAL SRAM state
  * @retval HAL_SRAM_STATE_xxx
  */
HAL_SRAM_StateTypeDef SRAM_GetState(void);

/**
  * @brief  Get the SRAM handle (for advanced use)
  * @retval pointer to SRAM_HandleTypeDef
  */
SRAM_HandleTypeDef *SRAM_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_SRAM_H */
