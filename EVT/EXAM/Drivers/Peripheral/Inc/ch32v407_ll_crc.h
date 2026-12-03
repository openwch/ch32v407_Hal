/**
  ******************************************************************************
  * @file    ch32v407_ll_crc.h
  * @author  MCU Application Team
  * @brief   Header file of CRC LL module.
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
  *   Modifications are limited to the MSP layer and register access macros
  *   under the guidance of the CH32V407 reference manual.
  *   ST HAL API names, parameters and return semantics are preserved.
  *   Adaptations: Copyright (c) 2026 Adapt-HAL-V407-MRRS-AI.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __CH32V407_LL_CRC_H
#define __CH32V407_LL_CRC_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "ch32v407xx.h"

/** @addtogroup CH32V407_LL_Driver
  * @{
  */

#if defined(CRC)

/* CH32V407 LL CRC implementation.
   Register set: DATAR (32-bit data and result), IDATAR (8-bit data) and
   CTLR (RESET bit only): there is no polynomial size or bit reversal
   configuration on this device. */

#if !defined(__STATIC_INLINE)
#define __STATIC_INLINE                       static inline
#endif /* __STATIC_INLINE */

/**
  * @brief  Reset the CRC calculation unit (reload the 0xFFFFFFFF initial value).
  * @param  CRCx CRC Instance
  * @retval None
  */
__STATIC_INLINE void LL_CRC_ResetCRCCalculationUnit(CRC_TypeDef *CRCx)
{
  SET_BIT(CRCx->CTLR, CRC_CTLR_RESET_Msk);
}

/**
  * @brief  Feed the CRC calculation unit with 32-bit data.
  * @param  CRCx CRC Instance
  * @param  Data 32-bit value to be fed
  * @retval None
  */
__STATIC_INLINE void LL_CRC_FeedData32(CRC_TypeDef *CRCx, uint32_t Data)
{
  WRITE_REG(CRCx->DATAR, Data);
}

/**
  * @brief  Feed the CRC calculation unit with 8-bit data.
  * @param  CRCx CRC Instance
  * @param  Data 8-bit value to be fed
  * @retval None
  */
__STATIC_INLINE void LL_CRC_FeedData8(CRC_TypeDef *CRCx, uint8_t Data)
{
  WRITE_REG(CRCx->IDATAR, Data);
}

/**
  * @brief  Read the CRC calculation result.
  * @param  CRCx CRC Instance
  * @retval The 32-bit CRC result
  */
__STATIC_INLINE uint32_t LL_CRC_ReadData32(CRC_TypeDef *CRCx)
{
  return (uint32_t)(READ_REG(CRCx->DATAR));
}

/**
  * @brief  De-initialize the CRC unit.
  * @param  CRCx CRC Instance
  * @retval An ErrorStatus enumeration value (READY, the CH32 success value)
  */
ErrorStatus LL_CRC_DeInit(CRC_TypeDef *CRCx);

#endif /* defined(CRC) */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __CH32V407_LL_CRC_H */
