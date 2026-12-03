/**
  ******************************************************************************
  * @file    ch32v407_hal_dvp.c
  * @author  MCU Application Team
  * @brief   DVP HAL module driver.
  *          This file provides firmware functions to manage the following
  *          functionalities of the CH32V407 Digital Video Port (DVP) peripheral:
  *           + Initialization and de-initialization functions
  *           + Capture, internal DMA and cropping configuration functions
  *           + Polling, interrupt and callback management functions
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
  * @note CH32V407-PORT:
  *   Derived from the corresponding STMicroelectronics STM32F4xx HAL driver
  *   source file. This file has been adapted for the CH32V407 (Qingke RISC-V3V).
  *   Uses STM32 HAL coding conventions with CH32V407-specific registers,
  *   capture semantics and peripheral control. This is not an STM32 DCMI driver.
  *   Adaptations: Copyright (c) 2026 Adapt-HAL-V407-MRRS-AI.
  ******************************************************************************
    @verbatim
  ==============================================================================
                    ##### DVP Peripheral features #####
  ==============================================================================
  [..]
    The CH32V407 Digital Video Port (DVP) provides the following features:
    (+) Parallel camera data acquisition with an 8-, 10- or 12-bit data bus.
    (+) Programmable pixel-clock sampling edge and HSYNC/VSYNC active levels.
    (+) Raw image and JPEG compressed-data reception.
    (+) Continuous or single-frame snapshot capture.
    (+) Capture of all frames, one frame out of two, or one frame out of four.
    (+) Programmable horizontal and vertical cropping window.
    (+) An internal DMA with two alternating receive-buffer addresses.
    (+) Frame-start, row/block-complete, frame-reception-complete, FIFO-overflow
        and VSYNC-end interrupt events.

  [..]
    The internal DMA alternates buffers per image row in raw mode and per
    configured DMA block in JPEG mode. The two addresses do not represent two
    complete frame buffers. Raw 10-/12-bit samples are stored in 16-bit units.

                     ##### How to use this driver #####
  ==============================================================================
  [..]
    (#) Zero-initialize a DVP_HandleTypeDef, set Instance to DVP and configure
        the Init structure to match the camera output.
        (++) Select the sampling edge, synchronization polarities, capture rate,
             data-bus width and raw/JPEG format.
        (++) In raw mode, RowNumber is the frame height and ColumnNumber is the
             number of valid pixel-clock cycles per row. RGB565 over an 8-bit
             bus requires ColumnNumber = image width * 2.
        (++) In JPEG mode, ColumnNumber specifies the DMA block length and
             RowNumber has no hardware function; it may be set to zero.

    (#) Implement HAL_DVP_MspInit() to enable the DVP clock, configure camera
        pins, and configure/enable DVP_IRQn when using interrupts. Configure the
        camera separately and call HAL_DVP_Init() before starting reception.
        Initialization leaves the handle READY and does not start capture.

    (#) If cropping is required, call HAL_DVP_ConfigCrop() and then
        HAL_DVP_EnableCrop() while the handle is READY. Keep RowNumber and
        ColumnNumber matched to the incoming raw frame. Crop horizontal values
        are expressed in pixel-clock cycles; vertical values are in rows.

    (#) Start internal-DMA capture with HAL_DVP_Start_DMA(), selecting
        DVP_MODE_CONTINUOUS or DVP_MODE_SNAPSHOT and supplying two nonzero,
        four-byte-aligned receive addresses.
        (++) Allocate sufficient storage for a complete received row or JPEG
             block at each address. The application owns buffer-size checks.
        (++) The DVP internal DMA does not require a general-purpose DMA handle.
        (++) Consume a completed buffer before the hardware reuses it.

    (#) Call HAL_DVP_IRQHandler() from DVP_IRQHandler(). Implement the required
        application callbacks:
        (++) HAL_DVP_VsyncEventCallback(): frame start (STR_FRM).
        (++) HAL_DVP_LineEventCallback(): received row/JPEG block (ROW_DONE).
        (++) HAL_DVP_FrameEventCallback(): frame reception complete (FRM_DONE).
        (++) HAL_DVP_FrameEndCallback(): VSYNC end (STP_FRM).
        (++) HAL_DVP_ErrorCallback(): FIFO overflow.
        FRM_DONE reports frame-data completion. STP_FRM only describes the
        synchronization signal and must not be used to stop DMA prematurely.
        The HAL clears captured interrupt flags before calling the callbacks.
        JPEG completion before the first observed STR_FRM is discarded;
        it does not stop a snapshot or invoke FrameEventCallback.
        FrameStarted is maintained by HAL and must not be modified by user code.

    (#) With USE_HAL_DVP_REGISTER_CALLBACKS set to 0, override the weak callback
        functions. With the option set to 1, the default callbacks are installed
        during initialization and may be replaced using HAL_DVP_RegisterCallback()
        in the states permitted by that API. Do not restart capture from an
        earlier callback while the same IRQ still has events to dispatch.

    (#) HAL_DVP_Start() and HAL_DVP_Start_IT() start reception without internal
        DMA. The application must drain the receive FIFO. HAL_DVP_PollForEvent()
        waits for an event in polling mode; it does not copy image data and
        requires a working HAL_GetTick() for finite timeouts.

    (#) HAL_DVP_ChangeMemory() may update an inactive DMA address. Complete the
        update before the next hardware switch. DVP_DMA_BUFFER1 is a register
        mask, not the array index 1.

    (#) Call HAL_DVP_Stop() before reconfiguration or to recover from an error.
        Stop aborts reception immediately; it does not wait for a complete frame.
        Use HAL_DVP_GetState() and HAL_DVP_GetError() to inspect driver status.

    (#) Low-level register macros bypass the handle state machine. Serialize
        their use with IRQ processing. The HAL handle lock is neither an RTOS
        mutex nor a hardware-DMA synchronization mechanism.
  @endverbatim
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_hal.h"

#ifdef HAL_DVP_MODULE_ENABLED

/** @addtogroup CH32V407_HAL_Driver
  * @{
  */
