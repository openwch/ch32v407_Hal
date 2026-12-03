/**
  ******************************************************************************
  * @file    ch32v407_ll_psram.h
  * @brief   Header file of PSRAM LL module.
  ******************************************************************************
  * @attention
  *
  * This LL-style PSRAM driver is refactored from the WCH standard peripheral
  * library (ch32v4x7_psram.c/h). Value macros keep the original "un-shifted"
  * semantics so that existing BSP code can migrate with minimal changes.
  *
  ******************************************************************************
  */
#ifndef __CH32V407_LL_PSRAM_H
#define __CH32V407_LL_PSRAM_H

#ifdef __cplusplus
extern "C" {
#endif

#include "ch32v407xx.h"

/* Exported macros -----------------------------------------------------------*/
#ifndef __STATIC_INLINE
  #if defined(__GNUC__)
    #define __STATIC_INLINE  static inline __attribute__((always_inline))
  #else
    #define __STATIC_INLINE  static inline
  #endif
#endif

#ifndef WRITE_REG
  #define WRITE_REG(REG, VAL)                    ((REG) = (VAL))
#endif
#ifndef READ_REG
  #define READ_REG(REG)                          ((REG))
#endif
#ifndef MODIFY_REG
  #define MODIFY_REG(REG, CLEARMASK, SETMASK) \
      WRITE_REG((REG), (((READ_REG(REG)) & (~(CLEARMASK))) | (SETMASK)))
#endif
#ifndef SET_BIT
  #define SET_BIT(REG, BIT)                      ((REG) |= (BIT))
#endif
#ifndef CLEAR_BIT
  #define CLEAR_BIT(REG, BIT)                    ((REG) &= ~(BIT))
#endif
#ifndef READ_BIT
  #define READ_BIT(REG, BIT)                     ((REG) & (BIT))
#endif

/* Exported types ------------------------------------------------------------*/
typedef struct {
    uint32_t PSRAM_trc;      /*!< TRC value, 0x00 ~ 0xFF */
    uint32_t PSRAM_tcph;     /*!< TCPH value, 0x00 ~ 0xFF */
    uint32_t PSRAM_txlpd;    /*!< TXLPD value, 0x00 ~ 0xFF */
} PSRAMTimingInitTypeDef;

typedef struct {
    uint32_t PSRAM_cfifo;
    uint32_t PSRAM_cap_cfg;
    uint32_t PSRAM_exti_lpmd;
    PSRAMTimingInitTypeDef *PSRAMTimingStruct;
} PSRAMInitTypeDef;

typedef struct {
    uint32_t PSRAM_DMA_DAT_DIR;      /*!< 0 = MEM, 1 = PSRAM (not shifted) */
    uint32_t PSRAM_DMA_MEMORY_SIZE;  /*!< 0x400 / 0x800 (already aligned to bit10/bit11) */
    uint32_t PSRAM_DMA_DMA_ONEBL;    /*!< 0/1/2/3/8 (not shifted, shifted left by 16 internally) */
    uint32_t PSRAM_DMA_TOWBL_TOUT;   /*!< 0 ~ 15 (not shifted, shifted left by 20 internally) */
    uint32_t PSRAM_DMA_DATA_NUM;     /*!< Number of data, 0x0000 ~ 0xFFFF */
} PSRAMDMATypeDef;

/* Register fields (_Pos / _Msk) ---------------------------------------------*/
/* ---- CTLR ---- */
#define LL_PSRAM_CTLR_CFIFO_Pos            (4U)
#define LL_PSRAM_CTLR_CFIFO_Msk            (0x1UL << LL_PSRAM_CTLR_CFIFO_Pos)
#define LL_PSRAM_CTLR_DMA_CFIFO_Pos        (5U)    /* manual: DFIFO */
#define LL_PSRAM_CTLR_DMA_CFIFO_Msk        (0x1UL << LL_PSRAM_CTLR_DMA_CFIFO_Pos)
#define LL_PSRAM_CTLR_CAP_Pos              (8U)
#define LL_PSRAM_CTLR_CAP_Msk              (0x7UL << LL_PSRAM_CTLR_CAP_Pos)
#define LL_PSRAM_CTLR_EXTI_LPMD_Pos        (16U)
#define LL_PSRAM_CTLR_EXTI_LPMD_Msk        (0x1UL << LL_PSRAM_CTLR_EXTI_LPMD_Pos)

/* ---- TIMING ---- */
#define LL_PSRAM_TIMING_TRC_Pos            (0U)
#define LL_PSRAM_TIMING_TRC_Msk            (0xFFUL << LL_PSRAM_TIMING_TRC_Pos)
#define LL_PSRAM_TIMING_TCPH_Pos           (16U)
#define LL_PSRAM_TIMING_TCPH_Msk           (0xFFUL << LL_PSRAM_TIMING_TCPH_Pos)
#define LL_PSRAM_TIMING_TXLPD_Pos          (24U)
#define LL_PSRAM_TIMING_TXLPD_Msk          (0xFFUL << LL_PSRAM_TIMING_TXLPD_Pos)

/* ---- LATENCY ---- */
#define LL_PSRAM_LATENCY_RD_Pos            (0U)
#define LL_PSRAM_LATENCY_RD_Msk            (0xFFUL << LL_PSRAM_LATENCY_RD_Pos)
#define LL_PSRAM_LATENCY_WR_Pos            (8U)
#define LL_PSRAM_LATENCY_WR_Msk            (0xFFUL << LL_PSRAM_LATENCY_WR_Pos)

/* ---- ADDR ---- */
#define LL_PSRAM_ADDR_BUSY_Pos             (0U)
#define LL_PSRAM_ADDR_BUSY_Msk             (0x1UL << LL_PSRAM_ADDR_BUSY_Pos)
#define LL_PSRAM_ADDR_MW_Pos               (1U)
#define LL_PSRAM_ADDR_MW_Msk               (0x1UL << LL_PSRAM_ADDR_MW_Pos)
#define LL_PSRAM_ADDR_CMD_Pos              (8U)
#define LL_PSRAM_ADDR_CMD_Msk              (0xFFUL << LL_PSRAM_ADDR_CMD_Pos)
#define LL_PSRAM_ADDR_MR_ADDR_Pos          (16U)   /* manual: MR_ADDR0[7:0] */
#define LL_PSRAM_ADDR_MR_ADDR_Msk          (0xFFUL << LL_PSRAM_ADDR_MR_ADDR_Pos)

/* ---- DMACR ---- */
#define LL_PSRAM_DMACR_EN_Pos              (0U)
#define LL_PSRAM_DMACR_EN_Msk              (0x1UL << LL_PSRAM_DMACR_EN_Pos)
#define LL_PSRAM_DMACR_DIR_Pos             (4U)
#define LL_PSRAM_DMACR_DIR_Msk             (0x1UL << LL_PSRAM_DMACR_DIR_Pos)
#define LL_PSRAM_DMACR_MEMSIZE_Pos         (10U)
#define LL_PSRAM_DMACR_MEMSIZE_Msk         (0x3UL << LL_PSRAM_DMACR_MEMSIZE_Pos)
#define LL_PSRAM_DMACR_ONEBL_Pos           (16U)
#define LL_PSRAM_DMACR_ONEBL_Msk           (0xFUL << LL_PSRAM_DMACR_ONEBL_Pos)
#define LL_PSRAM_DMACR_TOUT_Pos            (20U)
#define LL_PSRAM_DMACR_TOUT_Msk            (0xFUL << LL_PSRAM_DMACR_TOUT_Pos)

/* ---- CECFG ---- */
#define LL_PSRAM_CECFG_CEPW_Pos            (16U)
#define LL_PSRAM_CECFG_CEPW_Msk            (0x1UL << LL_PSRAM_CECFG_CEPW_Pos)

/* ---- IER / ISR ----
 * Bit positions confirmed by the BSP: DMA completion flag = ISR bit1 (0x2).
 * Verify them against the reference manual before running on hardware and
 * update the three _Pos values below if they differ. */
#define LL_PSRAM_IT_DMA_Pos                (1U)     /* DMATEN / DMATF */
#define LL_PSRAM_IT_DMA_Msk                (0x1UL << LL_PSRAM_IT_DMA_Pos)
#define LL_PSRAM_IT_CEM_ERR_Pos            (2U)     /* CENEIEN / CENEIF */
#define LL_PSRAM_IT_CEM_ERR_Msk            (0x1UL << LL_PSRAM_IT_CEM_ERR_Pos)
#define LL_PSRAM_IT_ADDR_ERR_Pos           (3U)     /* AEIEN / AEIF */
#define LL_PSRAM_IT_ADDR_ERR_Msk           (0x1UL << LL_PSRAM_IT_ADDR_ERR_Pos)

/* ---- CMD0_CFG / CMD1_CFG fields ---- */
#define LL_PSRAM_CMD0_SYNCBWR_Pos          (24U)
#define LL_PSRAM_CMD0_SYNCBWR_Msk          (0xFFUL << LL_PSRAM_CMD0_SYNCBWR_Pos)
#define LL_PSRAM_CMD0_SYNCBR_Pos           (16U)
#define LL_PSRAM_CMD0_SYNCBR_Msk           (0xFFUL << LL_PSRAM_CMD0_SYNCBR_Pos)
#define LL_PSRAM_CMD0_SYNCW_Pos            (8U)
#define LL_PSRAM_CMD0_SYNCW_Msk            (0xFFUL << LL_PSRAM_CMD0_SYNCW_Pos)
#define LL_PSRAM_CMD0_SYNCR_Pos            (0U)
#define LL_PSRAM_CMD0_SYNCR_Msk            (0xFFUL << LL_PSRAM_CMD0_SYNCR_Pos)

#define LL_PSRAM_CMD1_REFRESH_Pos          (24U)   /* manual: REFRESH[7:0], reset 0xB0 */
#define LL_PSRAM_CMD1_REFRESH_Msk          (0xFFUL << LL_PSRAM_CMD1_REFRESH_Pos)
#define LL_PSRAM_CMD1_GLOBRST_Pos          (16U)   /* manual: GLRST[7:0], reset 0xFF */
#define LL_PSRAM_CMD1_GLOBRST_Msk          (0xFFUL << LL_PSRAM_CMD1_GLOBRST_Pos)
#define LL_PSRAM_CMD1_WRREG_Pos            (8U)    /* manual: MREGW[7:0], reset 0xC0 */
#define LL_PSRAM_CMD1_WRREG_Msk            (0xFFUL << LL_PSRAM_CMD1_WRREG_Pos)
#define LL_PSRAM_CMD1_RDREG_Pos            (0U)    /* manual: MREGR[7:0], reset 0x40 */
#define LL_PSRAM_CMD1_RDREG_Msk            (0xFFUL << LL_PSRAM_CMD1_RDREG_Pos)

/* Field values ---------------------------------------------------------------*/
/* Values keep the original library "un-shifted" semantics and remain fully
   compatible with the parameters passed by the BSP. */
/* Clear-FIFO */
#define LL_PSRAM_CFIFO_BTWWRRD             (0x0UL)   /*!< Shifted left by 4 internally */
#define LL_PSRAM_CFIFO_WRADD               (0x1UL)   /*!< Shifted left by 4 internally */
#define PSRAM_CFIFO_BTWWRRD                LL_PSRAM_CFIFO_BTWWRRD
#define PSRAM_CFIFO_WRADD                  LL_PSRAM_CFIFO_WRADD

/* Capacity: hardware encoding of the original library, bit8 is always 1 */
#define LL_PSRAM_CAP_32M                   (0x100UL)
#define LL_PSRAM_CAP_64M                   (0x300UL)
#define LL_PSRAM_CAP_128M                  (0x500UL)
#define LL_PSRAM_CAP_256M                  (0x700UL)
#define PSRAM_CAP_32M                      LL_PSRAM_CAP_32M
#define PSRAM_CAP_64M                      LL_PSRAM_CAP_64M
#define PSRAM_CAP_128M                     LL_PSRAM_CAP_128M
#define PSRAM_CAP_256M                     LL_PSRAM_CAP_256M
#define PSRAM_CAPCFG_32M                   LL_PSRAM_CAP_32M    /*!< Spelling used by the original .c file */

/* LPMD / EXIT_LPMD (CTLR bit16; manual: writing 1 triggers the exit from low
 * power mode, writing 0 has no effect) */
#define LL_PSRAM_LPMD_EXIT_TRIGGER         (0x1UL)   /*!< Shifted left by 16 internally */
#define LL_PSRAM_LPMD_NO_ACTION            (0x0UL)
/* Compatible names kept from the original library (same semantics) */
#define LL_PSRAM_LPMD_Enable               LL_PSRAM_LPMD_EXIT_TRIGGER
#define LL_PSRAM_LPMD_Disable              LL_PSRAM_LPMD_NO_ACTION
#define PSRAM_LPMD_Enable                  LL_PSRAM_LPMD_EXIT_TRIGGER
#define PSRAM_LPMD_Disable                 LL_PSRAM_LPMD_NO_ACTION

/* DMA direction (not shifted, shifted left by 4 internally; manual DAT_DIR:
 * 1 = MEM->PSRAM, 0 = PSRAM->MEM) */
#define LL_PSRAM_DMA_DIR_MEM_TO_PSRAM      (0x1UL)
#define LL_PSRAM_DMA_DIR_PSRAM_TO_MEM      (0x0UL)
/* Compatible names kept from the original library (same semantics) */
#define LL_PSRAM_DMA_DIR_MEM               LL_PSRAM_DMA_DIR_PSRAM_TO_MEM
#define LL_PSRAM_DMA_DIR_PSRAM             LL_PSRAM_DMA_DIR_MEM_TO_PSRAM
#define DMA_DIR_MEM                        LL_PSRAM_DMA_DIR_PSRAM_TO_MEM
#define DMA_DIR_PSRAM                      LL_PSRAM_DMA_DIR_MEM_TO_PSRAM

/* DMA width (already aligned to bit10/bit11, identical to the original library,
 * no further shift) */
#define LL_PSRAM_DMA_SIZE_16               (0x400UL)
#define LL_PSRAM_DMA_SIZE_32               (0x800UL)
#define PSRAM_DMA_SIZE_16                  LL_PSRAM_DMA_SIZE_16
#define PSRAM_DMA_SIZE_32                  LL_PSRAM_DMA_SIZE_32

/* DMA burst length (not shifted, shifted left by 16 internally) */
#define DMA_BRST_NUM2                      (0x0UL)
#define DMA_BRST_NUM4                      (0x1UL)
#define DMA_BRST_NUM6                      (0x2UL)
#define DMA_BRST_NUM8                      (0x3UL)
#define DMA_BRST_NUM16                     (0x8UL)

/* DMA pause time (not shifted, shifted left by 20 internally) */
#define DMA_PAUSE_TIM0                     (0x0UL)
#define DMA_PAUSE_TIM1                     (0x1UL)
#define DMA_PAUSE_TIM2                     (0x2UL)
#define DMA_PAUSE_TIM3                     (0x3UL)
#define DMA_PAUSE_TIM4                     (0x4UL)
#define DMA_PAUSE_TIM5                     (0x5UL)
#define DMA_PAUSE_TIM6                     (0x6UL)
#define DMA_PAUSE_TIM7                     (0x7UL)
#define DMA_PAUSE_TIM8                     (0x8UL)
#define DMA_PAUSE_TIM9                     (0x9UL)
#define DMA_PAUSE_TIM10                    (0xAUL)
#define DMA_PAUSE_TIM11                    (0xBUL)
#define DMA_PAUSE_TIM12                    (0xCUL)
#define DMA_PAUSE_TIM13                    (0xDUL)
#define DMA_PAUSE_TIM14                    (0xEUL)
#define DMA_PAUSE_TIM15                    (0xFUL)

/* MW / BUSY bit values of ADDR.
 * Note: these are not values of the ADDR.CMD field. The manual defines the
 * CMD field as "0x40 to read a mode register, 0xC0 to write a mode register",
 * which corresponds to MREGR/MREGW of CMD1_CFG. */
#define LL_PSRAM_ADDR_MW_SET               (0x2UL)
#define LL_PSRAM_ADDR_MW_CLEAR             (0x0UL)
#define LL_PSRAM_ADDR_BUSY_SET             (0x1UL)
#define CMD_MW_Write                       LL_PSRAM_ADDR_MW_SET      /*!< Legacy name, MW bit only */
#define CMD_MW_Read                        LL_PSRAM_ADDR_MW_CLEAR    /*!< Legacy name, MW bit only */
#define CMD_BUSY                           LL_PSRAM_ADDR_BUSY_SET    /*!< Legacy name, BUSY bit only */

/* Internal state machine constants */
#define Idle_state                         (0x0UL)
#define SdAdd_state                        (0x1UL)
#define WrReg_state                        (0x2UL)
#define ReReg_state                        (0x3UL)
#define WrDelay_state                      (0x4UL)
#define WrDat_state                        (0x6UL)
#define RdDelay_state                      (0x7UL)
#define WtCEM_Completion                   (0xFUL)

/* Exported functions --------------------------------------------------------*/
void LL_PSRAM_StructInit   (PSRAMInitTypeDef *init);
void LL_PSRAM_DMAStructInit(PSRAMDMATypeDef  *dma);
void LL_PSRAM_Init         (PSRAMInitTypeDef *init);
void LL_PSRAM_DeInit       (void);
void LL_PSRAM_ConfigDMA    (uint32_t *pBuffer, uint32_t addr, PSRAMDMATypeDef *cfg);

/* Mode register addresses (available to LL-only users) ----------------------*/
#define LL_PSRAM_MR_ADDR_0                 (0x00UL)
#define LL_PSRAM_MR_ADDR_1                 (0x01UL)
#define LL_PSRAM_MR_ADDR_2                 (0x02UL)
#define LL_PSRAM_MR_ADDR_4                 (0x04UL)
#define LL_PSRAM_MR_ADDR_6                 (0x06UL)
#define LL_PSRAM_MR_ADDR_8                 (0x08UL)

/* Parameter checking macros (for use with assert_param) ---------------------*/
#define IS_LL_PSRAM_CFIFO(__VALUE__)     (((__VALUE__) == LL_PSRAM_CFIFO_BTWWRRD) || \
                                          ((__VALUE__) == LL_PSRAM_CFIFO_WRADD))
