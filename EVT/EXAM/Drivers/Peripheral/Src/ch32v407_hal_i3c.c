/**
  ******************************************************************************
  * @file    ch32v407_hal_i3c.c
  * @author  MCU Application Team
  * @brief   ARGB-style HAL module driver for the CH32V407 I3C bus (controller only).
  *
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2017 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  *
  * Device behaviour:
  *   1. Init raises RESET.HST_SIE_RST and then clears it to reset the protocol
  *      layer, and only then sets CFGR.EN (RM §19.3.2, §19.4.7).
  *   2. DEVR0 holds the controller's own dynamic address; DEVR1-4 hold the
  *      managed targets (RM §19.4.14/15).
  *   3. There is no S-FIFO, SMODE, TDWR/RDWR, STALL error bit or
  *      MAXRLR/MAXWLR/BCR/DCR. A frame is described explicitly and holds at
  *      most two messages.
  *   4. No _DMA APIs: this driver only provides the polling and interrupt paths.
  *   5. An error does not leave the state at HAL_I3C_STATE_ERROR: the state
  *      returns to READY, ErrorCode is set and ErrorCallback is invoked.
  *      Staying in ERROR would make every later transfer return HAL_BUSY.
  *
  * Not yet verified on hardware: timing measurements, the IBI/HJ interrupt
  * path, whether ERRF arrives on the EV or the ER vector, and multi-target DAA.
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_hal.h"

#ifdef HAL_I3C_MODULE_ENABLED

/* The device header uses the plain I3C member names (I3C->CTLR, I3C->CFGR,
 * I3C->EVR, I3C->DEVR0, ...), which is exactly what this driver uses, so no
 * member aliases are needed.
 *
 * Only the transmit and receive byte registers keep accessors, because their
 * register names (I3C_TDR / I3C_RDR) are also the names used for them in the
 * device header and the byte loops read more clearly with a function-like form. */
#define I3C_TDR(__INST__)   ((__INST__)->TDR)
#define I3C_RDR(__INST__)   ((__INST__)->RDR)

/** @defgroup I3C_Private_Constants I3C Private Constants
  * @{
  */
#define I3C_FLUSH_TIMEOUT_MS       10U      /*!< upper bound when waiting for the FIFO self-clearing bits (RM §19.4.3) */
#define I3C_DAA_PAYLOAD_BYTES      8U       /*!< each target returns 8 bytes during ENTDAA (RM §19.3.3.2) */
#define I3C_DAA_MAX_DYNAMIC_ADDR   0x7FU
/**
  * @}
  */

/** @defgroup I3C_Private_Variables I3C Private Variables
  * @{
  */
static I3C_TypeDef *const I3C_Instance = I3C;
/**
  * @}
  */

/* Private function prototypes -----------------------------------------------*/
static void I3C_ApplyBusConfig(I3C_TypeDef *inst, const I3C_CtrlBusConfTypeDef *pBus);
static void I3C_ApplyCtrlConfig(I3C_TypeDef *inst, const I3C_CtrlConfTypeDef *pConf);
static uint32_t I3C_GetErrorSources(I3C_TypeDef *inst);
static HAL_StatusTypeDef I3C_CheckReady(const I3C_HandleTypeDef *hi3c);
static HAL_StatusTypeDef I3C_WaitOnFlagUntilTimeout(I3C_HandleTypeDef *hi3c, uint32_t flag,
                                                    FlagStatus status, uint32_t timeout,
                                                    uint32_t tickstart);
static void I3C_FlushFifos(I3C_TypeDef *inst);
static HAL_StatusTypeDef I3C_FlushBits(I3C_HandleTypeDef *hi3c, uint32_t bits);

static void I3C_MessageInit(I3C_MessageTypeDef *msg);
static void I3C_AddTxSegment(I3C_MessageTypeDef *msg, const uint8_t *pBuffer, uint16_t size);
static uint16_t I3C_TxRemaining(const I3C_MessageTypeDef *msg);
static uint16_t I3C_RxRemaining(const I3C_MessageTypeDef *msg);
static void I3C_WriteTxByte(I3C_TypeDef *inst, I3C_MessageTypeDef *msg);
static void I3C_ReadRxByte(I3C_TypeDef *inst, I3C_MessageTypeDef *msg);

static HAL_StatusTypeDef I3C_BuildCCCFrame(I3C_HandleTypeDef *hi3c, const I3C_CCCTypeDef *pCCC,
                                           uint32_t direction);
static HAL_StatusTypeDef I3C_BuildPrivateFrame(I3C_HandleTypeDef *hi3c,
                                               const I3C_PrivateTypeDef *pDesc);
static HAL_StatusTypeDef I3C_BuildTransmitThenReceive(I3C_HandleTypeDef *hi3c, uint8_t targetAddr,
                                                      const uint8_t *pTx, uint16_t txSize,
                                                      uint8_t *pRx, uint16_t rxSize);
static HAL_StatusTypeDef I3C_BuildLegacyFrame(I3C_HandleTypeDef *hi3c, uint8_t devAddress,
                                              const uint8_t *pTx, uint8_t *pRx,
                                              uint16_t size, uint32_t direction);
static HAL_StatusTypeDef I3C_BuildFrameForOption(I3C_HandleTypeDef *hi3c,
                                                 const I3C_PrivateTypeDef *pDesc,
                                                 uint32_t option, uint32_t direction);
static void I3C_RestoreArbHeader(I3C_HandleTypeDef *hi3c);
static HAL_StatusTypeDef I3C_PerformFrame(I3C_HandleTypeDef *hi3c, HAL_I3C_StateTypeDef state,
                                          uint32_t timeout);
static HAL_StatusTypeDef I3C_StartTransferIT(I3C_HandleTypeDef *hi3c, HAL_I3C_StateTypeDef state);
static void I3C_TransferComplete(I3C_HandleTypeDef *hi3c);
static void I3C_TransferError(I3C_HandleTypeDef *hi3c, uint32_t error);
static void I3C_FrameISR(I3C_HandleTypeDef *hi3c);
static void I3C_DAASR(I3C_HandleTypeDef *hi3c);
static void I3C_HandleIBI(I3C_HandleTypeDef *hi3c);
static void I3C_HandleHotJoin(I3C_HandleTypeDef *hi3c);
static HAL_StatusTypeDef I3C_ProbeDevice(I3C_HandleTypeDef *hi3c, uint8_t devAddress,
                                         uint32_t messageType, uint32_t trials, uint32_t timeout);
static HAL_StatusTypeDef I3C_IsBroadcastCCCAllowed(uint8_t ccc);
static void I3C_CallTxCplt(I3C_HandleTypeDef *hi3c);
static void I3C_CallRxCplt(I3C_HandleTypeDef *hi3c);
static void I3C_CallMultipleCplt(I3C_HandleTypeDef *hi3c);
static void I3C_CallDAACplt(I3C_HandleTypeDef *hi3c);
static void I3C_CallError(I3C_HandleTypeDef *hi3c);
static void I3C_CallAbort(I3C_HandleTypeDef *hi3c);
static void I3C_RestoreNotifications(I3C_HandleTypeDef *hi3c);

/* ==========================================================================
 * 1. Initialization / de-initialization
 * ========================================================================== */

/**
  * @brief  Initialize I3C as controller.
  * @note   The order follows RM §19.3.2: clear EN -> reset the protocol layer
  *         (RESET.HST_SIE_RST) -> CRINIT=1 -> TIMINGR0/1 -> TIMINGR2/CFGR/DEVR0
  *         -> FIFO -> EN=1.
  * @param  hi3c: handle; `Instance` must be I3C (the only instance).
  * @retval HAL status.
  */
HAL_StatusTypeDef HAL_I3C_Init(I3C_HandleTypeDef *hi3c)
{
  uint8_t index;

  if (hi3c == NULL)
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);

  if (hi3c->Instance == NULL)
  {
    hi3c->Instance = I3C_Instance;
  }

  if (!IS_I3C_ALL_INSTANCE(hi3c->Instance))
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
    __HAL_UNLOCK(hi3c);
    return HAL_ERROR;
  }

#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
  if ((hi3c->State == HAL_I3C_STATE_RESET) || (hi3c->MspInitCallback == NULL))
  {
    hi3c->MspInitCallback = HAL_I3C_MspInit;
    hi3c->MspDeInitCallback = HAL_I3C_MspDeInit;
    hi3c->CtrlTxCpltCallback = HAL_I3C_CtrlTxCpltCallback;
    hi3c->CtrlRxCpltCallback = HAL_I3C_CtrlRxCpltCallback;
    hi3c->CtrlMultipleXferCpltCallback = HAL_I3C_CtrlMultipleXferCpltCallback;
    hi3c->CtrlDAACpltCallback = HAL_I3C_CtrlDAACpltCallback;
    hi3c->IBICallback = NULL;
    hi3c->HotJoinCallback = NULL;
    hi3c->ErrorCallback = HAL_I3C_ErrorCallback;
    hi3c->AbortCpltCallback = HAL_I3C_AbortCpltCallback;
  }
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */

  hi3c->ErrorCode = HAL_I3C_ERROR_NONE;
  hi3c->Mode      = HAL_I3C_MODE_NONE;
  hi3c->NotificationMask = 0U;
  hi3c->ArbHeaderSaved   = 0U;
  hi3c->ArbHeaderActive  = 0U;

  /* Clock: HAL convention puts it in MspInit; enable it once more here (idempotent) so a user MspInit cannot forget it */
  __HAL_RCC_I3C_CLK_ENABLE();

#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
  if (hi3c->MspInitCallback != NULL)
  {
    hi3c->MspInitCallback(hi3c);
  }
  else
  {
    HAL_I3C_MspInit(hi3c);
  }
#else
  HAL_I3C_MspInit(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */

  /* 1) Disable EN first: RM §19.3.2 requires all configuration to be done while disabled */
  CLEAR_BIT(hi3c->Instance->CFGR, I3C_CFGR_EN);

  /* 2) Protocol layer reset (RM §19.4.7): set then clear the bit so that a
   *    repeated Init returns the protocol layer to a known state.
   *    32 __NOP() are about 1.6 us at 20 MHz and cover the clock-domain crossing;
   *    the exact pulse width needs on-board measurement. */
  SET_BIT(hi3c->Instance->RESET, I3C_RESET_HST_SIE_RST_Msk);
  for (index = 0U; index < 32U; index++)
  {
    __NOP();
  }
  CLEAR_BIT(hi3c->Instance->RESET, I3C_RESET_HST_SIE_RST_Msk);

  /* 3) Controller role (RM §19.4.3 CRINIT) */
  SET_BIT(hi3c->Instance->CFGR, I3C_CFGR_CRINIT);

  /* 4) Clear the own dynamic address first so a repeated Init starts clean */
  WRITE_REG(hi3c->Instance->DEVR0, 0U);

  /* 5) Bus timing + controller configuration */
  I3C_ApplyBusConfig(hi3c->Instance, &hi3c->Init.CtrlBusCharacteristic);
  I3C_ApplyCtrlConfig(hi3c->Instance, &hi3c->Init.CtrlConf);

  /* 6) FIFO defaults: 1-byte threshold, no preload */
  MODIFY_REG(hi3c->Instance->CFGR,
             I3C_CFGR_TXTHRES | I3C_CFGR_RXTHRES | I3C_CFGR_TMODE,
             0U);

  /* 7) Clear the events left over from power-up or a previous run */
  WRITE_REG(hi3c->Instance->CEVR,
            I3C_CEVR_CFCF | I3C_CEVR_CERRF | I3C_CEVR_CIBIF | I3C_CEVR_CHJF |
            I3C_CEVR_CRXTGTENDF);

  /* 8) Enable (last step of RM §19.3.2) */
  SET_BIT(hi3c->Instance->CFGR, I3C_CFGR_EN);

  hi3c->Mode = HAL_I3C_MODE_CONTROLLER;
  hi3c->State = HAL_I3C_STATE_READY;

  __HAL_UNLOCK(hi3c);
  return HAL_OK;
}

/**
  * @brief  De-initialize: disable EN, reset I3C through RCC, call MspDeInit.
  */
HAL_StatusTypeDef HAL_I3C_DeInit(I3C_HandleTypeDef *hi3c)
{
  if (hi3c == NULL)
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);

  if (!IS_I3C_ALL_INSTANCE(hi3c->Instance))
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
    __HAL_UNLOCK(hi3c);
    return HAL_ERROR;
  }

  CLEAR_BIT(hi3c->Instance->CFGR, I3C_CFGR_EN);
  WRITE_REG(hi3c->Instance->INTENR, 0U);

  __HAL_RCC_I3C_FORCE_RESET();
  __HAL_RCC_I3C_RELEASE_RESET();

#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
  if (hi3c->MspDeInitCallback != NULL)
  {
    hi3c->MspDeInitCallback(hi3c);
  }
  else
  {
    HAL_I3C_MspDeInit(hi3c);
  }
#else
  HAL_I3C_MspDeInit(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */

  hi3c->Mode      = HAL_I3C_MODE_NONE;
  hi3c->ErrorCode = HAL_I3C_ERROR_NONE;
  hi3c->State     = HAL_I3C_STATE_RESET;

  __HAL_UNLOCK(hi3c);
  return HAL_OK;
}

/**
  * @brief  MSP initialization (weak function).
  * @note   The clock is already enabled by `HAL_I3C_Init()`; this is the place
  *         for GPIO / NVIC setup.
  *         PB10 = SCL and PB11 = SDA in alternate-function push-pull is the
  *         pin pair used by the vendor example.
  *         For interrupt mode the application must call
  *         `HAL_NVIC_EnableIRQ(I3C_EV_IRQn)` and the same for `I3C_ER_IRQn`, and
  *         set their priorities.
  */
__weak void HAL_I3C_MspInit(I3C_HandleTypeDef *hi3c)
{
  UNUSED(hi3c);
  __HAL_RCC_I3C_CLK_ENABLE();
}

/**
  * @brief  MSP de-initialization (weak function).
  */
__weak void HAL_I3C_MspDeInit(I3C_HandleTypeDef *hi3c)
{
  UNUSED(hi3c);
}

/* ==========================================================================
 * 2. Configuration
 * ========================================================================== */

/**
  * @brief  Write TIMINGR0 / TIMINGR1 (RM §19.4.16/17).
  */
static void I3C_ApplyBusConfig(I3C_TypeDef *inst, const I3C_CtrlBusConfTypeDef *pBus)
{
  uint32_t timingr0;
  uint32_t timingr1;

  timingr0 = ((uint32_t)pBus->SCLPPLowDuration) |
             ((uint32_t)pBus->SCLI3CHighDuration << 8) |
             ((uint32_t)pBus->SCLODLowDuration << 16) |
             ((uint32_t)pBus->SCLI2CHighDuration << 24);

  timingr1 = (pBus->SDAHoldTime & I3C_TIMINGR1_SDA_HD) |
             (pBus->WaitTime & I3C_TIMINGR1_ASNCR) |
             (((uint32_t)pBus->BusFreeDuration & 0x7FU) << 16) |
             ((uint32_t)pBus->BusIdleDuration);

  WRITE_REG(inst->TIMINGR0, timingr0);
  WRITE_REG(inst->TIMINGR1, timingr1);
}

