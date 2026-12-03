/**
  ******************************************************************************
  * @file    ch32v407_hal_psram.c
  * @author  MCU Application Team
  * @brief   PSRAM HAL module driver.
  *          This file provides firmware functions to manage the following
  *          functionalities of the CH32V407 built-in PSRAM controller:
  *           + Handle-based controller initialization and de-initialization
  *           + Latency, data and address register access
  *           + Clear-FIFO, capacity, CE width check and command configuration
  *           + Blocking and interrupt driven DMA transfers
  *           + Interrupt, flag and state management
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
  *   HAL-style PSRAM controller driver for the CH32V407 built-in PSRAM. The
  *   driver is self-contained: it accesses the PSRAM registers directly
  *   through the device header and does not call any LL function. The
  *   chip-level API (MR registers / latency / blocking DMA) is provided by the
  *   BSP layer (BSP/psram.c).
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_hal_psram.h"
#include "ch32v407_hal.h"
#include "ch32_assert_template.h"

/** @addtogroup CH32V407_HAL_Driver
  * @{
  */
/** @addtogroup PSRAM
  * @{
  */

/* Private macros ------------------------------------------------------------*/
/* Assertion: reuse the project HAL assert mechanism
   (assert_param -> assert_failed when USE_FULL_ASSERT is defined) */
#define PSRAM_ASSERT(expr)   assert_param(expr)

/* Private functions ---------------------------------------------------------*/
/**
  * @brief  Check that the PSRAM handle is valid and ready.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @retval HAL_OK when the handle is ready, HAL_BUSY or HAL_ERROR otherwise
  */
static inline HAL_StatusTypeDef PSRAM_CheckReady(HAL_PSRAM_HandleTypeDef *hpsram)
{
    if (hpsram == 0 || hpsram->Instance != PSRAM) { return HAL_ERROR; }
    if (hpsram->State != HAL_PSRAM_STATE_READY)   { return HAL_BUSY;  }
    return HAL_OK;
}

/* Exported functions --------------------------------------------------------*/
/**
  * @brief  Initialize the PSRAM MSP.
  * @note   The controller clock and reset are handled by HAL_PSRAM_Init().
  *         Board level setup (pin mux, power, ...) belongs here.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @retval None
  */
__weak void HAL_PSRAM_MspInit(HAL_PSRAM_HandleTypeDef *hpsram)
{
    (void)hpsram;
}

/**
  * @brief  De-initialize the PSRAM MSP.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @retval None
  */
__weak void HAL_PSRAM_MspDeInit(HAL_PSRAM_HandleTypeDef *hpsram)
{
    (void)hpsram;
}

/**
  * @brief  Set each field of a PSRAM_InitTypeDef structure to its default value.
  * @param  init Pointer to a PSRAM_InitTypeDef structure.
  * @retval None
  */
void HAL_PSRAM_StructInit(PSRAM_InitTypeDef *init)
{
    PSRAM_ASSERT(init != 0);
    if (init == 0) { return; }

    init->PSRAM_cfifo     = PSRAM_CFIFO_BTWWRRD;
    init->PSRAM_cap_cfg   = PSRAM_CAP_64M;      /* must match the device: RET=32Mb, VET/WEU=64Mb */
    init->PSRAM_exti_lpmd = PSRAM_LPMD_NO_ACTION;

    if (init->PSRAMTimingStruct != 0)
    {
        /* TIMING reset value 0x070C0014: TXLPD=0x07, TCPH=0x0C, TRC=0x14 */
        init->PSRAMTimingStruct->PSRAM_trc   = 0x14U;
        init->PSRAMTimingStruct->PSRAM_tcph  = 0x0CU;
        init->PSRAMTimingStruct->PSRAM_txlpd = 0x07U;
    }
}

/**
  * @brief  Set each field of a PSRAM_DMATypeDef structure to its default value.
  * @param  dma Pointer to a PSRAM_DMATypeDef structure.
  * @retval None
  */