#define IS_LL_PSRAM_CAPACITY(__VALUE__)  (((__VALUE__) == LL_PSRAM_CAP_32M)  || \
                                          ((__VALUE__) == LL_PSRAM_CAP_64M)  || \
                                          ((__VALUE__) == LL_PSRAM_CAP_128M) || \
                                          ((__VALUE__) == LL_PSRAM_CAP_256M))
#define IS_LL_PSRAM_LPMD(__VALUE__)      (((__VALUE__) == LL_PSRAM_LPMD_Enable) || \
                                          ((__VALUE__) == LL_PSRAM_LPMD_Disable))
#define IS_LL_PSRAM_MR_ADDR(__VALUE__)   ((__VALUE__) <= 0x08UL)
#define IS_LL_PSRAM_BYTE(__VALUE__)      ((__VALUE__) <= 0xFFUL)
#define IS_LL_PSRAM_DMA_DIR(__VALUE__)   (((__VALUE__) == LL_PSRAM_DMA_DIR_MEM) || \
                                          ((__VALUE__) == LL_PSRAM_DMA_DIR_PSRAM))
#define IS_LL_PSRAM_DMA_SIZE(__VALUE__)  (((__VALUE__) == LL_PSRAM_DMA_SIZE_16) || \
                                          ((__VALUE__) == LL_PSRAM_DMA_SIZE_32))