/**
  * @brief  Write TIMINGR2 / CFGR HJACK and PULLUP_EN / DEVR0 (RM §19.4.18/3/14).
  */
static void I3C_ApplyCtrlConfig(I3C_TypeDef *inst, const I3C_CtrlConfTypeDef *pConf)
{
  uint32_t timingr2;

  timingr2 = ((uint32_t)pConf->StallTime << 8) |
             ((pConf->ACKStallState != DISABLE) ? I3C_TIMINGR2_STALLA : 0U) |
             ((pConf->CCCStallState != DISABLE) ? I3C_TIMINGR2_STALLC : 0U) |
             ((pConf->TxStallState != DISABLE) ? I3C_TIMINGR2_STALLD : 0U) |
             ((pConf->RxStallState != DISABLE) ? I3C_TIMINGR2_STALLT : 0U);
  WRITE_REG(inst->TIMINGR2, timingr2);

  MODIFY_REG(inst->CFGR,
             I3C_CFGR_HJACK | I3C_CFGR_PULLUP_EN,
             ((pConf->HotJoinAllowed != DISABLE) ? I3C_CFGR_HJACK : 0U) |
             ((pConf->PullUpSDA != DISABLE) ? I3C_CFGR_PULLUP_EN : 0U));

  MODIFY_REG(inst->DEVR0,
             I3C_DEVR0_DA | I3C_DEVR0_DAVAL,
             (((uint32_t)pConf->DynamicAddr << 1) & I3C_DEVR0_DA) |
             ((pConf->DynamicAddr != 0U) ? I3C_DEVR0_DAVAL : 0U));
}

/**
  * @brief  Update the bus timing at run time (RM §19.3.2 only allows this while the bus is idle).
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_BusCharacteristicConfig(I3C_HandleTypeDef *hi3c,
                                                       const I3C_CtrlBusConfTypeDef *pConfig)
{
  if ((hi3c == NULL) || (pConfig == NULL))
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);

  if ((hi3c->State != HAL_I3C_STATE_READY) && (hi3c->State != HAL_I3C_STATE_RESET))
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
    __HAL_UNLOCK(hi3c);
    return HAL_BUSY;
  }

  assert_param(IS_I3C_SDA_HOLD_TIME(pConfig->SDAHoldTime));
  assert_param(IS_I3C_OWN_ACTIVITY_STATE(pConfig->WaitTime));

  I3C_ApplyBusConfig(hi3c->Instance, pConfig);
  hi3c->Init.CtrlBusCharacteristic = *pConfig;

  __HAL_UNLOCK(hi3c);
  return HAL_OK;
}

/**
  * @brief  Update TIMINGR2 / CFGR (HJACK, PULLUP_EN) / DEVR0 at run time.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_Config(I3C_HandleTypeDef *hi3c, const I3C_CtrlConfTypeDef *pConfig)
{
  if ((hi3c == NULL) || (pConfig == NULL))
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);

  if ((hi3c->State != HAL_I3C_STATE_READY) && (hi3c->State != HAL_I3C_STATE_RESET))
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
    __HAL_UNLOCK(hi3c);
    return HAL_BUSY;
  }

  assert_param(IS_I3C_DYNAMIC_ADDRESS(pConfig->DynamicAddr));

  I3C_ApplyCtrlConfig(hi3c->Instance, pConfig);
  hi3c->Init.CtrlConf = *pConfig;

  __HAL_UNLOCK(hi3c);
  return HAL_OK;
}

/**
  * @brief  Read back the current configuration (RM §19.4.16-18, §19.4.3, §19.4.14).
  * @param  pBus/pConf/pFifo: any may be NULL; only non-NULL outputs are filled.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_GetConfig(I3C_HandleTypeDef *hi3c,
                                         I3C_CtrlBusConfTypeDef *pBus,
                                         I3C_CtrlConfTypeDef *pConf,
                                         I3C_FifoConfTypeDef *pFifo)
{
  uint32_t timingr0;
  uint32_t timingr1;
  uint32_t cfgr;
  uint32_t devr0;

  if (hi3c == NULL)
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);

  timingr0 = READ_REG(hi3c->Instance->TIMINGR0);
  timingr1 = READ_REG(hi3c->Instance->TIMINGR1);
  cfgr     = READ_REG(hi3c->Instance->CFGR);
  devr0    = READ_REG(hi3c->Instance->DEVR0);

  if (pBus != NULL)
  {
    pBus->SCLPPLowDuration   = (uint8_t)(timingr0 & 0xFFU);
    pBus->SCLI3CHighDuration = (uint8_t)((timingr0 >> 8) & 0xFFU);
    pBus->SCLODLowDuration   = (uint8_t)((timingr0 >> 16) & 0xFFU);
    pBus->SCLI2CHighDuration = (uint8_t)((timingr0 >> 24) & 0xFFU);
    pBus->SDAHoldTime        = timingr1 & I3C_TIMINGR1_SDA_HD;
    pBus->WaitTime           = timingr1 & I3C_TIMINGR1_ASNCR;
    pBus->BusFreeDuration    = (uint8_t)((timingr1 >> 16) & 0x7FU);
    pBus->BusIdleDuration    = (uint8_t)(timingr1 & 0xFFU);
  }

  if (pConf != NULL)
  {
    pConf->DynamicAddr     = (uint8_t)((devr0 & I3C_DEVR0_DA) >> I3C_DEVR0_DA_Pos);
    pConf->StallTime       = (uint8_t)((READ_REG(hi3c->Instance->TIMINGR2) >> 8) & 0xFFU);
    pConf->HotJoinAllowed  = ((cfgr & I3C_CFGR_HJACK) != 0U) ? ENABLE : DISABLE;
    pConf->ACKStallState   = ((READ_REG(hi3c->Instance->TIMINGR2) & I3C_TIMINGR2_STALLA) != 0U)
                             ? ENABLE : DISABLE;
    pConf->CCCStallState   = ((READ_REG(hi3c->Instance->TIMINGR2) & I3C_TIMINGR2_STALLC) != 0U)
                             ? ENABLE : DISABLE;
    pConf->TxStallState    = ((READ_REG(hi3c->Instance->TIMINGR2) & I3C_TIMINGR2_STALLD) != 0U)
                             ? ENABLE : DISABLE;
    pConf->RxStallState    = ((READ_REG(hi3c->Instance->TIMINGR2) & I3C_TIMINGR2_STALLT) != 0U)
                             ? ENABLE : DISABLE;
    pConf->PullUpSDA       = ((cfgr & I3C_CFGR_PULLUP_EN) != 0U) ? ENABLE : DISABLE;
  }

  if (pFifo != NULL)
  {
    pFifo->RxFifoThreshold = (cfgr & I3C_CFGR_RXTHRES) ? HAL_I3C_RXFIFO_THRESHOLD_4_4
                                                       : HAL_I3C_RXFIFO_THRESHOLD_1_4;
    pFifo->TxFifoThreshold = (cfgr & I3C_CFGR_TXTHRES) ? HAL_I3C_TXFIFO_THRESHOLD_4_4
                                                       : HAL_I3C_TXFIFO_THRESHOLD_1_4;
    pFifo->ControlFifo     = (cfgr & I3C_CFGR_TMODE) ? HAL_I3C_CONTROLFIFO_ENABLE
                                                     : HAL_I3C_CONTROLFIFO_DISABLE;
  }

  __HAL_UNLOCK(hi3c);
  return HAL_OK;
}

/**
  * @brief  Configure DEVR1-4 (managed targets); semantics in RM §19.4.15.
  * @note   DEVR0 is not written (that is the controller's own address).
  *         bit17 (called CRACK in the device header for DEVR3/4) stays 0 per the RM.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_ConfigBusDevices(I3C_HandleTypeDef *hi3c,
                                                const I3C_DeviceConfTypeDef *pDesc,
                                                uint8_t nbDevice)
{
  uint8_t index;
  uint32_t value;

  if ((hi3c == NULL) || (pDesc == NULL) || (nbDevice == 0U))
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);

  for (index = 0U; index < nbDevice; index++)
  {
    const I3C_DeviceConfTypeDef *desc = &pDesc[index];

    if (!IS_I3C_DEVICE_INDEX(desc->DeviceIndex) ||
        !IS_I3C_DYNAMIC_ADDRESS(desc->TargetDynamicAddr))
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
      __HAL_UNLOCK(hi3c);
      return HAL_ERROR;
    }

    /* DEVR1/DEVR2 expose IBIACK at bit16, while DEVR3/DEVR4 expose CRACK at
     * bit17 and have no IBIACK field. An IBI acknowledge request is therefore
     * refused for device index 3 and 4 instead of writing a reserved bit. */
    if ((desc->DeviceIndex > 2U) && (desc->IBIAck != DISABLE))
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
      __HAL_UNLOCK(hi3c);
      return HAL_ERROR;
    }

    value = (((uint32_t)desc->TargetDynamicAddr << 1) & I3C_DEVRX_DA) |
            ((desc->IBIAck != DISABLE) ? I3C_DEVRX_IBIACK : 0U) |
            ((desc->IBIPayload != DISABLE) ? I3C_DEVRX_IBIDEN : 0U) |
            ((desc->CtrlStopTransfer != DISABLE) ? I3C_DEVRX_SUSP : 0U);

    switch (desc->DeviceIndex)
    {
      case 1U:
        WRITE_REG(hi3c->Instance->DEVR1, value);
        break;
      case 2U:
        WRITE_REG(hi3c->Instance->DEVR2, value);
        break;
      case 3U:
        WRITE_REG(hi3c->Instance->DEVR3, value);
        break;
      case 4U:
        WRITE_REG(hi3c->Instance->DEVR4, value);
        break;
      default:
        break;
    }
  }

  __HAL_UNLOCK(hi3c);
  return HAL_OK;
}

/**
  * @brief  Set the FIFO thresholds and preload mode (RM §19.4.3).
  */
HAL_StatusTypeDef HAL_I3C_SetConfigFifo(I3C_HandleTypeDef *hi3c, const I3C_FifoConfTypeDef *pConfig)
{
  uint32_t value;

  if ((hi3c == NULL) || (pConfig == NULL))
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);

  assert_param(IS_I3C_FIFO_THRESHOLD(pConfig->RxFifoThreshold));
  assert_param(IS_I3C_FIFO_THRESHOLD(pConfig->TxFifoThreshold));
  assert_param(IS_I3C_CONTROLFIFO(pConfig->ControlFifo));

  value = pConfig->TxFifoThreshold | pConfig->RxFifoThreshold | pConfig->ControlFifo;
  MODIFY_REG(hi3c->Instance->CFGR,
             I3C_CFGR_TXTHRES | I3C_CFGR_RXTHRES | I3C_CFGR_TMODE,
             value);

  __HAL_UNLOCK(hi3c);
  return HAL_OK;
}

/**
  * @brief  Read back the FIFO configuration.
  */
HAL_StatusTypeDef HAL_I3C_GetConfigFifo(I3C_HandleTypeDef *hi3c, I3C_FifoConfTypeDef *pConfig)
{
  uint32_t cfgr;

  if ((hi3c == NULL) || (pConfig == NULL))
  {
    return HAL_ERROR;
  }

  cfgr = READ_REG(hi3c->Instance->CFGR);
  pConfig->RxFifoThreshold = (cfgr & I3C_CFGR_RXTHRES) ? HAL_I3C_RXFIFO_THRESHOLD_4_4
                                                       : HAL_I3C_RXFIFO_THRESHOLD_1_4;
  pConfig->TxFifoThreshold = (cfgr & I3C_CFGR_TXTHRES) ? HAL_I3C_TXFIFO_THRESHOLD_4_4
                                                       : HAL_I3C_TXFIFO_THRESHOLD_1_4;
  pConfig->ControlFifo     = (cfgr & I3C_CFGR_TMODE) ? HAL_I3C_CONTROLFIFO_ENABLE
                                                     : HAL_I3C_CONTROLFIFO_DISABLE;
  return HAL_OK;
}

/**
  * @brief  HDR reset timing (RM §19.4.3 RSTPTRN).
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_SetConfigResetPattern(I3C_HandleTypeDef *hi3c, uint32_t resetPattern)
{
  if (hi3c == NULL)
  {
    return HAL_ERROR;
  }

  assert_param(IS_I3C_RESET_PATTERN(resetPattern));

  MODIFY_REG(hi3c->Instance->CFGR, I3C_CFGR_RSTPTRN, resetPattern);
  return HAL_OK;
}

/**
  * @brief  Read the HDR reset timing configuration.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_GetConfigResetPattern(I3C_HandleTypeDef *hi3c, uint32_t *pResetPattern)
{
  if ((hi3c == NULL) || (pResetPattern == NULL))
  {
    return HAL_ERROR;
  }

  *pResetPattern = READ_REG(hi3c->Instance->CFGR) & I3C_CFGR_RSTPTRN;
  return HAL_OK;
}

/* ==========================================================================
 * 3. Timing calculation (RM §19.4.16-18)
 * ========================================================================== */

