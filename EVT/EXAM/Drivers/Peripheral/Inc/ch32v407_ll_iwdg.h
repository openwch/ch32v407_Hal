/**
  ******************************************************************************
  * @file    ch32v407_ll_iwdg.h
  * @author  MCU Application Team
  * @brief   Header file of IWDG LL module.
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
#ifndef __CH32V407_LL_IWDG_H
#define __CH32V407_LL_IWDG_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "ch32v407xx.h"

/** @addtogroup CH32V407_LL_Driver
  * @{
  */

#if defined(IWDG)

/* CH32V407 LL IWDG implementation.
   Registers: CTLR (KEY), PSCR (PR divider), RLDR (RL reload value),
   STATR (PVU and RVU update flags). */

#if !defined(__STATIC_INLINE)
#define __STATIC_INLINE                       static inline
#endif /* __STATIC_INLINE */

/* Exported types ------------------------------------------------------------*/
/**
  * @brief  LL IWDG Init Structure definition
  */
typedef struct
{
  uint32_t Prescaler;   /*!< Specifies the prescaler divider (LL_IWDG_PRESCALER_*) */
  uint32_t Reload;      /*!< Specifies the 12-bit reload value of the counter */
} LL_IWDG_InitTypeDef;

/* Exported constants --------------------------------------------------------*/
/** @defgroup IWDG_LL_EC_KEY KEY
  * @{
  */
#define LL_IWDG_KEY_RELOAD                   0x0000AAAAU   /*!< Reload the counter */
#define LL_IWDG_KEY_ENABLE                   0x0000CCCCU   /*!< Start the watchdog */
#define LL_IWDG_KEY_WRITE_ACCESS_ENABLE      0x00005555U   /*!< Enable the access to PSCR and RLDR */
#define LL_IWDG_KEY_WRITE_ACCESS_DISABLE     0x00000000U   /*!< Disable the access to PSCR and RLDR */
/**
  * @}
  */

/** @defgroup IWDG_LL_EC_PRESCALER Prescaler divider
  * @{
  */
#define LL_IWDG_PRESCALER_4                  0x00000000U   /*!< Divider /4 */
#define LL_IWDG_PRESCALER_8                  0x00000001U   /*!< Divider /8 */
#define LL_IWDG_PRESCALER_16                 0x00000002U   /*!< Divider /16 */
#define LL_IWDG_PRESCALER_32                 0x00000003U   /*!< Divider /32 */
#define LL_IWDG_PRESCALER_64                 0x00000004U   /*!< Divider /64 */
#define LL_IWDG_PRESCALER_128                0x00000005U   /*!< Divider /128 */
#define LL_IWDG_PRESCALER_256                0x00000006U   /*!< Divider /256 */
/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/** @defgroup IWDG_LL_EF_Configuration Configuration
  * @{
  */

/** @brief  Enable the write access to the prescaler and reload registers. */
__STATIC_INLINE void LL_IWDG_EnableWriteAccess(IWDG_TypeDef *IWDGx)
{
  WRITE_REG(IWDGx->CTLR, LL_IWDG_KEY_WRITE_ACCESS_ENABLE);
}

/** @brief  Disable the write access to the prescaler and reload registers. */
__STATIC_INLINE void LL_IWDG_DisableWriteAccess(IWDG_TypeDef *IWDGx)
{
  WRITE_REG(IWDGx->CTLR, LL_IWDG_KEY_WRITE_ACCESS_DISABLE);
}

/** @brief  Set the prescaler divider. */
__STATIC_INLINE void LL_IWDG_SetPrescaler(IWDG_TypeDef *IWDGx, uint32_t Prescaler)
{
  MODIFY_REG(IWDGx->PSCR, IWDG_PSCR_PR_Msk, Prescaler);
}

/** @brief  Get the prescaler divider. */
__STATIC_INLINE uint32_t LL_IWDG_GetPrescaler(IWDG_TypeDef *IWDGx)
{
  return (READ_BIT(IWDGx->PSCR, IWDG_PSCR_PR_Msk));
}

/** @brief  Set the reload value of the counter (12 bits). */
__STATIC_INLINE void LL_IWDG_SetReload(IWDG_TypeDef *IWDGx, uint32_t Reload)
{
  WRITE_REG(IWDGx->RLDR, (Reload & IWDG_RLDR_RL_Msk));
}

/** @brief  Get the reload value of the counter. */
__STATIC_INLINE uint32_t LL_IWDG_GetReload(IWDG_TypeDef *IWDGx)
{
  return (READ_REG(IWDGx->RLDR));
}

/** @brief  Reload the watchdog counter (kick the dog). */
__STATIC_INLINE void LL_IWDG_ReloadCounter(IWDG_TypeDef *IWDGx)
{
  WRITE_REG(IWDGx->CTLR, LL_IWDG_KEY_RELOAD);
}

/** @brief  Start the watchdog. Once started it cannot be stopped. */
__STATIC_INLINE void LL_IWDG_Enable(IWDG_TypeDef *IWDGx)
{
  WRITE_REG(IWDGx->CTLR, LL_IWDG_KEY_ENABLE);
}

/** @brief  Check whether the prescaler value update is ongoing. */
__STATIC_INLINE uint32_t LL_IWDG_IsActiveFlag_PVU(IWDG_TypeDef *IWDGx)
{
  return ((READ_BIT(IWDGx->STATR, IWDG_STATR_PVU_Msk) == IWDG_STATR_PVU_Msk) ? 1UL : 0UL);
}

/** @brief  Check whether the reload value update is ongoing. */
__STATIC_INLINE uint32_t LL_IWDG_IsActiveFlag_RVU(IWDG_TypeDef *IWDGx)
{
  return ((READ_BIT(IWDGx->STATR, IWDG_STATR_RVU_Msk) == IWDG_STATR_RVU_Msk) ? 1UL : 0UL);
}

/**
  * @}
  */

/** @defgroup IWDG_LL_EF_Init Initialization and de-initialization functions
  * @{
  */

/** @brief  Initialize the IWDG according to the specified parameters.
  * @retval An ErrorStatus enumeration value (READY, the CH32 success value) */
ErrorStatus LL_IWDG_Init(IWDG_TypeDef *IWDGx, LL_IWDG_InitTypeDef *IWDG_InitStruct);

/** @brief  De-initialize the IWDG configuration (prescaler and reload back to their reset values).
  * @retval An ErrorStatus enumeration value (READY, the CH32 success value) */
ErrorStatus LL_IWDG_DeInit(IWDG_TypeDef *IWDGx);

/** @brief  Set each field of a @ref LL_IWDG_InitTypeDef structure to its default value. */
void LL_IWDG_StructInit(LL_IWDG_InitTypeDef *IWDG_InitStruct);


#endif /* IWDG */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __CH32V407_LL_IWDG_H */