#define IS_LL_PSRAM_DMA_ONEBL(__VALUE__) ((__VALUE__) <= 0x8UL)
#define IS_LL_PSRAM_DMA_TOUT(__VALUE__)  ((__VALUE__) <= 0xFUL)

/* Field access functions (inline) -------------------------------------------*/
/* ---- CTLR ---- */
__STATIC_INLINE void LL_PSRAM_SetClearFifoMode(uint32_t mode)
{
    MODIFY_REG(PSRAM->CTLR, LL_PSRAM_CTLR_CFIFO_Msk,
               ((mode & 0x1UL) << LL_PSRAM_CTLR_CFIFO_Pos));
}
__STATIC_INLINE uint32_t LL_PSRAM_GetClearFifoMode(void)
{
    return (PSRAM->CTLR & LL_PSRAM_CTLR_CFIFO_Msk) >> LL_PSRAM_CTLR_CFIFO_Pos;
}

__STATIC_INLINE void LL_PSRAM_SetCapacity(uint32_t cap)
{
    MODIFY_REG(PSRAM->CTLR, LL_PSRAM_CTLR_CAP_Msk, cap & LL_PSRAM_CTLR_CAP_Msk);
}
__STATIC_INLINE uint32_t LL_PSRAM_GetCapacity(void)
{
    return PSRAM->CTLR & LL_PSRAM_CTLR_CAP_Msk;
}