void HAL_PSRAM_DMAStructInit(PSRAM_DMATypeDef *dma)
{
    PSRAM_ASSERT(dma != 0);
    if (dma == 0) { return; }

    dma->PSRAM_DMA_DAT_DIR     = PSRAM_DMA_DIR_PSRAM_TO_MEM;
    dma->PSRAM_DMA_MEMORY_SIZE = PSRAM_DMASIZE_16BIT;
    dma->PSRAM_DMA_DMA_ONEBL   = PSRAM_DMA_BRST_NUM2;
    dma->PSRAM_DMA_TOWBL_TOUT  = PSRAM_DMA_PAUSE_TIM0;
    dma->PSRAM_DMA_DATA_NUM    = 0U;
}

/**
  * @brief  Initialize the PSRAM controller according to the handle parameters.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_Init(HAL_PSRAM_HandleTypeDef *hpsram)
{
    uint32_t ctlr;

    PSRAM_ASSERT(hpsram != 0);
    if (hpsram == 0 || hpsram->Instance != PSRAM) { return HAL_ERROR; }
    if (hpsram->State == HAL_PSRAM_STATE_READY)   { return HAL_OK;    }
    if (hpsram->State != HAL_PSRAM_STATE_RESET)   { return HAL_BUSY;  }

    hpsram->State     = HAL_PSRAM_STATE_BUSY;
    hpsram->ErrorCode = HAL_PSRAM_ERROR_NONE;

    /* Controller clock and reset */
    SET_BIT(RCC->HBPCENR, RCC_HBPCENR_PSRAMEN_Msk);
    SET_BIT(RCC->HBRSTR,  RCC_HBRSTR_PSRAMRST_Msk);
    CLEAR_BIT(RCC->HBRSTR, RCC_HBRSTR_PSRAMRST_Msk);

    HAL_PSRAM_MspInit(hpsram);

    /* CTLR: CFIFO / capacity / EXIT_LPMD (only the fields owned by this structure) */
    ctlr = ((hpsram->Init.PSRAM_cfifo     & 0x1UL) << PSRAM_CTLR_CFIFO_Pos)
         |  (hpsram->Init.PSRAM_cap_cfg   & PSRAM_CTLR_CAP_CFG_Msk)
         | ((hpsram->Init.PSRAM_exti_lpmd & 0x1UL) << PSRAM_CTLR_EXIT_LPMD_Pos);

    MODIFY_REG(PSRAM->CTLR,
               (PSRAM_CTLR_CFIFO_Msk | PSRAM_CTLR_CAP_CFG_Msk | PSRAM_CTLR_EXIT_LPMD_Msk),
               ctlr);

    /* TIMING: TRC / TCPH / TXLPD */
    if (hpsram->Init.PSRAMTimingStruct != 0)
    {
        MODIFY_REG(PSRAM->TIMING,
                   (PSRAM_TIMING_TRC_Msk | PSRAM_TIMING_TCPH_Msk | PSRAM_TIMING_TXLPD_Msk),
                   ((hpsram->Init.PSRAMTimingStruct->PSRAM_trc & 0xFFUL)
                  | ((hpsram->Init.PSRAMTimingStruct->PSRAM_tcph  & 0xFFUL) << PSRAM_TIMING_TCPH_Pos)
                  | ((hpsram->Init.PSRAMTimingStruct->PSRAM_txlpd & 0xFFUL) << PSRAM_TIMING_TXLPD_Pos)));
    }

    /* Delay_Ms(1) as in the official example: wait for the PSRAM device to settle */
    HAL_Delay(1);

    hpsram->State = HAL_PSRAM_STATE_READY;
    return HAL_OK;
}

/**
  * @brief  De-initialize the PSRAM controller and its MSP.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_DeInit(HAL_PSRAM_HandleTypeDef *hpsram)
{
    PSRAM_ASSERT(hpsram != 0);
    if (hpsram == 0) { return HAL_ERROR; }

    hpsram->State = HAL_PSRAM_STATE_BUSY;
    HAL_PSRAM_MspDeInit(hpsram);

    /* Reset the controller through the RCC reset line */
    SET_BIT(RCC->HBRSTR, RCC_HBRSTR_PSRAMRST_Msk);
    CLEAR_BIT(RCC->HBRSTR, RCC_HBRSTR_PSRAMRST_Msk);

    hpsram->ErrorCode = HAL_PSRAM_ERROR_NONE;
    hpsram->State     = HAL_PSRAM_STATE_RESET;
    return HAL_OK;
}

