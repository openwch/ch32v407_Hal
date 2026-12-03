/**
  ******************************************************************************
  * @file    ch32v407_hal_argb.c
  * @author  MCU Application Team
  * @brief   ARGB HAL module driver.
  *          This file provides firmware functions to manage the following
  *          functionalities of the CH32V407 Addressable RGB (ARGB) peripheral:
  *           + Initialization and de-initialization functions
  *           + Start/stop and polling, interrupt and DMA transmit functions
  *           + Peripheral state and error management functions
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
    @verbatim
  ==============================================================================
                    ##### ARGB Peripheral features #####
  ==============================================================================
  [..]
    The CH32V407 Addressable RGB (ARGB) module drives a single-wire chain of
    addressable RGB LED controllers such as the WS2812B:
    (+) One output data line carrying the 0/1 codes of every bit of every byte.
    (+) Programmable 0 code high level width (CCRL), 1 code high level width
        (CCRH) and common 0/1 code period (DAT_ARR), all in system clock cycles.
    (+) Programmable RESET code width (RST_ARR) for latching the chain.
    (+) Programmable refresh cycle length in bytes (DAT_CYC) so the module stops
        by itself after the last byte of the chain.
    (+) Selectable bit order (MSB or LSB first) and selectable position of the
        RESET code: before the data or after the data.
    (+) Refresh-cycle-complete, RESET-complete, data-length-reached,
        byte-sent, half-cycle and DATAR-empty flags.
    (+) DMA request used to stream the chain data without CPU load.

  [..]
    The module holds a single data byte. The hardware does not check that the
    application wrote a new byte, so a byte left in DATAR is sent repeatedly.
    In polling and interrupt mode DATAR must be refilled inside the window
    between the DATAR-empty flag and the end of the byte currently on the wire.
    DMA mode performs this refill in hardware and is the more reliable choice
    for long chains.

                     ##### How to use this driver #####
  ==============================================================================
  [..]
    (#) Zero-initialize an ARGB_HandleTypeDef, set Instance to ARGB and fill the
        Init structure with the timings of the LED controller in use.
        (++) Convert every timing from the datasheet of the LED controller into
             system clock cycles with SystemCoreClock.
        (++) Match DataLength to the chain: one byte per colour component, that
             is DataLength = number of LEDs * 3 - 1 for a WS2812B chain.
        (++) Select ARGB_MODE_DATA_FIRST to send the RESET code after the data,
             which is what a WS2812B chain needs to latch a frame.

    (#) Implement HAL_ARGB_MspInit() to enable the ARGB clock with
        __HAL_RCC_ARGB_CLK_ENABLE(), configure the ARGB_OUT pin as an alternate
        function output and, when interrupts are used, enable ARGB_IRQn. When DMA
        mode is used, also configure the DMA channel tied to the ARGB request
        (DMA1 channel 10) for byte transfers with memory increment enabled,
        peripheral increment disabled, and link it with
        __HAL_LINKDMA(hargb, hdmatx, hdma_argb). Call HAL_ARGB_Init() afterwards.

    (#) HAL_ARGB_Init() writes the timing registers and leaves the handle READY
        with the transmitter disabled; it does not start a refresh cycle.

    (#) Send the chain data with one of the following:
        (++) HAL_ARGB_Transmit(): blocking, returns after the refresh cycle and
             the RESET code have been sent, or after Timeout milliseconds.
        (++) HAL_ARGB_Transmit_IT(): the DATAR-empty interrupt refills one byte
             per interrupt and the data-length interrupt reports completion.
        (++) HAL_ARGB_Transmit_DMA(): the DMA channel refills DATAR. The driver
             waits inside the DMA completion callback for the end of the last
             byte and for the RESET code before reporting completion.
        Size must not exceed Init.DataLength + 1, because the module ends the
        refresh cycle by itself after that many bytes.

    (#) The transmitter stays enabled between transfers so that consecutive
        frames can be sent without reconfiguration. Call HAL_ARGB_Stop() to
        release the module, or HAL_ARGB_Abort()/HAL_ARGB_Abort_IT() to abort a
        transfer in progress.

    (#) Call HAL_ARGB_IRQHandler() from ARGB_IRQHandler() when interrupt mode is
        used, and implement the callbacks required by the application:
        HAL_ARGB_TxCpltCallback(), HAL_ARGB_TxHalfCpltCallback() and
        HAL_ARGB_ErrorCallback().

    (#) With USE_HAL_ARGB_REGISTER_CALLBACKS set to 1, the default callbacks are
        installed during initialization and may be replaced with
        HAL_ARGB_RegisterCallback() in the states permitted by that function.

    (#) Use HAL_ARGB_GetState() and HAL_ARGB_GetError() to inspect the driver.
        The low-level macros bypass the handle state machine; serialize their use
        with the ARGB interrupt. The HAL lock is neither an RTOS mutex nor an
        interrupt critical section.
  @endverbatim
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_hal.h"

#ifdef HAL_ARGB_MODULE_ENABLED

/** @addtogroup CH32V407_HAL_Driver
  * @{
  */

/** @addtogroup ARGB
  * @{
  */