/* CTLR.EXIT_LPMD: writing 1 triggers the device to exit low power, writing 0
 * has no effect. It is a one-shot trigger, so no Disable/IsEnabled API. */
__STATIC_INLINE void LL_PSRAM_ExitLowPower(void)
{
    SET_BIT(PSRAM->CTLR, LL_PSRAM_CTLR_EXTI_LPMD_Msk);
}

__STATIC_INLINE void LL_PSRAM_EnableDMAClearFifo(void)
{
    SET_BIT(PSRAM->CTLR, LL_PSRAM_CTLR_DMA_CFIFO_Msk);
}
__STATIC_INLINE void LL_PSRAM_DisableDMAClearFifo(void)
{
    CLEAR_BIT(PSRAM->CTLR, LL_PSRAM_CTLR_DMA_CFIFO_Msk);
}
__STATIC_INLINE uint32_t LL_PSRAM_IsEnabledDMAClearFifo(void)
{
    return READ_BIT(PSRAM->CTLR, LL_PSRAM_CTLR_DMA_CFIFO_Msk);
}

/* ---- TIMING ---- */
__STATIC_INLINE void LL_PSRAM_SetTimingTrc(uint32_t trc)
{
    MODIFY_REG(PSRAM->TIMING, LL_PSRAM_TIMING_TRC_Msk,
               (trc & 0xFFUL) << LL_PSRAM_TIMING_TRC_Pos);
}
__STATIC_INLINE uint32_t LL_PSRAM_GetTimingTrc(void)
{
    return (PSRAM->TIMING & LL_PSRAM_TIMING_TRC_Msk) >> LL_PSRAM_TIMING_TRC_Pos;
}

