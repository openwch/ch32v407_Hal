/**
  ******************************************************************************
  * @file    ch32v407_hal_psram.h
  * @author  MCU Application Team
  * @brief   Header file of the CH32V407 PSRAM HAL module.
  *          This file contains the exported types, constants, macros and
  *          function prototypes of the PSRAM HAL driver.
  *
  ******************************************************************************
  * @attention
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  * @note CH32V407-PORT:
  *   HAL-style PSRAM controller driver for the CH32V407 built-in PSRAM. Only
  *   the controller-level (handle / state machine) API is provided here.
  *   The driver accesses the PSRAM registers directly through the device
  *   header (ch32v407xx.h) and never calls the LL driver
  *   (ch32v407_ll_psram.h). The chip-level API (MR registers / latency /
  *   blocking DMA) lives in the BSP layer instead, see BSP/psram.h and
  *   BSP/psram.c.
  *   HAL_PSRAM_Init() enables the controller clock, resets the controller,
  *   programs CTLR/TIMING and waits for the settle time, mirroring the SPL
  *   PSRAM_INIT flow.
  ******************************************************************************
  */
#ifndef __CH32V407_HAL_PSRAM_H
#define __CH32V407_HAL_PSRAM_H

#ifdef __cplusplus
extern "C" {
#endif

#include "ch32v407_hal_def.h"

/** @addtogroup CH32V407_HAL_Driver
  * @{
  */
/** @defgroup PSRAM PSRAM
  * @brief PSRAM HAL module driver
  * @{
  */
/* Register bit definitions --------------------------------------------------*/
/* The register bit definitions of the PSRAM controller are all provided by the
   device header ch32v407xx.h (PSRAM_CTLR_* / PSRAM_TIMING_* / PSRAM_ADDR_* /
   PSRAM_DMACR_* / PSRAM_CMD0_CFG_* / PSRAM_CMD1_CFG_* / PSRAM_CECFG_* /
   PSRAM_LATENCY_* / PSRAM_ISR_* / PSRAM_IER_*). The HAL layer references them
   directly instead of redefining them, consistent with the other HAL drivers
   of this project. */

/* Exported constants --------------------------------------------------------*/
/* Field values */
/* CTLR clear-FIFO mode */
#define PSRAM_CFIFO_BTWWRRD             (0x0UL)
#define PSRAM_CFIFO_WRADD               (0x1UL)

/* CTLR capacity encoding */
#define PSRAM_CAP_32M                   (0x100UL)
#define PSRAM_CAP_64M                   (0x300UL)
#define PSRAM_CAP_128M                  (0x500UL)
#define PSRAM_CAP_256M                  (0x700UL)

/* CTLR EXIT_LPMD (write 1 to trigger the exit from low power, write 0 has no
   effect) */
#define PSRAM_LPMD_TRIGGER              (0x1UL)
#define PSRAM_LPMD_NO_ACTION            (0x0UL)

/* ADDR MW bit */
#define PSRAM_MW_SET                    (0x1UL)
#define PSRAM_MW_CLEAR                  (0x0UL)

/* DMACR direction (1 = MEM -> PSRAM, 0 = PSRAM -> MEM) */
#define PSRAM_DMA_DIR_MEM_TO_PSRAM      (0x1UL)
#define PSRAM_DMA_DIR_PSRAM_TO_MEM      (0x0UL)

/* DMACR width (already aligned to bit10/bit11, no further shift) */
#define PSRAM_DMASIZE_16BIT             (0x400UL)
#define PSRAM_DMASIZE_32BIT             (0x800UL)

/* DMACR burst length (not shifted) */
#define PSRAM_DMA_BRST_NUM2             (0x0UL)
#define PSRAM_DMA_BRST_NUM4             (0x1UL)
#define PSRAM_DMA_BRST_NUM6             (0x2UL)
#define PSRAM_DMA_BRST_NUM8             (0x3UL)
#define PSRAM_DMA_BRST_NUM16            (0x8UL)

/* DMACR pause time (not shifted) */
#define PSRAM_DMA_PAUSE_TIM0            (0x0UL)
#define PSRAM_DMA_PAUSE_TIM1            (0x1UL)
#define PSRAM_DMA_PAUSE_TIM2            (0x2UL)
#define PSRAM_DMA_PAUSE_TIM3            (0x3UL)
#define PSRAM_DMA_PAUSE_TIM4            (0x4UL)
#define PSRAM_DMA_PAUSE_TIM5            (0x5UL)
#define PSRAM_DMA_PAUSE_TIM6            (0x6UL)
#define PSRAM_DMA_PAUSE_TIM7            (0x7UL)
#define PSRAM_DMA_PAUSE_TIM8            (0x8UL)
#define PSRAM_DMA_PAUSE_TIM9            (0x9UL)
#define PSRAM_DMA_PAUSE_TIM10           (0xAUL)
#define PSRAM_DMA_PAUSE_TIM11           (0xBUL)
#define PSRAM_DMA_PAUSE_TIM12           (0xCUL)
#define PSRAM_DMA_PAUSE_TIM13           (0xDUL)
#define PSRAM_DMA_PAUSE_TIM14           (0xEUL)
#define PSRAM_DMA_PAUSE_TIM15           (0xFUL)

/* Exported macros -----------------------------------------------------------*/
/* Register access macros (not redefined when already provided by CMSIS) */
#ifndef WRITE_REG
  #define WRITE_REG(REG, VAL)                  ((REG) = (VAL))
#endif
#ifndef READ_REG
  #define READ_REG(REG)                        ((REG))
#endif
#ifndef MODIFY_REG
  #define MODIFY_REG(REG, CLEARMASK, SETMASK) \
      WRITE_REG((REG), (((READ_REG(REG)) & (~(CLEARMASK))) | (SETMASK)))
#endif
#ifndef SET_BIT
  #define SET_BIT(REG, BIT)                    ((REG) |= (BIT))
#endif
#ifndef CLEAR_BIT
  #define CLEAR_BIT(REG, BIT)                  ((REG) &= ~(BIT))
#endif
#ifndef READ_BIT
  #define READ_BIT(REG, BIT)                   ((REG) & (BIT))
#endif

/* Exported types ------------------------------------------------------------*/
/* The structures are defined by the HAL layer itself and are fully independent
   from the LL layer. */
typedef struct
{
    uint32_t PSRAM_trc;      /*!< TRC value, 0x00 ~ 0xFF */
    uint32_t PSRAM_tcph;     /*!< TCPH value, 0x00 ~ 0xFF */
    uint32_t PSRAM_txlpd;    /*!< TXLPD value, 0x00 ~ 0xFF */
} PSRAM_TimingInitTypeDef;

typedef struct
{
    uint32_t PSRAM_cfifo;                          /*!< PSRAM_CFIFO_xx */
    uint32_t PSRAM_cap_cfg;                        /*!< PSRAM_CAP_xx */
    uint32_t PSRAM_exti_lpmd;                      /*!< PSRAM_LPMD_xx */
    PSRAM_TimingInitTypeDef *PSRAMTimingStruct;    /*!< Pointer to the timing structure */
} PSRAM_InitTypeDef;

typedef struct
{
    uint32_t PSRAM_DMA_DAT_DIR;      /*!< PSRAM_DMA_DIR_xx (not shifted) */
    uint32_t PSRAM_DMA_MEMORY_SIZE;  /*!< PSRAM_DMASIZE_xx (already aligned to bit10/bit11) */
    uint32_t PSRAM_DMA_DMA_ONEBL;    /*!< PSRAM_DMA_BRST_xx (not shifted) */
    uint32_t PSRAM_DMA_TOWBL_TOUT;   /*!< PSRAM_DMA_PAUSE_xx (not shifted) */
    uint32_t PSRAM_DMA_DATA_NUM;     /*!< Data number, 0x0000 ~ 0xFFFF */
} PSRAM_DMATypeDef;

#if defined(__GNUC__)
  #ifndef __weak
    #define __weak __attribute__((weak))
  #endif
#endif
#ifndef __weak
  #define __weak
#endif

/* Exported types ------------------------------------------------------------*/
/* Handle state and error codes */
typedef enum {
    HAL_PSRAM_STATE_RESET = 0x00U,
    HAL_PSRAM_STATE_READY = 0x01U,
    HAL_PSRAM_STATE_BUSY  = 0x02U,
    HAL_PSRAM_STATE_ERROR = 0x03U
} HAL_PSRAM_StateTypeDef;

#define HAL_PSRAM_ERROR_NONE       (0x00000000UL)
#define HAL_PSRAM_ERROR_PARAM      (0x00000001UL)
#define HAL_PSRAM_ERROR_STATE      (0x00000002UL)
#define HAL_PSRAM_ERROR_DMA        (0x00000004UL)
#define HAL_PSRAM_ERROR_CE         (0x00000008UL)
#define HAL_PSRAM_ERROR_ADDR       (0x00000010UL)

/* Exported macros -----------------------------------------------------------*/
/* HAL prefixed aliases */
#define HAL_PSRAM_IT_DMA           PSRAM_ISR_DMATF_Msk
#define HAL_PSRAM_IT_CEM_ERR       PSRAM_ISR_CENEIF_Msk
#define HAL_PSRAM_IT_ADDR_ERR      PSRAM_ISR_AEIF_Msk

/* CTLR.EXIT_LPMD: one-shot trigger bit, writing 1 makes PSRAM exit low power,
   writing 0 has no effect */
#define HAL_PSRAM_LPMD_Enable      PSRAM_LPMD_TRIGGER
#define HAL_PSRAM_LPMD_Disable     PSRAM_LPMD_NO_ACTION
#define HAL_PSRAM_LPMD_TRIGGER     PSRAM_LPMD_TRIGGER
#define HAL_PSRAM_LPMD_NO_ACTION   PSRAM_LPMD_NO_ACTION

/* DMACR.DAT_DIR: 1 = MEM->PSRAM (write PSRAM), 0 = PSRAM->MEM (read PSRAM) */
#define HAL_PSRAM_DMA_DIR_MEM          PSRAM_DMA_DIR_PSRAM_TO_MEM
#define HAL_PSRAM_DMA_DIR_PSRAM        PSRAM_DMA_DIR_MEM_TO_PSRAM
#define HAL_PSRAM_DMA_DIR_MEM_TO_PSRAM PSRAM_DMA_DIR_MEM_TO_PSRAM
#define HAL_PSRAM_DMA_DIR_PSRAM_TO_MEM PSRAM_DMA_DIR_PSRAM_TO_MEM

/* Exported types ------------------------------------------------------------*/
/* Handle definition */
typedef struct __HAL_PSRAM_HandleTypeDef HAL_PSRAM_HandleTypeDef;

struct __HAL_PSRAM_HandleTypeDef {
    PSRAM_TypeDef               *Instance;
    PSRAM_InitTypeDef            Init;
    __IO HAL_PSRAM_StateTypeDef  State;
    __IO uint32_t                ErrorCode;
    void (*DmaCpltCallback)(HAL_PSRAM_HandleTypeDef *hpsram);
    void (*ErrorCallback)  (HAL_PSRAM_HandleTypeDef *hpsram);
};

/* Exported constants --------------------------------------------------------*/
/* Chip-level constants (MR addresses / frequency codes / latency table of the
   built-in PSRAM) */
/* Capacity (board / chip level) */
#define HAL_PSRAM_MEMORY_32MB      (0U)
#define HAL_PSRAM_MEMORY_64MB      (1U)

/* MR addresses */
#define HAL_PSRAM_MR_ADDR_0        (0x00U)
#define HAL_PSRAM_MR_ADDR_1        (0x01U)
#define HAL_PSRAM_MR_ADDR_2        (0x02U)
#define HAL_PSRAM_MR_ADDR_4        (0x04U)
#define HAL_PSRAM_MR_ADDR_6        (0x06U)
#define HAL_PSRAM_MR_ADDR_8        (0x08U)

/* Frequency codes (used when writing MR4 / MR0) */
#define HAL_PSRAM_FRE_133M         (0x85U)
#define HAL_PSRAM_FRE_166M         (0xA6U)
#define HAL_PSRAM_FRE_200M         (0xC8U)

/* MR4 write latency codes */
#define HAL_PSRAM_MR4_WR_133M      (0x2U)
#define HAL_PSRAM_MR4_WR_166M      (0x6U)
#define HAL_PSRAM_MR4_WR_200M      (0x1U)

/* MR0 read latency codes */
#define HAL_PSRAM_MR0_RD_133M      (0x2U)
#define HAL_PSRAM_MR0_RD_166M      (0x3U)
#define HAL_PSRAM_MR0_RD_200M      (0x4U)

/* Latency value codes (used when writing the LATENCY register) */
#define HAL_PSRAM_LAT_66M          (0x3U)
#define HAL_PSRAM_LAT_109M         (0x4U)
#define HAL_PSRAM_LAT_133M         (0x5U)
#define HAL_PSRAM_LAT_166M         (0x6U)
#define HAL_PSRAM_LAT_200M         (0x7U)

/* Read latency type */
#define HAL_PSRAM_RD_VARIABLE      (0x0U)
#define HAL_PSRAM_RD_FIXED         (0x1U)

/* MR command codes (read back from CMD1_CFG at run time, register read only) */
#define HAL_PSRAM_CMD_MR_RESET     ((uint32_t)((PSRAM->CMD1_CFG & PSRAM_CMD1_CFG_GLRST_Msk) >> PSRAM_CMD1_CFG_GLRST_Pos))
#define HAL_PSRAM_CMD_MR_READ      ((uint32_t)((PSRAM->CMD1_CFG & PSRAM_CMD1_CFG_MREGR_Msk) >> PSRAM_CMD1_CFG_MREGR_Pos))
#define HAL_PSRAM_CMD_MR_WRITE     ((uint32_t)((PSRAM->CMD1_CFG & PSRAM_CMD1_CFG_MREGW_Msk) >> PSRAM_CMD1_CFG_MREGW_Pos))

/* DMA width */
#define HAL_PSRAM_DMA_SIZE_16BIT   PSRAM_DMASIZE_16BIT
#define HAL_PSRAM_DMA_SIZE_32BIT   PSRAM_DMASIZE_32BIT

/* Exported macros -----------------------------------------------------------*/
/* Assertion macros.
   Used by PSRAM_ASSERT() -> assert_param() in the .c file.
   They are only evaluated when USE_FULL_ASSERT is defined. */
#define IS_PSRAM_INSTANCE(INSTANCE)   ((INSTANCE) == PSRAM)

#define IS_PSRAM_FUNCTIONAL_STATE(STATE)  (((STATE) == DISABLE) || ((STATE) == ENABLE))

#define IS_PSRAM_LATENCY(LAT)         ((LAT) <= 0xFFU)
#define IS_PSRAM_MR_ADDR(ADDR)        ((ADDR) <= 0xFFU)
#define IS_PSRAM_CMD(CMD)             ((CMD) <= 0xFFU)
#define IS_PSRAM_MR_FREQ(FREQ)        ((FREQ) <= 0xFFU)

#define IS_PSRAM_DMA_SIZE(SIZE)       (((SIZE) == PSRAM_DMASIZE_16BIT) || ((SIZE) == PSRAM_DMASIZE_32BIT))
#define IS_PSRAM_DMA_DIR(DIR)         (((DIR) == PSRAM_DMA_DIR_MEM_TO_PSRAM) || \
                                       ((DIR) == PSRAM_DMA_DIR_PSRAM_TO_MEM))