/**
  @verbatim
  ============================================================================
                         ##### How to use this driver #####
  ============================================================================
  (#) Zero-initialize an ARGB_HandleTypeDef, set Instance = ARGB, fill Init and
      implement HAL_ARGB_MspInit (clock, ARGB_OUT pin, ARGB_IRQn, DMA channel).
  (#) Call HAL_ARGB_Init, then send data with HAL_ARGB_Transmit,
      HAL_ARGB_Transmit_IT or HAL_ARGB_Transmit_DMA.
  (#) Call HAL_ARGB_IRQHandler from the application's ARGB interrupt handler
      when interrupt or DMA mode is used.
  (#) The transmitter stays enabled between transfers; call HAL_ARGB_Stop or
      HAL_ARGB_Abort to release or abort. Low-level macros bypass the state
      machine and must be serialized with the ARGB interrupt.
  @endverbatim
  */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/

/** @brief Timeout used at the end of a DMA transfer to wait for the last byte
  *        and the RESET code to leave the shift register. The longest RESET code
  *        is 0x1FFFF cycles, that is below 0.7 ms at 200 MHz. */
#define ARGB_DMA_TC_TIMEOUT        10U

/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
static void ARGB_StopTransfer(ARGB_HandleTypeDef *hargb);
static HAL_StatusTypeDef ARGB_WaitFlag(ARGB_HandleTypeDef *hargb, uint32_t Flag, uint32_t Timeout);
static HAL_StatusTypeDef ARGB_WaitFrameEnd(ARGB_HandleTypeDef *hargb, uint32_t Timeout);
static uint32_t ARGB_IsFrameEnd(const ARGB_HandleTypeDef *hargb, uint32_t Flags);
static HAL_StatusTypeDef ARGB_StartTransmit(ARGB_HandleTypeDef *hargb, uint8_t *pData, uint16_t Size,
                                            HAL_ARGB_StateTypeDef State);
static HAL_StatusTypeDef ARGB_TimeoutHandler(ARGB_HandleTypeDef *hargb);
static void ARGB_TransmitCplt(ARGB_HandleTypeDef *hargb);
static void ARGB_ErrorCplt(ARGB_HandleTypeDef *hargb);
static void ARGB_DMATransmitCplt(DMA_HandleTypeDef *hdma);
static void ARGB_DMAHalfCplt(DMA_HandleTypeDef *hdma);
static void ARGB_DMAError(DMA_HandleTypeDef *hdma);
static void ARGB_DMAAbortCplt(DMA_HandleTypeDef *hdma);

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Disable the transmitter, its interrupts and the DMA request link.
  * @note   Call only with the handle lock held or from an interrupt context.
  * @param  hargb Pointer to an ARGB handle.
  * @retval None
  */
static void ARGB_StopTransfer(ARGB_HandleTypeDef *hargb)
{
  __HAL_ARGB_DISABLE(hargb);
  __HAL_ARGB_DISABLE_IT(hargb, ARGB_IT_ALL);
  __HAL_ARGB_DISABLE_DMA(hargb);
}

/**
  * @brief  Wait for one STATR flag.
  * @param  hargb Pointer to an ARGB handle.
  * @param  Flag ARGB_FLAG_x to wait for.
  * @param  Timeout Timeout in milliseconds, or HAL_MAX_DELAY.
  * @retval HAL status
  */
static HAL_StatusTypeDef ARGB_WaitFlag(ARGB_HandleTypeDef *hargb, uint32_t Flag, uint32_t Timeout)
{
  uint32_t tickstart = HAL_GetTick();

  while (__HAL_ARGB_GET_FLAG(hargb, Flag) == 0U)
  {
    if ((Timeout != HAL_MAX_DELAY) && ((HAL_GetTick() - tickstart) >= Timeout))
    {
      return HAL_TIMEOUT;
    }
  }
  return HAL_OK;
}

/**
  * @brief  Wait for the end of the current refresh cycle.
  * @note   The data-length flag ends the data phase in every mode. When the RESET
  *         code follows the data, its completion flag is required as well.
  * @param  hargb Pointer to an ARGB handle.
  * @param  Timeout Timeout in milliseconds, or HAL_MAX_DELAY.
  * @retval HAL status
  */
static HAL_StatusTypeDef ARGB_WaitFrameEnd(ARGB_HandleTypeDef *hargb, uint32_t Timeout)
{
  if (ARGB_WaitFlag(hargb, ARGB_FLAG_TC, Timeout) != HAL_OK)
  {
    return HAL_TIMEOUT;
  }
  if (hargb->Init.Mode == ARGB_MODE_DATA_FIRST)
  {
    if (ARGB_WaitFlag(hargb, ARGB_FLAG_RST, Timeout) != HAL_OK)
    {
      return HAL_TIMEOUT;
    }
  }
  return HAL_OK;
}

/**
  * @brief  Check whether the captured flags report the end of a refresh cycle.
  * @param  hargb Pointer to an ARGB handle.
  * @param  Flags Captured ARGB_FLAG_x bitmask.
  * @retval 0 when the cycle is still running, 1 when it is complete.
  */
static uint32_t ARGB_IsFrameEnd(const ARGB_HandleTypeDef *hargb, uint32_t Flags)
{
  uint32_t required = ARGB_FLAG_TC;

  if (hargb->Init.Mode == ARGB_MODE_DATA_FIRST)
  {
    required |= ARGB_FLAG_RST;
  }
  return ((Flags & required) == required) ? 1U : 0U;
}