/** @addtogroup DVP
  * @{
  */
/**
  @verbatim
  ============================================================================
                         ##### How to use this driver #####
  ============================================================================
  (#) Zero-initialize a DVP_HandleTypeDef, set Instance = DVP and fill Init.
  (#) Override HAL_DVP_MspInit to enable the clock, configure camera pins and
      enable DVP_IRQn. Call HAL_DVP_Init. Configure/enable crop if required.
  (#) Call HAL_DVP_Start_DMA with two word-aligned buffers. In raw mode each
      buffer must hold one complete row (10/12-bit samples occupy 16 bits).
      In JPEG mode each buffer must hold the configured DMA block.
  (#) Call HAL_DVP_IRQHandler from the application's DVP interrupt handler.
      Consume completed rows/blocks before hardware reuses their buffers.
      FRM_DONE reports frame data completion, including in the WCH JPEG
      example. STP_FRM only reports VSYNC end; it must not stop DMA early.
  (#) Call HAL_DVP_Stop before reconfiguration or to recover from an error.
  (#) Low-level macros bypass the handle state machine. Serialize them with
      IRQ processing and use them only when their hardware preconditions hold.
      The HAL lock is not an RTOS mutex or interrupt critical section.
  @endverbatim
  */

/* Private functions ---------------------------------------------------------*/
static void DVP_StopTransfer(DVP_HandleTypeDef *hdvp)
{
  /* Abort reception without waiting for the external frame to finish.
     An ENABLE clear alone may not immediately stop active reception.
     Keep the receiver reset until DVP_Start releases receiver/FIFO reset.
     Do not reset the whole peripheral: preserve format, crop and DMA addresses. */
  WRITE_REG(hdvp->Instance->IER, 0U);
  __HAL_DVP_DISABLE_DMA(hdvp);
  __HAL_DVP_FORCE_RECEIVE_RESET(hdvp);
  __HAL_DVP_DISABLE(hdvp);
  hdvp->FrameStarted = 0U;
}

/* JPEG reception may report the preceding frame end before the first
   STR_FRM after enable. It must not complete the new acquisition.
   Read raw flags so tracking also works when STR_FRM IRQ is masked. */
static uint32_t DVP_FilterFrameEvent(DVP_HandleTypeDef *hdvp, uint32_t Flags)
{
  if((Flags & DVP_FLAG_STR_FRM) != 0U)
  {
    hdvp->FrameStarted = 1U;
  }
  if((hdvp->Init.JPEGMode == DVP_JPEG_ENABLE) && (hdvp->FrameStarted == 0U))
  {
    Flags &= ~DVP_FLAG_FRM_DONE;
  }
  return Flags;
}

static uint32_t DVP_IsSnapshotComplete(const DVP_HandleTypeDef *hdvp, uint32_t Flags)
{
  if((hdvp->Instance->CR1 & DVP_CR1_RB_DVP_CM_Msk) == 0U)
  {
    return 0U;
  }
  return Flags & DVP_IT_FRM_DONE;
}