__STATIC_INLINE void LL_PSRAM_SetTimingTcph(uint32_t tcph)
{
    MODIFY_REG(PSRAM->TIMING, LL_PSRAM_TIMING_TCPH_Msk,
               (tcph & 0xFFUL) << LL_PSRAM_TIMING_TCPH_Pos);
}
__STATIC_INLINE uint32_t LL_PSRAM_GetTimingTcph(void)
{
    return (PSRAM->TIMING & LL_PSRAM_TIMING_TCPH_Msk) >> LL_PSRAM_TIMING_TCPH_Pos;
}

__STATIC_INLINE void LL_PSRAM_SetTimingTxlpd(uint32_t txlpd)
{
    MODIFY_REG(PSRAM->TIMING, LL_PSRAM_TIMING_TXLPD_Msk,
               (txlpd & 0xFFUL) << LL_PSRAM_TIMING_TXLPD_Pos);
}
__STATIC_INLINE uint32_t LL_PSRAM_GetTimingTxlpd(void)
{
    return (PSRAM->TIMING & LL_PSRAM_TIMING_TXLPD_Msk) >> LL_PSRAM_TIMING_TXLPD_Pos;
}

/* ---- LATENCY ---- */
__STATIC_INLINE void LL_PSRAM_SetReadLatency(uint32_t lat)
{
    MODIFY_REG(PSRAM->LATENCY, LL_PSRAM_LATENCY_RD_Msk,
               (lat & 0xFFUL) << LL_PSRAM_LATENCY_RD_Pos);
}
__STATIC_INLINE uint32_t LL_PSRAM_GetReadLatency(void)
{
    return (PSRAM->LATENCY & LL_PSRAM_LATENCY_RD_Msk) >> LL_PSRAM_LATENCY_RD_Pos;
}
__STATIC_INLINE void LL_PSRAM_SetWriteLatency(uint32_t lat)
{
    MODIFY_REG(PSRAM->LATENCY, LL_PSRAM_LATENCY_WR_Msk,
               (lat & 0xFFUL) << LL_PSRAM_LATENCY_WR_Pos);
}
__STATIC_INLINE uint32_t LL_PSRAM_GetWriteLatency(void)
{
    return (PSRAM->LATENCY & LL_PSRAM_LATENCY_WR_Msk) >> LL_PSRAM_LATENCY_WR_Pos;
}