/**
  * @brief  Prepare the handle and the module for one refresh cycle.
  * @note   The transmitter is enabled here, so the module waits for data and the
  *         DATAR-empty flag is set for the first byte. The lock is released on
  *         return in every path.
  * @param  hargb Pointer to an ARGB handle.
  * @param  pData Pointer to the chain data.
  * @param  Size Number of bytes, not above Init.DataLength + 1.
  * @param  State Busy state to install.
  * @retval HAL status
  */
static HAL_StatusTypeDef ARGB_StartTransmit(ARGB_HandleTypeDef *hargb, uint8_t *pData, uint16_t Size,
                                            HAL_ARGB_StateTypeDef State)
{
  if ((hargb == NULL) || (hargb->Instance == NULL) || (pData == NULL))
  {
    return HAL_ERROR;
  }
  assert_param(IS_ARGB_ALL_INSTANCE(hargb->Instance));
  if ((Size == 0U) || ((uint32_t)Size > (hargb->Init.DataLength + 1U)))
  {
    return HAL_ERROR;
  }
  __HAL_LOCK(hargb);
  if (hargb->State != HAL_ARGB_STATE_READY)
  {
    __HAL_UNLOCK(hargb);
    return HAL_BUSY;
  }
  ARGB_StopTransfer(hargb);
  __HAL_ARGB_CLEAR_FLAG(hargb, ARGB_FLAG_ALL);
  hargb->ErrorCode   = HAL_ARGB_ERROR_NONE;
  hargb->pTxBuffPtr  = pData;
  hargb->TxXferSize  = Size;
  hargb->TxXferCount = Size;
  hargb->State       = State;
  __HAL_ARGB_ENABLE(hargb);
  __HAL_UNLOCK(hargb);
  return HAL_OK;
}

/**
  * @brief  Report a transfer that ran out of time and release the module.
  * @param  hargb Pointer to an ARGB handle.
  * @retval HAL_TIMEOUT
  */
static HAL_StatusTypeDef ARGB_TimeoutHandler(ARGB_HandleTypeDef *hargb)
{
  if ((hargb->State == HAL_ARGB_STATE_BUSY_TX_DMA) && (hargb->hdmatx != NULL))
  {
    HAL_DMA_Abort(hargb->hdmatx);
  }
  ARGB_StopTransfer(hargb);
  __HAL_ARGB_CLEAR_FLAG(hargb, ARGB_FLAG_ALL);
  __HAL_LOCK(hargb);
  hargb->pTxBuffPtr  = NULL;
  hargb->TxXferSize  = 0U;
  hargb->TxXferCount = 0U;
  hargb->ErrorCode |= HAL_ARGB_ERROR_TIMEOUT;
  hargb->State      = HAL_ARGB_STATE_TIMEOUT;
  __HAL_UNLOCK(hargb);
  return HAL_TIMEOUT;
}

/**
  * @brief  Close a completed refresh cycle and notify the application.
  * @note   The transmitter is left enabled, so the module returns to its idle
  *         state and is ready for the next refresh cycle.
  * @param  hargb Pointer to an ARGB handle.
  * @retval None
  */
static void ARGB_TransmitCplt(ARGB_HandleTypeDef *hargb)
{
  ARGB_StopTransfer(hargb);
  __HAL_ARGB_CLEAR_FLAG(hargb, ARGB_FLAG_ALL);
  hargb->pTxBuffPtr  = NULL;
  hargb->TxXferSize  = 0U;
  hargb->TxXferCount = 0U;
  hargb->State       = HAL_ARGB_STATE_READY;
#if (USE_HAL_ARGB_REGISTER_CALLBACKS == 1U)
  hargb->TxCpltCallback(hargb);
#else
  HAL_ARGB_TxCpltCallback(hargb);
#endif
}

/**
  * @brief  Report an error and notify the application.
  * @param  hargb Pointer to an ARGB handle.
  * @retval None
  */
static void ARGB_ErrorCplt(ARGB_HandleTypeDef *hargb)
{
  ARGB_StopTransfer(hargb);
  __HAL_ARGB_CLEAR_FLAG(hargb, ARGB_FLAG_ALL);
  hargb->pTxBuffPtr  = NULL;
  hargb->TxXferSize  = 0U;
  hargb->TxXferCount = 0U;
  hargb->State       = HAL_ARGB_STATE_ERROR;
#if (USE_HAL_ARGB_REGISTER_CALLBACKS == 1U)
  hargb->ErrorCallback(hargb);
#else
  HAL_ARGB_ErrorCallback(hargb);
#endif
}

/**
  * @brief  DMA transfer complete: wait for the end of the refresh cycle.
  * @note   The DMA channel reports completion when the last byte reached DATAR.
  *         That byte and the optional RESET code still have to be shifted out, so
  *         the cycle-end flags are awaited before the transfer is reported.
  * @param  hdma Pointer to the DMA handle linked to the ARGB handle.
  * @retval None
  */
static void ARGB_DMATransmitCplt(DMA_HandleTypeDef *hdma)
{
  ARGB_HandleTypeDef *hargb = (ARGB_HandleTypeDef *)hdma->Parent;

  if ((hargb == NULL) || (hargb->Instance == NULL))
  {
    return;
  }
  if (ARGB_WaitFrameEnd(hargb, ARGB_DMA_TC_TIMEOUT) != HAL_OK)
  {
    /* DMA callbacks run in interrupt context and do not take the process lock. */
    hargb->ErrorCode |= HAL_ARGB_ERROR_TIMEOUT;
    ARGB_ErrorCplt(hargb);
    return;
  }
  ARGB_TransmitCplt(hargb);
}