#define IS_PSRAM_IT(IT)               (((IT) != 0U) && \
                                       (((IT) & ~(PSRAM_ISR_DMATF_Msk | PSRAM_ISR_CENEIF_Msk | \
                                                  PSRAM_ISR_AEIF_Msk)) == 0U))

#define IS_PSRAM_RD_TYPE(TYPE)        (((TYPE) == HAL_PSRAM_RD_VARIABLE) || ((TYPE) == HAL_PSRAM_RD_FIXED))

/* Exported functions --------------------------------------------------------*/
/* Controller-level API (former HAL) */
HAL_StatusTypeDef HAL_PSRAM_Init(HAL_PSRAM_HandleTypeDef *hpsram);
HAL_StatusTypeDef HAL_PSRAM_DeInit(HAL_PSRAM_HandleTypeDef *hpsram);
void              HAL_PSRAM_MspInit(HAL_PSRAM_HandleTypeDef *hpsram);    /* Weak definition */
void              HAL_PSRAM_MspDeInit(HAL_PSRAM_HandleTypeDef *hpsram);  /* Weak definition */

void HAL_PSRAM_StructInit(PSRAM_InitTypeDef *init);
void HAL_PSRAM_DMAStructInit(PSRAM_DMATypeDef *dma);

HAL_StatusTypeDef HAL_PSRAM_SetReadLatency (HAL_PSRAM_HandleTypeDef *hpsram, uint32_t lat);
HAL_StatusTypeDef HAL_PSRAM_SetWriteLatency(HAL_PSRAM_HandleTypeDef *hpsram, uint32_t lat);
uint32_t          HAL_PSRAM_GetReadLatency (HAL_PSRAM_HandleTypeDef *hpsram);
uint32_t          HAL_PSRAM_GetWriteLatency(HAL_PSRAM_HandleTypeDef *hpsram);
HAL_StatusTypeDef HAL_PSRAM_SetData(HAL_PSRAM_HandleTypeDef *hpsram, uint16_t data);
HAL_StatusTypeDef HAL_PSRAM_GetData(HAL_PSRAM_HandleTypeDef *hpsram, uint16_t *pdata);