static HAL_StatusTypeDef DVP_Start(DVP_HandleTypeDef *hdvp, uint32_t Mode, uint32_t Address0, uint32_t Address1,
                                   uint32_t DMAEnable, uint32_t ITEnable)
{
  if((hdvp == NULL) || (hdvp->Instance == NULL) || !IS_DVP_CAPTURE_MODE(Mode))
  {
    return HAL_ERROR;
  }
  assert_param(IS_DVP_CAPTURE_MODE(Mode));
  if((DMAEnable != 0U) && (!IS_DVP_DMA_ADDRESS(Address0) || !IS_DVP_DMA_ADDRESS(Address1)))
  {
    return HAL_ERROR;
  }
  __HAL_LOCK(hdvp);
  if(hdvp->State != HAL_DVP_STATE_READY)
  {
    __HAL_UNLOCK(hdvp);
    return HAL_BUSY;
  }
  __HAL_DVP_DISABLE(hdvp);
  WRITE_REG(hdvp->Instance->IER, 0U);
  /* Reset the receiver and FIFO before starting a new acquisition. */
  __HAL_DVP_MODIFY_CR1(hdvp, DVP_CR1_RB_DVP_DMA_ENABLE_Msk | DVP_CR1_RB_DVP_CM_Msk,
                       Mode | DVP_CR1_RB_DVP_RCV_CLR_Msk | DVP_CR1_RB_DVP_ALL_CLR_Msk);
  __HAL_DVP_MODIFY_CR1(hdvp, DVP_CR1_RB_DVP_RCV_CLR_Msk | DVP_CR1_RB_DVP_ALL_CLR_Msk, 0U);
  __HAL_DVP_CLEAR_FLAG(hdvp, DVP_IT_ALL);
  if(DMAEnable != 0U)
  {
    WRITE_REG(hdvp->Instance->DMA_BUF0, Address0);
    WRITE_REG(hdvp->Instance->DMA_BUF1, Address1);
    __HAL_DVP_ENABLE_DMA(hdvp);
  }
  hdvp->FrameStarted = 0U;
  hdvp->ErrorCode = HAL_DVP_ERROR_NONE;
  hdvp->State     = HAL_DVP_STATE_BUSY;
  if(ITEnable != 0U)
  {
    __HAL_DVP_ENABLE_IT(hdvp, DVP_IT_ALL);
  }
  __HAL_UNLOCK(hdvp);
  __HAL_DVP_ENABLE(hdvp);
  return HAL_OK;
}

/* Exported functions --------------------------------------------------------*/
#if (USE_HAL_DVP_REGISTER_CALLBACKS == 1U)
/**
  * @brief  Register a user DVP callback.
  * @param  hdvp Pointer to a DVP handle.
  * @param  CallbackID Callback identifier.
  * @param  pCallback User callback function.
  * @note   In RESET, only MSP callbacks may be registered. In READY all
  *         callbacks may be registered. Registration is rejected while busy.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DVP_RegisterCallback(DVP_HandleTypeDef *hdvp, HAL_DVP_CallbackIDTypeDef CallbackID,
                                           pDVP_CallbackTypeDef pCallback)
{
  if(hdvp == NULL)
  {
    return HAL_ERROR;
  }
  if(pCallback == NULL)
  {
    hdvp->ErrorCode |= HAL_DVP_ERROR_INVALID_CALLBACK;
    return HAL_ERROR;
  }
  __HAL_LOCK(hdvp);
  if((hdvp->State != HAL_DVP_STATE_READY) &&
     !((hdvp->State == HAL_DVP_STATE_RESET) &&
       ((CallbackID == HAL_DVP_MSPINIT_CB_ID) || (CallbackID == HAL_DVP_MSPDEINIT_CB_ID))))
  {
    hdvp->ErrorCode |= HAL_DVP_ERROR_INVALID_CALLBACK;
    __HAL_UNLOCK(hdvp);
    return HAL_ERROR;
  }
  switch(CallbackID)
  {
    case HAL_DVP_FRAME_EVENT_CB_ID:
      hdvp->FrameEventCallback = pCallback;
      break;
    case HAL_DVP_VSYNC_EVENT_CB_ID:
      hdvp->VsyncEventCallback = pCallback;
      break;
    case HAL_DVP_LINE_EVENT_CB_ID:
      hdvp->LineEventCallback = pCallback;
      break;
    case HAL_DVP_FRAME_END_CB_ID:
      hdvp->FrameEndCallback = pCallback;
      break;
    case HAL_DVP_ERROR_CB_ID:
      hdvp->ErrorCallback = pCallback;
      break;
    case HAL_DVP_MSPINIT_CB_ID:
      hdvp->MspInitCallback = pCallback;
      break;
    case HAL_DVP_MSPDEINIT_CB_ID:
      hdvp->MspDeInitCallback = pCallback;
      break;
    default:
      hdvp->ErrorCode |= HAL_DVP_ERROR_INVALID_CALLBACK;
      __HAL_UNLOCK(hdvp);
      return HAL_ERROR;
  }
  __HAL_UNLOCK(hdvp);
  return HAL_OK;
}

/**
  * @brief  Restore the default weak callback.
  * @param  hdvp Pointer to a DVP handle.
  * @param  CallbackID Callback identifier.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DVP_UnRegisterCallback(DVP_HandleTypeDef *hdvp, HAL_DVP_CallbackIDTypeDef CallbackID)
{
  switch(CallbackID)
  {
    case HAL_DVP_FRAME_EVENT_CB_ID:
      return HAL_DVP_RegisterCallback(hdvp, CallbackID, HAL_DVP_FrameEventCallback);
    case HAL_DVP_VSYNC_EVENT_CB_ID:
      return HAL_DVP_RegisterCallback(hdvp, CallbackID, HAL_DVP_VsyncEventCallback);
    case HAL_DVP_LINE_EVENT_CB_ID:
      return HAL_DVP_RegisterCallback(hdvp, CallbackID, HAL_DVP_LineEventCallback);
    case HAL_DVP_FRAME_END_CB_ID:
      return HAL_DVP_RegisterCallback(hdvp, CallbackID, HAL_DVP_FrameEndCallback);
    case HAL_DVP_ERROR_CB_ID:
      return HAL_DVP_RegisterCallback(hdvp, CallbackID, HAL_DVP_ErrorCallback);
    case HAL_DVP_MSPINIT_CB_ID:
      return HAL_DVP_RegisterCallback(hdvp, CallbackID, HAL_DVP_MspInit);
    case HAL_DVP_MSPDEINIT_CB_ID:
      return HAL_DVP_RegisterCallback(hdvp, CallbackID, HAL_DVP_MspDeInit);
    default:
      if(hdvp != NULL)
      {
        hdvp->ErrorCode |= HAL_DVP_ERROR_INVALID_CALLBACK;
      }
      return HAL_ERROR;
  }
}
#endif /* USE_HAL_DVP_REGISTER_CALLBACKS */