/* Controller level: latency and data ----------------------------------------*/
/**
  * @brief  Set the PSRAM read latency.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  lat Read latency value (8 bits).
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_SetReadLatency(HAL_PSRAM_HandleTypeDef *hpsram, uint32_t lat)
{
    PSRAM_ASSERT(hpsram != 0);
    PSRAM_ASSERT(IS_PSRAM_LATENCY(lat));
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    if (lat > 0xFFU) {
        hpsram->ErrorCode |= HAL_PSRAM_ERROR_PARAM;
        return HAL_ERROR;
    }
    MODIFY_REG(PSRAM->LATENCY, PSRAM_LATENCY_RLATENCY_Msk, (lat & 0xFFUL) << PSRAM_LATENCY_RLATENCY_Pos);
    return HAL_OK;
}

/**
  * @brief  Set the PSRAM write latency.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  lat Write latency value (8 bits).
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_SetWriteLatency(HAL_PSRAM_HandleTypeDef *hpsram, uint32_t lat)
{
    PSRAM_ASSERT(hpsram != 0);
    PSRAM_ASSERT(IS_PSRAM_LATENCY(lat));
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    if (lat > 0xFFU) {
        hpsram->ErrorCode |= HAL_PSRAM_ERROR_PARAM;
        return HAL_ERROR;
    }
    MODIFY_REG(PSRAM->LATENCY, PSRAM_LATENCY_WLATENCY_Msk, (lat & 0xFFUL) << PSRAM_LATENCY_WLATENCY_Pos);
    return HAL_OK;
}

/**
  * @brief  Get the PSRAM read latency.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @retval Read latency value
  */
uint32_t HAL_PSRAM_GetReadLatency(HAL_PSRAM_HandleTypeDef *hpsram)
{
    PSRAM_ASSERT(hpsram != 0);
    if (hpsram == 0) { return 0U; }
    return (uint32_t)((PSRAM->LATENCY & PSRAM_LATENCY_RLATENCY_Msk) >> PSRAM_LATENCY_RLATENCY_Pos);
}

/**
  * @brief  Get the PSRAM write latency.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @retval Write latency value
  */
uint32_t HAL_PSRAM_GetWriteLatency(HAL_PSRAM_HandleTypeDef *hpsram)
{
    PSRAM_ASSERT(hpsram != 0);
    if (hpsram == 0) { return 0U; }
    return (uint32_t)((PSRAM->LATENCY & PSRAM_LATENCY_WLATENCY_Msk) >> PSRAM_LATENCY_WLATENCY_Pos);
}

/**
  * @brief  Write a data word to the PSRAM data register.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  data Data word to write.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_SetData(HAL_PSRAM_HandleTypeDef *hpsram, uint16_t data)
{
    PSRAM_ASSERT(hpsram != 0);
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    WRITE_REG(PSRAM->DATA, (uint32_t)data);
    return HAL_OK;
}

/**
  * @brief  Read a data word from the PSRAM data register.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  pdata Pointer to the destination data word.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_GetData(HAL_PSRAM_HandleTypeDef *hpsram, uint16_t *pdata)
{
    PSRAM_ASSERT(pdata != 0);
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    if (pdata == 0) {
        hpsram->ErrorCode |= HAL_PSRAM_ERROR_PARAM;
        return HAL_ERROR;
    }
    *pdata = (uint16_t)READ_REG(PSRAM->DATA);
    return HAL_OK;
}

/* Controller level: address --------------------------------------------------*/
/**
  * @brief  Set the ADDR.BUSY bit to start a mode register access.
  * @note   BUSY is set by software and cleared by hardware; a software write
  *         of 0 has no meaning and is therefore ignored.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  state ENABLE to start the access, DISABLE to do nothing.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_SetBusy(HAL_PSRAM_HandleTypeDef *hpsram, FunctionalState state)
{
    PSRAM_ASSERT(hpsram != 0);
    PSRAM_ASSERT(IS_PSRAM_FUNCTIONAL_STATE(state));
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    if (state != DISABLE) { SET_BIT(PSRAM->ADDR, PSRAM_ADDR_BUSY_Msk); }
    return HAL_OK;
}

/**
  * @brief  Check the ADDR.BUSY bit.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @retval 1 when a mode register access is still ongoing, 0 otherwise
  */