/**
  * @brief  DMA half transfer complete.
  * @param  hdma Pointer to the DMA handle linked to the ARGB handle.
  * @retval None
  */
static void ARGB_DMAHalfCplt(DMA_HandleTypeDef *hdma)
{
  ARGB_HandleTypeDef *hargb = (ARGB_HandleTypeDef *)hdma->Parent;

  if ((hargb == NULL) || (hargb->State != HAL_ARGB_STATE_BUSY_TX_DMA))
  {
    return;
  }
#if (USE_HAL_ARGB_REGISTER_CALLBACKS == 1U)
  hargb->TxHalfCpltCallback(hargb);
#else
  HAL_ARGB_TxHalfCpltCallback(hargb);
#endif
}

/**
  * @brief  DMA transfer error.
  * @param  hdma Pointer to the DMA handle linked to the ARGB handle.
  * @retval None
  */
static void ARGB_DMAError(DMA_HandleTypeDef *hdma)
{
  ARGB_HandleTypeDef *hargb = (ARGB_HandleTypeDef *)hdma->Parent;

  if (hargb == NULL)
  {
    return;
  }
  /* DMA callbacks run in interrupt context and do not take the process lock. */
  hargb->ErrorCode |= HAL_ARGB_ERROR_DMA;
  ARGB_ErrorCplt(hargb);
}

/**
  * @brief  DMA abort complete, entered asynchronously after HAL_ARGB_Abort_IT().
  * @note   HAL_ARGB_Abort_IT() keeps the handle lock and releases it here.
  * @param  hdma Pointer to the DMA handle linked to the ARGB handle.
  * @retval None
  */
static void ARGB_DMAAbortCplt(DMA_HandleTypeDef *hdma)
{
  ARGB_HandleTypeDef *hargb = (ARGB_HandleTypeDef *)hdma->Parent;

  if (hargb == NULL)
  {
    return;
  }
  ARGB_StopTransfer(hargb);
  __HAL_ARGB_CLEAR_FLAG(hargb, ARGB_FLAG_ALL);
  hargb->pTxBuffPtr  = NULL;
  hargb->TxXferSize  = 0U;
  hargb->TxXferCount = 0U;
  hargb->State       = HAL_ARGB_STATE_READY;
  __HAL_UNLOCK(hargb);
}

/* Exported functions --------------------------------------------------------*/

#if (USE_HAL_ARGB_REGISTER_CALLBACKS == 1U)
/**
  * @brief  Register a user ARGB callback.
  * @param  hargb Pointer to an ARGB handle.
  * @param  CallbackID Callback identifier.
  * @param  pCallback User callback function.
  * @note   In RESET, only MSP callbacks may be registered. In READY all callbacks
  *         may be registered. Registration is rejected while busy.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_ARGB_RegisterCallback(ARGB_HandleTypeDef *hargb, HAL_ARGB_CallbackIDTypeDef CallbackID,
                                            pARGB_CallbackTypeDef pCallback)
{
  if (hargb == NULL)
  {
    return HAL_ERROR;
  }
  if (pCallback == NULL)
  {
    hargb->ErrorCode |= HAL_ARGB_ERROR_INVALID_CALLBACK;
    return HAL_ERROR;
  }
  __HAL_LOCK(hargb);
  if((hargb->State != HAL_ARGB_STATE_READY) &&
     !((hargb->State == HAL_ARGB_STATE_RESET) &&
       ((CallbackID == HAL_ARGB_MSPINIT_CB_ID) || (CallbackID == HAL_ARGB_MSPDEINIT_CB_ID))))
  {
    hargb->ErrorCode |= HAL_ARGB_ERROR_INVALID_CALLBACK;
    __HAL_UNLOCK(hargb);
    return HAL_ERROR;
  }
  switch(CallbackID)
  {
    case HAL_ARGB_TX_CPLT_CB_ID:
      hargb->TxCpltCallback = pCallback;
      break;
    case HAL_ARGB_TX_HALF_CPLT_CB_ID:
      hargb->TxHalfCpltCallback = pCallback;
      break;
    case HAL_ARGB_ERROR_CB_ID:
      hargb->ErrorCallback = pCallback;
      break;
    case HAL_ARGB_MSPINIT_CB_ID:
      hargb->MspInitCallback = pCallback;
      break;
    case HAL_ARGB_MSPDEINIT_CB_ID:
      hargb->MspDeInitCallback = pCallback;
      break;
    default:
      hargb->ErrorCode |= HAL_ARGB_ERROR_INVALID_CALLBACK;
      __HAL_UNLOCK(hargb);
      return HAL_ERROR;
  }
  __HAL_UNLOCK(hargb);
  return HAL_OK;
}

/**
  * @brief  Restore the default weak callback.
  * @param  hargb Pointer to an ARGB handle.
  * @param  CallbackID Callback identifier.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_ARGB_UnRegisterCallback(ARGB_HandleTypeDef *hargb, HAL_ARGB_CallbackIDTypeDef CallbackID)
{
  switch(CallbackID)
  {
    case HAL_ARGB_TX_CPLT_CB_ID:
      return HAL_ARGB_RegisterCallback(hargb, CallbackID, HAL_ARGB_TxCpltCallback);
    case HAL_ARGB_TX_HALF_CPLT_CB_ID:
      return HAL_ARGB_RegisterCallback(hargb, CallbackID, HAL_ARGB_TxHalfCpltCallback);
    case HAL_ARGB_ERROR_CB_ID:
      return HAL_ARGB_RegisterCallback(hargb, CallbackID, HAL_ARGB_ErrorCallback);
    case HAL_ARGB_MSPINIT_CB_ID:
      return HAL_ARGB_RegisterCallback(hargb, CallbackID, HAL_ARGB_MspInit);
    case HAL_ARGB_MSPDEINIT_CB_ID:
      return HAL_ARGB_RegisterCallback(hargb, CallbackID, HAL_ARGB_MspDeInit);
    default:
      if(hargb != NULL)
      {
        hargb->ErrorCode |= HAL_ARGB_ERROR_INVALID_CALLBACK;
      }
      return HAL_ERROR;
  }
}
#endif /* USE_HAL_ARGB_REGISTER_CALLBACKS */