/**
  * @brief  Derive the TIMINGR0/1 fields from the frequency (no register access).
  *
  * Formulas (RM §19.4.16-18):
  *   tSCLH_I3C = (SCLH_I3C + 1) * tHCLK      -- I3C message high level
  *   tSCLL_PP  = (SCLL_PP  + 1) * tHCLK      -- push-pull low level
  *   tSCLL_OD  = (SCLL_OD  + 1) * tHCLK      -- open-drain low level
  *   tSCLH_I2C = (SCLH_I2C + 1) * tHCLK      -- legacy I2C high level
  *   All four fields are 8 bits wide, so the lowest SCL that can be generated
  *   is **fHCLK / 512**: a 100 kHz legacy I2C bus requires fHCLK <= 51.2 MHz;
  *   above that HAL_ERROR is returned instead of silently truncating.
  *
  * Basis for the other fields:
  *   SDA_HD = 1.5 tHCLK;
  *   ASNCR  = 2;
  *   AVAL   = kernel cycles for 1 us, minus 1 (RM §19.4.17,
  *            tSTALL = (AVAL+1) * 100 us);
  *   FREE   = kernel cycles for 1.3 us, saturating at 7 bits (the RM only says
  *            "bus free condition time"; the exact tBUF/tCAS values need
  *            on-board measurement).
  *
  * `SCLL_OD` serves both the legacy I2C low level and the I3C open-drain low
  *   level (RM §19.4.16), so it is derived from fSCL_I2C; the I3C open-drain
  *   high level still uses `SCLH_I3C`. The two phases running at different rates
  *   is expected (the address/ACK phase follows the I2C low time: legal but
  *   slower).
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_CalcBusTiming(uint32_t kernelFreqHz,
                                             uint32_t sclI3cFreqHz,
                                             uint32_t sclI2cFreqHz,
                                             I3C_CtrlBusConfTypeDef *pBus)
{
  uint64_t half;
  uint64_t aval;
  uint64_t freeCycles;

  if ((pBus == NULL) || (kernelFreqHz == 0U) ||
      (sclI3cFreqHz == 0U) || (sclI2cFreqHz == 0U))
  {
    return HAL_ERROR;
  }

  /* I3C push-pull: half a period high and half low */
  half = ((uint64_t)kernelFreqHz + (uint64_t)sclI3cFreqHz) /
         (2ULL * (uint64_t)sclI3cFreqHz);
  if ((half == 0ULL) || (half > 256ULL))
  {
    return HAL_ERROR;
  }
  pBus->SCLI3CHighDuration = (uint8_t)(half - 1ULL);
  pBus->SCLPPLowDuration   = (uint8_t)(half - 1ULL);

  /* Legacy I2C open drain: also half a period high and half low */
  half = ((uint64_t)kernelFreqHz + (uint64_t)sclI2cFreqHz) /
         (2ULL * (uint64_t)sclI2cFreqHz);
  if ((half == 0ULL) || (half > 256ULL))
  {
    return HAL_ERROR;
  }
  pBus->SCLI2CHighDuration = (uint8_t)(half - 1ULL);
  pBus->SCLODLowDuration   = (uint8_t)(half - 1ULL);

  /* AVAL: kernel cycles for 1 us, minus 1, 8 bits wide */
  aval = (uint64_t)kernelFreqHz / 1000000ULL;
  if (aval == 0ULL)
  {
    aval = 1ULL;
  }
  if (aval > 256ULL)
  {
    return HAL_ERROR;
  }
  pBus->BusIdleDuration = (uint8_t)(aval - 1ULL);

  /* FREE: bus free time of 1.3 us, saturating at 7 bits */
  freeCycles = ((uint64_t)kernelFreqHz * 13ULL) / 10000000ULL;
  if (freeCycles > 127ULL)
  {
    freeCycles = 127ULL;
  }
  pBus->BusFreeDuration = (uint8_t)freeCycles;

  pBus->SDAHoldTime = HAL_I3C_SDA_HOLD_TIME_1_5;
  pBus->WaitTime    = HAL_I3C_OWN_ACTIVITY_STATE_2;

  return HAL_OK;
}

/**
  * @brief  Compute and write TIMINGR0/1, and update the Init data in the handle.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_SetBusTiming(I3C_HandleTypeDef *hi3c,
                                            uint32_t kernelFreqHz,
                                            uint32_t sclI3cFreqHz,
                                            uint32_t sclI2cFreqHz)
{
  I3C_CtrlBusConfTypeDef bus;
  HAL_StatusTypeDef status;

  if (hi3c == NULL)
  {
    return HAL_ERROR;
  }

  status = HAL_I3C_Ctrl_CalcBusTiming(kernelFreqHz, sclI3cFreqHz, sclI2cFreqHz, &bus);
  if (status != HAL_OK)
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
    return status;
  }

  status = HAL_I3C_Ctrl_BusCharacteristicConfig(hi3c, &bus);
  return status;
}

/* ==========================================================================
 * 4. FIFO management
 * ========================================================================== */

/**
  * @brief  Set a self-clearing (write-0) FLUSH bit and wait until it clears.
  */
static HAL_StatusTypeDef I3C_FlushBits(I3C_HandleTypeDef *hi3c, uint32_t bits)
{
  uint32_t tickstart = HAL_GetTick();

  SET_BIT(hi3c->Instance->CFGR, bits);
  while (READ_BIT(hi3c->Instance->CFGR, bits) != 0U)
  {
    if ((HAL_GetTick() - tickstart) > I3C_FLUSH_TIMEOUT_MS)
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_TIMEOUT;
      return HAL_TIMEOUT;
    }
  }
  return HAL_OK;
}

/**
  * @brief  Flush the C-FIFO, TX-FIFO and RX-FIFO (RM §19.4.3).
  */
HAL_StatusTypeDef HAL_I3C_FlushAllFifo(I3C_HandleTypeDef *hi3c)
{
  if (hi3c == NULL)
  {
    return HAL_ERROR;
  }
  return I3C_FlushBits(hi3c, I3C_CFGR_CFLUSH | I3C_CFGR_TXFLUSH | I3C_CFGR_RXFLUSH);
}

HAL_StatusTypeDef HAL_I3C_FlushTxFifo(I3C_HandleTypeDef *hi3c)
{
  if (hi3c == NULL)
  {
    return HAL_ERROR;
  }
  return I3C_FlushBits(hi3c, I3C_CFGR_TXFLUSH);
}

HAL_StatusTypeDef HAL_I3C_FlushRxFifo(I3C_HandleTypeDef *hi3c)
{
  if (hi3c == NULL)
  {
    return HAL_ERROR;
  }
  return I3C_FlushBits(hi3c, I3C_CFGR_RXFLUSH);
}

HAL_StatusTypeDef HAL_I3C_FlushControlFifo(I3C_HandleTypeDef *hi3c)
{
  if (hi3c == NULL)
  {
    return HAL_ERROR;
  }
  return I3C_FlushBits(hi3c, I3C_CFGR_CFLUSH);
}

/**
  * @brief  Clear the FIFO configuration bits (not the FIFO contents).
  */
HAL_StatusTypeDef HAL_I3C_ClearConfigFifo(I3C_HandleTypeDef *hi3c)
{
  if (hi3c == NULL)
  {
    return HAL_ERROR;
  }
  CLEAR_BIT(hi3c->Instance->CFGR, I3C_CFGR_TXTHRES | I3C_CFGR_RXTHRES | I3C_CFGR_TMODE);
  return HAL_OK;
}

/**
  * @brief  Flush all three FIFOs after an error/timeout so the next frame starts clean.
  */
static void I3C_FlushFifos(I3C_TypeDef *inst)
{
  SET_BIT(inst->CFGR, I3C_CFGR_CFLUSH | I3C_CFGR_TXFLUSH | I3C_CFGR_RXFLUSH);
}

/* ==========================================================================
 * 5. Frame construction and execution (polling)
 * ========================================================================== */

static void I3C_MessageInit(I3C_MessageTypeDef *msg)
{
  uint8_t index;

  msg->Ctrl       = 0U;
  msg->TxSegCount = 0U;
  msg->pRx        = NULL;
  msg->RxSize     = 0U;
  msg->RxIndex    = 0U;
  for (index = 0U; index < I3C_MAX_TX_SEGMENT; index++)
  {
    msg->Tx[index].pBuffer = NULL;
    msg->Tx[index].Size    = 0U;
    msg->Tx[index].Index   = 0U;
  }
}

static void I3C_AddTxSegment(I3C_MessageTypeDef *msg, const uint8_t *pBuffer, uint16_t size)
{
  if ((size == 0U) || (msg->TxSegCount >= I3C_MAX_TX_SEGMENT))
  {
    return;
  }
  msg->Tx[msg->TxSegCount].pBuffer = pBuffer;
  msg->Tx[msg->TxSegCount].Size    = size;
  msg->Tx[msg->TxSegCount].Index   = 0U;
  msg->TxSegCount++;
}

static uint16_t I3C_TxRemaining(const I3C_MessageTypeDef *msg)
{
  uint16_t remaining = 0U;
  uint8_t index;

  for (index = 0U; index < msg->TxSegCount; index++)
  {
    remaining = (uint16_t)(remaining + (msg->Tx[index].Size - msg->Tx[index].Index));
  }
  return remaining;
}

static uint16_t I3C_RxRemaining(const I3C_MessageTypeDef *msg)
{
  return (uint16_t)(msg->RxSize - msg->RxIndex);
}

static void I3C_WriteTxByte(I3C_TypeDef *inst, I3C_MessageTypeDef *msg)
{
  uint8_t index;

  for (index = 0U; index < msg->TxSegCount; index++)
  {
    if (msg->Tx[index].Index < msg->Tx[index].Size)
    {
      WRITE_REG(I3C_TDR(inst), (uint32_t)msg->Tx[index].pBuffer[msg->Tx[index].Index]);
      msg->Tx[index].Index++;
      return;
    }
  }
}

static void I3C_ReadRxByte(I3C_TypeDef *inst, I3C_MessageTypeDef *msg)
{
  if (msg->RxIndex < msg->RxSize)
  {
    msg->pRx[msg->RxIndex] = (uint8_t)READ_REG(I3C_RDR(inst));
    msg->RxIndex++;
  }
}

/**
  * @brief  Build a CCC frame.
  *
  * Direct CCC (CCC[7]=1, RM §19.4.2):
  *   message 0: MTYPE=0110 + CCC[7:0] + DCNT=1 + MEND=0, TX = defining byte;
  *   message 1: MTYPE=0011 + ADD + RNW + DCNT + MEND=1, data transfer.
  * Broadcast CCC (CCC[7]=0):
  *   single message: MTYPE=0110 + CCC + DCNT=(defining byte ? 1 : 0) + data
  *   length + MEND=1.
  *   Broadcast read has no real use case (the GET* commands are direct CCCs),
  *   so it returns NOT_ALLOWED.
  */
static HAL_StatusTypeDef I3C_BuildCCCFrame(I3C_HandleTypeDef *hi3c, const I3C_CCCTypeDef *pCCC,
                                           uint32_t direction)
{
  I3C_FrameTypeDef *frame = &hi3c->Frame;
  uint32_t dataSize = pCCC->CCCBuf.Size;
  uint32_t hasDefiningByte;
  uint32_t cccWord;

  I3C_MessageInit(&frame->Msg[0]);
  I3C_MessageInit(&frame->Msg[1]);
  frame->Count = 1U;
  frame->Index = 0U;

  if (!IS_I3C_DIRECTION(pCCC->Direction) || !IS_I3C_DIRECTION(direction))
  {
    return HAL_ERROR;
  }
  /* The descriptor direction must match the call: this rejects misuse such as "read with TransmitCCC" */
  if (pCCC->Direction != direction)
  {
    return HAL_ERROR;
  }
  if ((dataSize > 0xFFFFU) ||
      ((dataSize > 0U) && (pCCC->CCCBuf.pBuffer == NULL)))
  {
    return HAL_ERROR;
  }

  hasDefiningByte = (pCCC->DefiningByteEnable != DISABLE) ? 1U : 0U;
  hi3c->DefiningByte = pCCC->DefiningByte;
  cccWord = ((uint32_t)pCCC->CCC & 0xFFU) << I3C_CTLR_CCC_Pos;

  if ((pCCC->CCC & 0x80U) != 0U)
  {
    /* ---- direct CCC: the defining byte is optional ----
     * GETPID/GETBCR/GETDCR/GETSTATUS have none; SETDASA/SETNEWDA and friends do. */
    if (!IS_I3C_DYNAMIC_ADDRESS(pCCC->TargetAddr))
    {
      return HAL_ERROR;
    }

    frame->Msg[0].Ctrl = cccWord | HAL_I3C_CONTROLLER_MTYPE_CCC | hasDefiningByte;
    if (hasDefiningByte != 0U)
    {
      I3C_AddTxSegment(&frame->Msg[0], &hi3c->DefiningByte, 1U);
    }

    frame->Msg[1].Ctrl = HAL_I3C_CONTROLLER_MTYPE_DIRECT |
                         (((uint32_t)pCCC->TargetAddr << I3C_CTLR_ADD_Pos) & I3C_CTLR_ADD) |
                         (direction & I3C_CTLR_RNW) |
                         ((uint32_t)dataSize & I3C_CTLR_DCNT) |
                         HAL_I3C_GENERATE_STOP;

    if (direction == HAL_I3C_DIRECTION_WRITE)
    {
      if (dataSize > 0U)
      {
        I3C_AddTxSegment(&frame->Msg[1], pCCC->CCCBuf.pBuffer, (uint16_t)dataSize);
      }
    }
    else
    {
      if (dataSize == 0U)
      {
        return HAL_ERROR;
      }
      frame->Msg[1].pRx    = pCCC->CCCBuf.pBuffer;
      frame->Msg[1].RxSize = (uint16_t)dataSize;
    }

    frame->Count = 2U;
    return HAL_OK;
  }

  /* ---- broadcast CCC: write only ---- */
  if (direction != HAL_I3C_DIRECTION_WRITE)
  {
    return HAL_ERROR;
  }
  if (I3C_IsBroadcastCCCAllowed(pCCC->CCC) != HAL_OK)
  {
    return HAL_ERROR;
  }
  if ((hasDefiningByte + dataSize) > 0xFFFFU)
  {
    return HAL_ERROR;
  }

  frame->Msg[0].Ctrl = cccWord | HAL_I3C_CONTROLLER_MTYPE_CCC |
                       ((hasDefiningByte + dataSize) & I3C_CTLR_DCNT) |
                       HAL_I3C_GENERATE_STOP;
  if (hasDefiningByte != 0U)
  {
    I3C_AddTxSegment(&frame->Msg[0], &hi3c->DefiningByte, 1U);
  }
  if (dataSize > 0U)
  {
    I3C_AddTxSegment(&frame->Msg[0], pCCC->CCCBuf.pBuffer, (uint16_t)dataSize);
  }
  frame->Count = 1U;
  return HAL_OK;
}

/**
  * @brief  Build a private transfer frame (write / read / write-then-read).
  */
