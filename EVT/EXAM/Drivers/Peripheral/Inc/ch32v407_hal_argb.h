/**
  ******************************************************************************
  * @file    ch32v407_hal_argb.h
  * @author  MCU Application Team
  * @brief   Header file of the CH32V407 ARGB HAL module.
  *          This file contains the exported types, constants, macros and
  *          function prototypes of the ARGB HAL driver.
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
  *   The STMicroelectronics STM32F4xx HAL has no addressable-RGB peripheral, so
  *   this driver is written in HAL style for the CH32V407 ARGB module described
  *   in the CH32V407 reference manual, following the conventions of the other
  *   CH32V407 HAL drivers (handle, MSP layer, process lock, state machine,
  *   assert_param checks, polling/IT/DMA transfer modes and callbacks).
  *   Adaptations: Copyright (c) 2026 Adapt-HAL-V407-MRRS-AI.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __CH32V407_HAL_ARGB_H
#define __CH32V407_HAL_ARGB_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_hal_def.h"

/** @addtogroup CH32V407_HAL_Driver
  * @{
  */

/** @defgroup ARGB ARGB
  * @brief ARGB HAL module driver
  * @{
  */

/* Exported types ------------------------------------------------------------*/

/**
  * @brief ARGB Initialization Structure definition.
  * @note  Every timing field is expressed in system clock cycles, so the values
  *        depend on SystemCoreClock. The field width of the hardware register is
  *        given for each field and is enforced by the IS_ARGB_* macros.
  */
typedef struct
{
  uint32_t DataLength;   /*!< Refresh cycle length in bytes minus one (DAT_CYC, 0..0xFFFF). */
  uint32_t DataPeriod;   /*!< 0/1 code period (DAT_ARR, 1..0x3FF). */
  uint32_t T0HPeriod;    /*!< 0 code high level width (CCRL, 1..0x3FF). */
  uint32_t T1HPeriod;    /*!< 1 code high level width (CCRH, 1..0x3FF). */
  uint32_t ResetPeriod;  /*!< RESET code width (RST_ARR, 1..0x1FFFF). */
  uint32_t Mode;         /*!< ARGB_MODE_RESET_FIRST or ARGB_MODE_DATA_FIRST. */
  uint32_t Endian;       /*!< ARGB_ENDIAN_MSB or ARGB_ENDIAN_LSB. */
} ARGB_InitTypeDef;

/**
  * @brief  HAL State structures definition.
  */
typedef enum
{
  HAL_ARGB_STATE_RESET = 0x00U,   /*!< Peripheral not initialized. */
  HAL_ARGB_STATE_READY = 0x01U,   /*!< Peripheral initialized, no transfer. */
  HAL_ARGB_STATE_BUSY = 0x02U,    /*!< Internal process ongoing. */
  HAL_ARGB_STATE_BUSY_TX = 0x03U, /*!< Polling or interrupt transfer ongoing. */
  HAL_ARGB_STATE_BUSY_TX_DMA = 0x04U, /*!< DMA transfer ongoing. */
  HAL_ARGB_STATE_TIMEOUT = 0x05U, /*!< Transfer aborted by a timeout. */
  HAL_ARGB_STATE_ERROR = 0x06U    /*!< Transfer aborted by an error. */
} HAL_ARGB_StateTypeDef;

/**
  * @brief  ARGB handle Structure definition.
  * @note   Link the DMA handle with __HAL_LINKDMA() in the MSP layer when DMA
  *         mode is used. The linked DMA stream must be the one tied to the ARGB
  *         request (DMA1 channel 10 on the CH32V407).
  */
typedef struct __ARGB_HandleTypeDef
{
  ARGB_TypeDef *Instance;              /*!< ARGB registers. */
  ARGB_InitTypeDef Init;               /*!< ARGB configuration. */
  uint8_t *pTxBuffPtr;                 /*!< Transmit buffer. */
  __IO uint16_t TxXferSize;            /*!< Number of bytes to send. */
  __IO uint16_t TxXferCount;           /*!< Number of bytes not yet loaded into DATAR. */
  DMA_HandleTypeDef *hdmatx;           /*!< DMA handle used for the ARGB request. */
  HAL_LockTypeDef Lock;                /*!< HAL process lock. */
  __IO HAL_ARGB_StateTypeDef State;    /*!< Driver state. */
  __IO uint32_t ErrorCode;             /*!< HAL_ARGB_ERROR_x flags. */
#if (USE_HAL_ARGB_REGISTER_CALLBACKS == 1U)
  void (*TxCpltCallback)(struct __ARGB_HandleTypeDef *hargb);        /*!< Transfer-complete callback. */
  void (*TxHalfCpltCallback)(struct __ARGB_HandleTypeDef *hargb);    /*!< Refresh-cycle-half callback. */
  void (*ErrorCallback)(struct __ARGB_HandleTypeDef *hargb);         /*!< Error callback. */
  void (*MspInitCallback)(struct __ARGB_HandleTypeDef *hargb);       /*!< MSP init callback. */
  void (*MspDeInitCallback)(struct __ARGB_HandleTypeDef *hargb);     /*!< MSP deinit callback. */
#endif /* USE_HAL_ARGB_REGISTER_CALLBACKS */
} ARGB_HandleTypeDef;