/**
  * @brief  Initialize the ARGB module.
  * @note   Zero-initialize the handle before its first use. MSP must enable the
  *         ARGB clock, configure the ARGB_OUT pin and, when used, the interrupt
  *         and the DMA channel tied to the ARGB request.
  * @param  hargb Pointer to an ARGB handle.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_ARGB_Init(ARGB_HandleTypeDef *hargb)
{
  if ((hargb == NULL) || (hargb->Instance == NULL))
  {
    return HAL_ERROR;
  }
  assert_param(IS_ARGB_ALL_INSTANCE(hargb->Instance));
  assert_param(IS_ARGB_MODE(hargb->Init.Mode));
  assert_param(IS_ARGB_ENDIAN(hargb->Init.Endian));
  if((!IS_ARGB_DATA_LENGTH(hargb->Init.DataLength)) || (!IS_ARGB_PERIOD(hargb->Init.DataPeriod)) ||
     (!IS_ARGB_PERIOD(hargb->Init.T0HPeriod)) || (!IS_ARGB_PERIOD(hargb->Init.T1HPeriod)) ||
     (!IS_ARGB_RESET_PERIOD(hargb->Init.ResetPeriod)) || (!IS_ARGB_MODE(hargb->Init.Mode)) ||
     (!IS_ARGB_ENDIAN(hargb->Init.Endian)))
  {
    return HAL_ERROR;
  }
  if(hargb->State == HAL_ARGB_STATE_RESET)
  {
    hargb->Lock = HAL_UNLOCKED;
#if (USE_HAL_ARGB_REGISTER_CALLBACKS == 1U)
    hargb->TxCpltCallback     = HAL_ARGB_TxCpltCallback;
    hargb->TxHalfCpltCallback = HAL_ARGB_TxHalfCpltCallback;
    hargb->ErrorCallback      = HAL_ARGB_ErrorCallback;

    if(hargb->MspInitCallback == NULL)
    {
      hargb->MspInitCallback = HAL_ARGB_MspInit;
    }
    if(hargb->MspDeInitCallback == NULL)
    {
      hargb->MspDeInitCallback = HAL_ARGB_MspDeInit;
    }
    hargb->MspInitCallback(hargb);
#else
    HAL_ARGB_MspInit(hargb);
#endif /* USE_HAL_ARGB_REGISTER_CALLBACKS */
  }
  __HAL_LOCK(hargb);
  if((hargb->State != HAL_ARGB_STATE_RESET) && (hargb->State != HAL_ARGB_STATE_READY))
  {
    __HAL_UNLOCK(hargb);
    return HAL_BUSY;
  }
  hargb->State = HAL_ARGB_STATE_BUSY;
  ARGB_StopTransfer(hargb);
  WRITE_REG(hargb->Instance->CTLR, hargb->Init.Mode | hargb->Init.Endian);
  WRITE_REG(hargb->Instance->DAT_ARR, (uint32_t)hargb->Init.DataPeriod);
  WRITE_REG(hargb->Instance->RST_ARR, (uint32_t)hargb->Init.ResetPeriod);
  WRITE_REG(hargb->Instance->CCRL, (uint32_t)hargb->Init.T0HPeriod);
  WRITE_REG(hargb->Instance->CCRH, (uint32_t)hargb->Init.T1HPeriod);
  WRITE_REG(hargb->Instance->DAT_CYC, (uint32_t)hargb->Init.DataLength);
  WRITE_REG(hargb->Instance->DATAR, 0U);
  __HAL_ARGB_CLEAR_FLAG(hargb, ARGB_FLAG_ALL);
  hargb->pTxBuffPtr  = NULL;
  hargb->TxXferSize  = 0U;
  hargb->TxXferCount = 0U;
  hargb->ErrorCode   = HAL_ARGB_ERROR_NONE;
  hargb->State       = HAL_ARGB_STATE_READY;
  __HAL_UNLOCK(hargb);
  return HAL_OK;
}