/**
  * @brief  Initialize the DVP peripheral.
  * @note   Zero-initialize the handle before its first use. MSP must enable the DVP clock and configure GPIO/PFIC.
  * @param  hdvp Pointer to a DVP handle.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DVP_Init(DVP_HandleTypeDef *hdvp)
{
  if((hdvp == NULL) || (hdvp->Instance == NULL))
  {
    return HAL_ERROR;
  }
  assert_param(IS_DVP_ALL_INSTANCE(hdvp->Instance));
  assert_param(IS_DVP_PCKPOLARITY(hdvp->Init.PCKPolarity));
  assert_param(IS_DVP_HSPOLARITY(hdvp->Init.HSPolarity));
  assert_param(IS_DVP_VSPOLARITY(hdvp->Init.VSPolarity));
  assert_param(IS_DVP_CAPTURE_RATE(hdvp->Init.CaptureRate));
  assert_param(IS_DVP_EXTENDED_DATA(hdvp->Init.ExtendedDataMode));
  assert_param(IS_DVP_JPEG_MODE(hdvp->Init.JPEGMode));
  if((!IS_DVP_PCKPOLARITY(hdvp->Init.PCKPolarity)) || (!IS_DVP_HSPOLARITY(hdvp->Init.HSPolarity)) ||
     (!IS_DVP_VSPOLARITY(hdvp->Init.VSPolarity)) || (!IS_DVP_CAPTURE_RATE(hdvp->Init.CaptureRate)) ||
     (!IS_DVP_EXTENDED_DATA(hdvp->Init.ExtendedDataMode)) || (!IS_DVP_JPEG_MODE(hdvp->Init.JPEGMode)) ||
     (hdvp->Init.RowNumber > DVP_ROW_NUM_RB_DVP_ROW_NUM_Msk) ||
     ((hdvp->Init.RowNumber == 0U) && (hdvp->Init.JPEGMode == DVP_JPEG_DISABLE)) ||
     (hdvp->Init.ColumnNumber == 0U) || (hdvp->Init.ColumnNumber > DVP_COL_NUM_RB_DVP_COL_NUM_Msk))
  {
    return HAL_ERROR;
  }
  if(hdvp->State == HAL_DVP_STATE_RESET)
  {
    hdvp->Lock = HAL_UNLOCKED;
#if (USE_HAL_DVP_REGISTER_CALLBACKS == 1U)
    hdvp->FrameEventCallback = HAL_DVP_FrameEventCallback;
    hdvp->VsyncEventCallback = HAL_DVP_VsyncEventCallback;
    hdvp->LineEventCallback  = HAL_DVP_LineEventCallback;
    hdvp->FrameEndCallback   = HAL_DVP_FrameEndCallback;
    hdvp->ErrorCallback      = HAL_DVP_ErrorCallback;

    if(hdvp->MspInitCallback == NULL)
    {
      hdvp->MspInitCallback = HAL_DVP_MspInit;
    }
    if(hdvp->MspDeInitCallback == NULL)
    {
      hdvp->MspDeInitCallback = HAL_DVP_MspDeInit;
    }
#endif
#if (USE_HAL_DVP_REGISTER_CALLBACKS == 1U)
    hdvp->MspInitCallback(hdvp);
#else
    HAL_DVP_MspInit(hdvp);
#endif
  }
  __HAL_LOCK(hdvp);
  if(hdvp->State == HAL_DVP_STATE_BUSY)
  {
    __HAL_UNLOCK(hdvp);
    return HAL_BUSY;
  }
  hdvp->State = HAL_DVP_STATE_BUSY;
  __HAL_DVP_DISABLE(hdvp);
  WRITE_REG(hdvp->Instance->IER, 0U);
  __HAL_DVP_MODIFY_CR1(hdvp, 0xFFU, DVP_CR1_RB_DVP_ALL_CLR_Msk | DVP_CR1_RB_DVP_RCV_CLR_Msk);
  WRITE_REG(hdvp->Instance->CR0, (uint8_t)(hdvp->Init.PCKPolarity | hdvp->Init.HSPolarity | hdvp->Init.VSPolarity | hdvp->Init.ExtendedDataMode | hdvp->Init.JPEGMode));
  __HAL_DVP_MODIFY_CR1(hdvp, 0xFFU, hdvp->Init.CaptureRate);
  WRITE_REG(hdvp->Instance->ROW_NUM, (uint16_t)hdvp->Init.RowNumber);
  WRITE_REG(hdvp->Instance->COL_NUM, (uint16_t)hdvp->Init.ColumnNumber);
  WRITE_REG(hdvp->Instance->DMA_BUF0, 0U);
  WRITE_REG(hdvp->Instance->DMA_BUF1, 0U);
  WRITE_REG(hdvp->Instance->HOFFCNT, 0U);
  WRITE_REG(hdvp->Instance->VST, 0U);
  WRITE_REG(hdvp->Instance->CAPCNT, 0U);
  WRITE_REG(hdvp->Instance->VLINE, 0U);
  __HAL_DVP_CLEAR_FLAG(hdvp, DVP_IT_ALL);
  hdvp->FrameStarted = 0U;
  hdvp->ErrorCode = HAL_DVP_ERROR_NONE;
  hdvp->State     = HAL_DVP_STATE_READY;
  __HAL_UNLOCK(hdvp);
  return HAL_OK;
}

/**
  * @brief  Deinitialize the DVP peripheral.
  * @param  hdvp Pointer to a DVP handle.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DVP_DeInit(DVP_HandleTypeDef *hdvp)
{
  if((hdvp == NULL) || (hdvp->Instance == NULL))
  {
    return HAL_ERROR;
  }
  assert_param(IS_DVP_ALL_INSTANCE(hdvp->Instance));
  if(hdvp->State == HAL_DVP_STATE_RESET)
  {
    return HAL_OK;
  }
  __HAL_LOCK(hdvp);
  DVP_StopTransfer(hdvp);
  __HAL_RCC_DVP_FORCE_RESET();
  __HAL_RCC_DVP_RELEASE_RESET();
#if (USE_HAL_DVP_REGISTER_CALLBACKS == 1U)
  hdvp->MspDeInitCallback(hdvp);
#else
  HAL_DVP_MspDeInit(hdvp);
#endif
  hdvp->FrameStarted = 0U;
  hdvp->ErrorCode = HAL_DVP_ERROR_NONE;
  hdvp->State     = HAL_DVP_STATE_RESET;
  __HAL_UNLOCK(hdvp);
  return HAL_OK;
}

/**
  * @brief  Low-level peripheral MspInit.
  * @param  hdvp Pointer to a DVP handle.
  * @retval None
  */