#if (USE_HAL_ARGB_REGISTER_CALLBACKS == 1U)
/**
  * @brief  HAL ARGB Callback ID enumeration definition.
  */
typedef enum
{
  HAL_ARGB_TX_CPLT_CB_ID = 0x00U,       /*!< Transfer-complete callback ID. */
  HAL_ARGB_TX_HALF_CPLT_CB_ID = 0x01U,  /*!< Refresh-cycle-half callback ID. */
  HAL_ARGB_ERROR_CB_ID = 0x02U,         /*!< Error callback ID. */
  HAL_ARGB_MSPINIT_CB_ID = 0x03U,       /*!< MSP init callback ID. */
  HAL_ARGB_MSPDEINIT_CB_ID = 0x04U      /*!< MSP deinit callback ID. */
} HAL_ARGB_CallbackIDTypeDef;

/**
  * @brief  HAL ARGB Callback pointer definition.
  */
typedef void (*pARGB_CallbackTypeDef)(ARGB_HandleTypeDef *hargb);
#endif /* USE_HAL_ARGB_REGISTER_CALLBACKS */

/* Exported constants --------------------------------------------------------*/

/**
  * @brief  HAL ARGB Error Code definition.
  */
#define HAL_ARGB_ERROR_NONE              0x00000000U   /*!< No error. */
#define HAL_ARGB_ERROR_TIMEOUT           0x00000001U   /*!< A flag was not set before the timeout. */
#define HAL_ARGB_ERROR_DMA               0x00000002U   /*!< DMA transfer error. */
#define HAL_ARGB_ERROR_INVALID_CALLBACK  0x00000004U   /*!< Invalid callback registration. */

/**
  * @brief  ARGB output mode: position of the RESET code in the refresh cycle.
  */
#define ARGB_MODE_RESET_FIRST            0x00000000U              /*!< Send RESET, then data. */
#define ARGB_MODE_DATA_FIRST             ARGB_CTLR_MODE_Msk       /*!< Send data, then RESET. */

/**
  * @brief  ARGB bit order inside one data byte.
  */
#define ARGB_ENDIAN_MSB                  0x00000000U              /*!< Most significant bit first. */
#define ARGB_ENDIAN_LSB                  ARGB_CTLR_LSB_Msk        /*!< Least significant bit first. */

/**
  * @brief  ARGB interrupt definition (CTLR enable bits).
  */
#define ARGB_IT_FRH                      ARGB_CTLR_FRHIE_Msk      /*!< Refresh cycle complete. */
#define ARGB_IT_RST                      ARGB_CTLR_RSTIE_Msk      /*!< RESET code complete. */
#define ARGB_IT_TC                       ARGB_CTLR_TCIE_Msk       /*!< Data length reached. */
#define ARGB_IT_BYTE                     ARGB_CTLR_BYTEIE_Msk     /*!< One data byte shifted out. */
#define ARGB_IT_HALF                     ARGB_CTLR_HALFIE_Msk     /*!< Half of the refresh cycle sent. */
#define ARGB_IT_TXE                      ARGB_CTLR_TXEIE_Msk      /*!< DATAR can accept a new byte. */
#define ARGB_IT_ALL                      (ARGB_IT_FRH | ARGB_IT_RST | ARGB_IT_TC | ARGB_IT_BYTE | ARGB_IT_HALF | ARGB_IT_TXE)

/**
  * @brief  ARGB flag definition (STATR status bits, cleared by writing 1).
  */
#define ARGB_FLAG_FRH                    ARGB_STATR_FRHIF_Msk     /*!< Refresh cycle complete. */
#define ARGB_FLAG_RST                    ARGB_STATR_RSTIF_Msk     /*!< RESET code complete. */
#define ARGB_FLAG_TC                     ARGB_STATR_TCIF_Msk      /*!< Data length reached. */
#define ARGB_FLAG_BYTE                   ARGB_STATR_BYTEIF_Msk    /*!< One data byte shifted out. */
#define ARGB_FLAG_HALF                   ARGB_STATR_HALFIF_Msk    /*!< Half of the refresh cycle sent. */
#define ARGB_FLAG_TXE                    ARGB_STATR_TXEIF_Msk     /*!< DATAR can accept a new byte. */
#define ARGB_FLAG_ALL                    (ARGB_FLAG_FRH | ARGB_FLAG_RST | ARGB_FLAG_TC | ARGB_FLAG_BYTE | ARGB_FLAG_HALF | \
                                          ARGB_FLAG_TXE)

