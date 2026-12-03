/**
  ******************************************************************************
  * @file    ch32v407_ll_rng.h
  * @author  MCU Application Team
  * @brief   Header file of RNG LL module.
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
#ifndef __CH32V407_LL_RNG_H
#define __CH32V407_LL_RNG_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "ch32v407xx.h"

/** @addtogroup CH32V407_LL_Driver
  * @{
  */

#if defined (RNG)

/* CH32V407 LL RNG implementation.
   Registers: CR (RNGEN, IE), SR (DRDY data ready, SECS and CEIS seed error,
   CECS and SEIS clock error), DR (random data). */

#if !defined(__STATIC_INLINE)
#define __STATIC_INLINE                       static inline
#endif /* __STATIC_INLINE */

/* Exported functions --------------------------------------------------------*/
/** @defgroup RNG_LL_EF_Configuration RNG Configuration functions
  * @{
  */

/** @brief  Enable the random number generator. */
__STATIC_INLINE void LL_RNG_Enable(RNG_TypeDef *RNGx)
{
  SET_BIT(RNGx->CR, RNG_CR_RNGEN_Msk);
}

/** @brief  Disable the random number generator. */
__STATIC_INLINE void LL_RNG_Disable(RNG_TypeDef *RNGx)
{
  CLEAR_BIT(RNGx->CR, RNG_CR_RNGEN_Msk);
}

/** @brief  Check whether the random number generator is enabled. */
__STATIC_INLINE uint32_t LL_RNG_IsEnabled(RNG_TypeDef *RNGx)
{
  return ((READ_BIT(RNGx->CR, RNG_CR_RNGEN_Msk) == RNG_CR_RNGEN_Msk) ? 1UL : 0UL);
}

/**
  * @}
  */

/** @defgroup RNG_LL_EF_FLAG_Management FLAG Management
  * @{
  */

/** @brief  Check whether the data ready flag is set. */
__STATIC_INLINE uint32_t LL_RNG_IsActiveFlag_DRDY(RNG_TypeDef *RNGx)
{
  return ((READ_BIT(RNGx->SR, RNG_SR_DRDY_Msk) == RNG_SR_DRDY_Msk) ? 1UL : 0UL);
}

/** @brief  Check whether the seed error interrupt flag is set. */
__STATIC_INLINE uint32_t LL_RNG_IsActiveFlag_SEIS(RNG_TypeDef *RNGx)
{
  return ((READ_BIT(RNGx->SR, RNG_SR_SEIS_Msk) == RNG_SR_SEIS_Msk) ? 1UL : 0UL);
}

/** @brief  Check whether the clock error interrupt flag is set. */
__STATIC_INLINE uint32_t LL_RNG_IsActiveFlag_CEIS(RNG_TypeDef *RNGx)
{
  return ((READ_BIT(RNGx->SR, RNG_SR_CEIS_Msk) == RNG_SR_CEIS_Msk) ? 1UL : 0UL);
}

/** @brief  Check whether the seed error current status flag is set. */
__STATIC_INLINE uint32_t LL_RNG_IsActiveFlag_SECS(RNG_TypeDef *RNGx)
{
  return ((READ_BIT(RNGx->SR, RNG_SR_SECS_Msk) == RNG_SR_SECS_Msk) ? 1UL : 0UL);
}

/** @brief  Check whether the clock error current status flag is set. */
__STATIC_INLINE uint32_t LL_RNG_IsActiveFlag_CECS(RNG_TypeDef *RNGx)
{
  return ((READ_BIT(RNGx->SR, RNG_SR_CECS_Msk) == RNG_SR_CECS_Msk) ? 1UL : 0UL);
}

/** @brief  Clear the seed error interrupt flag (cleared by writing 0). */
__STATIC_INLINE void LL_RNG_ClearFlag_SEIS(RNG_TypeDef *RNGx)
{
  CLEAR_BIT(RNGx->SR, RNG_SR_SEIS_Msk);
}

/** @brief  Clear the clock error interrupt flag (cleared by writing 0). */
__STATIC_INLINE void LL_RNG_ClearFlag_CEIS(RNG_TypeDef *RNGx)
{
  CLEAR_BIT(RNGx->SR, RNG_SR_CEIS_Msk);
}

/**
  * @}
  */

/** @defgroup RNG_LL_EF_IT_Management IT Management
  * @{
  */

/** @brief  Enable the RNG interrupt. */
__STATIC_INLINE void LL_RNG_EnableIT(RNG_TypeDef *RNGx)
{
  SET_BIT(RNGx->CR, RNG_CR_IE_Msk);
}

/** @brief  Disable the RNG interrupt. */
__STATIC_INLINE void LL_RNG_DisableIT(RNG_TypeDef *RNGx)
{
  CLEAR_BIT(RNGx->CR, RNG_CR_IE_Msk);
}

/** @brief  Check whether the RNG interrupt is enabled. */
__STATIC_INLINE uint32_t LL_RNG_IsEnabledIT(RNG_TypeDef *RNGx)
{
  return ((READ_BIT(RNGx->CR, RNG_CR_IE_Msk) == RNG_CR_IE_Msk) ? 1UL : 0UL);
}

/**
  * @}
  */

/** @defgroup RNG_LL_EF_Data_Management Data Management
  * @{
  */

/** @brief  Read the 32-bit random data. */
__STATIC_INLINE uint32_t LL_RNG_ReadRandData32(RNG_TypeDef *RNGx)
{
  return (uint32_t)(READ_REG(RNGx->DR));
}

/**
  * @}
  */

/** @defgroup RNG_LL_EF_Init Initialization and de-initialization functions
  * @{
  */

/** @brief  De-initialize the RNG (disable the generator).
  * @retval An ErrorStatus enumeration value (READY, the CH32 success value) */
ErrorStatus LL_RNG_DeInit(RNG_TypeDef *RNGx);


#endif /* RNG */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __CH32V407_LL_RNG_H */