static HAL_StatusTypeDef I3C_BuildPrivateFrame(I3C_HandleTypeDef *hi3c,
                                               const I3C_PrivateTypeDef *pDesc)
{
  I3C_FrameTypeDef *frame = &hi3c->Frame;
  uint32_t txSize = pDesc->TxBuf.Size;
  uint32_t rxSize = pDesc->RxBuf.Size;
  uint32_t direction = pDesc->Direction;

  I3C_MessageInit(&frame->Msg[0]);
  I3C_MessageInit(&frame->Msg[1]);
  frame->Count = 0U;
  frame->Index = 0U;

  if (!IS_I3C_DIRECTION(direction) || !IS_I3C_DYNAMIC_ADDRESS(pDesc->TargetAddr))
  {
    return HAL_ERROR;
  }
  if ((txSize > 0xFFFFU) || (rxSize > 0xFFFFU))
  {
    return HAL_ERROR;
  }
  if (((txSize > 0U) && (pDesc->TxBuf.pBuffer == NULL)) ||
      ((rxSize > 0U) && (pDesc->RxBuf.pBuffer == NULL)))
  {
    return HAL_ERROR;
  }

  if ((direction == HAL_I3C_DIRECTION_WRITE) || (direction == HAL_I3C_DIRECTION_BOTH))
  {
    if (txSize == 0U)
    {
      return HAL_ERROR;
    }
    frame->Msg[frame->Count].Ctrl =
        HAL_I3C_CONTROLLER_MTYPE_PRIVATE |
        (((uint32_t)pDesc->TargetAddr << I3C_CTLR_ADD_Pos) & I3C_CTLR_ADD) |
        ((uint32_t)txSize & I3C_CTLR_DCNT) |
        ((direction == HAL_I3C_DIRECTION_BOTH) ? HAL_I3C_GENERATE_RESTART
                                               : HAL_I3C_GENERATE_STOP);
    I3C_AddTxSegment(&frame->Msg[frame->Count], pDesc->TxBuf.pBuffer, (uint16_t)txSize);
    frame->Count++;
  }

  if ((direction == HAL_I3C_DIRECTION_READ) || (direction == HAL_I3C_DIRECTION_BOTH))
  {
    if (rxSize == 0U)
    {
      return HAL_ERROR;
    }
    frame->Msg[frame->Count].Ctrl =
        HAL_I3C_CONTROLLER_MTYPE_PRIVATE |
        (((uint32_t)pDesc->TargetAddr << I3C_CTLR_ADD_Pos) & I3C_CTLR_ADD) |
        I3C_CTLR_RNW |
        ((uint32_t)rxSize & I3C_CTLR_DCNT) |
        HAL_I3C_GENERATE_STOP;
    frame->Msg[frame->Count].pRx    = pDesc->RxBuf.pBuffer;
    frame->Msg[frame->Count].RxSize = (uint16_t)rxSize;
    frame->Count++;
  }

  return (frame->Count > 0U) ? HAL_OK : HAL_ERROR;
}

/**
  * @brief  Build a "write then read" frame (repeated START, register read).
  */
static HAL_StatusTypeDef I3C_BuildTransmitThenReceive(I3C_HandleTypeDef *hi3c, uint8_t targetAddr,
                                                      const uint8_t *pTx, uint16_t txSize,
                                                      uint8_t *pRx, uint16_t rxSize)
{
  I3C_PrivateTypeDef desc;

  desc.TargetAddr = targetAddr;
  desc.Direction  = HAL_I3C_DIRECTION_BOTH;
  desc.TxBuf.pBuffer = (uint8_t *)pTx;
  desc.TxBuf.Size    = txSize;
  desc.RxBuf.pBuffer = pRx;
  desc.RxBuf.Size    = rxSize;

  return I3C_BuildPrivateFrame(hi3c, &desc);
}

/**
  * @brief  Build a legacy I2C single-message frame (RM §19.4.1 `CTLR`).
  *
  * @note   Two hard constraints:
  *         - with `MTYPE=0100b` `MEND` must be 1 -> there is no
  *           write-then-read/repeated START for legacy I2C; a frame holds a
  *           single message terminated by STOP;
  *         - `CFGR.NOARBH` must be 1, otherwise the 0x7E arbitration header is
  *           sent after START and an ordinary I2C device will not respond
  *           (RM §19.4.3). The caller sets NOARBH temporarily and restores it.
  */
static HAL_StatusTypeDef I3C_BuildLegacyFrame(I3C_HandleTypeDef *hi3c, uint8_t devAddress,
                                              const uint8_t *pTx, uint8_t *pRx,
                                              uint16_t size, uint32_t direction)
{
  I3C_FrameTypeDef *frame = &hi3c->Frame;

  I3C_MessageInit(&frame->Msg[0]);
  I3C_MessageInit(&frame->Msg[1]);
  frame->Count = 0U;
  frame->Index = 0U;

  if ((size == 0U) || !IS_I3C_DYNAMIC_ADDRESS(devAddress) ||
      ((direction != HAL_I3C_DIRECTION_WRITE) && (direction != HAL_I3C_DIRECTION_READ)))
  {
    return HAL_ERROR;
  }
  if (((direction == HAL_I3C_DIRECTION_WRITE) && (pTx == NULL)) ||
      ((direction == HAL_I3C_DIRECTION_READ) && (pRx == NULL)))
  {
    return HAL_ERROR;
  }

  frame->Msg[0].Ctrl = HAL_I3C_CONTROLLER_MTYPE_LEGACY_I2C |
                       (((uint32_t)devAddress << I3C_CTLR_ADD_Pos) & I3C_CTLR_ADD) |
                       ((uint32_t)size & I3C_CTLR_DCNT) |
                       ((direction == HAL_I3C_DIRECTION_READ) ? I3C_CTLR_RNW : 0U) |
                       HAL_I3C_GENERATE_STOP;

  if (direction == HAL_I3C_DIRECTION_WRITE)
  {
    I3C_AddTxSegment(&frame->Msg[0], pTx, size);
  }
  else
  {
    frame->Msg[0].pRx    = pRx;
    frame->Msg[0].RxSize = size;
  }

  frame->Count = 1U;
  return HAL_OK;
}

/**
  * @brief  Build a frame from the `option` bit field and set `CFGR.NOARBH`.
  *
  * @note   The `option` bit layout is defined in `ch32v407_hal_i3c.h`:
  *         - `MTYPE` accepts only 0010 (private I3C) and 0100 (legacy I2C);
  *         - `MEND` must be 1 (the single-message path does not support a
  *           repeated START; write-then-read uses its own API);
  *         - bit2 controls whether the 0x7E arbitration header is sent (it must
  *           be 1 for legacy I2C to an ordinary device);
  *         - private/legacy I2C have no defining byte, so bit0 must be 0.
  *         The previous `NOARBH` value is saved in the handle and restored by
  *         `I3C_RestoreArbHeader()` when the transfer ends.
  */
static HAL_StatusTypeDef I3C_BuildFrameForOption(I3C_HandleTypeDef *hi3c,
                                                 const I3C_PrivateTypeDef *pDesc,
                                                 uint32_t option, uint32_t direction)
{
  uint32_t mtype = option & I3C_OPERATION_TYPE_MASK;
  HAL_StatusTypeDef status;

  if (pDesc == NULL)
  {
    return HAL_ERROR;
  }
  if ((option & I3C_RESTART_STOP_MASK) == 0U)
  {
    return HAL_ERROR;   /* the single-message path must end with STOP; use TransmitThenReceive for a repeated START */
  }
  if ((option & I3C_DEFINE_BYTE_MASK) != 0U)
  {
    return HAL_ERROR;   /* private/legacy I2C have no defining byte */
  }
  if (pDesc->Direction != direction)
  {
    return HAL_ERROR;
  }

  if (mtype == HAL_I3C_CONTROLLER_MTYPE_PRIVATE)
  {
    status = I3C_BuildPrivateFrame(hi3c, pDesc);
  }
  else if (mtype == HAL_I3C_CONTROLLER_MTYPE_LEGACY_I2C)
  {
    if ((pDesc->TargetAddr > 0x7FU) ||
        ((direction == HAL_I3C_DIRECTION_WRITE) && (pDesc->TxBuf.Size == 0U)) ||
        ((direction == HAL_I3C_DIRECTION_READ) && (pDesc->RxBuf.Size == 0U)))
    {
      return HAL_ERROR;
    }

    status = I3C_BuildLegacyFrame(hi3c, pDesc->TargetAddr,
                                  pDesc->TxBuf.pBuffer, pDesc->RxBuf.pBuffer,
                                  (direction == HAL_I3C_DIRECTION_WRITE) ?
                                      pDesc->TxBuf.Size : pDesc->RxBuf.Size,
                                  direction);
  }
  else
  {
    return HAL_ERROR;
  }

  if (status == HAL_OK)
  {
    hi3c->ArbHeaderSaved = READ_BIT(hi3c->Instance->CFGR, I3C_CFGR_NOARBH);
    if ((option & I3C_ARBITRATION_HEADER_MASK) != 0U)
    {
      SET_BIT(hi3c->Instance->CFGR, I3C_CFGR_NOARBH);
    }
    else
    {
      CLEAR_BIT(hi3c->Instance->CFGR, I3C_CFGR_NOARBH);
    }
    hi3c->ArbHeaderActive = 1U;
  }

  return status;
}

/**
  * @brief  Restore `CFGR.NOARBH` (only the value changed by `option`).
  */
static void I3C_RestoreArbHeader(I3C_HandleTypeDef *hi3c)
{
  if (hi3c->ArbHeaderActive != 0U)
  {
    if (hi3c->ArbHeaderSaved == 0U)
    {
      CLEAR_BIT(hi3c->Instance->CFGR, I3C_CFGR_NOARBH);
    }
    else
    {
      SET_BIT(hi3c->Instance->CFGR, I3C_CFGR_NOARBH);
    }
    hi3c->ArbHeaderActive = 0U;
  }
}

/**
  * @brief  Execute `hi3c->Frame` in polling mode (RM §19.3.2).
  *
  * Key points:
  *   - TX is written only when `EVR.TXFNFF=1` (TX-FIFO not full);
  *   - RX is read only when `EVR.RXFNEF=1` (RX-FIFO not empty);
  *   - multi-message frames: write the next control word only after the current
  *     message has been fully queued and `EVR.CFNFF=1`, which avoids a C-FIFO
  *     underrun (RM §19.3.4.1);
  *   - on error clear `CERRF`, and after FCF clear `CFCF` (RM §19.4.13).
  */
static HAL_StatusTypeDef I3C_PerformFrame(I3C_HandleTypeDef *hi3c, HAL_I3C_StateTypeDef state,
                                          uint32_t timeout)
{
  I3C_TypeDef *inst = hi3c->Instance;
  I3C_FrameTypeDef *frame = &hi3c->Frame;
  I3C_MessageTypeDef *msg;
  uint32_t tickstart;
  uint32_t evr;
  HAL_StatusTypeDef status = HAL_OK;

  hi3c->State = state;
  hi3c->ErrorCode = HAL_I3C_ERROR_NONE;

  /* Clear leftovers from the previous frame */
  WRITE_REG(inst->CEVR, I3C_CEVR_CFCF | I3C_CEVR_CERRF);

  if ((READ_REG(inst->EVR) & I3C_EVR_CFEF) == 0U)
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
    hi3c->State = HAL_I3C_STATE_READY;
    return HAL_BUSY;
  }

  tickstart = HAL_GetTick();
  frame->Index = 0U;
  msg = &frame->Msg[0];

  /* Writing the first control word starts the frame (RM §19.3.2, no trigger) */
  WRITE_REG(inst->CTLR, msg->Ctrl);

  for (;;)
  {
    /* --- TX: fill while the TX-FIFO is not full --- */
    while ((I3C_TxRemaining(msg) > 0U) &&
           ((READ_REG(inst->EVR) & I3C_EVR_TXFNFF) != 0U))
    {
      I3C_WriteTxByte(inst, msg);
    }

    /* --- RX: drain while the RX-FIFO is not empty --- */
    while ((I3C_RxRemaining(msg) > 0U) &&
           ((READ_REG(inst->EVR) & I3C_EVR_RXFNEF) != 0U))
    {
      I3C_ReadRxByte(inst, msg);
    }

    /* --- multi-message frame: current message done and C-FIFO has room, write the next control word --- */
    if (((uint32_t)frame->Index + 1U < (uint32_t)frame->Count) &&
        (I3C_TxRemaining(msg) == 0U) &&
        ((READ_REG(inst->EVR) & I3C_EVR_CFNFF) != 0U))
    {
      frame->Index++;
      msg = &frame->Msg[frame->Index];
      WRITE_REG(inst->CTLR, msg->Ctrl);
    }

    evr = READ_REG(inst->EVR);

    if ((evr & I3C_EVR_ERRF) != 0U)
    {
      hi3c->ErrorCode = I3C_GetErrorSources(inst);
      WRITE_REG(inst->CEVR, I3C_CEVR_CERRF);
      I3C_FlushFifos(inst);
      status = HAL_ERROR;
      break;
    }

    if ((evr & I3C_EVR_FCF) != 0U)
    {
      /* Drain the remaining RX-FIFO bytes before the frame completes */
      while ((I3C_RxRemaining(msg) > 0U) &&
             ((READ_REG(inst->EVR) & I3C_EVR_RXFNEF) != 0U))
      {
        I3C_ReadRxByte(inst, msg);
      }
      WRITE_REG(inst->CEVR, I3C_CEVR_CFCF);

      /* Target ended the read early (RM §19.3.4.3): fewer bytes than requested */
      if ((READ_REG(inst->EVR) & I3C_EVR_RXTGTENDF) != 0U)
      {
        WRITE_REG(inst->CEVR, I3C_CEVR_CRXTGTENDF);
        if (I3C_RxRemaining(msg) > 0U)
        {
          hi3c->ErrorCode |= HAL_I3C_ERROR_SIZE;
          status = HAL_ERROR;
        }
      }

      if (frame->Index + 1U != frame->Count)
      {
        /* FCF before all control words were sent: the frame is incomplete */
        hi3c->ErrorCode |= HAL_I3C_ERROR_SIZE;
        I3C_FlushFifos(inst);
        status = HAL_ERROR;
      }
      break;
    }

    if (timeout != HAL_MAX_DELAY)
    {
      if ((timeout == 0U) || ((HAL_GetTick() - tickstart) > timeout))
      {
        hi3c->ErrorCode = HAL_I3C_ERROR_TIMEOUT;
        I3C_FlushFifos(inst);
        status = HAL_TIMEOUT;
        break;
      }
    }
  }

  hi3c->State = HAL_I3C_STATE_READY;
  return status;
}

/**
  * @brief  Pre-transfer checks: mode, state, FIFO cleanliness.
  */
static HAL_StatusTypeDef I3C_CheckReady(const I3C_HandleTypeDef *hi3c)
{
  if (hi3c->Mode != HAL_I3C_MODE_CONTROLLER)
  {
    return HAL_ERROR;
  }
  if (hi3c->State != HAL_I3C_STATE_READY)
  {
    return HAL_BUSY;
  }
  if (((READ_REG(hi3c->Instance->EVR) & I3C_EVR_CFEF) == 0U) ||
      ((READ_REG(hi3c->Instance->EVR) & I3C_EVR_TXFEF) == 0U))
  {
    return HAL_BUSY;
  }
  return HAL_OK;
}

/* ---- polling API ---- */

HAL_StatusTypeDef HAL_I3C_Ctrl_TransmitCCC(I3C_HandleTypeDef *hi3c, const I3C_CCCTypeDef *pCCC,
                                           uint32_t timeout)
{
  HAL_StatusTypeDef status;

  if ((hi3c == NULL) || (pCCC == NULL))
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);
  status = I3C_CheckReady(hi3c);
  if (status == HAL_ERROR)
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
  }
  else if (status == HAL_OK)
  {
    status = I3C_BuildCCCFrame(hi3c, pCCC, HAL_I3C_DIRECTION_WRITE);
    if (status == HAL_OK)
    {
      status = I3C_PerformFrame(hi3c, HAL_I3C_STATE_BUSY_TX, timeout);
    }
    else
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
    }
  }
  __HAL_UNLOCK(hi3c);
  return status;
}

