/**
  ******************************************************************************
  * @file    ch32v407_ll_psram.c
  * @brief   PSRAM LL module driver for CH32V407 (non-inline part).
  *
  *          Refactored from the WCH standard peripheral library V1.0.3.
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include "ch32v407_ll_psram.h"
#include "ch32_assert_template.h"

/** @addtogroup CH32V407_LL_Driver
  * @{
  */

/**
  * @brief  Set each field of a @ref PSRAMInitTypeDef structure to its default value.
  * @param  init pointer to a @ref PSRAMInitTypeDef structure
  * @retval None
  */
void LL_PSRAM_StructInit(PSRAMInitTypeDef *init)
{
    if (init == 0) { return; }

    init->PSRAM_cfifo     = LL_PSRAM_CFIFO_BTWWRRD;
    init->PSRAM_cap_cfg   = LL_PSRAM_CAP_32M;   /* must match the device: RET=32Mb, VET/WEU=64Mb */
    init->PSRAM_exti_lpmd = LL_PSRAM_LPMD_NO_ACTION;

    if (init->PSRAMTimingStruct != 0) {
        /* TIMING reset value is 0x070C0014: TXLPD=0x07, TCPH=0x0C, TRC=0x14 */
        init->PSRAMTimingStruct->PSRAM_trc   = 0x14U;
        init->PSRAMTimingStruct->PSRAM_tcph  = 0x0CU;
        init->PSRAMTimingStruct->PSRAM_txlpd = 0x07U;
    }
}

/**
  * @brief  Set each field of a @ref PSRAMDMATypeDef structure to its default value.
  * @param  dma pointer to a @ref PSRAMDMATypeDef structure
  * @retval None
  */
void LL_PSRAM_DMAStructInit(PSRAMDMATypeDef *dma)
{
    if (dma == 0) { return; }

    dma->PSRAM_DMA_DAT_DIR     = LL_PSRAM_DMA_DIR_MEM;
    dma->PSRAM_DMA_MEMORY_SIZE = LL_PSRAM_DMA_SIZE_16;
    dma->PSRAM_DMA_DMA_ONEBL   = DMA_BRST_NUM2;
    dma->PSRAM_DMA_TOWBL_TOUT  = DMA_PAUSE_TIM0;
    dma->PSRAM_DMA_DATA_NUM    = 0U;
}

/**
  * @brief  Initialize the PSRAM controller according to the specified parameters.
  * @param  init pointer to a @ref PSRAMInitTypeDef structure
  * @retval None
  */
void LL_PSRAM_Init(PSRAMInitTypeDef *init)
{
    uint32_t ctlr  = 0U;
    uint32_t trc   = 0x14U;
    uint32_t tcph  = 0x0CU;
    uint32_t txlpd = 0x07U;   /* TIMING reset value */

    if (init == 0) { return; }

    assert_param(IS_LL_PSRAM_CFIFO(init->PSRAM_cfifo));
    assert_param(IS_LL_PSRAM_CAPACITY(init->PSRAM_cap_cfg));
    assert_param(IS_LL_PSRAM_LPMD(init->PSRAM_exti_lpmd));

    if (init->PSRAMTimingStruct != 0) {
        trc   = init->PSRAMTimingStruct->PSRAM_trc   & 0xFFU;
        tcph  = init->PSRAMTimingStruct->PSRAM_tcph  & 0xFFU;
        txlpd = init->PSRAMTimingStruct->PSRAM_txlpd & 0xFFU;
    }

    /* CTLR: cfifo / cap / lpmd are all handled as "un-shifted value + mask",
       so the driver does not depend on the caller */
    ctlr |= ((init->PSRAM_cfifo     & 0x1UL) << LL_PSRAM_CTLR_CFIFO_Pos);
    ctlr |=  (init->PSRAM_cap_cfg   & LL_PSRAM_CTLR_CAP_Msk);
    ctlr |= ((init->PSRAM_exti_lpmd & 0x1UL) << LL_PSRAM_CTLR_EXTI_LPMD_Pos);

    /* Update only the fields owned by this structure, keep the other bits */
    MODIFY_REG(PSRAM->CTLR,
               (LL_PSRAM_CTLR_CFIFO_Msk | LL_PSRAM_CTLR_CAP_Msk | LL_PSRAM_CTLR_EXTI_LPMD_Msk),
               ctlr);

    MODIFY_REG(PSRAM->TIMING,
               (LL_PSRAM_TIMING_TRC_Msk | LL_PSRAM_TIMING_TCPH_Msk | LL_PSRAM_TIMING_TXLPD_Msk),
               (trc
                | (tcph  << LL_PSRAM_TIMING_TCPH_Pos)
                | (txlpd << LL_PSRAM_TIMING_TXLPD_Pos)));
}