HAL_StatusTypeDef HAL_PSRAM_SetBusy  (HAL_PSRAM_HandleTypeDef *hpsram, FunctionalState state);
uint32_t          HAL_PSRAM_IsBusy   (HAL_PSRAM_HandleTypeDef *hpsram);
HAL_StatusTypeDef HAL_PSRAM_SetMW    (HAL_PSRAM_HandleTypeDef *hpsram, FunctionalState state);
HAL_StatusTypeDef HAL_PSRAM_SetCMD   (HAL_PSRAM_HandleTypeDef *hpsram, uint8_t cmd);
HAL_StatusTypeDef HAL_PSRAM_SetMRAddr(HAL_PSRAM_HandleTypeDef *hpsram, uint8_t addr);

HAL_StatusTypeDef HAL_PSRAM_SetClearFifoMode(HAL_PSRAM_HandleTypeDef *hpsram, uint32_t mode);
HAL_StatusTypeDef HAL_PSRAM_SetCapacity     (HAL_PSRAM_HandleTypeDef *hpsram, uint32_t cap);
HAL_StatusTypeDef HAL_PSRAM_ExitLowPower    (HAL_PSRAM_HandleTypeDef *hpsram);
HAL_StatusTypeDef HAL_PSRAM_EnableDMAClearFifo (HAL_PSRAM_HandleTypeDef *hpsram);
HAL_StatusTypeDef HAL_PSRAM_DisableDMAClearFifo(HAL_PSRAM_HandleTypeDef *hpsram);
HAL_StatusTypeDef HAL_PSRAM_EnableCEWidthCheck (HAL_PSRAM_HandleTypeDef *hpsram);
HAL_StatusTypeDef HAL_PSRAM_DisableCEWidthCheck(HAL_PSRAM_HandleTypeDef *hpsram);