/**
  * @brief  Deinitialize the ARGB module.
  * @param  hargb Pointer to an ARGB handle.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_ARGB_DeInit(ARGB_HandleTypeDef *hargb)
{
  if ((hargb == NULL) || (hargb->Instance == NULL))
  {
    return HAL_ERROR;
  }
  assert_param(IS_ARGB_ALL_INSTANCE(hargb->Instance));
  if (hargb->State == HAL_ARGB_STATE_RESET)
  {
    return HAL_OK;
  }
  __HAL_LOCK(hargb);
  if ((hargb->State == HAL_ARGB_STATE_BUSY_TX_DMA) && (hargb->hdmatx != NULL))
  {
    HAL_DMA_Abort(hargb->hdmatx);
  }
  ARGB_StopTransfer(hargb);
  __HAL_ARGB_CLEAR_FLAG(hargb, ARGB_FLAG_ALL);
  __HAL_RCC_ARGB_FORCE_RESET();
  __HAL_RCC_ARGB_RELEASE_RESET();
#if (USE_HAL_ARGB_REGISTER_CALLBACKS == 1U)
  hargb->MspDeInitCallback(hargb);
#else
  HAL_ARGB_MspDeInit(hargb);
#endif /* USE_HAL_ARGB_REGISTER_CALLBACKS */
  hargb->pTxBuffPtr  = NULL;
  hargb->TxXferSize  = 0U;
  hargb->TxXferCount = 0U;
  hargb->ErrorCode   = HAL_ARGB_ERROR_NONE;
  hargb->State       = HAL_ARGB_STATE_RESET;
  __HAL_UNLOCK(hargb);
  return HAL_OK;
}

/**
  * @brief  Low-level peripheral MspInit.
  * @param  hargb Pointer to an ARGB handle.
  * @retval None
  */
__weak void HAL_ARGB_MspInit(ARGB_HandleTypeDef *hargb)
{
  UNUSED(hargb);
  /* Implement this function in the user application. */
}

/**
  * @brief  Low-level peripheral MspDeInit.
  * @param  hargb Pointer to an ARGB handle.
  * @retval None
  */
__weak void HAL_ARGB_MspDeInit(ARGB_HandleTypeDef *hargb)
{
  UNUSED(hargb);
  /* Implement this function in the user application. */
}