HAL_StatusTypeDef HAL_I3C_Ctrl_ReceiveCCC(I3C_HandleTypeDef *hi3c, const I3C_CCCTypeDef *pCCC,
                                          uint32_t timeout)
{
  HAL_StatusTypeDef status;

  if ((hi3c == NULL) || (pCCC == NULL))
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);
  status = I3C_CheckReady(hi3c);
  if (status == HAL_ERROR)
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
  }
  else if (status == HAL_OK)
  {
    status = I3C_BuildCCCFrame(hi3c, pCCC, HAL_I3C_DIRECTION_READ);
    if (status == HAL_OK)
    {
      status = I3C_PerformFrame(hi3c, HAL_I3C_STATE_BUSY_RX, timeout);
    }
    else
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
    }
  }
  __HAL_UNLOCK(hi3c);
  return status;
}

HAL_StatusTypeDef HAL_I3C_Ctrl_Transmit(I3C_HandleTypeDef *hi3c, const I3C_PrivateTypeDef *pDesc,
                                        uint32_t option, uint32_t timeout)
{
  HAL_StatusTypeDef status;

  if ((hi3c == NULL) || (pDesc == NULL))
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);
  status = I3C_CheckReady(hi3c);
  if (status == HAL_ERROR)
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
  }
  else if (status == HAL_OK)
  {
    status = I3C_BuildFrameForOption(hi3c, pDesc, option, HAL_I3C_DIRECTION_WRITE);
    if (status == HAL_OK)
    {
      status = I3C_PerformFrame(hi3c, HAL_I3C_STATE_BUSY_TX, timeout);
    }
    else
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
    }
    I3C_RestoreArbHeader(hi3c);
  }
  __HAL_UNLOCK(hi3c);
  return status;
}

HAL_StatusTypeDef HAL_I3C_Ctrl_Receive(I3C_HandleTypeDef *hi3c, const I3C_PrivateTypeDef *pDesc,
                                       uint32_t option, uint32_t timeout)
{
  HAL_StatusTypeDef status;

  if ((hi3c == NULL) || (pDesc == NULL))
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);
  status = I3C_CheckReady(hi3c);
  if (status == HAL_ERROR)
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
  }
  else if (status == HAL_OK)
  {
    status = I3C_BuildFrameForOption(hi3c, pDesc, option, HAL_I3C_DIRECTION_READ);
    if (status == HAL_OK)
    {
      status = I3C_PerformFrame(hi3c, HAL_I3C_STATE_BUSY_RX, timeout);
    }
    else
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
    }
    I3C_RestoreArbHeader(hi3c);
  }
  __HAL_UNLOCK(hi3c);
  return status;
}

HAL_StatusTypeDef HAL_I3C_Ctrl_TransmitThenReceive(I3C_HandleTypeDef *hi3c, uint8_t targetAddr,
                                                   const uint8_t *pTx, uint16_t txSize,
                                                   uint8_t *pRx, uint16_t rxSize,
                                                   uint32_t timeout)
{
  HAL_StatusTypeDef status;

  if ((hi3c == NULL) || (pTx == NULL) || (pRx == NULL))
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);
  status = I3C_CheckReady(hi3c);
  if (status == HAL_ERROR)
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
  }
  else if (status == HAL_OK)
  {
    status = I3C_BuildTransmitThenReceive(hi3c, targetAddr, pTx, txSize, pRx, rxSize);
    if (status == HAL_OK)
    {
      status = I3C_PerformFrame(hi3c, HAL_I3C_STATE_BUSY_TX_RX, timeout);
    }
    else
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
    }
  }
  __HAL_UNLOCK(hi3c);
  return status;
}

/* ==========================================================================
 * 6. Interrupt path
 * ========================================================================== */

/**
  * @brief  Start a frame and enable the interrupts it needs (the EV/ER NVIC lines
  *         are enabled by MspInit).
  * @note   Write the control word first and only then enable the interrupt:
  *         otherwise a CFNFF raised the moment IE is set can enter the ISR
  *         before the control word has been written.
  */
static HAL_StatusTypeDef I3C_StartTransferIT(I3C_HandleTypeDef *hi3c, HAL_I3C_StateTypeDef state)
{
  if ((hi3c->Frame.Count == 0U) || (hi3c->Frame.Count > I3C_MAX_MESSAGES))
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_SIZE;
    return HAL_ERROR;
  }

  hi3c->State = state;
  hi3c->ErrorCode = HAL_I3C_ERROR_NONE;
  hi3c->Frame.Index = 0U;

  WRITE_REG(hi3c->Instance->CEVR, I3C_CEVR_CFCF | I3C_CEVR_CERRF);
  WRITE_REG(hi3c->Instance->CTLR, hi3c->Frame.Msg[0].Ctrl);
  __HAL_I3C_ENABLE_IT(hi3c, HAL_I3C_IT_XFER);

  return HAL_OK;
}

HAL_StatusTypeDef HAL_I3C_Ctrl_TransmitCCC_IT(I3C_HandleTypeDef *hi3c, const I3C_CCCTypeDef *pCCC)
{
  HAL_StatusTypeDef status;

  if ((hi3c == NULL) || (pCCC == NULL))
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);
  status = I3C_CheckReady(hi3c);
  if (status == HAL_ERROR)
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
  }
  else if (status == HAL_OK)
  {
    status = I3C_BuildCCCFrame(hi3c, pCCC, HAL_I3C_DIRECTION_WRITE);
    if (status == HAL_OK)
    {
      hi3c->pCCC = pCCC;
      hi3c->pPrivate = NULL;
      status = I3C_StartTransferIT(hi3c, HAL_I3C_STATE_BUSY_TX);
    }
    else
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
    }
  }
  __HAL_UNLOCK(hi3c);
  return status;
}

HAL_StatusTypeDef HAL_I3C_Ctrl_ReceiveCCC_IT(I3C_HandleTypeDef *hi3c, const I3C_CCCTypeDef *pCCC)
{
  HAL_StatusTypeDef status;

  if ((hi3c == NULL) || (pCCC == NULL))
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);
  status = I3C_CheckReady(hi3c);
  if (status == HAL_ERROR)
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
  }
  else if (status == HAL_OK)
  {
    status = I3C_BuildCCCFrame(hi3c, pCCC, HAL_I3C_DIRECTION_READ);
    if (status == HAL_OK)
    {
      hi3c->pCCC = pCCC;
      hi3c->pPrivate = NULL;
      status = I3C_StartTransferIT(hi3c, HAL_I3C_STATE_BUSY_RX);
    }
    else
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
    }
  }
  __HAL_UNLOCK(hi3c);
  return status;
}

HAL_StatusTypeDef HAL_I3C_Ctrl_Transmit_IT(I3C_HandleTypeDef *hi3c, const I3C_PrivateTypeDef *pDesc,
                                           uint32_t option)
{
  HAL_StatusTypeDef status;

  if ((hi3c == NULL) || (pDesc == NULL))
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);
  status = I3C_CheckReady(hi3c);
  if (status == HAL_ERROR)
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
  }
  else if (status == HAL_OK)
  {
    status = I3C_BuildFrameForOption(hi3c, pDesc, option, HAL_I3C_DIRECTION_WRITE);
    if (status == HAL_OK)
    {
      hi3c->pPrivate = pDesc;
      hi3c->pCCC = NULL;
      status = I3C_StartTransferIT(hi3c, HAL_I3C_STATE_BUSY_TX);
    }
    else
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
    }
    if (status != HAL_OK)
    {
      I3C_RestoreArbHeader(hi3c);
    }
  }
  __HAL_UNLOCK(hi3c);
  return status;
}

HAL_StatusTypeDef HAL_I3C_Ctrl_Receive_IT(I3C_HandleTypeDef *hi3c, const I3C_PrivateTypeDef *pDesc,
                                          uint32_t option)
{
  HAL_StatusTypeDef status;

  if ((hi3c == NULL) || (pDesc == NULL))
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);
  status = I3C_CheckReady(hi3c);
  if (status == HAL_ERROR)
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
  }
  else if (status == HAL_OK)
  {
    status = I3C_BuildFrameForOption(hi3c, pDesc, option, HAL_I3C_DIRECTION_READ);
    if (status == HAL_OK)
    {
      hi3c->pPrivate = pDesc;
      hi3c->pCCC = NULL;
      status = I3C_StartTransferIT(hi3c, HAL_I3C_STATE_BUSY_RX);
    }
    else
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
    }
    if (status != HAL_OK)
    {
      I3C_RestoreArbHeader(hi3c);
    }
  }
  __HAL_UNLOCK(hi3c);
  return status;
}

HAL_StatusTypeDef HAL_I3C_Ctrl_TransmitThenReceive_IT(I3C_HandleTypeDef *hi3c, uint8_t targetAddr,
                                                      const uint8_t *pTx, uint16_t txSize,
                                                      uint8_t *pRx, uint16_t rxSize)
{
  HAL_StatusTypeDef status;

  if ((hi3c == NULL) || (pTx == NULL) || (pRx == NULL))
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);
  status = I3C_CheckReady(hi3c);
  if (status == HAL_ERROR)
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
  }
  else if (status == HAL_OK)
  {
    status = I3C_BuildTransmitThenReceive(hi3c, targetAddr, pTx, txSize, pRx, rxSize);
    if (status == HAL_OK)
    {
      hi3c->pPrivate = NULL;
      hi3c->pCCC = NULL;
      status = I3C_StartTransferIT(hi3c, HAL_I3C_STATE_BUSY_TX_RX);
    }
    else
    {
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_PARAM;
    }
  }
  __HAL_UNLOCK(hi3c);
  return status;
}

/**
  * @brief  Transfer complete: disable the transfer interrupts, return to READY and
  *         invoke the status callbacks.
  */
static void I3C_TransferComplete(I3C_HandleTypeDef *hi3c)
{
  HAL_I3C_StateTypeDef state = hi3c->State;

  I3C_RestoreArbHeader(hi3c);
  I3C_RestoreNotifications(hi3c);
  hi3c->State = HAL_I3C_STATE_READY;

  switch (state)
  {
    case HAL_I3C_STATE_BUSY_TX:
      I3C_CallTxCplt(hi3c);
      break;
    case HAL_I3C_STATE_BUSY_RX:
      I3C_CallRxCplt(hi3c);
      break;
    case HAL_I3C_STATE_BUSY_TX_RX:
      I3C_CallMultipleCplt(hi3c);
      break;
    case HAL_I3C_STATE_BUSY_DAA:
      I3C_CallDAACplt(hi3c);
      break;
    default:
      break;
  }
}

/**
  * @brief  Error teardown of the interrupt path.
  */
static void I3C_TransferError(I3C_HandleTypeDef *hi3c, uint32_t error)
{
  I3C_RestoreArbHeader(hi3c);
  I3C_RestoreNotifications(hi3c);
  WRITE_REG(hi3c->Instance->CEVR, I3C_CEVR_CERRF);
  I3C_FlushFifos(hi3c->Instance);

  if (error != 0U)
  {
    hi3c->ErrorCode |= error;
  }
  else if (hi3c->ErrorCode == HAL_I3C_ERROR_NONE)
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_PERR;
  }

  /* Back to READY: see difference 5 in the file header */
  hi3c->State = HAL_I3C_STATE_READY;
  I3C_CallError(hi3c);
}

/**
  * @brief  Transfer state machine for the EV interrupt.
  */
static void I3C_FrameISR(I3C_HandleTypeDef *hi3c)
{
  I3C_TypeDef *inst = hi3c->Instance;
  I3C_FrameTypeDef *frame = &hi3c->Frame;
  I3C_MessageTypeDef *msg = &frame->Msg[frame->Index];
  uint32_t evr;

  while ((I3C_TxRemaining(msg) > 0U) && ((READ_REG(inst->EVR) & I3C_EVR_TXFNFF) != 0U))
  {
    I3C_WriteTxByte(inst, msg);
  }

  while ((I3C_RxRemaining(msg) > 0U) && ((READ_REG(inst->EVR) & I3C_EVR_RXFNEF) != 0U))
  {
    I3C_ReadRxByte(inst, msg);
  }

  if (((uint32_t)frame->Index + 1U < (uint32_t)frame->Count) &&
      (I3C_TxRemaining(msg) == 0U) &&
      ((READ_REG(inst->EVR) & I3C_EVR_CFNFF) != 0U))
  {
    frame->Index++;
    msg = &frame->Msg[frame->Index];
    WRITE_REG(inst->CTLR, msg->Ctrl);
  }

  evr = READ_REG(inst->EVR);

  if ((evr & I3C_EVR_FCF) != 0U)
  {
    uint8_t shortRead = 0U;

    while ((I3C_RxRemaining(msg) > 0U) && ((READ_REG(inst->EVR) & I3C_EVR_RXFNEF) != 0U))
    {
      I3C_ReadRxByte(inst, msg);
    }
    WRITE_REG(inst->CEVR, I3C_CEVR_CFCF);

    if ((READ_REG(inst->EVR) & I3C_EVR_RXTGTENDF) != 0U)
    {
      WRITE_REG(inst->CEVR, I3C_CEVR_CRXTGTENDF);
      shortRead = (I3C_RxRemaining(msg) > 0U) ? 1U : 0U;
    }

    if (frame->Index + 1U == frame->Count)
    {
      if (shortRead != 0U)
      {
        I3C_TransferError(hi3c, HAL_I3C_ERROR_SIZE);
      }
      else
      {
        I3C_TransferComplete(hi3c);
      }
    }
    else
    {
      /* FCF before the frame finished: finish as a protocol error */
      I3C_TransferError(hi3c, HAL_I3C_ERROR_SIZE);
    }
  }
  else if ((evr & I3C_EVR_ERRF) != 0U)
  {
    hi3c->ErrorCode = I3C_GetErrorSources(inst);
    I3C_TransferError(hi3c, hi3c->ErrorCode);
  }
  else
  {
    /* Keep waiting for the next event */
  }
}

/**
  * @brief  ENTDAA interrupt state machine (RM §19.3.3.2).
  *
  * The 8 bytes of PID/BCR/DCR from each target are collected from the RX-FIFO;
  * once 8 bytes are in, the assigned address is written to the TX-FIFO.
  * `DAARxCount` keeps the progress across interrupts (waiting for RXFNEF inside
  * the ISR is not allowed).
  */