__weak void HAL_DVP_MspInit(DVP_HandleTypeDef *hdvp)
{
  UNUSED(hdvp);
  /* Implement this function in the user application. */
}

/**
  * @brief  Low-level peripheral MspDeInit.
  * @param  hdvp Pointer to a DVP handle.
  * @retval None
  */
__weak void HAL_DVP_MspDeInit(DVP_HandleTypeDef *hdvp)
{
  UNUSED(hdvp);
  /* Implement this function in the user application. */
}

/**
  * @brief  Frame reception complete (FRM_DONE).
  * @note   With internal DMA enabled, RM describes this as the last data written to RAM.
  *         Without DMA the application remains responsible for reading received data.
  *         Snapshot completion stops and resets reception before this callback;
  *         the hardware row counter is therefore not retained.
  * @param  hdvp Pointer to a DVP handle.
  * @retval None
  */
__weak void HAL_DVP_FrameEventCallback(DVP_HandleTypeDef *hdvp)
{
  UNUSED(hdvp);
  /* Implement this function in the user application. */
}

/**
  * @brief  Start-of-frame event.
  * @param  hdvp Pointer to a DVP handle.
  * @retval None
  */
__weak void HAL_DVP_VsyncEventCallback(DVP_HandleTypeDef *hdvp)
{
  UNUSED(hdvp);
  /* Implement this function in the user application. */
}

/**
  * @brief  End-of-row event (JPEG: DMA block ready).
  * @param  hdvp Pointer to a DVP handle.
  * @retval None
  */
__weak void HAL_DVP_LineEventCallback(DVP_HandleTypeDef *hdvp)
{
  UNUSED(hdvp);
  /* Implement this function in the user application. */
}

/**
  * @brief  VSYNC end-of-frame event.
  * @param  hdvp Pointer to a DVP handle.
  * @retval None
  */
__weak void HAL_DVP_FrameEndCallback(DVP_HandleTypeDef *hdvp)
{
  UNUSED(hdvp);
  /* Implement this function in the user application. */
}

/**
  * @brief  FIFO overflow callback; capture has been stopped.
  * @param  hdvp Pointer to a DVP handle.
  * @retval None
  */
__weak void HAL_DVP_ErrorCallback(DVP_HandleTypeDef *hdvp)
{
  UNUSED(hdvp);
  /* Implement this function in the user application. */
}