uint32_t HAL_PSRAM_IsBusy(HAL_PSRAM_HandleTypeDef *hpsram)
{
    PSRAM_ASSERT(hpsram != 0);
    if (hpsram == 0) { return 0U; }
    return ((READ_REG(PSRAM->ADDR) & PSRAM_ADDR_BUSY_Msk) != 0U) ? 1U : 0U;
}

/**
  * @brief  Set the ADDR.MW bit (mode register access selection).
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  state ENABLE to set the MW bit, DISABLE to clear it.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_SetMW(HAL_PSRAM_HandleTypeDef *hpsram, FunctionalState state)
{
    PSRAM_ASSERT(hpsram != 0);
    PSRAM_ASSERT(IS_PSRAM_FUNCTIONAL_STATE(state));
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    MODIFY_REG(PSRAM->ADDR, PSRAM_ADDR_MW_Msk,
               (state != DISABLE) ? PSRAM_ADDR_MW_Msk : 0U);
    return HAL_OK;
}

/**
  * @brief  Set the ADDR.CMD command code.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  cmd Command code (8 bits).
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_SetCMD(HAL_PSRAM_HandleTypeDef *hpsram, uint8_t cmd)
{
    PSRAM_ASSERT(hpsram != 0);
    PSRAM_ASSERT(IS_PSRAM_CMD(cmd));
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    MODIFY_REG(PSRAM->ADDR, PSRAM_ADDR_CMD_Msk,
               ((uint32_t)cmd << PSRAM_ADDR_CMD_Pos) & PSRAM_ADDR_CMD_Msk);
    return HAL_OK;
}

/**
  * @brief  Set the ADDR.MR_ADDR mode register address.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  addr Mode register address.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_SetMRAddr(HAL_PSRAM_HandleTypeDef *hpsram, uint8_t addr)
{
    PSRAM_ASSERT(hpsram != 0);
    PSRAM_ASSERT(IS_PSRAM_MR_ADDR(addr));
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    MODIFY_REG(PSRAM->ADDR, PSRAM_ADDR_MR_ADDR0_Msk,
               ((uint32_t)addr << PSRAM_ADDR_MR_ADDR0_Pos) & PSRAM_ADDR_MR_ADDR0_Msk);
    return HAL_OK;
}

/* Controller level: control, CE width check and commands --------------------*/
/**
  * @brief  Set the CTLR clear-FIFO mode.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  mode PSRAM_CFIFO_BTWWRRD or PSRAM_CFIFO_WRADD.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_SetClearFifoMode(HAL_PSRAM_HandleTypeDef *hpsram, uint32_t mode)
{
    PSRAM_ASSERT(hpsram != 0);
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    MODIFY_REG(PSRAM->CTLR, PSRAM_CTLR_CFIFO_Msk, ((mode & 0x1UL) << PSRAM_CTLR_CFIFO_Pos));
    return HAL_OK;
}

/**
  * @brief  Set the CTLR device capacity code.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  cap Capacity code (PSRAM_CAP_xx).
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_SetCapacity(HAL_PSRAM_HandleTypeDef *hpsram, uint32_t cap)
{
    PSRAM_ASSERT(hpsram != 0);
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    MODIFY_REG(PSRAM->CTLR, PSRAM_CTLR_CAP_CFG_Msk, cap & PSRAM_CTLR_CAP_CFG_Msk);
    return HAL_OK;
}

/**
  * @brief  Trigger the PSRAM exit from low-power mode.
  * @note   CTLR.EXIT_LPMD is a one-shot trigger bit: writing 1 triggers the
  *         exit, writing 0 has no effect.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_ExitLowPower(HAL_PSRAM_HandleTypeDef *hpsram)
{
    PSRAM_ASSERT(hpsram != 0);
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    SET_BIT(PSRAM->CTLR, PSRAM_CTLR_EXIT_LPMD_Msk);
    return HAL_OK;
}

/**
  * @brief  Enable the clear-FIFO function of the DMA path.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_EnableDMAClearFifo(HAL_PSRAM_HandleTypeDef *hpsram)
{
    PSRAM_ASSERT(hpsram != 0);
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    SET_BIT(PSRAM->CTLR, PSRAM_CTLR_DFIFO_Msk);
    return HAL_OK;
}

/**
  * @brief  Disable the clear-FIFO function of the DMA path.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_DisableDMAClearFifo(HAL_PSRAM_HandleTypeDef *hpsram)
{
    PSRAM_ASSERT(hpsram != 0);
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    CLEAR_BIT(PSRAM->CTLR, PSRAM_CTLR_DFIFO_Msk);
    return HAL_OK;
}

/**
  * @brief  Enable the CE pulse width check.
  * @note   CECFG.CEPWEN is active low: clearing it enables the check.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_EnableCEWidthCheck(HAL_PSRAM_HandleTypeDef *hpsram)
{
    PSRAM_ASSERT(hpsram != 0);
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    CLEAR_BIT(PSRAM->CECFG, PSRAM_CECFG_CEPWEN_Msk);
    return HAL_OK;
}

/**
  * @brief  Disable the CE pulse width check.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_DisableCEWidthCheck(HAL_PSRAM_HandleTypeDef *hpsram)
{
    PSRAM_ASSERT(hpsram != 0);
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    SET_BIT(PSRAM->CECFG, PSRAM_CECFG_CEPWEN_Msk);
    return HAL_OK;
}

/**
  * @brief  Set the synchronous burst write command (CMD0_CFG.SW_LB).
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  cmd Command code (8 bits).
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_SetSyncBurstWriteCmd(HAL_PSRAM_HandleTypeDef *hpsram, uint8_t cmd)
{
    PSRAM_ASSERT(hpsram != 0);
    PSRAM_ASSERT(IS_PSRAM_CMD(cmd));
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    MODIFY_REG(PSRAM->CMD0_CFG, PSRAM_CMD0_CFG_SW_LB_Msk,
               ((uint32_t)cmd << PSRAM_CMD0_CFG_SW_LB_Pos) & PSRAM_CMD0_CFG_SW_LB_Msk);
    return HAL_OK;
}

/**
  * @brief  Set the synchronous burst read command (CMD0_CFG.SR_LB).
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  cmd Command code (8 bits).
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_SetSyncBurstReadCmd(HAL_PSRAM_HandleTypeDef *hpsram, uint8_t cmd)
{
    PSRAM_ASSERT(hpsram != 0);
    PSRAM_ASSERT(IS_PSRAM_CMD(cmd));
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    MODIFY_REG(PSRAM->CMD0_CFG, PSRAM_CMD0_CFG_SR_LB_Msk,
               ((uint32_t)cmd << PSRAM_CMD0_CFG_SR_LB_Pos) & PSRAM_CMD0_CFG_SR_LB_Msk);
    return HAL_OK;
}

/**
  * @brief  Set the synchronous write command (CMD0_CFG.SW).
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  cmd Command code (8 bits).
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_SetSyncWriteCmd(HAL_PSRAM_HandleTypeDef *hpsram, uint8_t cmd)
{
    PSRAM_ASSERT(hpsram != 0);
    PSRAM_ASSERT(IS_PSRAM_CMD(cmd));
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    MODIFY_REG(PSRAM->CMD0_CFG, PSRAM_CMD0_CFG_SW_Msk,
               ((uint32_t)cmd << PSRAM_CMD0_CFG_SW_Pos) & PSRAM_CMD0_CFG_SW_Msk);
    return HAL_OK;
}

/**
  * @brief  Set the synchronous read command (CMD0_CFG.SR).
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  cmd Command code (8 bits).
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_SetSyncReadCmd(HAL_PSRAM_HandleTypeDef *hpsram, uint8_t cmd)
{
    PSRAM_ASSERT(hpsram != 0);
    PSRAM_ASSERT(IS_PSRAM_CMD(cmd));
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    MODIFY_REG(PSRAM->CMD0_CFG, PSRAM_CMD0_CFG_SR_Msk,
               ((uint32_t)cmd << PSRAM_CMD0_CFG_SR_Pos) & PSRAM_CMD0_CFG_SR_Msk);
    return HAL_OK;
}

/**
  * @brief  Set the refresh command (CMD1_CFG.REFRESH).
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  cmd Command code (8 bits).
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_SetRefreshCmd(HAL_PSRAM_HandleTypeDef *hpsram, uint8_t cmd)
{
    PSRAM_ASSERT(hpsram != 0);
    PSRAM_ASSERT(IS_PSRAM_CMD(cmd));
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    MODIFY_REG(PSRAM->CMD1_CFG, PSRAM_CMD1_CFG_REFRESH_Msk,
               ((uint32_t)cmd << PSRAM_CMD1_CFG_REFRESH_Pos) & PSRAM_CMD1_CFG_REFRESH_Msk);
    return HAL_OK;
}

/**
  * @brief  Set the global reset command (CMD1_CFG.GLRST).
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  cmd Command code (8 bits).
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_SetGlobalRstCmd(HAL_PSRAM_HandleTypeDef *hpsram, uint8_t cmd)
{
    PSRAM_ASSERT(hpsram != 0);
    PSRAM_ASSERT(IS_PSRAM_CMD(cmd));
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    MODIFY_REG(PSRAM->CMD1_CFG, PSRAM_CMD1_CFG_GLRST_Msk,
               ((uint32_t)cmd << PSRAM_CMD1_CFG_GLRST_Pos) & PSRAM_CMD1_CFG_GLRST_Msk);
    return HAL_OK;
}

/**
  * @brief  Set the mode register write command (CMD1_CFG.MREGW).
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  cmd Command code (8 bits).
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_SetWriteRegCmd(HAL_PSRAM_HandleTypeDef *hpsram, uint8_t cmd)
{
    PSRAM_ASSERT(hpsram != 0);
    PSRAM_ASSERT(IS_PSRAM_CMD(cmd));
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    MODIFY_REG(PSRAM->CMD1_CFG, PSRAM_CMD1_CFG_MREGW_Msk,
               ((uint32_t)cmd << PSRAM_CMD1_CFG_MREGW_Pos) & PSRAM_CMD1_CFG_MREGW_Msk);
    return HAL_OK;
}

/**
  * @brief  Set the mode register read command (CMD1_CFG.MREGR).
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  cmd Command code (8 bits).
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_SetReadRegCmd(HAL_PSRAM_HandleTypeDef *hpsram, uint8_t cmd)
{
    PSRAM_ASSERT(hpsram != 0);
    PSRAM_ASSERT(IS_PSRAM_CMD(cmd));
    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    MODIFY_REG(PSRAM->CMD1_CFG, PSRAM_CMD1_CFG_MREGR_Msk,
               ((uint32_t)cmd << PSRAM_CMD1_CFG_MREGR_Pos) & PSRAM_CMD1_CFG_MREGR_Msk);
    return HAL_OK;
}

/* Controller level: DMA ------------------------------------------------------*/
/**
  * @brief  Start a PSRAM DMA transfer.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  pBuffer Pointer to the memory buffer.
  * @param  addr PSRAM address.
  * @param  dmaCfg Pointer to a PSRAM_DMATypeDef structure.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_DMA_Start(HAL_PSRAM_HandleTypeDef *hpsram,
                                      uint32_t *pBuffer, uint32_t addr,
                                      PSRAM_DMATypeDef *dmaCfg)
{
    PSRAM_ASSERT(hpsram != 0);
    PSRAM_ASSERT(pBuffer != 0);
    PSRAM_ASSERT(dmaCfg  != 0);

    HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram);
    if (st != HAL_OK) { return st; }
    if (pBuffer == 0 || dmaCfg == 0) {
        hpsram->ErrorCode |= HAL_PSRAM_ERROR_PARAM;
        return HAL_ERROR;
    }

    hpsram->State = HAL_PSRAM_STATE_BUSY;

    /* DMA memory address / PSRAM address / number of data */
    WRITE_REG(PSRAM->DMA_MEM_ADDR,   (uint32_t)pBuffer);
    WRITE_REG(PSRAM->DMA_PSRAM_ADDR, addr);
    WRITE_REG(PSRAM->DATA_NUM,       dmaCfg->PSRAM_DMA_DATA_NUM & 0xFFFFU);

    /* DMACR: direction / width / burst length / pause time */
    WRITE_REG(PSRAM->DMACR,
              (((dmaCfg->PSRAM_DMA_DAT_DIR    & 0x1UL) << PSRAM_DMACR_DAT_DIR_Pos)
             |  (dmaCfg->PSRAM_DMA_MEMORY_SIZE & PSRAM_DMACR_MEMORY_SIZE_Msk)
             | ((dmaCfg->PSRAM_DMA_DMA_ONEBL   & 0xFUL) << PSRAM_DMACR_DMA_ONEBL_Pos)
             | ((dmaCfg->PSRAM_DMA_TOWBL_TOUT  & 0xFUL) << PSRAM_DMACR_TOWBL_TOUT_Pos)));

    SET_BIT(PSRAM->DMACR, PSRAM_DMACR_DMAEN_Msk);
    return HAL_OK;
}

