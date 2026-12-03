/**
  ******************************************************************************
  * @file    ch32v407_ll_dma.c
  * @author  MCU Application Team
  * @brief   DMA LL module driver.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2017 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file in
  * the root directory of this software component.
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
#if defined(USE_FULL_LL_DRIVER) || defined(CH32V407)

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_ll_dma.h"
#ifdef  USE_FULL_ASSERT
#include "ch32_assert.h"
#else
#define assert_param(expr) ((void)0U)
#endif

/** @addtogroup CH32V407_LL_Driver
  * @{
  */

#if defined (DMA1) || defined (DMA2)

/* CH32V407 LL DMA implementation */

/**
  * @brief  Initialize the channel according to the specified parameters (CFGR only).
  * @note   The peripheral address, the memory address and the number of data are
  *         set with LL_DMA_SetPeriphAddress / LL_DMA_SetMemoryAddress /
  *         LL_DMA_SetDataLength once the channel is configured.
  * @param  DMAy_Channelx DMA channel, for example DMA1_Channel4
  * @param  DMA_InitStruct pointer to a @ref LL_DMA_InitTypeDef structure
  * @retval An ErrorStatus enumeration value (READY, the CH32 success value)
  */
ErrorStatus LL_DMA_Init(DMA_Channel_TypeDef *DMAy_Channelx, LL_DMA_InitTypeDef *DMA_InitStruct)
{
  uint32_t cfgr;

  /* Disable the channel before modifying the configuration register */
  CLEAR_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_EN);

  cfgr = DMA_InitStruct->Direction | DMA_InitStruct->Mode |
         DMA_InitStruct->PeriphInc | DMA_InitStruct->MemInc |
         DMA_InitStruct->PeriphDataAlignment | DMA_InitStruct->MemDataAlignment |
         DMA_InitStruct->Priority;

  WRITE_REG(DMAy_Channelx->CFGR, cfgr);

  return SUCCESS;
}

/**
  * @brief  De-initialize the channel registers.
  * @param  DMAy_Channelx DMA channel, for example DMA1_Channel4
  * @retval An ErrorStatus enumeration value (READY, the CH32 success value)
  */
ErrorStatus LL_DMA_DeInit(DMA_Channel_TypeDef *DMAy_Channelx)
{
  /* Disable the channel first */
  CLEAR_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_EN);

  WRITE_REG(DMAy_Channelx->CFGR, 0x00000000U);
  WRITE_REG(DMAy_Channelx->CNTR, 0x00000000U);
  WRITE_REG(DMAy_Channelx->PADDR, 0x00000000U);
  WRITE_REG(DMAy_Channelx->MADDR, 0x00000000U);

  return SUCCESS;
}

/**
  * @brief  Set each field of a @ref LL_DMA_InitTypeDef structure to its default value.
  * @param  DMA_InitStruct pointer to a @ref LL_DMA_InitTypeDef structure
  * @retval None
  */
void LL_DMA_StructInit(LL_DMA_InitTypeDef *DMA_InitStruct)
{
  DMA_InitStruct->Direction           = LL_DMA_DIRECTION_PERIPH_TO_MEMORY;
  DMA_InitStruct->Mode                = LL_DMA_MODE_NORMAL;
  DMA_InitStruct->PeriphInc           = LL_DMA_PERIPH_NOINCREMENT;
  DMA_InitStruct->MemInc              = LL_DMA_MEMORY_INCREMENT;
  DMA_InitStruct->PeriphDataAlignment = LL_DMA_PDATAALIGN_BYTE;
  DMA_InitStruct->MemDataAlignment    = LL_DMA_MDATAALIGN_BYTE;
  DMA_InitStruct->Priority            = LL_DMA_PRIORITY_LOW;
}

#endif /* DMA1 || DMA2 */

/**
  * @}
  */

#endif /* USE_FULL_LL_DRIVER || CH32V407 */

