/**
  ******************************************************************************
  * @file    norflash.h
  * @brief   CH32V407 NOR FLASH driver (BSP layer, based on HAL_NOR)
  *          Interface follows the official EXAM/FSMC/NORFLASH example, the
  *          implementation calls the HAL layer only.
  *
  *          Device : MT28EW128ABA1LJS-0SIT, 128Mbit (16MByte) x16 parallel NOR
  *          Bus    : FSMC Bank1 NOR/SRAM sub bank 1 (NE1, base 0x60000000),
  *                   16-bit data bus with multiplexed address/data lines
  *                   (A0..A15 driven on D0..D15 and latched by FSMC_NADV),
  *                   A16..A22 on dedicated address pins
  ******************************************************************************
  */

#ifndef __BSP_NORFLASH_H
#define __BSP_NORFLASH_H

#ifdef __cplusplus
extern "C" {
#endif

/* ch32v407_hal.h pulls in ch32v407_hal_conf.h and the enabled module headers.
 * HAL_NOR_MODULE_ENABLED must be defined in ch32v407_hal_conf.h, the NOR
 * header is guarded by "#if defined(FMC_Bank1) || defined(FSMC_Bank1)". */
#include "ch32v407_hal.h"

/* ----------------------------------------------------------------------------
 * Memory mapping
 * ---------------------------------------------------------------------------- */
#define NORFLASH_BASE_ADDR          (0x60000000UL)          /* FSMC bank1 NE1          */
#define NORFLASH_SIZE_BYTES         (16UL * 1024UL * 1024UL) /* 128Mbit = 16MByte      */
#define NORFLASH_BLOCK_SIZE         (0x20000UL)             /* uniform block, 128KByte */

/* ----------------------------------------------------------------------------
 * Bus configuration
 *   NORFLASH_DATA_ADDRESS_MUX: official example wiring, the address lines A0..A15
 *   share the data lines and are latched by FSMC_NADV.
 * ---------------------------------------------------------------------------- */
#define NORFLASH_DATA_ADDRESS_MUX   FSMC_DATA_ADDRESS_MUX_ENABLE

/* ----------------------------------------------------------------------------
 * FSMC timing, unit: HCLK cycles (this project runs HCLK = 200MHz, 1 cycle =
 * 5ns). Because the unit shrinks with the clock, the official example values
 * (address setup 8 / data setup 10, taken for a slower HCLK) are too short here
 * and make the multiplexed accesses unreliable (unstable device ID, incomplete
 * erase, corrupted data), so the values below are scaled for margin:
 *   AddressSetupTime 15 ->  75ns   address setup (address latch setup)
 *   AddressHoldTime   0 ->   0ns   address hold
 *   DataSetupTime    30 -> 150ns   data phase
 *   BusTurnAround     2 ->  10ns   bus turnaround
 *   AccessMode         C   asynchronous mode C, used for multiplexed accesses
 *   CLKDivision / DataLatency are only used by synchronous burst accesses; the
 *   LL layer programs (value - 1) and (value - 2), so the minimum valid values
 *   are used here instead of the 0 values of the official SPL example.
 * ---------------------------------------------------------------------------- */
#define NORFLASH_ADDR_SETUP_TIME    (15U)
#define NORFLASH_ADDR_HOLD_TIME     (0U)
#define NORFLASH_DATA_SETUP_TIME    (30U)
#define NORFLASH_BUS_TURNAROUND     (2U)
#define NORFLASH_CLK_DIVISION       (2U)
#define NORFLASH_DATA_LATENCY       (2U)

/* ----------------------------------------------------------------------------
 * Operation timeouts (unit: ms)
 * ---------------------------------------------------------------------------- */
#define NORFLASH_BLOCK_ERASE_TIMEOUT    (10000U)
#define NORFLASH_PROGRAM_TIMEOUT        (1000U)
#define NORFLASH_CHIP_ERASE_TIMEOUT     (300000U)

/* ----------------------------------------------------------------------------
 * CFI primary command sets supported by the HAL NOR driver
 * (values are defined in ch32v407_hal_nor.c, JEDEC JEP137B)
 * ---------------------------------------------------------------------------- */
#define NORFLASH_CMD_SET_INTEL_SHARP    (0x0001U)
#define NORFLASH_CMD_SET_AMD_FUJITSU    (0x0002U)

/* ----------------------------------------------------------------------------
 * Values answered by the JEDEC CFI query, CFI words 0x10..0x13
 * ---------------------------------------------------------------------------- */
#define NORFLASH_CFI_Q                  (0x0051U)   /* 'Q' */
#define NORFLASH_CFI_R                  (0x0052U)   /* 'R' */
#define NORFLASH_CFI_Y                  (0x0059U)   /* 'Y' */

/**
  * @brief NOR FLASH device information (valid after NORFLASH_Init)
  */
typedef struct
{
  uint32_t manufacturer;      /*!< manufacturer code read back from the device   */
  uint32_t device1;           /*!< device code 1                                 */
  uint32_t device2;           /*!< device code 2                                 */
  uint32_t device3;           /*!< device code 3                                 */
  uint32_t commandSet;        /*!< CFI primary command set detected by HAL_NOR_Init */
  uint32_t capacityBytes;     /*!< configured device capacity in bytes           */
  uint32_t blockSize;         /*!< configured erase block size in bytes          */

  /* bring-up diagnostics (raw bus accesses, useful when the CFI detection fails) */
  uint32_t initStatus;        /*!< status of the last HAL_NOR_Init call          */
  uint32_t halCommandSet;     /*!< command set value read by HAL_NOR_Init        */
  uint32_t muxUsed;           /*!< address/data multiplexing value tried last    */
  uint32_t cfiFirst;          /*!< CFI word 0x10 of the first (cold) query       */
  uint32_t cfiQ;              /*!< CFI word 0x10 of the repeated query, 0x0051   */
  uint32_t cfiR;              /*!< CFI word 0x11, expected 0x0052 'R'            */
  uint32_t cfiY;              /*!< CFI word 0x12, expected 0x0059 'Y'            */
  uint32_t cfiCommandSet;     /*!< CFI word 0x13, primary command set            */
  uint32_t rawManufacturer;   /*!< raw autoselect manufacturer code              */
  uint32_t rawDevice;         /*!< raw autoselect device code                    */
  uint32_t busPullUp;         /*!< data pins read back as GPIO with pull-up      */
  uint32_t busPullDown;       /*!< data pins read back as GPIO with pull-down    */
} NORFLASH_InfoTypeDef;

/**
  * @brief  Initialize the NOR FLASH: FSMC clock and bus pins (MspInit), Bank1
  *         setup through HAL_NOR_Init, command set detection and ID read
  * @retval 0 = success, 1 = HAL_NOR_Init failed, 2 = unsupported command set,
  *         3 = ID read failed, 4 = return to read mode failed
  */
uint8_t NORFLASH_Init(void);

/**
  * @brief  Get the device information (valid after NORFLASH_Init)
  * @retval pointer to the device information
  */
const NORFLASH_InfoTypeDef *NORFLASH_GetInfo(void);

/**
  * @brief  Get the name of the detected command set
  * @retval "AMD/Fujitsu" / "Intel/Sharp" / "unknown"
  */
const char *NORFLASH_GetCommandSetName(void);

/**
  * @brief  Erase the block that contains the given address
  * @param  offset: byte offset from the bank base address
  * @retval 0 = success, non-zero = failure
  */
uint8_t NORFLASH_EraseBlock(uint32_t offset);

/**
  * @brief  Write half words to the NOR FLASH (the target block must be erased)
  * @param  offset: byte offset from the bank base address
  * @param  pBuf  : source buffer, half words
  * @param  count : number of half words to write
  * @retval 0 = success, non-zero = failure
  */
uint8_t NORFLASH_WriteHalfWords(uint32_t offset, const uint16_t *pBuf, uint32_t count);

/**
  * @brief  Read half words from the NOR FLASH
  * @param  offset: byte offset from the bank base address
  * @param  pBuf  : destination buffer, half words
  * @param  count : number of half words to read
  * @retval 0 = success, non-zero = failure
  */
uint8_t NORFLASH_ReadHalfWords(uint32_t offset, uint16_t *pBuf, uint32_t count);

/**
  * @brief  Put the device back into read mode (reset command)
  * @retval 0 = success, non-zero = failure
  */
uint8_t NORFLASH_Reset(void);

/**
  * @brief  Get the device ready/busy state (RY/BY# pin, PD6)
  * @retval 1 = ready, 0 = busy
  */
uint8_t NORFLASH_IsReady(void);

/**
  * @brief  Get the NOR handle (for advanced use)
  * @retval pointer to NOR_HandleTypeDef
  */
NOR_HandleTypeDef *NORFLASH_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_NORFLASH_H */