/**
  * @brief  Stop the ongoing PSRAM DMA transfer.
  * @note   The reference manual requires DMAEN to be cleared together with
  *         DAT_DIR.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_DMA_Stop(HAL_PSRAM_HandleTypeDef *hpsram)
{
    PSRAM_ASSERT(hpsram != 0);
    if (hpsram == 0) { return HAL_ERROR; }
    CLEAR_BIT(PSRAM->DMACR, (PSRAM_DMACR_DMAEN_Msk | PSRAM_DMACR_DAT_DIR_Msk));
    hpsram->State = HAL_PSRAM_STATE_READY;
    return HAL_OK;
}

/**
  * @brief  Handle the PSRAM DMA transfer complete and error interrupts.
  * @note   Call this function from the PSRAM interrupt handler. The DMA
  *         complete callback or the error callback is invoked when it has been
  *         registered in the handle.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @retval None
  */
void HAL_PSRAM_DMA_IRQHandler(HAL_PSRAM_HandleTypeDef *hpsram)
{
    PSRAM_ASSERT(hpsram != 0);
    if (hpsram == 0) { return; }

    if (READ_BIT(PSRAM->ISR, PSRAM_ISR_DMATF_Msk) != 0U) {
        WRITE_REG(PSRAM->ISR, PSRAM_ISR_DMATF_Msk);
        CLEAR_BIT(PSRAM->DMACR, (PSRAM_DMACR_DMAEN_Msk | PSRAM_DMACR_DAT_DIR_Msk));
        hpsram->State = HAL_PSRAM_STATE_READY;
        if (hpsram->DmaCpltCallback != 0) { hpsram->DmaCpltCallback(hpsram); }
    }

    if ((READ_BIT(PSRAM->ISR, PSRAM_ISR_CENEIF_Msk) != 0U) ||
        (READ_BIT(PSRAM->ISR, PSRAM_ISR_AEIF_Msk) != 0U)) {
        if (READ_BIT(PSRAM->ISR, PSRAM_ISR_CENEIF_Msk) != 0U) {
            WRITE_REG(PSRAM->ISR, PSRAM_ISR_CENEIF_Msk);
            hpsram->ErrorCode |= HAL_PSRAM_ERROR_CE;
        }
        if (READ_BIT(PSRAM->ISR, PSRAM_ISR_AEIF_Msk) != 0U) {
            WRITE_REG(PSRAM->ISR, PSRAM_ISR_AEIF_Msk);
            hpsram->ErrorCode |= HAL_PSRAM_ERROR_ADDR;
        }
        hpsram->ErrorCode |= HAL_PSRAM_ERROR_DMA;
        hpsram->State     = HAL_PSRAM_STATE_ERROR;
        if (hpsram->ErrorCallback != 0) { hpsram->ErrorCallback(hpsram); }
    }
}