/* Exported macros -----------------------------------------------------------*/

#if (USE_HAL_ARGB_REGISTER_CALLBACKS == 1U)
#define __HAL_ARGB_RESET_HANDLE_STATE(__HANDLE__)                                                                      \
do                                                                                                                     \
{                                                                                                                      \
  (__HANDLE__)->State = HAL_ARGB_STATE_RESET;                                                                          \
  (__HANDLE__)->MspInitCallback = NULL;                                                                                \
  (__HANDLE__)->MspDeInitCallback = NULL;                                                                              \
} while (0U)
#else
#define __HAL_ARGB_RESET_HANDLE_STATE(__HANDLE__)          ((__HANDLE__)->State = HAL_ARGB_STATE_RESET)
#endif /* USE_HAL_ARGB_RESET_HANDLE_STATE */

/** @brief Enable the ARGB transmitter (CTLR.TE). The module then waits for data. */
#define __HAL_ARGB_ENABLE(__HANDLE__)                      SET_BIT((__HANDLE__)->Instance->CTLR, ARGB_CTLR_TE_Msk)
/** @brief Disable the ARGB transmitter immediately. */
#define __HAL_ARGB_DISABLE(__HANDLE__)                     CLEAR_BIT((__HANDLE__)->Instance->CTLR, ARGB_CTLR_TE_Msk)
/** @brief Enable the ARGB/DMA request link (CTLR.DMAEN). */
#define __HAL_ARGB_ENABLE_DMA(__HANDLE__)                  SET_BIT((__HANDLE__)->Instance->CTLR, ARGB_CTLR_DMAEN_Msk)
/** @brief Disable the ARGB/DMA request link (CTLR.DMAEN). */
#define __HAL_ARGB_DISABLE_DMA(__HANDLE__)                 CLEAR_BIT((__HANDLE__)->Instance->CTLR, ARGB_CTLR_DMAEN_Msk)
#define __HAL_ARGB_ENABLE_IT(__HANDLE__, __INTERRUPT__)    SET_BIT((__HANDLE__)->Instance->CTLR, (__INTERRUPT__))
#define __HAL_ARGB_DISABLE_IT(__HANDLE__, __INTERRUPT__)   CLEAR_BIT((__HANDLE__)->Instance->CTLR, (__INTERRUPT__))
#define __HAL_ARGB_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__)                                                                \
((((__HANDLE__)->Instance->CTLR & (__INTERRUPT__)) == (__INTERRUPT__)) ? 1UL : 0UL)
#define __HAL_ARGB_GET_IT(__HANDLE__, __INTERRUPT__)                                                                       \
(((ARGB_IT_TO_FLAG((__HANDLE__)->Instance->CTLR) & (__INTERRUPT__)) != 0U) ? 1UL : 0UL)
/** @brief Query one STATR flag. */
#define __HAL_ARGB_GET_FLAG(__HANDLE__, __FLAG__)                                                                          \
((((__HANDLE__)->Instance->STATR & (__FLAG__)) == (__FLAG__)) ? 1UL : 0UL)
/** @brief Clear one or more STATR flags.
  * @note  STATR is declared read-only in the device header although its flag bits
  *        are write-1-to-clear, so the clear is performed through a writable alias.
  */
#define __HAL_ARGB_CLEAR_FLAG(__HANDLE__, __FLAG__)                                                                        \
WRITE_REG(*(volatile uint32_t *)&((__HANDLE__)->Instance->STATR), (__FLAG__))
/** @brief Number of data bytes already shifted out of the current refresh cycle. */
#define __HAL_ARGB_GET_BYTE_COUNT(__HANDLE__)                                                                              \
(((__HANDLE__)->Instance->STATR & ARGB_STATR_BYTE_CNT_Msk) >> ARGB_STATR_BYTE_CNT_Pos)
/** @brief Bit index inside the byte currently being shifted out, 0..7. */
#define __HAL_ARGB_GET_BIT_COUNT(__HANDLE__)                                                                               \
(((__HANDLE__)->Instance->STATR & ARGB_STATR_BIT_CNT_Msk) >> ARGB_STATR_BIT_CNT_Pos)
/** @brief Raw 2-bit STATR STATE field. */
#define __HAL_ARGB_GET_TX_STATE(__HANDLE__)                                                                                \
(((__HANDLE__)->Instance->STATR & ARGB_STATR_STATE_Msk) >> ARGB_STATR_STATE_Pos)
/** @brief Current 0/1 code period counter value. */
#define __HAL_ARGB_GET_COUNTER(__HANDLE__)                 (READ_REG((__HANDLE__)->Instance->CNTR) & ARGB_CNTR_CNT_Msk)