static void I3C_DAASR(I3C_HandleTypeDef *hi3c)
{
  I3C_TypeDef *inst = hi3c->Instance;
  uint32_t evr = READ_REG(inst->EVR);

  if ((evr & I3C_EVR_ERRF) != 0U)
  {
    hi3c->ErrorCode = I3C_GetErrorSources(inst);
    I3C_TransferError(hi3c, hi3c->ErrorCode);
    return;
  }

  if ((evr & I3C_EVR_TXFNFF) != 0U)
  {
    while ((hi3c->DAARxCount < I3C_DAA_PAYLOAD_BYTES) &&
           ((READ_REG(inst->EVR) & I3C_EVR_RXFNEF) != 0U))
    {
      hi3c->DAACurrentPayload |=
          ((uint64_t)((uint8_t)READ_REG(I3C_RDR(inst)))) << (8U * hi3c->DAARxCount);
      hi3c->DAARxCount++;
    }

    if (hi3c->DAARxCount == I3C_DAA_PAYLOAD_BYTES)
    {
      uint8_t address = hi3c->DAANextAddr;

      if (hi3c->DAACount < hi3c->DAAMaxTargets)
      {
        hi3c->pDAAPayload[hi3c->DAACount] = hi3c->DAACurrentPayload;
        hi3c->DAACount++;
      }
      else
      {
        /* Array too small: an address byte must still be sent or the bus stalls; use 0x7F as a placeholder and record SIZE */
        hi3c->ErrorCode |= HAL_I3C_ERROR_SIZE;
        address = I3C_DAA_MAX_DYNAMIC_ADDR;
      }

      WRITE_REG(I3C_TDR(inst), (uint32_t)address);

      if (hi3c->DAANextAddr < I3C_DAA_MAX_DYNAMIC_ADDR)
      {
        hi3c->DAANextAddr++;
      }
      hi3c->DAACurrentPayload = 0U;
      hi3c->DAARxCount = 0U;
    }
  }

  if ((evr & I3C_EVR_FCF) != 0U)
  {
    WRITE_REG(inst->CEVR, I3C_CEVR_CFCF);

    if (hi3c->DAAPhase == 0U)
    {
      /* RSTDAA done -> send ENTDAA immediately */
      hi3c->DAAPhase = 1U;
      hi3c->DAACurrentPayload = 0U;
      hi3c->DAARxCount = 0U;
      WRITE_REG(inst->CTLR, (((uint32_t)HAL_I3C_CCC_ENTDAA) << I3C_CTLR_CCC_Pos) |
                            HAL_I3C_CONTROLLER_MTYPE_CCC | HAL_I3C_GENERATE_STOP);
    }
    else
    {
      I3C_TransferComplete(hi3c);
    }
  }
}

/**
  * @brief  Decode an IBI: RMR.RADD / IBIDR / RMR.IBIRDCNT (RM §19.4.6/§19.4.10).
  * @note   On some parts IBIRDCNT reads back as 0x7 after the IBI flag is
  *         cleared, so it is read before clearing and clamped to 0..4.
  */
static void I3C_HandleIBI(I3C_HandleTypeDef *hi3c)
{
  uint32_t rmr = READ_REG(hi3c->Instance->RMR);
  uint32_t ibidr = READ_REG(hi3c->Instance->IBIDR);
  uint8_t targetAddr = (uint8_t)((rmr & I3C_RMR_RADD) >> I3C_RMR_RADD_Pos);
  uint8_t extra = (uint8_t)(rmr & I3C_RMR_IBIRDCNT);
  uint8_t payloadSize;
  uint32_t payload = 0U;
  uint8_t i;

  /* RM §19.4.10: IBIRDCNT is the number of extra bytes after the MDB, so the
   * total is IBIRDCNT + 1; it must be read before clearing the IBI flag, which
   * can make it read back as 0x7. Clamp to 1..4.
   * RM §19.4.6: the newest byte enters at IBIDB3[31:24] and older bytes shift
   * down, so the first byte received sits at IBIDB(4 - total). The callback
   * normalizes this to time order with byte0 in the lowest byte. */
  payloadSize = (uint8_t)((extra >= HAL_I3C_IBI_MAX_PAYLOAD) ? HAL_I3C_IBI_MAX_PAYLOAD
                                                             : (extra + 1U));
  for (i = 0U; i < payloadSize; i++)
  {
    uint32_t shift = (uint32_t)(4U - payloadSize + i) * 8U;
    payload |= (((ibidr >> shift) & 0xFFU) << ((uint32_t)i * 8U));
  }

  WRITE_REG(hi3c->Instance->CEVR, I3C_CEVR_CIBIF);

#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
  if (hi3c->IBICallback != NULL)
  {
    hi3c->IBICallback(hi3c, targetAddr, payload, payloadSize);
  }
#else
  HAL_I3C_IBICallback(hi3c, targetAddr, payload, payloadSize);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
}

/**
  * @brief  Hot join: clear HJF and invoke the callback; the application should
  *         then start ENTDAA (RM §19.3.3.7).
  */
static void I3C_HandleHotJoin(I3C_HandleTypeDef *hi3c)
{
  WRITE_REG(hi3c->Instance->CEVR, I3C_CEVR_CHJF);

#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
  if (hi3c->HotJoinCallback != NULL)
  {
    hi3c->HotJoinCallback(hi3c);
  }
#else
  HAL_I3C_HotJoinCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
}

/**
  * @brief  I3C event interrupt (`I3C_EV_IRQn` = 49).
  * @note   The application must provide `void I3C_EV_IRQHandler(void)` and call
  *         this function from it.
  */
void HAL_I3C_EV_IRQHandler(I3C_HandleTypeDef *hi3c)
{
  uint32_t flags;
  uint32_t sources;
  uint32_t itMasks;

  if (hi3c == NULL)
  {
    return;
  }

  flags   = READ_REG(hi3c->Instance->EVR);
  sources = READ_REG(hi3c->Instance->INTENR);
  itMasks = flags & sources;

  /* Asynchronous event: unrelated to the transfer state */
  if (((itMasks & I3C_EVR_IBIF) != 0U))
  {
    I3C_HandleIBI(hi3c);
  }
  if (((itMasks & I3C_EVR_HJF) != 0U))
  {
    I3C_HandleHotJoin(hi3c);
  }

  /* Target ended the read early: only the counter (STATR.XDCNT) is available and
   * there is no dedicated callback; CRXTGTENDF must be cleared or enabling
   * RXTGTENDIE would keep interrupting. */
  if ((itMasks & I3C_EVR_RXTGTENDF) != 0U)
  {
    WRITE_REG(hi3c->Instance->CEVR, I3C_CEVR_CRXTGTENDF);
  }

  /* ERRF normally arrives on the ER vector; some parts/configurations only show it in EV, so handle it here as well */
  if ((itMasks & I3C_EVR_ERRF) != 0U)
  {
    if ((hi3c->State == HAL_I3C_STATE_BUSY_DAA))
    {
      I3C_DAASR(hi3c);
    }
    else if ((hi3c->State == HAL_I3C_STATE_BUSY_TX) ||
             (hi3c->State == HAL_I3C_STATE_BUSY_RX) ||
             (hi3c->State == HAL_I3C_STATE_BUSY_TX_RX))
    {
      hi3c->ErrorCode = I3C_GetErrorSources(hi3c->Instance);
      I3C_TransferError(hi3c, hi3c->ErrorCode);
    }
    else
    {
      WRITE_REG(hi3c->Instance->CEVR, I3C_CEVR_CERRF);
    }
    return;
  }

  if (hi3c->State == HAL_I3C_STATE_BUSY_DAA)
  {
    I3C_DAASR(hi3c);
  }
  else if ((hi3c->State == HAL_I3C_STATE_BUSY_TX) ||
           (hi3c->State == HAL_I3C_STATE_BUSY_RX) ||
           (hi3c->State == HAL_I3C_STATE_BUSY_TX_RX))
  {
    I3C_FrameISR(hi3c);
  }
  else
  {
    /* CFNFF and friends while idle: leave the flags alone and keep the hardware state */
  }
}

/**
  * @brief  I3C error interrupt (`I3C_ER_IRQn` = 50).
  */
void HAL_I3C_ER_IRQHandler(I3C_HandleTypeDef *hi3c)
{
  if (hi3c == NULL)
  {
    return;
  }

  if ((READ_REG(hi3c->Instance->EVR) & I3C_EVR_ERRF) == 0U)
  {
    return;
  }

  if (hi3c->State == HAL_I3C_STATE_BUSY_DAA)
  {
    I3C_DAASR(hi3c);
  }
  else if ((hi3c->State == HAL_I3C_STATE_BUSY_TX) ||
           (hi3c->State == HAL_I3C_STATE_BUSY_RX) ||
           (hi3c->State == HAL_I3C_STATE_BUSY_TX_RX))
  {
    hi3c->ErrorCode = I3C_GetErrorSources(hi3c->Instance);
    I3C_TransferError(hi3c, hi3c->ErrorCode);
  }
  else
  {
    hi3c->ErrorCode |= I3C_GetErrorSources(hi3c->Instance);
    WRITE_REG(hi3c->Instance->CEVR, I3C_CEVR_CERRF);
    I3C_FlushFifos(hi3c->Instance);
    I3C_CallError(hi3c);
  }
}

/* ==========================================================================
 * 7. Dynamic address assignment
 * ========================================================================== */

uint8_t HAL_I3C_Ctrl_GetDAACount(const I3C_HandleTypeDef *hi3c)
{
  return (hi3c == NULL) ? 0U : hi3c->DAACount;
}

/**
  * @brief  RSTDAA + ENTDAA (polling), RM §19.3.3.2.
  * @param  pPayload       result array (8 bytes per target);
  * @param  maxTargets     array capacity;
  * @param  firstAddr      first dynamic address to assign;
  * @param  dynOption     I3C_RSTDAA_THEN_ENTDAA / I3C_ONLY_ENTDAA；
  * @param  pAssignedCount number of targets actually enumerated (may be NULL);
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_DynAddrAssign(I3C_HandleTypeDef *hi3c,
                                             uint64_t *pPayload,
                                             uint8_t maxTargets,
                                             uint8_t firstAddr,
                                             uint32_t dynOption,
                                             uint8_t *pAssignedCount,
                                             uint32_t timeout)
{
  I3C_TypeDef *inst;
  uint32_t tickstart;
  uint32_t evr;
  HAL_StatusTypeDef status = HAL_OK;

  if ((hi3c == NULL) || (pPayload == NULL) || (maxTargets == 0U) ||
      !IS_I3C_DYNAMIC_ADDRESS(firstAddr) || !IS_I3C_ENTDAA_OPTION(dynOption))
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);

  status = I3C_CheckReady(hi3c);
  if (status != HAL_OK)
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
    __HAL_UNLOCK(hi3c);
    return status;
  }

  inst = hi3c->Instance;
  hi3c->pDAAPayload     = pPayload;
  hi3c->DAAMaxTargets   = maxTargets;
  hi3c->DAACount        = 0U;
  hi3c->DAANextAddr     = firstAddr;
  hi3c->DAACurrentPayload = 0U;
  hi3c->DAARxCount      = 0U;
  hi3c->State           = HAL_I3C_STATE_BUSY_DAA;
  hi3c->ErrorCode       = HAL_I3C_ERROR_NONE;
  tickstart             = HAL_GetTick();

  WRITE_REG(inst->CEVR, I3C_CEVR_CFCF | I3C_CEVR_CERRF);

  /* Phase 0: optional RSTDAA (broadcast CCC 0x06, STOP) */
  if (dynOption == I3C_RSTDAA_THEN_ENTDAA)
  {
    WRITE_REG(inst->CTLR, (((uint32_t)HAL_I3C_CCC_RSTDAA) << I3C_CTLR_CCC_Pos) |
                          HAL_I3C_CONTROLLER_MTYPE_CCC | HAL_I3C_GENERATE_STOP);

    /* Wait for FCF or ERRF: waiting for FCF alone would burn the full timeout on an error */
    for (;;)
    {
      evr = READ_REG(inst->EVR);
      if ((evr & (I3C_EVR_FCF | I3C_EVR_ERRF)) != 0U)
      {
        break;
      }
      if (timeout != HAL_MAX_DELAY)
      {
        if ((timeout == 0U) || ((HAL_GetTick() - tickstart) > timeout))
        {
          hi3c->ErrorCode = HAL_I3C_ERROR_TIMEOUT;
          I3C_FlushFifos(inst);
          hi3c->State = HAL_I3C_STATE_READY;
          __HAL_UNLOCK(hi3c);
          return HAL_TIMEOUT;
        }
      }
    }

    if ((evr & I3C_EVR_ERRF) != 0U)
    {
      hi3c->ErrorCode = I3C_GetErrorSources(inst);
      WRITE_REG(inst->CEVR, I3C_CEVR_CERRF);
      I3C_FlushFifos(inst);
      hi3c->State = HAL_I3C_STATE_READY;
      __HAL_UNLOCK(hi3c);
      return HAL_ERROR;
    }
    WRITE_REG(inst->CEVR, I3C_CEVR_CFCF);
  }

  /* Phase 1: ENTDAA (broadcast CCC 0x07). Per target: read 8 bytes of PID/BCR/DCR -> write the address */
  WRITE_REG(inst->CEVR, I3C_CEVR_CFCF | I3C_CEVR_CERRF);
  WRITE_REG(inst->CTLR, (((uint32_t)HAL_I3C_CCC_ENTDAA) << I3C_CTLR_CCC_Pos) |
                        HAL_I3C_CONTROLLER_MTYPE_CCC | HAL_I3C_GENERATE_STOP);

  for (;;)
  {
    evr = READ_REG(inst->EVR);

    if ((evr & I3C_EVR_TXFNFF) != 0U)
    {
      uint8_t index;
      uint64_t payload = 0U;
      uint8_t address = hi3c->DAANextAddr;

      status = HAL_OK;
      for (index = 0U; index < I3C_DAA_PAYLOAD_BYTES; index++)
      {
        uint32_t rx_tick = HAL_GetTick();

        /* Wait for the RX data first; ERRF is checked after the 8 bytes are in */
        while (((READ_REG(inst->EVR) & I3C_EVR_RXFNEF) == 0U) &&
               ((READ_REG(inst->EVR) & I3C_EVR_ERRF) == 0U) &&
               ((timeout == HAL_MAX_DELAY) ||
                ((HAL_GetTick() - rx_tick) <= timeout)))
        {
        }
        if ((READ_REG(inst->EVR) & I3C_EVR_RXFNEF) == 0U)
        {
          status = HAL_TIMEOUT;
          break;
        }
        payload |= ((uint64_t)((uint8_t)READ_REG(I3C_RDR(inst)))) << (8U * index);
      }

      if (status != HAL_OK)
      {
        /* Error while waiting for RX: fold the STATER root cause into ErrorCode */
        if ((READ_REG(inst->EVR) & I3C_EVR_ERRF) != 0U)
        {
          hi3c->ErrorCode = I3C_GetErrorSources(inst);
        }
        break;
      }

      if (hi3c->DAACount < hi3c->DAAMaxTargets)
      {
        pPayload[hi3c->DAACount] = payload;
        hi3c->DAACount++;
      }
      else
      {
        hi3c->ErrorCode |= HAL_I3C_ERROR_SIZE;
        address = I3C_DAA_MAX_DYNAMIC_ADDR;
      }

      WRITE_REG(I3C_TDR(inst), (uint32_t)address);
      if (hi3c->DAANextAddr < I3C_DAA_MAX_DYNAMIC_ADDR)
      {
        hi3c->DAANextAddr++;
      }
    }

    evr = READ_REG(inst->EVR);

    if ((evr & I3C_EVR_ERRF) != 0U)
    {
      hi3c->ErrorCode |= I3C_GetErrorSources(inst);
      WRITE_REG(inst->CEVR, I3C_CEVR_CERRF);
      I3C_FlushFifos(inst);
      status = HAL_ERROR;
      break;
    }

    if ((evr & I3C_EVR_FCF) != 0U)
    {
      WRITE_REG(inst->CEVR, I3C_CEVR_CFCF);
      break;
    }

    if (timeout != HAL_MAX_DELAY)
    {
      if ((timeout == 0U) || ((HAL_GetTick() - tickstart) > timeout))
      {
        hi3c->ErrorCode = HAL_I3C_ERROR_TIMEOUT;
        I3C_FlushFifos(inst);
        status = HAL_TIMEOUT;
        break;
      }
    }
  }

  hi3c->State = HAL_I3C_STATE_READY;
  if (pAssignedCount != NULL)
  {
    *pAssignedCount = hi3c->DAACount;
  }

  __HAL_UNLOCK(hi3c);
  return status;
}