/* Controller level: interrupts, flags and state -----------------------------*/
/**
  * @brief  Enable the selected PSRAM interrupts.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  it Interrupt mask (HAL_PSRAM_IT_DMA, HAL_PSRAM_IT_CEM_ERR,
  *         HAL_PSRAM_IT_ADDR_ERR or their bitwise combination).
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_EnableIT(HAL_PSRAM_HandleTypeDef *hpsram, uint32_t it)
{ PSRAM_ASSERT(hpsram != 0); PSRAM_ASSERT(IS_PSRAM_IT(it)); HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram); if (st != HAL_OK) return st; SET_BIT(PSRAM->IER, it & (PSRAM_ISR_DMATF_Msk | PSRAM_ISR_CENEIF_Msk | PSRAM_ISR_AEIF_Msk)); return HAL_OK; }

/**
  * @brief  Disable the selected PSRAM interrupts.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  it Interrupt mask (HAL_PSRAM_IT_DMA, HAL_PSRAM_IT_CEM_ERR,
  *         HAL_PSRAM_IT_ADDR_ERR or their bitwise combination).
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_PSRAM_DisableIT(HAL_PSRAM_HandleTypeDef *hpsram, uint32_t it)
{ PSRAM_ASSERT(hpsram != 0); PSRAM_ASSERT(IS_PSRAM_IT(it)); HAL_StatusTypeDef st = PSRAM_CheckReady(hpsram); if (st != HAL_OK) return st; CLEAR_BIT(PSRAM->IER, it & (PSRAM_ISR_DMATF_Msk | PSRAM_ISR_CENEIF_Msk | PSRAM_ISR_AEIF_Msk)); return HAL_OK; }

/**
  * @brief  Get the status register flags.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  flag Flag mask to test.
  * @retval SET when any of the selected flags is set, RESET otherwise
  */