/**
  * @brief  De-initialize the PSRAM controller (reset through the RCC reset line).
  * @retval None
  */
void LL_PSRAM_DeInit(void)
{
    /* Reset the controller through the RCC reset line */
    LL_PSRAM_ForceReset();
    LL_PSRAM_ReleaseReset();
}

/**
  * @brief  Configure and start a PSRAM DMA transfer (same semantics as the
  *         PSRAMDMASet function of the original library).
  * @param  pBuffer pointer to the memory buffer
  * @param  addr PSRAM address
  * @param  cfg pointer to a @ref PSRAMDMATypeDef structure, with the following
  *         field meaning:
  *           PSRAM_DMA_DAT_DIR     : 0 = MEM, 1 = PSRAM (not shifted, shifted left by 4 internally)
  *           PSRAM_DMA_MEMORY_SIZE : 0x400 / 0x800 (already aligned to bit10/bit11, no shift)
  *           PSRAM_DMA_DMA_ONEBL   : 0/1/2/3/8 (not shifted, shifted left by 16 internally)
  *           PSRAM_DMA_TOWBL_TOUT  : 0 ~ 15 (not shifted, shifted left by 20 internally)
  *           PSRAM_DMA_DATA_NUM    : 0x0000 ~ 0xFFFF
  * @retval None
  */
void LL_PSRAM_ConfigDMA(uint32_t *pBuffer, uint32_t addr, PSRAMDMATypeDef *cfg)
{
    if (pBuffer == 0 || cfg == 0) { return; }

    assert_param(IS_LL_PSRAM_DMA_DIR(cfg->PSRAM_DMA_DAT_DIR));
    assert_param(IS_LL_PSRAM_DMA_SIZE(cfg->PSRAM_DMA_MEMORY_SIZE));
    assert_param(IS_LL_PSRAM_DMA_ONEBL(cfg->PSRAM_DMA_DMA_ONEBL));
    assert_param(IS_LL_PSRAM_DMA_TOUT(cfg->PSRAM_DMA_TOWBL_TOUT));

    WRITE_REG(PSRAM->DMA_MEM_ADDR,   (uint32_t)pBuffer);
    WRITE_REG(PSRAM->DMA_PSRAM_ADDR, addr);
    WRITE_REG(PSRAM->DATA_NUM,       cfg->PSRAM_DMA_DATA_NUM & 0xFFFFU);

    WRITE_REG(PSRAM->DMACR,
              (((cfg->PSRAM_DMA_DAT_DIR    & 0x1UL) << LL_PSRAM_DMACR_DIR_Pos)
             |  (cfg->PSRAM_DMA_MEMORY_SIZE & LL_PSRAM_DMACR_MEMSIZE_Msk)
             | ((cfg->PSRAM_DMA_DMA_ONEBL   & 0xFUL) << LL_PSRAM_DMACR_ONEBL_Pos)
             | ((cfg->PSRAM_DMA_TOWBL_TOUT  & 0xFUL) << LL_PSRAM_DMACR_TOUT_Pos)));
}

/**
  * @}
  */