/**
  * @brief  RSTDAA + ENTDAA (interrupt mode).
  * @note   The result is read in `HAL_I3C_CtrlDAACpltCallback()` through
  *         `HAL_I3C_Ctrl_GetDAACount()`.
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_DynAddrAssign_IT(I3C_HandleTypeDef *hi3c,
                                                uint64_t *pPayload,
                                                uint8_t maxTargets,
                                                uint8_t firstAddr,
                                                uint32_t dynOption)
{
  HAL_StatusTypeDef status;

  if ((hi3c == NULL) || (pPayload == NULL) || (maxTargets == 0U) ||
      !IS_I3C_DYNAMIC_ADDRESS(firstAddr) || !IS_I3C_ENTDAA_OPTION(dynOption))
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);

  status = I3C_CheckReady(hi3c);
  if (status != HAL_OK)
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
    __HAL_UNLOCK(hi3c);
    return status;
  }

  hi3c->pDAAPayload       = pPayload;
  hi3c->DAAMaxTargets     = maxTargets;
  hi3c->DAACount          = 0U;
  hi3c->DAANextAddr       = firstAddr;
  hi3c->DAACurrentPayload = 0U;
  hi3c->DAARxCount        = 0U;
  hi3c->ErrorCode         = HAL_I3C_ERROR_NONE;
  hi3c->State             = HAL_I3C_STATE_BUSY_DAA;

  WRITE_REG(hi3c->Instance->CEVR, I3C_CEVR_CFCF | I3C_CEVR_CERRF);

  if (dynOption == I3C_RSTDAA_THEN_ENTDAA)
  {
    hi3c->DAAPhase = 0U;
    WRITE_REG(hi3c->Instance->CTLR, (((uint32_t)HAL_I3C_CCC_RSTDAA) << I3C_CTLR_CCC_Pos) |
                                    HAL_I3C_CONTROLLER_MTYPE_CCC | HAL_I3C_GENERATE_STOP);
  }
  else
  {
    hi3c->DAAPhase = 1U;
    WRITE_REG(hi3c->Instance->CTLR, (((uint32_t)HAL_I3C_CCC_ENTDAA) << I3C_CTLR_CCC_Pos) |
                                    HAL_I3C_CONTROLLER_MTYPE_CCC | HAL_I3C_GENERATE_STOP);
  }

  __HAL_I3C_ENABLE_IT(hi3c, HAL_I3C_IT_XFER);
  __HAL_UNLOCK(hi3c);
  return HAL_OK;
}

/**
  * @brief  Set the controller's own dynamic address (DEVR0, RM §19.4.14).
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_SetDynAddr(I3C_HandleTypeDef *hi3c, uint8_t devAddress)
{
  if ((hi3c == NULL) || !IS_I3C_DYNAMIC_ADDRESS(devAddress))
  {
    return HAL_ERROR;
  }

  if (hi3c->State != HAL_I3C_STATE_READY)
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
    return HAL_BUSY;
  }

  MODIFY_REG(hi3c->Instance->DEVR0,
             I3C_DEVR0_DA | I3C_DEVR0_DAVAL,
             (((uint32_t)devAddress << 1) & I3C_DEVR0_DA) |
             ((devAddress != 0U) ? I3C_DEVR0_DAVAL : 0U));
  hi3c->Init.CtrlConf.DynamicAddr = devAddress;
  return HAL_OK;
}

/* ==========================================================================
 * 8. Ready probe and arbitration
 * ========================================================================== */

/**
  * @brief  Probe whether a device ACKs using a "zero-length write".
  * @note   This probe sends no data, only the address; ANACK means the device is
  *         absent or not ready.
  */
static HAL_StatusTypeDef I3C_ProbeDevice(I3C_HandleTypeDef *hi3c, uint8_t devAddress,
                                         uint32_t messageType, uint32_t trials, uint32_t timeout)
{
  I3C_TypeDef *inst = hi3c->Instance;
  uint32_t trial;
  uint32_t tickstart;
  uint32_t evr;
  uint32_t noarbh;
  HAL_StatusTypeDef status = HAL_ERROR;

  if ((trials == 0U) || !IS_I3C_DYNAMIC_ADDRESS(devAddress))
  {
    return HAL_ERROR;
  }

  hi3c->PreviousState = hi3c->State;
  hi3c->State = HAL_I3C_STATE_BUSY;
  hi3c->ErrorCode = HAL_I3C_ERROR_NONE;

  /* Probing an ordinary I2C device must not send the 0x7E arbitration header (RM §19.4.3), so set NOARBH temporarily */
  noarbh = READ_BIT(inst->CFGR, I3C_CFGR_NOARBH);
  if (messageType == HAL_I3C_CONTROLLER_MTYPE_LEGACY_I2C)
  {
    SET_BIT(inst->CFGR, I3C_CFGR_NOARBH);
  }

  for (trial = 0U; trial < trials; trial++)
  {
    WRITE_REG(inst->CEVR, I3C_CEVR_CFCF | I3C_CEVR_CERRF);
    /* RM §19.4.1 requires a non-zero DCNT, but this zero-length write probe
     * sends the address with DCNT=0. On hardware (2026-10-26) no address is
     * sent at all and even a non-existent address reports FCF; the 1-byte read
     * variant reports no ANACK and can hang the bus after a failure. */
    WRITE_REG(inst->CTLR, (((uint32_t)devAddress << I3C_CTLR_ADD_Pos) & I3C_CTLR_ADD) |
                          messageType | HAL_I3C_GENERATE_STOP);

    tickstart = HAL_GetTick();
    for (;;)
    {
      evr = READ_REG(inst->EVR);
      if ((evr & (I3C_EVR_FCF | I3C_EVR_ERRF)) != 0U)
      {
        break;
      }
      if (timeout != HAL_MAX_DELAY)
      {
        if ((timeout == 0U) || ((HAL_GetTick() - tickstart) > timeout))
        {
          hi3c->ErrorCode = HAL_I3C_ERROR_TIMEOUT;
          I3C_FlushFifos(inst);
          hi3c->State = HAL_I3C_STATE_READY;
          if (noarbh == 0U)
          {
            CLEAR_BIT(inst->CFGR, I3C_CFGR_NOARBH);
          }
          return HAL_TIMEOUT;
        }
      }
    }

    if ((evr & I3C_EVR_FCF) != 0U)
    {
      WRITE_REG(inst->CEVR, I3C_CEVR_CFCF);
      status = HAL_OK;
      break;
    }

    hi3c->ErrorCode = I3C_GetErrorSources(inst);
    WRITE_REG(inst->CEVR, I3C_CEVR_CERRF);
    I3C_FlushFifos(inst);
  }

  if ((status != HAL_OK) && (hi3c->ErrorCode == HAL_I3C_ERROR_NONE))
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_ADDRESS_NACK;
  }

  if (noarbh == 0U)
  {
    CLEAR_BIT(inst->CFGR, I3C_CFGR_NOARBH);
  }

  hi3c->State = HAL_I3C_STATE_READY;
  return status;
}

HAL_StatusTypeDef HAL_I3C_Ctrl_IsDeviceI3C_Ready(I3C_HandleTypeDef *hi3c, uint8_t devAddress,
                                                 uint32_t trials, uint32_t timeout)
{
  if (hi3c == NULL)
  {
    return HAL_ERROR;
  }
  __HAL_LOCK(hi3c);
  {
    HAL_StatusTypeDef status = I3C_ProbeDevice(hi3c, devAddress,
                                               HAL_I3C_CONTROLLER_MTYPE_PRIVATE, trials, timeout);
    __HAL_UNLOCK(hi3c);
    return status;
  }
}

HAL_StatusTypeDef HAL_I3C_Ctrl_IsDeviceI2C_Ready(I3C_HandleTypeDef *hi3c, uint8_t devAddress,
                                                 uint32_t trials, uint32_t timeout)
{
  if (hi3c == NULL)
  {
    return HAL_ERROR;
  }
  __HAL_LOCK(hi3c);
  {
    HAL_StatusTypeDef status = I3C_ProbeDevice(hi3c, devAddress,
                                               HAL_I3C_CONTROLLER_MTYPE_LEGACY_I2C, trials, timeout);
    __HAL_UNLOCK(hi3c);
    return status;
  }
}

/**
  * @brief  Send an arbitration header (0x7E + W) after a controller role change
  *         (RM §19.3.3).
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_GenerateArbitration(I3C_HandleTypeDef *hi3c, uint32_t timeout)
{
  I3C_TypeDef *inst;
  uint32_t tickstart;
  HAL_StatusTypeDef status;

  if (hi3c == NULL)
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);

  status = I3C_CheckReady(hi3c);
  if (status != HAL_OK)
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
    __HAL_UNLOCK(hi3c);
    return status;
  }

  inst = hi3c->Instance;
  hi3c->State = HAL_I3C_STATE_BUSY;
  hi3c->ErrorCode = HAL_I3C_ERROR_NONE;
  tickstart = HAL_GetTick();

  WRITE_REG(inst->CEVR, I3C_CEVR_CFCF | I3C_CEVR_CERRF);
  WRITE_REG(inst->CTLR, HAL_I3C_CONTROLLER_MTYPE_HEADER | HAL_I3C_GENERATE_STOP);

  status = I3C_WaitOnFlagUntilTimeout(hi3c, I3C_EVR_FCF, RESET, timeout, tickstart);

  if ((READ_REG(inst->EVR) & I3C_EVR_FCF) != 0U)
  {
    WRITE_REG(inst->CEVR, I3C_CEVR_CFCF);
  }

  if ((READ_REG(inst->EVR) & I3C_EVR_ERRF) != 0U)
  {
    hi3c->ErrorCode = I3C_GetErrorSources(inst);
    WRITE_REG(inst->CEVR, I3C_CEVR_CERRF);
    I3C_FlushFifos(inst);
    status = HAL_ERROR;
  }

  hi3c->State = HAL_I3C_STATE_READY;
  __HAL_UNLOCK(hi3c);
  return status;
}

/* ==========================================================================
 * 9. Abort and state
 * ========================================================================== */

/**
  * @brief  Abort the current frame (there is no ABORT bit; force SCL to stall
  *         following the CE1 recipe of RM §19.3.5).
  * @note   Writing `CTLR.MTYPE=0000` makes the hardware stop driving SCL; then
  *         flush the three FIFOs and clear the events. This is a best-effort
  *         abort and does not guarantee that the bus returns to idle.
  */
HAL_StatusTypeDef HAL_I3C_Abort(I3C_HandleTypeDef *hi3c)
{
  if (hi3c == NULL)
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);

  hi3c->State = HAL_I3C_STATE_ABORT;
  WRITE_REG(hi3c->Instance->CTLR, HAL_I3C_CONTROLLER_MTYPE_RELEASE);
  I3C_RestoreArbHeader(hi3c);
  I3C_RestoreNotifications(hi3c);

  I3C_FlushFifos(hi3c->Instance);
  WRITE_REG(hi3c->Instance->CEVR, I3C_CEVR_CFCF | I3C_CEVR_CERRF);

  hi3c->pCCC = NULL;
  hi3c->pPrivate = NULL;
  hi3c->Frame.Count = 0U;
  hi3c->Frame.Index = 0U;

  hi3c->State = HAL_I3C_STATE_READY;
  __HAL_UNLOCK(hi3c);
  return HAL_OK;
}

/**
  * @brief  Abort (interrupt form). There is no abort interrupt source, so the
  *         callback is invoked before returning.
  */
HAL_StatusTypeDef HAL_I3C_Abort_IT(I3C_HandleTypeDef *hi3c)
{
  if (hi3c == NULL)
  {
    return HAL_ERROR;
  }

  (void)HAL_I3C_Abort(hi3c);
  I3C_CallAbort(hi3c);
  return HAL_OK;
}

HAL_I3C_StateTypeDef HAL_I3C_GetState(const I3C_HandleTypeDef *hi3c)
{
  return (hi3c == NULL) ? HAL_I3C_STATE_RESET : hi3c->State;
}

HAL_I3C_ModeTypeDef HAL_I3C_GetMode(const I3C_HandleTypeDef *hi3c)
{
  return (hi3c == NULL) ? HAL_I3C_MODE_NONE : hi3c->Mode;
}

uint32_t HAL_I3C_GetError(const I3C_HandleTypeDef *hi3c)
{
  return (hi3c == NULL) ? HAL_I3C_ERROR_NONE : hi3c->ErrorCode;
}

/* ==========================================================================
 * 10. Notifications and CCC whitelist
 * ========================================================================== */

HAL_StatusTypeDef HAL_I3C_ActivateNotification(I3C_HandleTypeDef *hi3c, uint32_t interruptMask)
{
  if ((hi3c == NULL) || (interruptMask == 0U) ||
      ((interruptMask & ~HAL_I3C_ALL_NOTIFY_ITS) != 0U))
  {
    return HAL_ERROR;
  }

  if (hi3c->Mode != HAL_I3C_MODE_CONTROLLER)
  {
    hi3c->ErrorCode = HAL_I3C_ERROR_NOT_ALLOWED;
    return HAL_ERROR;
  }

  __HAL_I3C_ENABLE_IT(hi3c, interruptMask);
  hi3c->NotificationMask |= interruptMask;
  return HAL_OK;
}

HAL_StatusTypeDef HAL_I3C_DeactivateNotification(I3C_HandleTypeDef *hi3c, uint32_t interruptMask)
{
  if (hi3c == NULL)
  {
    return HAL_ERROR;
  }

  __HAL_I3C_DISABLE_IT(hi3c, interruptMask);
  hi3c->NotificationMask &= ~interruptMask;
  return HAL_OK;
}