/** @brief Map the CTLR interrupt-enable bits onto their STATR flag positions.
  * @note  CTLR bits 8..13 (FRHIE..TXEIE) report through STATR bits 0..5 (FRHIF..TXEIF).
  */
#define ARGB_IT_TO_FLAG(__CTLR__)                          ((__CTLR__) >> 8U)

/* Private macros ------------------------------------------------------------*/
#define IS_ARGB_ALL_INSTANCE(INSTANCE)                     ((INSTANCE) == ARGB)
#define IS_ARGB_MODE(MODE)                                                                                             \
(((MODE) == ARGB_MODE_RESET_FIRST) || ((MODE) == ARGB_MODE_DATA_FIRST))
#define IS_ARGB_ENDIAN(ENDIAN)                                                                                         \
(((ENDIAN) == ARGB_ENDIAN_MSB) || ((ENDIAN) == ARGB_ENDIAN_LSB))
#define IS_ARGB_DATA_LENGTH(LENGTH)                        ((LENGTH) <= ARGB_DAT_CYC_DAT_CYC_Msk)
#define IS_ARGB_PERIOD(PERIOD)                             (((PERIOD) != 0U) && ((PERIOD) <= ARGB_DAT_ARR_DAT_ARR_Msk))
#define IS_ARGB_RESET_PERIOD(PERIOD)                                                                                   \
(((PERIOD) != 0U) && ((PERIOD) <= ARGB_RST_ARR_RST_ARR_Msk))

#if (USE_HAL_ARGB_REGISTER_CALLBACKS == 1U)
HAL_StatusTypeDef HAL_ARGB_RegisterCallback(ARGB_HandleTypeDef *hargb, HAL_ARGB_CallbackIDTypeDef CallbackID,
                                            pARGB_CallbackTypeDef pCallback);
HAL_StatusTypeDef HAL_ARGB_UnRegisterCallback(ARGB_HandleTypeDef *hargb, HAL_ARGB_CallbackIDTypeDef CallbackID);
#endif /* USE_HAL_ARGB_REGISTER_CALLBACKS */

/* Exported functions --------------------------------------------------------*/
HAL_StatusTypeDef HAL_ARGB_Init(ARGB_HandleTypeDef *hargb);
HAL_StatusTypeDef HAL_ARGB_DeInit(ARGB_HandleTypeDef *hargb);
void HAL_ARGB_MspInit(ARGB_HandleTypeDef *hargb);
void HAL_ARGB_MspDeInit(ARGB_HandleTypeDef *hargb);
HAL_StatusTypeDef HAL_ARGB_Start(ARGB_HandleTypeDef *hargb);
HAL_StatusTypeDef HAL_ARGB_Stop(ARGB_HandleTypeDef *hargb);
HAL_StatusTypeDef HAL_ARGB_Transmit(ARGB_HandleTypeDef *hargb, uint8_t *pData, uint16_t Size, uint32_t Timeout);
HAL_StatusTypeDef HAL_ARGB_Transmit_IT(ARGB_HandleTypeDef *hargb, uint8_t *pData, uint16_t Size);
HAL_StatusTypeDef HAL_ARGB_Transmit_DMA(ARGB_HandleTypeDef *hargb, uint8_t *pData, uint16_t Size);
HAL_StatusTypeDef HAL_ARGB_Abort(ARGB_HandleTypeDef *hargb);
HAL_StatusTypeDef HAL_ARGB_Abort_IT(ARGB_HandleTypeDef *hargb);
void HAL_ARGB_IRQHandler(ARGB_HandleTypeDef *hargb);
void HAL_ARGB_TxCpltCallback(ARGB_HandleTypeDef *hargb);
void HAL_ARGB_TxHalfCpltCallback(ARGB_HandleTypeDef *hargb);
void HAL_ARGB_ErrorCallback(ARGB_HandleTypeDef *hargb);
HAL_ARGB_StateTypeDef HAL_ARGB_GetState(const ARGB_HandleTypeDef *hargb);
uint32_t HAL_ARGB_GetError(const ARGB_HandleTypeDef *hargb);

/** @} */
/** @} */

#ifdef __cplusplus
}
#endif

#endif /* __CH32V407_HAL_ARGB_H */