/**
  * @brief  Enable the transmitter and leave the module idle, waiting for data.
  * @note   The transmit functions enable the transmitter themselves, so this
  *         function is only needed when the application writes DATAR directly.
  * @param  hargb Pointer to an ARGB handle.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_ARGB_Start(ARGB_HandleTypeDef *hargb)
{
  if ((hargb == NULL) || (hargb->Instance == NULL))
  {
    return HAL_ERROR;
  }
  __HAL_LOCK(hargb);
  if (hargb->State != HAL_ARGB_STATE_READY)
  {
    __HAL_UNLOCK(hargb);
    return HAL_BUSY;
  }
  __HAL_ARGB_CLEAR_FLAG(hargb, ARGB_FLAG_ALL);
  __HAL_ARGB_ENABLE(hargb);
  __HAL_UNLOCK(hargb);
  return HAL_OK;
}

/**
  * @brief  Disable the transmitter, its interrupts and the DMA request link.
  * @note   A running transfer is aborted immediately; a partial refresh cycle is
  *         left on the output line. The linked DMA transfer is aborted as well.
  * @param  hargb Pointer to an ARGB handle.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_ARGB_Stop(ARGB_HandleTypeDef *hargb)
{
  if ((hargb == NULL) || (hargb->Instance == NULL))
  {
    return HAL_ERROR;
  }
  __HAL_LOCK(hargb);
  if (hargb->State == HAL_ARGB_STATE_RESET)
  {
    __HAL_UNLOCK(hargb);
    return HAL_ERROR;
  }
  if ((hargb->State == HAL_ARGB_STATE_BUSY_TX_DMA) && (hargb->hdmatx != NULL))
  {
    HAL_DMA_Abort(hargb->hdmatx);
  }
  ARGB_StopTransfer(hargb);
  __HAL_ARGB_CLEAR_FLAG(hargb, ARGB_FLAG_ALL);
  hargb->pTxBuffPtr  = NULL;
  hargb->TxXferSize  = 0U;
  hargb->TxXferCount = 0U;
  hargb->State       = HAL_ARGB_STATE_READY;
  __HAL_UNLOCK(hargb);
  return HAL_OK;
}

/**
  * @brief  Send one refresh cycle in blocking mode.
  * @note   DATAR must be refilled inside the window between the DATAR-empty flag
  *         and the end of the byte on the wire; this loop performs the refill as
  *         soon as the flag is set. Returns after the data phase and, when the
  *         RESET code follows the data, after the RESET code as well.
  * @param  hargb Pointer to an ARGB handle.
  * @param  pData Pointer to the chain data, ordered as required by the LEDs.
  * @param  Size Number of bytes, not above Init.DataLength + 1.
  * @param  Timeout Timeout in milliseconds, or HAL_MAX_DELAY.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_ARGB_Transmit(ARGB_HandleTypeDef *hargb, uint8_t *pData, uint16_t Size, uint32_t Timeout)
{
  HAL_StatusTypeDef status;

  status = ARGB_StartTransmit(hargb, pData, Size, HAL_ARGB_STATE_BUSY_TX);
  if (status != HAL_OK)
  {
    return status;
  }
  while (hargb->TxXferCount > 0U)
  {
    if (ARGB_WaitFlag(hargb, ARGB_FLAG_TXE, Timeout) != HAL_OK)
    {
      return ARGB_TimeoutHandler(hargb);
    }
    WRITE_REG(hargb->Instance->DATAR, (uint32_t)(*hargb->pTxBuffPtr));
    hargb->pTxBuffPtr++;
    hargb->TxXferCount--;
  }
  if (ARGB_WaitFrameEnd(hargb, Timeout) != HAL_OK)
  {
    return ARGB_TimeoutHandler(hargb);
  }
  __HAL_LOCK(hargb);
  ARGB_StopTransfer(hargb);
  __HAL_ARGB_CLEAR_FLAG(hargb, ARGB_FLAG_ALL);
  hargb->pTxBuffPtr = NULL;
  hargb->TxXferSize = 0U;
  hargb->State      = HAL_ARGB_STATE_READY;
  __HAL_UNLOCK(hargb);
  return HAL_OK;
}

/**
  * @brief  Send one refresh cycle using interrupts.
  * @note   The DATAR-empty interrupt refills one byte per interrupt, which keeps
  *         every write inside the window allowed by the single-byte buffer. The
  *         data-length interrupt and, when the RESET code follows the data, the
  *         RESET interrupt report the end of the cycle.
  * @param  hargb Pointer to an ARGB handle.
  * @param  pData Pointer to the chain data, ordered as required by the LEDs.
  * @param  Size Number of bytes, not above Init.DataLength + 1.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_ARGB_Transmit_IT(ARGB_HandleTypeDef *hargb, uint8_t *pData, uint16_t Size)
{
  HAL_StatusTypeDef status;
  uint32_t it = ARGB_IT_TXE | ARGB_IT_TC;

  status = ARGB_StartTransmit(hargb, pData, Size, HAL_ARGB_STATE_BUSY_TX);
  if (status != HAL_OK)
  {
    return status;
  }
  if (hargb->Init.Mode == ARGB_MODE_DATA_FIRST)
  {
    it |= ARGB_IT_RST;
  }
  __HAL_ARGB_ENABLE_IT(hargb, it);
  return HAL_OK;
}

/**
  * @brief  Send one refresh cycle using the DMA channel of the ARGB request.
  * @note   The DMA channel configured in the MSP must use byte transfers, memory
  *         increment enabled and peripheral increment disabled. Completion is
  *         reported after the last byte and the optional RESET code have left the
  *         module, from the DMA completion callback.
  * @param  hargb Pointer to an ARGB handle.
  * @param  pData Pointer to the chain data, ordered as required by the LEDs.
  * @param  Size Number of bytes, not above Init.DataLength + 1.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_ARGB_Transmit_DMA(ARGB_HandleTypeDef *hargb, uint8_t *pData, uint16_t Size)
{
  HAL_StatusTypeDef status;

  if ((hargb == NULL) || (hargb->hdmatx == NULL) || (hargb->hdmatx->Instance == NULL))
  {
    return HAL_ERROR;
  }
  status = ARGB_StartTransmit(hargb, pData, Size, HAL_ARGB_STATE_BUSY_TX_DMA);
  if (status != HAL_OK)
  {
    return status;
  }
  hargb->hdmatx->XferCpltCallback     = ARGB_DMATransmitCplt;
  hargb->hdmatx->XferHalfCpltCallback = ARGB_DMAHalfCplt;
  hargb->hdmatx->XferErrorCallback    = ARGB_DMAError;
  __HAL_ARGB_ENABLE_DMA(hargb);
  if (HAL_DMA_Start_IT(hargb->hdmatx, (uint32_t)pData, (uint32_t)&hargb->Instance->DATAR, (uint32_t)Size) != HAL_OK)
  {
    ARGB_StopTransfer(hargb);
    __HAL_LOCK(hargb);
    hargb->pTxBuffPtr  = NULL;
    hargb->TxXferSize  = 0U;
    hargb->TxXferCount = 0U;
    hargb->State       = HAL_ARGB_STATE_READY;
    __HAL_UNLOCK(hargb);
    return HAL_ERROR;
  }
  return HAL_OK;
}

/**
  * @brief  Abort a transfer in progress and return the module to the idle state.
  * @note   The linked DMA transfer is aborted in blocking mode.
  * @param  hargb Pointer to an ARGB handle.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_ARGB_Abort(ARGB_HandleTypeDef *hargb)
{
  if ((hargb == NULL) || (hargb->Instance == NULL))
  {
    return HAL_ERROR;
  }
  __HAL_LOCK(hargb);
  if (hargb->State == HAL_ARGB_STATE_RESET)
  {
    __HAL_UNLOCK(hargb);
    return HAL_ERROR;
  }
  if ((hargb->State == HAL_ARGB_STATE_BUSY_TX_DMA) && (hargb->hdmatx != NULL))
  {
    HAL_DMA_Abort(hargb->hdmatx);
  }
  ARGB_StopTransfer(hargb);
  __HAL_ARGB_CLEAR_FLAG(hargb, ARGB_FLAG_ALL);
  hargb->pTxBuffPtr  = NULL;
  hargb->TxXferSize  = 0U;
  hargb->TxXferCount = 0U;
  hargb->State       = HAL_ARGB_STATE_READY;
  __HAL_UNLOCK(hargb);
  return HAL_OK;
}

/**
  * @brief  Abort a transfer in progress without waiting for the linked DMA abort.
  * @note   When the DMA abort procedure cannot complete immediately, the handle
  *         lock is released by the DMA abort callback.
  * @param  hargb Pointer to an ARGB handle.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_ARGB_Abort_IT(ARGB_HandleTypeDef *hargb)
{
  if ((hargb == NULL) || (hargb->Instance == NULL))
  {
    return HAL_ERROR;
  }
  __HAL_LOCK(hargb);
  if (hargb->State == HAL_ARGB_STATE_RESET)
  {
    __HAL_UNLOCK(hargb);
    return HAL_ERROR;
  }
  if (hargb->State == HAL_ARGB_STATE_BUSY_TX_DMA)
  {
    hargb->hdmatx->XferAbortCallback = ARGB_DMAAbortCplt;
    ARGB_StopTransfer(hargb);
    __HAL_ARGB_CLEAR_FLAG(hargb, ARGB_FLAG_ALL);
    if (HAL_DMA_Abort_IT(hargb->hdmatx) != HAL_OK)
    {
      /* The DMA abort completes asynchronously and ARGB_DMAAbortCplt unlocks. */
      return HAL_OK;
    }
  }
  ARGB_StopTransfer(hargb);
  __HAL_ARGB_CLEAR_FLAG(hargb, ARGB_FLAG_ALL);
  hargb->pTxBuffPtr  = NULL;
  hargb->TxXferSize  = 0U;
  hargb->TxXferCount = 0U;
  hargb->State       = HAL_ARGB_STATE_READY;
  __HAL_UNLOCK(hargb);
  return HAL_OK;
}