/**
  * @brief  Broadcast CCC whitelist (RM §19.1/§19.3.3).
  * @note   Direct CCCs (bit7=1) are not filtered here: vendor-private direct CCCs
  *         are a legal use; only broadcast writes must be standard CCCs.
  */
static HAL_StatusTypeDef I3C_IsBroadcastCCCAllowed(uint8_t ccc)
{
  switch (ccc)
  {
    case HAL_I3C_CCC_ENEC:
    case HAL_I3C_CCC_DISEC:
    case HAL_I3C_CCC_ENTAS0:
    case HAL_I3C_CCC_ENTAS1:
    case HAL_I3C_CCC_ENTAS2:
    case HAL_I3C_CCC_ENTAS3:
    case HAL_I3C_CCC_RSTDAA:
    case HAL_I3C_CCC_ENTDAA:
    case HAL_I3C_CCC_SETMWL:
    case HAL_I3C_CCC_SETMRL:
    case HAL_I3C_CCC_RSTACT:
      return HAL_OK;
    default:
      return HAL_ERROR;
  }
}

/**
  * @brief  Check whether a CCC is allowed (direction is checked as well).
  * @note   For direct CCCs only the direction of the standard GET* commands is
  *         checked; unlisted direct CCCs are allowed (vendor private).
  */
HAL_StatusTypeDef HAL_I3C_Ctrl_IsCCCAllowed(uint8_t ccc, uint32_t direction)
{
  if (!IS_I3C_DIRECTION(direction))
  {
    return HAL_ERROR;
  }

  if ((ccc & 0x80U) != 0U)
  {
    switch (ccc)
    {
      case HAL_I3C_CCC_GETMWL:
      case HAL_I3C_CCC_GETMRL:
      case HAL_I3C_CCC_GETPID:
      case HAL_I3C_CCC_GETBCR:
      case HAL_I3C_CCC_GETDCR:
      case HAL_I3C_CCC_GETSTATUS:
      case HAL_I3C_CCC_GETCAPS:
      case HAL_I3C_CCC_GETMXDS:
        return (direction == HAL_I3C_DIRECTION_READ) ? HAL_OK : HAL_ERROR;
      case (0x80U | HAL_I3C_CCC_ENEC):
      case (0x80U | HAL_I3C_CCC_DISEC):
      case (0x80U | HAL_I3C_CCC_ENTAS0):
      case (0x80U | HAL_I3C_CCC_ENTAS1):
      case (0x80U | HAL_I3C_CCC_ENTAS2):
      case (0x80U | HAL_I3C_CCC_ENTAS3):
      case (0x80U | HAL_I3C_CCC_SETMWL):
      case (0x80U | HAL_I3C_CCC_SETMRL):
      case HAL_I3C_CCC_SETNEWDA:
      case (0x80U | HAL_I3C_CCC_RSTACT):
        return (direction == HAL_I3C_DIRECTION_WRITE) ? HAL_OK : HAL_ERROR;
      default:
        return HAL_OK;
    }
  }

  if (direction != HAL_I3C_DIRECTION_WRITE)
  {
    return HAL_ERROR;
  }
  return I3C_IsBroadcastCCCAllowed(ccc);
}

/* ==========================================================================
 * 11. Internal helpers
 * ========================================================================== */

/**
  * @brief  Read STATER and translate it into HAL error codes (RM §19.4.9).
  */
static uint32_t I3C_GetErrorSources(I3C_TypeDef *inst)
{
  uint32_t ser = READ_REG(inst->STATER);
  uint32_t error = 0U;

  if ((ser & I3C_STATER_DERR) != 0U)
  {
    error |= HAL_I3C_ERROR_DATA_HAND_OFF;
  }
  if ((ser & I3C_STATER_DNACK) != 0U)
  {
    error |= HAL_I3C_ERROR_DATA_NACK;
  }
  if ((ser & I3C_STATER_ANACK) != 0U)
  {
    error |= HAL_I3C_ERROR_ADDRESS_NACK;
  }
  if ((ser & I3C_STATER_COVR) != 0U)
  {
    error |= HAL_I3C_ERROR_COVR;
  }
  if ((ser & I3C_STATER_DOVR) != 0U)
  {
    error |= HAL_I3C_ERROR_DOVR;
  }
  if ((ser & I3C_STATER_PERR) != 0U)
  {
    error |= HAL_I3C_ERROR_PERR;
    switch (ser & I3C_STATER_CODERR)
    {
      case 0x0U:
        error |= HAL_I3C_ERROR_CE0;
        break;
      case 0x1U:
        error |= HAL_I3C_ERROR_CE1;
        break;
      case 0x2U:
        error |= HAL_I3C_ERROR_CE2;
        break;
      case 0x3U:
        error |= HAL_I3C_ERROR_CE3;
        break;
      default:
        break;
    }
  }

  return error;
}

/**
  * @brief  Wait until an EVR flag equals `status` (SET/RESET), with a timeout.
  */
static HAL_StatusTypeDef I3C_WaitOnFlagUntilTimeout(I3C_HandleTypeDef *hi3c, uint32_t flag,
                                                    FlagStatus status, uint32_t timeout,
                                                    uint32_t tickstart)
{
  while ((((READ_REG(hi3c->Instance->EVR) & flag) != 0U) ? SET : RESET) != status)
  {
    if (timeout != HAL_MAX_DELAY)
    {
      if ((timeout == 0U) || ((HAL_GetTick() - tickstart) > timeout))
      {
        hi3c->ErrorCode = HAL_I3C_ERROR_TIMEOUT;
        return HAL_TIMEOUT;
      }
    }
    /* While waiting for RX data or a normal flag, an ERRF means there is no point in burning the full timeout (the DAA RXFNEF wait hits this) */
    if ((flag != I3C_EVR_FCF) && ((READ_REG(hi3c->Instance->EVR) & I3C_EVR_ERRF) != 0U))
    {
      return HAL_ERROR;
    }
  }
  return HAL_OK;
}

/* ==========================================================================
 * 12. Callback dispatch
 * ========================================================================== */

static void I3C_CallTxCplt(I3C_HandleTypeDef *hi3c)
{
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
  if (hi3c->CtrlTxCpltCallback != NULL)
  {
    hi3c->CtrlTxCpltCallback(hi3c);
  }
#else
  HAL_I3C_CtrlTxCpltCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
}

static void I3C_CallRxCplt(I3C_HandleTypeDef *hi3c)
{
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
  if (hi3c->CtrlRxCpltCallback != NULL)
  {
    hi3c->CtrlRxCpltCallback(hi3c);
  }
#else
  HAL_I3C_CtrlRxCpltCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
}

static void I3C_CallMultipleCplt(I3C_HandleTypeDef *hi3c)
{
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
  if (hi3c->CtrlMultipleXferCpltCallback != NULL)
  {
    hi3c->CtrlMultipleXferCpltCallback(hi3c);
  }
#else
  HAL_I3C_CtrlMultipleXferCpltCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
}

static void I3C_CallDAACplt(I3C_HandleTypeDef *hi3c)
{
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
  if (hi3c->CtrlDAACpltCallback != NULL)
  {
    hi3c->CtrlDAACpltCallback(hi3c);
  }
#else
  HAL_I3C_CtrlDAACpltCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
}

static void I3C_CallError(I3C_HandleTypeDef *hi3c)
{
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
  if (hi3c->ErrorCallback != NULL)
  {
    hi3c->ErrorCallback(hi3c);
  }
#else
  HAL_I3C_ErrorCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
}

static void I3C_CallAbort(I3C_HandleTypeDef *hi3c)
{
#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
  if (hi3c->AbortCpltCallback != NULL)
  {
    hi3c->AbortCpltCallback(hi3c);
  }
#else
  HAL_I3C_AbortCpltCallback(hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */
}

/**
  * @brief  At the end of a frame, restore the notifications the user enabled
  *         explicitly and turn off the interrupts used during the transfer.
  * @note   ERRIE is enabled during a transfer; leaving it on would let a stale ER
  *         interrupt preempt a later blocking call (and set the state back to
  *         READY). So restore exactly from `NotificationMask` instead of a plain
  *         `&= ~XFER`.
  */
static void I3C_RestoreNotifications(I3C_HandleTypeDef *hi3c)
{
  uint32_t intenr;

  intenr = READ_REG(hi3c->Instance->INTENR);
  intenr &= ~(HAL_I3C_IT_CFNFIE | HAL_I3C_IT_TXFNEIE | HAL_I3C_IT_RXFNEIE |
              HAL_I3C_IT_FCIE   | HAL_I3C_IT_ERRIE  | HAL_I3C_IT_RXTGTENDIE |
              HAL_I3C_IT_IBIIE  | HAL_I3C_IT_HJIE);
  intenr |= (hi3c->NotificationMask & HAL_I3C_ALL_NOTIFY_ITS);
  WRITE_REG(hi3c->Instance->INTENR, intenr);
}

/* ==========================================================================
 * 13. Weak callbacks (overridable by the application)
 * ========================================================================== */

__weak void HAL_I3C_CtrlTxCpltCallback(I3C_HandleTypeDef *hi3c)
{
  UNUSED(hi3c);
}

__weak void HAL_I3C_CtrlRxCpltCallback(I3C_HandleTypeDef *hi3c)
{
  UNUSED(hi3c);
}

__weak void HAL_I3C_CtrlMultipleXferCpltCallback(I3C_HandleTypeDef *hi3c)
{
  UNUSED(hi3c);
}

__weak void HAL_I3C_CtrlDAACpltCallback(I3C_HandleTypeDef *hi3c)
{
  UNUSED(hi3c);
}

__weak void HAL_I3C_IBICallback(I3C_HandleTypeDef *hi3c, uint8_t targetAddr,
                                uint32_t payload, uint8_t payloadSize)
{
  UNUSED(hi3c);
  UNUSED(targetAddr);
  UNUSED(payload);
  UNUSED(payloadSize);
}

__weak void HAL_I3C_HotJoinCallback(I3C_HandleTypeDef *hi3c)
{
  UNUSED(hi3c);
}

__weak void HAL_I3C_ErrorCallback(I3C_HandleTypeDef *hi3c)
{
  UNUSED(hi3c);
}

__weak void HAL_I3C_AbortCpltCallback(I3C_HandleTypeDef *hi3c)
{
  UNUSED(hi3c);
}

/* ==========================================================================
 * 14. Callback registration (optional)
 * ========================================================================== */

#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
/**
  * @brief  Register a callback (controller-side IDs only; no Tgt*).
  */
HAL_StatusTypeDef HAL_I3C_RegisterCallback(I3C_HandleTypeDef *hi3c,
                                           HAL_I3C_CallbackIDTypeDef callbackID,
                                           pI3C_CallbackTypeDef pCallback)
{
  HAL_StatusTypeDef status = HAL_OK;

  if ((hi3c == NULL) || (pCallback == NULL))
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);

  switch (callbackID)
  {
    case HAL_I3C_CTRL_TX_COMPLETE_CB_ID:
      hi3c->CtrlTxCpltCallback = pCallback;
      break;
    case HAL_I3C_CTRL_RX_COMPLETE_CB_ID:
      hi3c->CtrlRxCpltCallback = pCallback;
      break;
    case HAL_I3C_CTRL_MULTIPLE_XFER_COMPLETE_CB_ID:
      hi3c->CtrlMultipleXferCpltCallback = pCallback;
      break;
    case HAL_I3C_CTRL_DAA_COMPLETE_CB_ID:
      hi3c->CtrlDAACpltCallback = pCallback;
      break;
    case HAL_I3C_HOTJOIN_CB_ID:
      hi3c->HotJoinCallback = pCallback;
      break;
    case HAL_I3C_ERROR_CB_ID:
      hi3c->ErrorCallback = pCallback;
      break;
    case HAL_I3C_ABORT_CB_ID:
      hi3c->AbortCpltCallback = pCallback;
      break;
    case HAL_I3C_MSPINIT_CB_ID:
      hi3c->MspInitCallback = pCallback;
      break;
    case HAL_I3C_MSPDEINIT_CB_ID:
      hi3c->MspDeInitCallback = pCallback;
      break;
    default:
      status = HAL_ERROR;
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_CALLBACK;
      break;
  }

  __HAL_UNLOCK(hi3c);
  return status;
}

/**
  * @brief  Register the IBI callback (it takes a payload argument, hence a separate
  *         function).
  */
HAL_StatusTypeDef HAL_I3C_RegisterIBICallback(I3C_HandleTypeDef *hi3c,
                                              pI3C_IBICallbackTypeDef pCallback)
{
  if ((hi3c == NULL) || (pCallback == NULL))
  {
    return HAL_ERROR;
  }
  hi3c->IBICallback = pCallback;
  return HAL_OK;
}

/**
  * @brief  Unregister a callback.
  */
HAL_StatusTypeDef HAL_I3C_UnRegisterCallback(I3C_HandleTypeDef *hi3c,
                                             HAL_I3C_CallbackIDTypeDef callbackID)
{
  HAL_StatusTypeDef status = HAL_OK;

  if (hi3c == NULL)
  {
    return HAL_ERROR;
  }

  __HAL_LOCK(hi3c);

  switch (callbackID)
  {
    case HAL_I3C_CTRL_TX_COMPLETE_CB_ID:
      hi3c->CtrlTxCpltCallback = NULL;
      break;
    case HAL_I3C_CTRL_RX_COMPLETE_CB_ID:
      hi3c->CtrlRxCpltCallback = NULL;
      break;
    case HAL_I3C_CTRL_MULTIPLE_XFER_COMPLETE_CB_ID:
      hi3c->CtrlMultipleXferCpltCallback = NULL;
      break;
    case HAL_I3C_CTRL_DAA_COMPLETE_CB_ID:
      hi3c->CtrlDAACpltCallback = NULL;
      break;
    case HAL_I3C_IBI_CB_ID:
      hi3c->IBICallback = NULL;
      break;
    case HAL_I3C_HOTJOIN_CB_ID:
      hi3c->HotJoinCallback = NULL;
      break;
    case HAL_I3C_ERROR_CB_ID:
      hi3c->ErrorCallback = NULL;
      break;
    case HAL_I3C_ABORT_CB_ID:
      hi3c->AbortCpltCallback = NULL;
      break;
    case HAL_I3C_MSPINIT_CB_ID:
      hi3c->MspInitCallback = NULL;
      break;
    case HAL_I3C_MSPDEINIT_CB_ID:
      hi3c->MspDeInitCallback = NULL;
      break;
    default:
      status = HAL_ERROR;
      hi3c->ErrorCode = HAL_I3C_ERROR_INVALID_CALLBACK;
      break;
  }

  __HAL_UNLOCK(hi3c);
  return status;
}
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS */

#endif /* HAL_I3C_MODULE_ENABLED */