HAL_StatusTypeDef HAL_PSRAM_SetSyncBurstWriteCmd(HAL_PSRAM_HandleTypeDef *hpsram, uint8_t cmd);
HAL_StatusTypeDef HAL_PSRAM_SetSyncBurstReadCmd (HAL_PSRAM_HandleTypeDef *hpsram, uint8_t cmd);
HAL_StatusTypeDef HAL_PSRAM_SetSyncWriteCmd     (HAL_PSRAM_HandleTypeDef *hpsram, uint8_t cmd);
HAL_StatusTypeDef HAL_PSRAM_SetSyncReadCmd      (HAL_PSRAM_HandleTypeDef *hpsram, uint8_t cmd);
HAL_StatusTypeDef HAL_PSRAM_SetRefreshCmd       (HAL_PSRAM_HandleTypeDef *hpsram, uint8_t cmd);
HAL_StatusTypeDef HAL_PSRAM_SetGlobalRstCmd     (HAL_PSRAM_HandleTypeDef *hpsram, uint8_t cmd);
HAL_StatusTypeDef HAL_PSRAM_SetWriteRegCmd      (HAL_PSRAM_HandleTypeDef *hpsram, uint8_t cmd);
HAL_StatusTypeDef HAL_PSRAM_SetReadRegCmd       (HAL_PSRAM_HandleTypeDef *hpsram, uint8_t cmd);