/* ---- DATA ---- */
__STATIC_INLINE void LL_PSRAM_SetData(uint16_t data)
{
    WRITE_REG(PSRAM->DATA, (uint32_t)data);
}
__STATIC_INLINE uint16_t LL_PSRAM_GetData(void)
{
    return (uint16_t)READ_REG(PSRAM->DATA);
}

/* ---- ADDR ---- */
__STATIC_INLINE void LL_PSRAM_SetBusy(uint32_t busy)
{
    /* BUSY is set by software to start an access and cleared by the controller.
     * A write of 0 from software has no meaning and is therefore ignored. */
    if (busy != 0U) {
        SET_BIT(PSRAM->ADDR, LL_PSRAM_ADDR_BUSY_Msk);
    }
}
__STATIC_INLINE uint32_t LL_PSRAM_IsBusy(void)
{
    return READ_BIT(PSRAM->ADDR, LL_PSRAM_ADDR_BUSY_Msk);
}

__STATIC_INLINE void LL_PSRAM_SetMW(uint32_t mw)
{
    MODIFY_REG(PSRAM->ADDR, LL_PSRAM_ADDR_MW_Msk,
               mw ? LL_PSRAM_ADDR_MW_Msk : 0U);
}
__STATIC_INLINE uint32_t LL_PSRAM_IsMW(void)
{
    return READ_BIT(PSRAM->ADDR, LL_PSRAM_ADDR_MW_Msk);
}

__STATIC_INLINE void LL_PSRAM_SetCMD(uint8_t cmd)
{
    MODIFY_REG(PSRAM->ADDR, LL_PSRAM_ADDR_CMD_Msk,
               ((uint32_t)cmd << LL_PSRAM_ADDR_CMD_Pos) & LL_PSRAM_ADDR_CMD_Msk);
}
__STATIC_INLINE uint8_t LL_PSRAM_GetCMD(void)
{
    return (uint8_t)((PSRAM->ADDR & LL_PSRAM_ADDR_CMD_Msk) >> LL_PSRAM_ADDR_CMD_Pos);
}

__STATIC_INLINE void LL_PSRAM_SetMRAddr(uint8_t addr)
{
    MODIFY_REG(PSRAM->ADDR, LL_PSRAM_ADDR_MR_ADDR_Msk,
               ((uint32_t)addr << LL_PSRAM_ADDR_MR_ADDR_Pos) & LL_PSRAM_ADDR_MR_ADDR_Msk);
}
__STATIC_INLINE uint8_t LL_PSRAM_GetMRAddr(void)
{
    return (uint8_t)((PSRAM->ADDR & LL_PSRAM_ADDR_MR_ADDR_Msk) >> LL_PSRAM_ADDR_MR_ADDR_Pos);
}

/* ---- DMACR ---- */
__STATIC_INLINE void LL_PSRAM_EnableDMA(void)
{
    SET_BIT(PSRAM->DMACR, LL_PSRAM_DMACR_EN_Msk);
}
__STATIC_INLINE void LL_PSRAM_DisableDMA(void)
{
    /* The manual requires DAT_DIR to be cleared together with DMAEN */
    CLEAR_BIT(PSRAM->DMACR, (LL_PSRAM_DMACR_EN_Msk | LL_PSRAM_DMACR_DIR_Msk));
}
__STATIC_INLINE uint32_t LL_PSRAM_IsEnabledDMA(void)
{
    return READ_BIT(PSRAM->DMACR, LL_PSRAM_DMACR_EN_Msk);
}

__STATIC_INLINE void LL_PSRAM_SetDMADirection(uint32_t dir)
{
    MODIFY_REG(PSRAM->DMACR, LL_PSRAM_DMACR_DIR_Msk,
               ((dir & 0x1UL) << LL_PSRAM_DMACR_DIR_Pos));
}
__STATIC_INLINE uint32_t LL_PSRAM_GetDMADirection(void)
{
    return (PSRAM->DMACR & LL_PSRAM_DMACR_DIR_Msk) >> LL_PSRAM_DMACR_DIR_Pos;
}

/* ---- CECFG ---- */
/* CECFG.CEPWEN: 1 = disable the CE pulse width detection, 0 = enable it
 * (active low versus the manual function name "CEPWEN"). */
__STATIC_INLINE void LL_PSRAM_DisableCEWidthCheck(void)
{
    SET_BIT(PSRAM->CECFG, LL_PSRAM_CECFG_CEPW_Msk);
}
__STATIC_INLINE void LL_PSRAM_EnableCEWidthCheck(void)
{
    CLEAR_BIT(PSRAM->CECFG, LL_PSRAM_CECFG_CEPW_Msk);
}
__STATIC_INLINE uint32_t LL_PSRAM_IsEnabledCEWidthCheck(void)
{
    return (READ_BIT(PSRAM->CECFG, LL_PSRAM_CECFG_CEPW_Msk) == 0U) ? 1UL : 0UL;
}