/**
  * @brief  Handle the enabled ARGB interrupts.
  * @note   Call from ARGB_IRQHandler(). The DATAR-empty case refills one byte and
  *         the cycle-end case closes the transfer and notifies the application.
  * @param  hargb Pointer to an ARGB handle.
  * @retval None
  */
void HAL_ARGB_IRQHandler(ARGB_HandleTypeDef *hargb)
{
  uint32_t enabled;
  uint32_t pending;

  if ((hargb == NULL) || (hargb->Instance == NULL))
  {
    return;
  }
  enabled = ARGB_IT_TO_FLAG(READ_REG(hargb->Instance->CTLR)) & ARGB_FLAG_ALL;
  pending = READ_REG(hargb->Instance->STATR) & enabled;
  if (pending == 0U)
  {
    return;
  }
  /* Clear only the captured write-1-to-clear flags before invoking user code. */
  __HAL_ARGB_CLEAR_FLAG(hargb, pending);

  if ((pending & ARGB_FLAG_TXE) != 0U)
  {
    if (hargb->TxXferCount > 0U)
    {
      WRITE_REG(hargb->Instance->DATAR, (uint32_t)(*hargb->pTxBuffPtr));
      hargb->pTxBuffPtr++;
      hargb->TxXferCount--;
    }
    if (hargb->TxXferCount == 0U)
    {
      __HAL_ARGB_DISABLE_IT(hargb, ARGB_IT_TXE);
    }
  }
  if ((pending & ARGB_FLAG_HALF) != 0U)
  {
#if (USE_HAL_ARGB_REGISTER_CALLBACKS == 1U)
    hargb->TxHalfCpltCallback(hargb);
#else
    HAL_ARGB_TxHalfCpltCallback(hargb);
#endif /* USE_HAL_ARGB_REGISTER_CALLBACKS */
  }
  if (ARGB_IsFrameEnd(hargb, pending) != 0U)
  {
    ARGB_TransmitCplt(hargb);
  }
}

/**
  * @brief  Refresh cycle complete callback.
  * @param  hargb Pointer to an ARGB handle.
  * @retval None
  */
__weak void HAL_ARGB_TxCpltCallback(ARGB_HandleTypeDef *hargb)
{
  UNUSED(hargb);
  /* Implement this function in the user application. */
}

/**
  * @brief  Half of the refresh cycle sent callback.
  * @param  hargb Pointer to an ARGB handle.
  * @retval None
  */
__weak void HAL_ARGB_TxHalfCpltCallback(ARGB_HandleTypeDef *hargb)
{
  UNUSED(hargb);
  /* Implement this function in the user application. */
}

/**
  * @brief  ARGB error callback; the module has been stopped.
  * @param  hargb Pointer to an ARGB handle.
  * @retval None
  */
__weak void HAL_ARGB_ErrorCallback(ARGB_HandleTypeDef *hargb)
{
  UNUSED(hargb);
  /* Implement this function in the user application. */
}

/**
  * @brief  Return the driver state.
  * @param  hargb Pointer to an ARGB handle.
  * @retval HAL ARGB state
  */
HAL_ARGB_StateTypeDef HAL_ARGB_GetState(const ARGB_HandleTypeDef *hargb)
{
  return hargb->State;
}

/**
  * @brief  Return the latched error code.
  * @param  hargb Pointer to an ARGB handle.
  * @retval HAL_ARGB_ERROR_x bitmask
  */
uint32_t HAL_ARGB_GetError(const ARGB_HandleTypeDef *hargb)
{
  return hargb->ErrorCode;
}

/** @} */
/** @} */

#endif /* HAL_ARGB_MODULE_ENABLED */