/**
  * @brief  Start capture without interrupts or DMA.
  * @note   Polling mode requires the application to drain DR in time; use PollForEvent to finish a snapshot.
  * @param  hdvp Pointer to a DVP handle.
  * @param  Mode DVP_MODE_CONTINUOUS or DVP_MODE_SNAPSHOT.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DVP_Start(DVP_HandleTypeDef *hdvp, uint32_t Mode)
{
  return DVP_Start(hdvp, Mode, 0U, 0U, 0U, 0U);
}

/**
  * @brief  Start capture with interrupt callbacks.
  * @note   DMA is disabled; the application must drain DR before the FIFO overflows.
  * @param  hdvp Pointer to a DVP handle.
  * @param  Mode DVP_MODE_CONTINUOUS or DVP_MODE_SNAPSHOT.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DVP_Start_IT(DVP_HandleTypeDef *hdvp, uint32_t Mode)
{
  return DVP_Start(hdvp, Mode, 0U, 0U, 0U, 1U);
}

/**
  * @brief  Start internal DMA capture with interrupt callbacks.
  * @note   DMA alternates buffers per row in raw mode, per programmed block in JPEG.
  *         These are absolute byte addresses, not lengths or offsets. Both registers
  *         are written on every start; addresses set by ChangeMemory before start are replaced.
  *         Service completed buffers before reuse. The driver does not assemble a full frame
  *         or automatically advance either buffer address through a frame-sized allocation.
  *         The caller owns buffer capacity and address accessibility checks.
  * @param  hdvp Pointer to a DVP handle.
  * @param  Mode DVP_MODE_CONTINUOUS or DVP_MODE_SNAPSHOT.
  * @param  Address0 Word-aligned DMA buffer 0 address.
  * @param  Address1 Word-aligned DMA buffer 1 address.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DVP_Start_DMA(DVP_HandleTypeDef *hdvp, uint32_t Mode, uint32_t Address0, uint32_t Address1)
{
  return DVP_Start(hdvp, Mode, Address0, Address1, 1U, 1U);
}

/**
  * @brief  Stop capture and disable DMA/interrupts.
  * @note   Immediate abort: receiver reset is held until the next start/init.
  *         A partial frame is discarded; ErrorCode is preserved.
  *         Receiver reset clears the hardware row counter. Do not use ROW_CNT
  *         after Stop or snapshot completion to obtain the completed frame height.
  * @param  hdvp Pointer to a DVP handle.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DVP_Stop(DVP_HandleTypeDef *hdvp)
{
  if((hdvp == NULL) || (hdvp->Instance == NULL))
  {
    return HAL_ERROR;
  }
  __HAL_LOCK(hdvp);
  if(hdvp->State == HAL_DVP_STATE_RESET)
  {
    __HAL_UNLOCK(hdvp);
    return HAL_ERROR;
  }
  DVP_StopTransfer(hdvp);
  __HAL_DVP_CLEAR_FLAG(hdvp, DVP_IT_ALL);
  hdvp->State = HAL_DVP_STATE_READY;
  __HAL_UNLOCK(hdvp);
  return HAL_OK;
}

/**
  * @brief  Configure the capture window.
  * @note   Sizes are encoded as N-1. Call while READY; offsets are written without adjustment.
  *         ROW_NUM/COL_NUM must still describe the sensor output, not the cropped dimensions.
  *         Horizontal units are input HCLK cycles, not necessarily image pixels.
  *         This function configures the window but does not enable it.
  * @param  hdvp Pointer to a DVP handle.
  * @param  X0 Horizontal offset in HCLK cycles, 0..16383.
  * @param  Y0 Vertical start line, 0..8191.
  * @param  XSize Captured HCLK cycles per line, 1..16384.
  * @param  YSize Captured lines, 1..16384.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DVP_ConfigCrop(DVP_HandleTypeDef *hdvp, uint32_t X0, uint32_t Y0, uint32_t XSize, uint32_t YSize)
{
  if((hdvp == NULL) || (hdvp->Instance == NULL))
  {
    return HAL_ERROR;
  }
  if((X0 > DVP_HOFFCNT_MAX) || (Y0 > DVP_VST_MAX) || (XSize == 0U) || (XSize > (DVP_CAPCNT_MAX + 1U)) || (YSize == 0U) ||
     (YSize > (DVP_VLINE_MAX + 1U)))
  {
    return HAL_ERROR;
  }
  __HAL_LOCK(hdvp);
  if(hdvp->State != HAL_DVP_STATE_READY)
  {
    __HAL_UNLOCK(hdvp);
    return HAL_BUSY;
  }
  WRITE_REG(hdvp->Instance->HOFFCNT, (uint16_t)X0);
  WRITE_REG(hdvp->Instance->VST, (uint16_t)Y0);
  WRITE_REG(hdvp->Instance->CAPCNT, (uint16_t)(XSize - 1U));
  WRITE_REG(hdvp->Instance->VLINE, (uint16_t)(YSize - 1U));
  __HAL_UNLOCK(hdvp);
  return HAL_OK;
}

/**
  * @brief  Enable the capture window.
  * @note   Call HAL_DVP_ConfigCrop first to select the intended window.
  *         Zero CAPCNT/VLINE values encode one sample/line, not an empty window.
  * @param  hdvp Pointer to a DVP handle.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DVP_EnableCrop(DVP_HandleTypeDef *hdvp)
{
  if((hdvp == NULL) || (hdvp->Instance == NULL))
  {
    return HAL_ERROR;
  }
  __HAL_LOCK(hdvp);
  if(hdvp->State != HAL_DVP_STATE_READY)
  {
    __HAL_UNLOCK(hdvp);
    return HAL_BUSY;
  }
  /* Zero encodes one sample/line, not an empty window. Configure the crop
     explicitly before enabling it; reset register values describe 1 x 1. */
  __HAL_DVP_MODIFY_CR1(hdvp, 0U, DVP_CR1_RB_DVP_CROP_Msk);
  __HAL_UNLOCK(hdvp);
  return HAL_OK;
}

