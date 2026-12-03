/**
  ******************************************************************************
  * @file    ch32v407_hal_dvp.h
  * @author  MCU Application Team
  * @brief   Header file of the CH32V407 DVP HAL module.
  *          This file contains the exported types, constants, macros and
  *          function prototypes of the DVP HAL driver.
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
  */


#ifndef __CH32V407_HAL_DVP_H
#define __CH32V407_HAL_DVP_H
#ifdef __cplusplus
extern "C" {
#endif
#include "ch32v407_hal_def.h"

/** @addtogroup CH32V407_HAL_Driver
  * @{
  */
/** @defgroup DVP DVP
  * @brief DVP HAL module driver
  * @{
  */
/* Exported types ------------------------------------------------------------*/
typedef struct
{
  uint32_t PCKPolarity;      /*!< Sampling edge: DVP_PCKPOLARITY_x. */
  uint32_t HSPolarity;       /*!< HSYNC data-valid level: DVP_HSPOLARITY_x. */
  uint32_t VSPolarity;       /*!< VSYNC data-valid level: DVP_VSPOLARITY_x. */
  uint32_t CaptureRate;      /*!< DVP_CR_ALL_FRAME / ALTERNATE_2_FRAME / ALTERNATE_4_FRAME. */
  uint32_t ExtendedDataMode; /*!< DVP_EXTEND_DATA_8B / 10B / 12B. */
  uint32_t JPEGMode;         /*!< DVP_JPEG_DISABLE or DVP_JPEG_ENABLE. */
  uint32_t RowNumber;        /*!< Raw: SENSOR rows per frame, 1..65535, also when cropping. Ignored in JPEG. */
  uint32_t ColumnNumber;     /*!< Raw: SENSOR HCLK cycles per row, also when cropping. JPEG: DMA block length. 1..65535. */
} DVP_InitTypeDef;

typedef enum
{
  HAL_DVP_STATE_RESET = 0x00U,
  HAL_DVP_STATE_READY = 0x01U,
  HAL_DVP_STATE_BUSY = 0x02U,
  HAL_DVP_STATE_TIMEOUT = 0x03U,
  HAL_DVP_STATE_ERROR = 0x04U
} HAL_DVP_StateTypeDef;

typedef struct __DVP_HandleTypeDef
{
  DVP_TypeDef *Instance;           /*!< DVP registers. */
  DVP_InitTypeDef Init;            /*!< DVP configuration. */
  HAL_LockTypeDef Lock;            /*!< HAL lock. */
  __IO HAL_DVP_StateTypeDef State; /*!< Driver state. */
  __IO uint32_t ErrorCode;         /*!< HAL_DVP_ERROR_x flags. */
  __IO uint32_t FrameStarted;      /*!< Internal first-frame synchronization state. */
#if (USE_HAL_DVP_REGISTER_CALLBACKS == 1U)
  void (*FrameEventCallback)(struct __DVP_HandleTypeDef *hdvp); /*!< frame_event callback. */
  void (*VsyncEventCallback)(struct __DVP_HandleTypeDef *hdvp); /*!< vsync_event callback. */
  void (*LineEventCallback)(struct __DVP_HandleTypeDef *hdvp);  /*!< line_event callback. */
  void (*FrameEndCallback)(struct __DVP_HandleTypeDef *hdvp);   /*!< frame_end callback. */
  void (*ErrorCallback)(struct __DVP_HandleTypeDef *hdvp);      /*!< error callback. */
  void (*MspInitCallback)(struct __DVP_HandleTypeDef *hdvp);            /*!< mspinit callback. */
  void (*MspDeInitCallback)(struct __DVP_HandleTypeDef *hdvp);          /*!< mspdeinit callback. */
#endif                                                            /* USE_HAL_DVP_REGISTER_CALLBACKS */
} DVP_HandleTypeDef;

#if (USE_HAL_DVP_REGISTER_CALLBACKS == 1U)
typedef enum
{
  HAL_DVP_FRAME_EVENT_CB_ID = 0x00U,
  HAL_DVP_VSYNC_EVENT_CB_ID = 0x01U,
  HAL_DVP_LINE_EVENT_CB_ID = 0x02U,
  HAL_DVP_FRAME_END_CB_ID = 0x03U,
  HAL_DVP_ERROR_CB_ID = 0x04U,
  HAL_DVP_MSPINIT_CB_ID = 0x05U,
  HAL_DVP_MSPDEINIT_CB_ID = 0x06U
} HAL_DVP_CallbackIDTypeDef;
typedef void (*pDVP_CallbackTypeDef)(DVP_HandleTypeDef *hdvp);
#endif

/* Exported constants --------------------------------------------------------*/
#define HAL_DVP_ERROR_NONE              0x00000000U
#define HAL_DVP_ERROR_OVR               0x00000001U
#define HAL_DVP_ERROR_TIMEOUT           0x00000002U
#define HAL_DVP_ERROR_INVALID_CALLBACK  0x00000004U
#define DVP_MODE_CONTINUOUS             0x00000000U
#define DVP_MODE_SNAPSHOT               DVP_CR1_RB_DVP_CM_Msk
#define DVP_PCKPOLARITY_RISING          0x00000000U
#define DVP_PCKPOLARITY_FALLING         DVP_CR0_RB_DVP_P_POLAR_Msk
#define DVP_HSPOLARITY_HIGH             0x00000000U
#define DVP_HSPOLARITY_LOW              DVP_CR0_RB_DVP_H_POLAR_Msk
#define DVP_VSPOLARITY_LOW              0x00000000U
#define DVP_VSPOLARITY_HIGH             DVP_CR0_RB_DVP_V_POLAR_Msk
#define DVP_EXTEND_DATA_8B              (0UL << DVP_CR0_RB_DVP_MSK_DAT_MOD_Pos)
#define DVP_EXTEND_DATA_10B             (1UL << DVP_CR0_RB_DVP_MSK_DAT_MOD_Pos)
#define DVP_EXTEND_DATA_12B             (2UL << DVP_CR0_RB_DVP_MSK_DAT_MOD_Pos)
#define DVP_JPEG_DISABLE                0x00000000U
#define DVP_JPEG_ENABLE                 DVP_CR0_RB_DVP_JPEG_Msk
#define DVP_CR_ALL_FRAME                (0UL << DVP_CR1_RB_DVP_FCRC_Pos)
#define DVP_CR_ALTERNATE_2_FRAME        (1UL << DVP_CR1_RB_DVP_FCRC_Pos)
#define DVP_CR_ALTERNATE_4_FRAME        (2UL << DVP_CR1_RB_DVP_FCRC_Pos)
#define DVP_DMA_BUFFER0                 0x00000000U
#define DVP_DMA_BUFFER1                 DVP_CR1_RB_DVP_BUF_TOG_Msk
#define DVP_IT_STR_FRM                  DVP_IER_RB_DVP_IE_STR_FRM_Msk
#define DVP_FLAG_STR_FRM                DVP_IFR_RB_DVP_IF_STR_FRM_Msk
#define DVP_IT_ROW_DONE                 DVP_IER_RB_DVP_IE_ROW_DONE_Msk
#define DVP_FLAG_ROW_DONE               DVP_IFR_RB_DVP_IF_ROW_DONE_Msk
#define DVP_IT_FRM_DONE                 DVP_IER_RB_DVP_IE_FRM_DONE_Msk
#define DVP_FLAG_FRM_DONE               DVP_IFR_RB_DVP_IF_FRM_DONE_Msk
#define DVP_IT_FIFO_OV                  DVP_IER_RB_DVP_IE_FIFO_OV_Msk
#define DVP_FLAG_FIFO_OV                DVP_IFR_RB_DVP_IF_FIFO_OV_Msk
#define DVP_IT_STP_FRM                  DVP_IER_RB_DVP_IE_STP_FRM_Msk
#define DVP_FLAG_STP_FRM                DVP_IFR_RB_DVP_IF_STP_FRM_Msk
#define DVP_IT_ALL                      (DVP_IT_STR_FRM | DVP_IT_ROW_DONE | DVP_IT_FRM_DONE | DVP_IT_FIFO_OV | DVP_IT_STP_FRM)
/* Bit 8 selects STATUS rather than IFR; the low byte is the hardware mask. */
#define DVP_FLAG_FIFO_RDY               (0x100U | DVP_STATUS_RB_DVP_FIFO_RDY_Msk)
#define DVP_FLAG_FIFO_FULL              (0x100U | DVP_STATUS_RB_DVP_FIFO_FULL_Msk)
#define DVP_FLAG_FIFO_OV_STATUS         (0x100U | DVP_STATUS_RB_DVP_FIFO_OV_Msk)

/* Exported macros -----------------------------------------------------------*/
#if (USE_HAL_DVP_REGISTER_CALLBACKS == 1U)
#define __HAL_DVP_RESET_HANDLE_STATE(__HANDLE__)                                                                       \
do                                                                                                                   \
{                                                                                                                    \
  (__HANDLE__)->State = HAL_DVP_STATE_RESET;                                                                         \
  (__HANDLE__)->MspInitCallback = NULL;                                                                                      \
  (__HANDLE__)->MspDeInitCallback = NULL;                                                                                    \
} while (0U)
#else
#define __HAL_DVP_RESET_HANDLE_STATE(__HANDLE__)            ((__HANDLE__)->State = HAL_DVP_STATE_RESET)
#endif
#define __HAL_DVP_ENABLE(__HANDLE__)                        SET_BIT((__HANDLE__)->Instance->CR0, DVP_CR0_RB_DVP_ENABLE_Msk)
/* Requests disable; active reception may not stop immediately. Use HAL_DVP_Stop
   for an immediate abort that also holds the receiver in reset. */
#define __HAL_DVP_DISABLE(__HANDLE__)                       CLEAR_BIT((__HANDLE__)->Instance->CR0, DVP_CR0_RB_DVP_ENABLE_Msk)
/** @brief Update CR1 without echoing the write-one-to-toggle BUF_TOG bit.
  * @note  Serialize register access with the DVP IRQ and other callers.
  */
#define __HAL_DVP_MODIFY_CR1(__HANDLE__, __CLEAR__, __SET__)                                                           \
WRITE_REG((__HANDLE__)->Instance->CR1, (uint8_t)(((uint32_t)(__HANDLE__)->Instance->CR1 &                              \
                                                  ~((uint32_t)(__CLEAR__) | DVP_CR1_RB_DVP_BUF_TOG_Msk)) |             \
                                                 (__SET__)))
#define __HAL_DVP_ENABLE_DMA(__HANDLE__)                    __HAL_DVP_MODIFY_CR1(__HANDLE__, 0U, DVP_CR1_RB_DVP_DMA_ENABLE_Msk)
#define __HAL_DVP_DISABLE_DMA(__HANDLE__)                   __HAL_DVP_MODIFY_CR1(__HANDLE__, DVP_CR1_RB_DVP_DMA_ENABLE_Msk, 0U)
#define __HAL_DVP_FORCE_RECEIVE_RESET(__HANDLE__)           __HAL_DVP_MODIFY_CR1(__HANDLE__, 0U, DVP_CR1_RB_DVP_RCV_CLR_Msk)
#define __HAL_DVP_RELEASE_RECEIVE_RESET(__HANDLE__)         __HAL_DVP_MODIFY_CR1(__HANDLE__, DVP_CR1_RB_DVP_RCV_CLR_Msk, 0U)
#define __HAL_DVP_FORCE_FIFO_RESET(__HANDLE__)              __HAL_DVP_MODIFY_CR1(__HANDLE__, 0U, DVP_CR1_RB_DVP_ALL_CLR_Msk)
#define __HAL_DVP_RELEASE_FIFO_RESET(__HANDLE__)            __HAL_DVP_MODIFY_CR1(__HANDLE__, DVP_CR1_RB_DVP_ALL_CLR_Msk, 0U)
#define __HAL_DVP_ENABLE_IT(__HANDLE__, __INTERRUPT__)      SET_BIT((__HANDLE__)->Instance->IER, (__INTERRUPT__))
#define __HAL_DVP_DISABLE_IT(__HANDLE__, __INTERRUPT__)     CLEAR_BIT((__HANDLE__)->Instance->IER, (__INTERRUPT__))
#define __HAL_DVP_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__)  (((__HANDLE__)->Instance->IER & (__INTERRUPT__)) == (__INTERRUPT__))
#define __HAL_DVP_GET_IT(__HANDLE__, __INTERRUPT__)                                                                    \
((((__HANDLE__)->Instance->IFR & (__HANDLE__)->Instance->IER) & (__INTERRUPT__)) == (__INTERRUPT__))
/** @brief Query one flag. Do not mix STATUS and IFR flags. */
#define __HAL_DVP_GET_FLAG(__HANDLE__, __FLAG__)                                                                       \
(((((__FLAG__)&0x100U) != 0U ? (__HANDLE__)->Instance->STATUS : (__HANDLE__)->Instance->IFR) & ((__FLAG__)&0xFFU)) != 0U)
/** @brief Clear IFR flags only; STATUS is read-only. W1C requires assignment. */
#define __HAL_DVP_CLEAR_FLAG(__HANDLE__, __FLAG__)          WRITE_REG((__HANDLE__)->Instance->IFR, (uint8_t)((__FLAG__)&DVP_IT_ALL))
#define __HAL_DVP_CLEAR_IT(__HANDLE__, __INTERRUPT__)       __HAL_DVP_CLEAR_FLAG(__HANDLE__, __INTERRUPT__)
#define __HAL_DVP_GET_FIFO_COUNT(__HANDLE__)                                                                           \
(((__HANDLE__)->Instance->STATUS & DVP_STATUS_RB_DVP_MSK_FIFO_CNT_Msk) >> DVP_STATUS_RB_DVP_MSK_FIFO_CNT_Pos)
/* Updated at frame end, not a live row counter; undefined meaning in JPEG.
   Receiver reset clears this register. Stop, timeout, overflow and snapshot
   completion use receiver reset; track row events in software when needed. */
#define __HAL_DVP_GET_ROW_COUNT(__HANDLE__)                 READ_REG((__HANDLE__)->Instance->ROW_CNT)
#define __HAL_DVP_GET_DATA(__HANDLE__)                      READ_REG((__HANDLE__)->Instance->DR)
/* Returns DVP_DMA_BUFFER0 or DVP_DMA_BUFFER1 (a mask, not the integer index 1). */
#define __HAL_DVP_GET_CURRENT_BUFFER(__HANDLE__)            READ_BIT((__HANDLE__)->Instance->CR1, DVP_CR1_RB_DVP_BUF_TOG_Msk)

/** @brief Intentionally toggle the DMA buffer selection while capture is stopped. */
#define __HAL_DVP_TOGGLE_BUFFER(__HANDLE__)                 __HAL_DVP_MODIFY_CR1(__HANDLE__, 0U, DVP_CR1_RB_DVP_BUF_TOG_Msk)

/* Register field limits. HAL_DVP_ConfigCrop takes actual sizes, encoded N-1.
   Horizontal units are input clock cycles; offsets are not decremented. */
#define DVP_HOFFCNT_MAX     0x3FFFU
#define DVP_VST_MAX         0x1FFFU
#define DVP_CAPCNT_MAX      0x3FFFU
#define DVP_VLINE_MAX       0x3FFFU
#define DVP_CROP_WIDTH_MAX  (DVP_CAPCNT_MAX + 1U)
#define DVP_CROP_HEIGHT_MAX (DVP_VLINE_MAX + 1U)

/* Private macros ------------------------------------------------------------*/
#define IS_DVP_ALL_INSTANCE(INSTANCE)                       ((INSTANCE) == DVP)
#define IS_DVP_CAPTURE_MODE(MODE)                           (((MODE) == DVP_MODE_CONTINUOUS) || ((MODE) == DVP_MODE_SNAPSHOT))
#define IS_DVP_PCKPOLARITY(POL)                             (((POL) == DVP_PCKPOLARITY_RISING) || ((POL) == DVP_PCKPOLARITY_FALLING))
#define IS_DVP_HSPOLARITY(POL)                              (((POL) == DVP_HSPOLARITY_LOW) || ((POL) == DVP_HSPOLARITY_HIGH))
#define IS_DVP_VSPOLARITY(POL)                              (((POL) == DVP_VSPOLARITY_LOW) || ((POL) == DVP_VSPOLARITY_HIGH))
#define IS_DVP_CAPTURE_RATE(RATE)                                                                                      \
(((RATE) == DVP_CR_ALL_FRAME) || ((RATE) == DVP_CR_ALTERNATE_2_FRAME) || ((RATE) == DVP_CR_ALTERNATE_4_FRAME))
#define IS_DVP_EXTENDED_DATA(DATA)                                                                                     \
(((DATA) == DVP_EXTEND_DATA_8B) || ((DATA) == DVP_EXTEND_DATA_10B) || ((DATA) == DVP_EXTEND_DATA_12B) ||             \
 ((DATA) == DVP_CR0_RB_DVP_MSK_DAT_MOD_Msk))
#define IS_DVP_JPEG_MODE(MODE)                              (((MODE) == DVP_JPEG_DISABLE) || ((MODE) == DVP_JPEG_ENABLE))
#define IS_DVP_DMA_ADDRESS(ADDR)                            (((ADDR) != 0U) && (((ADDR)&3U) == 0U))

#if (USE_HAL_DVP_REGISTER_CALLBACKS == 1U)
HAL_StatusTypeDef HAL_DVP_RegisterCallback(DVP_HandleTypeDef *hdvp, HAL_DVP_CallbackIDTypeDef CallbackID,
                                           pDVP_CallbackTypeDef pCallback);
HAL_StatusTypeDef HAL_DVP_UnRegisterCallback(DVP_HandleTypeDef *hdvp, HAL_DVP_CallbackIDTypeDef CallbackID);
#endif

/* Exported functions --------------------------------------------------------*/
HAL_StatusTypeDef HAL_DVP_Init(DVP_HandleTypeDef *hdvp);
HAL_StatusTypeDef HAL_DVP_DeInit(DVP_HandleTypeDef *hdvp);
void HAL_DVP_MspInit(DVP_HandleTypeDef *hdvp);
void HAL_DVP_MspDeInit(DVP_HandleTypeDef *hdvp);
void HAL_DVP_FrameEventCallback(DVP_HandleTypeDef *hdvp);
void HAL_DVP_VsyncEventCallback(DVP_HandleTypeDef *hdvp);
void HAL_DVP_LineEventCallback(DVP_HandleTypeDef *hdvp);
void HAL_DVP_FrameEndCallback(DVP_HandleTypeDef *hdvp);
void HAL_DVP_ErrorCallback(DVP_HandleTypeDef *hdvp);
HAL_StatusTypeDef HAL_DVP_Start(DVP_HandleTypeDef *hdvp, uint32_t Mode);
HAL_StatusTypeDef HAL_DVP_Start_IT(DVP_HandleTypeDef *hdvp, uint32_t Mode);
HAL_StatusTypeDef HAL_DVP_Start_DMA(DVP_HandleTypeDef *hdvp, uint32_t Mode, uint32_t Address0, uint32_t Address1);
/** @brief Abort capture and hold receiver reset until the next start/init.
  * @note ErrorCode is preserved; hardware reception counters are not retained.
  */
HAL_StatusTypeDef HAL_DVP_Stop(DVP_HandleTypeDef *hdvp);
/** @brief Configure a window while READY; this does not enable cropping.
  * @param X0 Horizontal offset in input clock cycles, 0..16383.
  * @param Y0 Vertical start line, 0..8191.
  * @param XSize Actual input clock cycles per captured line, 1..16384.
  * @param YSize Actual captured lines, 1..16384.
  * @note Keep ROW_NUM/COL_NUM matched to the full sensor output. The driver
  *       encodes sizes as N-1. The caller must keep the window inside the image.
  */
HAL_StatusTypeDef HAL_DVP_ConfigCrop(DVP_HandleTypeDef *hdvp, uint32_t X0, uint32_t Y0, uint32_t XSize,
                                     uint32_t YSize);
HAL_StatusTypeDef HAL_DVP_EnableCrop(DVP_HandleTypeDef *hdvp);
HAL_StatusTypeDef HAL_DVP_DisableCrop(DVP_HandleTypeDef *hdvp);
HAL_StatusTypeDef HAL_DVP_ChangeMemory(DVP_HandleTypeDef *hdvp, uint32_t Address, uint32_t Buffer);
HAL_StatusTypeDef HAL_DVP_PollForEvent(DVP_HandleTypeDef *hdvp, uint32_t Event, uint32_t Timeout);
void HAL_DVP_IRQHandler(DVP_HandleTypeDef *hdvp);
HAL_DVP_StateTypeDef HAL_DVP_GetState(const DVP_HandleTypeDef *hdvp);
uint32_t HAL_DVP_GetError(const DVP_HandleTypeDef *hdvp);
/** @} */
/** @} */
#ifdef __cplusplus
}
#endif
#endif /* __CH32V407_HAL_DVP_H */