HAL_StatusTypeDef HAL_PSRAM_DMA_Start(HAL_PSRAM_HandleTypeDef *hpsram,
                                      uint32_t *pBuffer, uint32_t addr,
                                      PSRAM_DMATypeDef *dmaCfg);
HAL_StatusTypeDef HAL_PSRAM_DMA_Stop(HAL_PSRAM_HandleTypeDef *hpsram);
void              HAL_PSRAM_DMA_IRQHandler(HAL_PSRAM_HandleTypeDef *hpsram);

HAL_StatusTypeDef HAL_PSRAM_EnableIT (HAL_PSRAM_HandleTypeDef *hpsram, uint32_t it);
HAL_StatusTypeDef HAL_PSRAM_DisableIT(HAL_PSRAM_HandleTypeDef *hpsram, uint32_t it);
FlagStatus        HAL_PSRAM_GetFlagStatus(HAL_PSRAM_HandleTypeDef *hpsram, uint32_t flag);
FlagStatus        HAL_PSRAM_GetTranFlagStatus(HAL_PSRAM_HandleTypeDef *hpsram, uint32_t flag);
void              HAL_PSRAM_ClearITPendingBit(HAL_PSRAM_HandleTypeDef *hpsram, uint32_t flag);

HAL_PSRAM_StateTypeDef HAL_PSRAM_GetState(HAL_PSRAM_HandleTypeDef *hpsram);
uint32_t               HAL_PSRAM_GetError(HAL_PSRAM_HandleTypeDef *hpsram);

/* Chip-level API moved to the BSP layer (BSP/psram.h) -----------------------*/
/* Wait_Busy_0() / PSRAMWriteReg() / ReadReg() / SetWrLatency() / SetRdLatency() /
   PSRAMDMAWrite() / PSRAMDMARead() / Global_RST_Set() */

/** @} */
/** @} */
#ifdef __cplusplus
}
#endif
#endif /* __CH32V407_HAL_PSRAM_H */