/**
  * @brief  Disable the crop window.
  * @param  hdvp Pointer to a DVP handle.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DVP_DisableCrop(DVP_HandleTypeDef *hdvp)
{
  if((hdvp == NULL) || (hdvp->Instance == NULL))
  {
    return HAL_ERROR;
  }
  __HAL_LOCK(hdvp);
  if(hdvp->State != HAL_DVP_STATE_READY)
  {
    __HAL_UNLOCK(hdvp);
    return HAL_BUSY;
  }
  __HAL_DVP_MODIFY_CR1(hdvp, DVP_CR1_RB_DVP_CROP_Msk, 0U);
  __HAL_UNLOCK(hdvp);
  return HAL_OK;
}

/**
  * @brief  Change a DMA buffer address.
  * @note   During capture call only for the inactive buffer in the row/block callback. Complete before the next switch;
  * the HAL lock cannot stop hardware.
  * @param  hdvp Pointer to a DVP handle.
  * @param  Address Word-aligned DMA buffer address.
  * @param  Buffer DVP_DMA_BUFFER0 or DVP_DMA_BUFFER1.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DVP_ChangeMemory(DVP_HandleTypeDef *hdvp, uint32_t Address, uint32_t Buffer)
{
  if((hdvp == NULL) || (hdvp->Instance == NULL) || !IS_DVP_DMA_ADDRESS(Address) ||
     ((Buffer != DVP_DMA_BUFFER0) && (Buffer != DVP_DMA_BUFFER1)))
  {
    return HAL_ERROR;
  }
  __HAL_LOCK(hdvp);
  if((hdvp->State != HAL_DVP_STATE_READY) && (hdvp->State != HAL_DVP_STATE_BUSY))
  {
    __HAL_UNLOCK(hdvp);
    return HAL_ERROR;
  }
  /* Snapshot hardware can clear ENABLE before software handles completion.
       Keep the current buffer protected until the HAL transfer is completed. */
  if(((hdvp->State == HAL_DVP_STATE_BUSY) || (READ_BIT(hdvp->Instance->CR0, DVP_CR0_RB_DVP_ENABLE_Msk) != 0U)) &&
     (__HAL_DVP_GET_CURRENT_BUFFER(hdvp) == Buffer))
  {
    __HAL_UNLOCK(hdvp);
    return HAL_BUSY;
  }
  if(Buffer == DVP_DMA_BUFFER0)
  {
    WRITE_REG(hdvp->Instance->DMA_BUF0, Address);
  }
  else
  {
    WRITE_REG(hdvp->Instance->DMA_BUF1, Address);
  }
  __HAL_UNLOCK(hdvp);
  return HAL_OK;
}