/* ---- CMD0_CFG / CMD1_CFG ---- */
__STATIC_INLINE void LL_PSRAM_SetSyncBurstWriteCmd(uint8_t cmd)
{
    MODIFY_REG(PSRAM->CMD0_CFG, LL_PSRAM_CMD0_SYNCBWR_Msk,
               ((uint32_t)cmd << LL_PSRAM_CMD0_SYNCBWR_Pos) & LL_PSRAM_CMD0_SYNCBWR_Msk);
}
__STATIC_INLINE void LL_PSRAM_SetSyncBurstReadCmd(uint8_t cmd)
{
    MODIFY_REG(PSRAM->CMD0_CFG, LL_PSRAM_CMD0_SYNCBR_Msk,
               ((uint32_t)cmd << LL_PSRAM_CMD0_SYNCBR_Pos) & LL_PSRAM_CMD0_SYNCBR_Msk);
}
__STATIC_INLINE void LL_PSRAM_SetSyncWriteCmd(uint8_t cmd)
{
    MODIFY_REG(PSRAM->CMD0_CFG, LL_PSRAM_CMD0_SYNCW_Msk,
               ((uint32_t)cmd << LL_PSRAM_CMD0_SYNCW_Pos) & LL_PSRAM_CMD0_SYNCW_Msk);
}
__STATIC_INLINE void LL_PSRAM_SetSyncReadCmd(uint8_t cmd)
{
    MODIFY_REG(PSRAM->CMD0_CFG, LL_PSRAM_CMD0_SYNCR_Msk,
               ((uint32_t)cmd << LL_PSRAM_CMD0_SYNCR_Pos) & LL_PSRAM_CMD0_SYNCR_Msk);
}

__STATIC_INLINE void LL_PSRAM_SetRefreshCmd(uint8_t cmd)
{
    MODIFY_REG(PSRAM->CMD1_CFG, LL_PSRAM_CMD1_REFRESH_Msk,
               ((uint32_t)cmd << LL_PSRAM_CMD1_REFRESH_Pos) & LL_PSRAM_CMD1_REFRESH_Msk);
}
__STATIC_INLINE void LL_PSRAM_SetGlobalRstCmd(uint8_t cmd)
{
    MODIFY_REG(PSRAM->CMD1_CFG, LL_PSRAM_CMD1_GLOBRST_Msk,
               ((uint32_t)cmd << LL_PSRAM_CMD1_GLOBRST_Pos) & LL_PSRAM_CMD1_GLOBRST_Msk);
}
__STATIC_INLINE void LL_PSRAM_SetWriteRegCmd(uint8_t cmd)
{
    MODIFY_REG(PSRAM->CMD1_CFG, LL_PSRAM_CMD1_WRREG_Msk,
               ((uint32_t)cmd << LL_PSRAM_CMD1_WRREG_Pos) & LL_PSRAM_CMD1_WRREG_Msk);
}
__STATIC_INLINE void LL_PSRAM_SetReadRegCmd(uint8_t cmd)
{
    MODIFY_REG(PSRAM->CMD1_CFG, LL_PSRAM_CMD1_RDREG_Msk,
               ((uint32_t)cmd << LL_PSRAM_CMD1_RDREG_Pos) & LL_PSRAM_CMD1_RDREG_Msk);
}

/* ---- Interrupts and flags ---- */
__STATIC_INLINE void LL_PSRAM_EnableIT(uint32_t mask)
{
    SET_BIT(PSRAM->IER, mask & (LL_PSRAM_IT_DMA_Msk
                              | LL_PSRAM_IT_CEM_ERR_Msk
                              | LL_PSRAM_IT_ADDR_ERR_Msk));
}
__STATIC_INLINE void LL_PSRAM_DisableIT(uint32_t mask)
{
    CLEAR_BIT(PSRAM->IER, mask & (LL_PSRAM_IT_DMA_Msk
                                | LL_PSRAM_IT_CEM_ERR_Msk
                                | LL_PSRAM_IT_ADDR_ERR_Msk));
}
__STATIC_INLINE uint32_t LL_PSRAM_IsEnabledIT(uint32_t mask)
{
    return READ_BIT(PSRAM->IER, mask);
}

__STATIC_INLINE uint32_t LL_PSRAM_IsActiveFlag_DMA(void)
{
    return READ_BIT(PSRAM->ISR, LL_PSRAM_IT_DMA_Msk);
}
__STATIC_INLINE uint32_t LL_PSRAM_IsActiveFlag_CEMErr(void)
{
    return READ_BIT(PSRAM->ISR, LL_PSRAM_IT_CEM_ERR_Msk);
}
__STATIC_INLINE uint32_t LL_PSRAM_IsActiveFlag_AddrErr(void)
{
    return READ_BIT(PSRAM->ISR, LL_PSRAM_IT_ADDR_ERR_Msk);
}