FlagStatus HAL_PSRAM_GetFlagStatus(HAL_PSRAM_HandleTypeDef *hpsram, uint32_t flag)
{ PSRAM_ASSERT(hpsram != 0); (void)hpsram; return (READ_REG(PSRAM->STATUS) & flag) ? SET : RESET; }

/**
  * @brief  Get the interrupt status register flags.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  flag Flag mask to test.
  * @retval SET when any of the selected flags is set, RESET otherwise
  */
FlagStatus HAL_PSRAM_GetTranFlagStatus(HAL_PSRAM_HandleTypeDef *hpsram, uint32_t flag)
{
    PSRAM_ASSERT(hpsram != 0);
    (void)hpsram;
    return ((READ_REG(PSRAM->ISR) & flag) != 0U) ? SET : RESET;
}

/**
  * @brief  Clear the selected interrupt pending flags.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @param  flag Flag mask to clear.
  * @retval None
  */
void HAL_PSRAM_ClearITPendingBit(HAL_PSRAM_HandleTypeDef *hpsram, uint32_t flag)
{ PSRAM_ASSERT(hpsram != 0); (void)hpsram; WRITE_REG(PSRAM->ISR, flag); }

/**
  * @brief  Return the PSRAM handle state.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @retval HAL_PSRAM_StateTypeDef state value
  */
HAL_PSRAM_StateTypeDef HAL_PSRAM_GetState(HAL_PSRAM_HandleTypeDef *hpsram)
{ PSRAM_ASSERT(hpsram != 0); return (hpsram == 0) ? HAL_PSRAM_STATE_RESET : hpsram->State; }

/**
  * @brief  Return the PSRAM handle error code.
  * @param  hpsram Pointer to a HAL_PSRAM_HandleTypeDef structure.
  * @retval Error code (HAL_PSRAM_ERROR_xx)
  */
uint32_t HAL_PSRAM_GetError(HAL_PSRAM_HandleTypeDef *hpsram)
{ PSRAM_ASSERT(hpsram != 0); return (hpsram == 0) ? HAL_PSRAM_ERROR_PARAM : hpsram->ErrorCode; }

/* Note: the former chip-level API (Wait_Busy_0 / WriteReg / ReadReg /
   SetWrLatency / SetRdLatency / PSRAMDMAWrite / PSRAMDMARead / Global_RST_Set)
   has been moved to the BSP layer, following the structure of the official
   PSRAM examples (see BSP/psram.c and BSP/psram.h). The HAL layer only keeps
   the handle-based controller-level API. */

/** @} */
/** @} */