/**
  * @brief  Wait for one capture event in polling mode.
  * @note   Poll FRM_DONE to finish raw or JPEG snapshots. This function does not drain the FIFO.
  *         FIFO overflow is an error, not a selectable successful event.
  * @param  hdvp Pointer to a DVP handle.
  * @param  Event One DVP_FLAG_STR_FRM/ROW_DONE/FRM_DONE/STP_FRM event.
  * @param  Timeout Timeout in milliseconds, or HAL_MAX_DELAY.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DVP_PollForEvent(DVP_HandleTypeDef *hdvp, uint32_t Event, uint32_t Timeout)
{
  uint32_t tickstart;
  uint32_t flags;
  uint32_t events;
  if((hdvp == NULL) || (hdvp->Instance == NULL) || (Event == 0U) ||
     ((Event & ~(DVP_FLAG_STR_FRM | DVP_FLAG_ROW_DONE | DVP_FLAG_FRM_DONE | DVP_FLAG_STP_FRM)) != 0U) ||
     ((Event & (Event - 1U)) != 0U))
  {
    return HAL_ERROR;
  }
  __HAL_LOCK(hdvp);
  if((hdvp->State != HAL_DVP_STATE_BUSY) || (hdvp->Instance->IER != 0U))
  {
    __HAL_UNLOCK(hdvp);
    return HAL_ERROR;
  }
  tickstart = HAL_GetTick();
  for(;;)
  {
    flags = READ_REG(hdvp->Instance->IFR);
    events = DVP_FilterFrameEvent(hdvp, flags);
    if((flags & DVP_FLAG_FIFO_OV) != 0U)
    {
      DVP_StopTransfer(hdvp);
      __HAL_DVP_CLEAR_FLAG(hdvp, DVP_FLAG_FIFO_OV);
      hdvp->ErrorCode |= HAL_DVP_ERROR_OVR;
      hdvp->State = HAL_DVP_STATE_ERROR;
      __HAL_UNLOCK(hdvp);
      return HAL_ERROR;
    }
    if(((flags & DVP_FLAG_FRM_DONE) != 0U) && ((events & DVP_FLAG_FRM_DONE) == 0U))
    {
      __HAL_DVP_CLEAR_FLAG(hdvp, DVP_FLAG_FRM_DONE);
    }
    if((events & Event) != 0U)
    {
      break;
    }
    if((Timeout != HAL_MAX_DELAY) && ((Timeout == 0U) || ((HAL_GetTick() - tickstart) >= Timeout)))
    {
      DVP_StopTransfer(hdvp);
      hdvp->ErrorCode |= HAL_DVP_ERROR_TIMEOUT;
      hdvp->State = HAL_DVP_STATE_TIMEOUT;
      __HAL_UNLOCK(hdvp);
      return HAL_TIMEOUT;
    }
  }
  __HAL_DVP_CLEAR_FLAG(hdvp, Event);
  if(DVP_IsSnapshotComplete(hdvp, Event) != 0U)
  {
    DVP_StopTransfer(hdvp);
    hdvp->State = HAL_DVP_STATE_READY;
  }
  __HAL_UNLOCK(hdvp);
  return HAL_OK;
}

/**
  * @brief  Handle all enabled DVP interrupts.
  * @note   Callbacks describe captured IRQ flags. FrameEventCallback is dispatched last
  *         and may restart a completed snapshot. Earlier callbacks must not restart capture.
  * @param  hdvp Pointer to a DVP handle.
  * @retval None
  */
void HAL_DVP_IRQHandler(DVP_HandleTypeDef *hdvp)
{
  uint32_t flags;
  uint32_t events;
  uint32_t pending;
  uint32_t complete;
  if((hdvp == NULL) || (hdvp->Instance == NULL))
  {
    return;
  }
  flags = READ_REG(hdvp->Instance->IFR);
  pending = flags & hdvp->Instance->IER & DVP_IT_ALL;
  if(pending == 0U)
  {
    return;
  }
  events = DVP_FilterFrameEvent(hdvp, flags);
  /* Clear even an ignored startup completion so it cannot retrigger. */
  __HAL_DVP_CLEAR_FLAG(hdvp, pending);
  if((pending & DVP_IT_FIFO_OV) != 0U)
  {
    DVP_StopTransfer(hdvp);
    hdvp->ErrorCode |= HAL_DVP_ERROR_OVR;
    hdvp->State = HAL_DVP_STATE_ERROR;
#if (USE_HAL_DVP_REGISTER_CALLBACKS == 1U)
    hdvp->ErrorCallback(hdvp);
#else
    HAL_DVP_ErrorCallback(hdvp);
#endif
    return;
  }
  pending &= events;
  complete = DVP_IsSnapshotComplete(hdvp, pending);
  if(complete != 0U)
  {
    DVP_StopTransfer(hdvp);
    hdvp->State = HAL_DVP_STATE_READY;
  }
  if((pending & DVP_IT_STR_FRM) != 0U)
  {
#if (USE_HAL_DVP_REGISTER_CALLBACKS == 1U)
    hdvp->VsyncEventCallback(hdvp);
#else
    HAL_DVP_VsyncEventCallback(hdvp);
#endif
  }
  if((pending & DVP_IT_ROW_DONE) != 0U)
  {
#if (USE_HAL_DVP_REGISTER_CALLBACKS == 1U)
    hdvp->LineEventCallback(hdvp);
#else
    HAL_DVP_LineEventCallback(hdvp);
#endif
  }
  if((pending & DVP_IT_STP_FRM) != 0U)
  {
#if (USE_HAL_DVP_REGISTER_CALLBACKS == 1U)
    hdvp->FrameEndCallback(hdvp);
#else
    HAL_DVP_FrameEndCallback(hdvp);
#endif
  }
  if((pending & DVP_IT_FRM_DONE) != 0U)
  {
#if (USE_HAL_DVP_REGISTER_CALLBACKS == 1U)
    hdvp->FrameEventCallback(hdvp);
#else
    HAL_DVP_FrameEventCallback(hdvp);
#endif
  }
}

/**
  * @brief  Return the driver state.
  * @param  hdvp Pointer to a DVP handle.
  * @retval HAL DVP state
  */
HAL_DVP_StateTypeDef HAL_DVP_GetState(const DVP_HandleTypeDef *hdvp)
{
  return hdvp->State;
}

/**
  * @brief  Return the latched error code.
  * @param  hdvp Pointer to a DVP handle.
  * @retval HAL_DVP_ERROR_x bitmask
  */
uint32_t HAL_DVP_GetError(const DVP_HandleTypeDef *hdvp)
{
  return hdvp->ErrorCode;
}

/** @} */
/** @} */

#endif /* HAL_DVP_MODULE_ENABLED */