__STATIC_INLINE void LL_PSRAM_ClearFlag(uint32_t mask)
{
    WRITE_REG(PSRAM->ISR, mask);
}
__STATIC_INLINE void LL_PSRAM_ClearFlag_DMA(void)
{
    WRITE_REG(PSRAM->ISR, LL_PSRAM_IT_DMA_Msk);
}
__STATIC_INLINE void LL_PSRAM_ClearFlag_CEMErr(void)
{
    WRITE_REG(PSRAM->ISR, LL_PSRAM_IT_CEM_ERR_Msk);
}
__STATIC_INLINE void LL_PSRAM_ClearFlag_AddrErr(void)
{
    WRITE_REG(PSRAM->ISR, LL_PSRAM_IT_ADDR_ERR_Msk);
}

/* ---- STATUS ---- */
__STATIC_INLINE uint32_t LL_PSRAM_ReadStatus(void)
{
    return READ_REG(PSRAM->STATUS);
}
__STATIC_INLINE uint32_t LL_PSRAM_IsActiveStatus(uint32_t mask)
{
    return READ_BIT(PSRAM->STATUS, mask);
}

/* ---- IER / ISR raw access ---- */
/**
  * @brief  Read the interrupt status register
  * @rmtoll ISR          ISR           LL_PSRAM_ReadISR
  * @retval ISR register value
  */
__STATIC_INLINE uint32_t LL_PSRAM_ReadISR(void)
{
    return READ_REG(PSRAM->ISR);
}

/**
  * @brief  Read the interrupt enable register
  * @rmtoll IER          IER           LL_PSRAM_ReadIER
  * @retval IER register value
  */
__STATIC_INLINE uint32_t LL_PSRAM_ReadIER(void)
{
    return READ_REG(PSRAM->IER);
}

/* ---- CMD1_CFG command codes ---- */
/**
  * @brief  Get the global reset command code
  * @rmtoll CMD1_CFG     GLOBRST       LL_PSRAM_GetGlobalRstCmd
  * @retval Command value between 0x00 and 0xFF
  */
__STATIC_INLINE uint8_t LL_PSRAM_GetGlobalRstCmd(void)
{
    return (uint8_t)((PSRAM->CMD1_CFG & LL_PSRAM_CMD1_GLOBRST_Msk) >> LL_PSRAM_CMD1_GLOBRST_Pos);
}

/**
  * @brief  Get the mode register write command code
  * @rmtoll CMD1_CFG     WRREG         LL_PSRAM_GetWriteRegCmd
  * @retval Command value between 0x00 and 0xFF
  */
__STATIC_INLINE uint8_t LL_PSRAM_GetWriteRegCmd(void)
{
    return (uint8_t)((PSRAM->CMD1_CFG & LL_PSRAM_CMD1_WRREG_Msk) >> LL_PSRAM_CMD1_WRREG_Pos);
}

/**
  * @brief  Get the mode register read command code
  * @rmtoll CMD1_CFG     RDREG         LL_PSRAM_GetReadRegCmd
  * @retval Command value between 0x00 and 0xFF
  */
__STATIC_INLINE uint8_t LL_PSRAM_GetReadRegCmd(void)
{
    return (uint8_t)((PSRAM->CMD1_CFG & LL_PSRAM_CMD1_RDREG_Msk) >> LL_PSRAM_CMD1_RDREG_Pos);
}

/* ---- RCC: clock and reset management ---- */
/**
  * @brief  Enable the PSRAM controller clock
  * @retval None
  */
__STATIC_INLINE void LL_PSRAM_EnableClock(void)
{
    SET_BIT(RCC->HBPCENR, RCC_HBPCENR_PSRAMEN_Msk);
}

/**
  * @brief  Disable the PSRAM controller clock
  * @retval None
  */
__STATIC_INLINE void LL_PSRAM_DisableClock(void)
{
    CLEAR_BIT(RCC->HBPCENR, RCC_HBPCENR_PSRAMEN_Msk);
}

/**
  * @brief  Check whether the PSRAM controller clock is enabled
  * @retval State of bit (1 or 0)
  */
__STATIC_INLINE uint32_t LL_PSRAM_IsEnabledClock(void)
{
    return READ_BIT(RCC->HBPCENR, RCC_HBPCENR_PSRAMEN_Msk);
}

/**
  * @brief  Force the PSRAM controller reset
  * @retval None
  */
__STATIC_INLINE void LL_PSRAM_ForceReset(void)
{
    SET_BIT(RCC->HBRSTR, RCC_HBRSTR_PSRAMRST_Msk);
}

/**
  * @brief  Release the PSRAM controller reset
  * @retval None
  */
__STATIC_INLINE void LL_PSRAM_ReleaseReset(void)
{
    CLEAR_BIT(RCC->HBRSTR, RCC_HBRSTR_PSRAMRST_Msk);
}

#ifdef __cplusplus
}
#endif
#endif /* __CH32V407_LL_PSRAM_H */