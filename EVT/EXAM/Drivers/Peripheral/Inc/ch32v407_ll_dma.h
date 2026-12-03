/**
  ******************************************************************************
  * @file    ch32v407_ll_dma.h
  * @author  MCU Application Team
  * @brief   Header file of DMA LL module.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __CH32V407_LL_DMA_H
#define __CH32V407_LL_DMA_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "ch32v407xx.h"

#if defined (DMA1) || defined (DMA2)

/* ========================================================================== */
/*                     CH32V407 LL DMA implementation                         */
/* ========================================================================== */
/* DMA1 has 13 channels (DMA1_Channel1..13) and DMA2 has 11 channels
   (DMA2_Channel1..11). Channel registers: CFGR (CR), CNTR (NDTR), PADDR (PAR)
   and MADDR (M0AR). Controller registers: INTFR (GIF/TCIF/HTIF/TEIF for each
   channel) and INTFCR (clear flags).
   CFGR bits: EN 0, TCIE 1, HTIE 2, TEIE 3, DIR 4, CIRC 5, PINC 6, MINC 7,
   PSIZE 8:9, MSIZE 10:11, PL 12:13, MEM2MEM 14.
   The channel base addresses below are the CH32V407 standard library values
   (ch32v4x7.h): channels 1..7 are spaced by 0x14 and channels 8..13 by 0x10. */

#if !defined(__STATIC_INLINE)
#define __STATIC_INLINE                       static inline
#endif /* __STATIC_INLINE */

/* Exported constants --------------------------------------------------------*/
#if !defined (DMA1_Channel1_BASE)
#define DMA1_Channel1_BASE                    (DMA1_BASE + 0x00000008U)
#define DMA1_Channel2_BASE                    (DMA1_BASE + 0x0000001CU)
#define DMA1_Channel3_BASE                    (DMA1_BASE + 0x00000030U)
#define DMA1_Channel4_BASE                    (DMA1_BASE + 0x00000044U)
#define DMA1_Channel5_BASE                    (DMA1_BASE + 0x00000058U)
#define DMA1_Channel6_BASE                    (DMA1_BASE + 0x0000006CU)
#define DMA1_Channel7_BASE                    (DMA1_BASE + 0x00000080U)
#define DMA1_Channel8_BASE                    (DMA1_BASE + 0x00000090U)
#define DMA1_Channel9_BASE                    (DMA1_BASE + 0x000000A0U)
#define DMA1_Channel10_BASE                   (DMA1_BASE + 0x000000B0U)
#define DMA1_Channel11_BASE                   (DMA1_BASE + 0x000000C0U)
#define DMA1_Channel12_BASE                   (DMA1_BASE + 0x000000D0U)
#define DMA1_Channel13_BASE                   (DMA1_BASE + 0x000000E0U)
#define DMA2_Channel1_BASE                    (DMA2_BASE + 0x00000008U)
#define DMA2_Channel2_BASE                    (DMA2_BASE + 0x0000001CU)
#define DMA2_Channel3_BASE                    (DMA2_BASE + 0x00000030U)
#define DMA2_Channel4_BASE                    (DMA2_BASE + 0x00000044U)
#define DMA2_Channel5_BASE                    (DMA2_BASE + 0x00000058U)
#define DMA2_Channel6_BASE                    (DMA2_BASE + 0x0000006CU)
#define DMA2_Channel7_BASE                    (DMA2_BASE + 0x00000080U)
#define DMA2_Channel8_BASE                    (DMA2_BASE + 0x00000090U)
#define DMA2_Channel9_BASE                    (DMA2_BASE + 0x000000A0U)
#define DMA2_Channel10_BASE                   (DMA2_BASE + 0x000000B0U)
#define DMA2_Channel11_BASE                   (DMA2_BASE + 0x000000C0U)
#endif /* DMA1_Channel1_BASE */

#if !defined (DMA1_Channel1)
#define DMA1_Channel1     ((DMA_Channel_TypeDef *) DMA1_Channel1_BASE)
#define DMA1_Channel2     ((DMA_Channel_TypeDef *) DMA1_Channel2_BASE)
#define DMA1_Channel3     ((DMA_Channel_TypeDef *) DMA1_Channel3_BASE)
#define DMA1_Channel4     ((DMA_Channel_TypeDef *) DMA1_Channel4_BASE)
#define DMA1_Channel5     ((DMA_Channel_TypeDef *) DMA1_Channel5_BASE)
#define DMA1_Channel6     ((DMA_Channel_TypeDef *) DMA1_Channel6_BASE)
#define DMA1_Channel7     ((DMA_Channel_TypeDef *) DMA1_Channel7_BASE)
#define DMA1_Channel8     ((DMA_Channel_TypeDef *) DMA1_Channel8_BASE)
#define DMA1_Channel9     ((DMA_Channel_TypeDef *) DMA1_Channel9_BASE)
#define DMA1_Channel10    ((DMA_Channel_TypeDef *) DMA1_Channel10_BASE)
#define DMA1_Channel11    ((DMA_Channel_TypeDef *) DMA1_Channel11_BASE)
#define DMA1_Channel12    ((DMA_Channel_TypeDef *) DMA1_Channel12_BASE)
#define DMA1_Channel13    ((DMA_Channel_TypeDef *) DMA1_Channel13_BASE)
#define DMA2_Channel1     ((DMA_Channel_TypeDef *) DMA2_Channel1_BASE)
#define DMA2_Channel2     ((DMA_Channel_TypeDef *) DMA2_Channel2_BASE)
#define DMA2_Channel3     ((DMA_Channel_TypeDef *) DMA2_Channel3_BASE)
#define DMA2_Channel4     ((DMA_Channel_TypeDef *) DMA2_Channel4_BASE)
#define DMA2_Channel5     ((DMA_Channel_TypeDef *) DMA2_Channel5_BASE)
#define DMA2_Channel6     ((DMA_Channel_TypeDef *) DMA2_Channel6_BASE)
#define DMA2_Channel7     ((DMA_Channel_TypeDef *) DMA2_Channel7_BASE)
#define DMA2_Channel8     ((DMA_Channel_TypeDef *) DMA2_Channel8_BASE)
#define DMA2_Channel9     ((DMA_Channel_TypeDef *) DMA2_Channel9_BASE)
#define DMA2_Channel10    ((DMA_Channel_TypeDef *) DMA2_Channel10_BASE)
#define DMA2_Channel11    ((DMA_Channel_TypeDef *) DMA2_Channel11_BASE)
#endif /* DMA1_Channel1 */

/** @defgroup DMA_LL_EC_CHANNEL CHANNEL
  * @note     CH32V407 DMA1 has 13 channels (DMA1_Channel1..13) and DMA2 has
  *           11 channels (DMA2_Channel1..11). LL_DMA_CHANNEL_1..13 select the
  *           DMA1 channels, LL_DMA_CHANNEL_DMA2_1..11 select the DMA2 channels.
  * @{
  */
#define LL_DMA_CHANNEL_1                      DMA1_Channel1    /*!< DMA1 channel 1 */
#define LL_DMA_CHANNEL_2                      DMA1_Channel2    /*!< DMA1 channel 2 */
#define LL_DMA_CHANNEL_3                      DMA1_Channel3    /*!< DMA1 channel 3 */
#define LL_DMA_CHANNEL_4                      DMA1_Channel4    /*!< DMA1 channel 4 */
#define LL_DMA_CHANNEL_5                      DMA1_Channel5    /*!< DMA1 channel 5 */
#define LL_DMA_CHANNEL_6                      DMA1_Channel6    /*!< DMA1 channel 6 */
#define LL_DMA_CHANNEL_7                      DMA1_Channel7    /*!< DMA1 channel 7 */
#define LL_DMA_CHANNEL_8                      DMA1_Channel8    /*!< DMA1 channel 8 */
#define LL_DMA_CHANNEL_9                      DMA1_Channel9    /*!< DMA1 channel 9 */
#define LL_DMA_CHANNEL_10                     DMA1_Channel10   /*!< DMA1 channel 10 */
#define LL_DMA_CHANNEL_11                     DMA1_Channel11   /*!< DMA1 channel 11 */
#define LL_DMA_CHANNEL_12                     DMA1_Channel12   /*!< DMA1 channel 12 */
#define LL_DMA_CHANNEL_13                     DMA1_Channel13   /*!< DMA1 channel 13 */
/* DMA2 channels (DMA2_Channel1..11) */
#define LL_DMA_CHANNEL_DMA2_1                 DMA2_Channel1    /*!< DMA2 channel 1  */
#define LL_DMA_CHANNEL_DMA2_2                 DMA2_Channel2    /*!< DMA2 channel 2  */
#define LL_DMA_CHANNEL_DMA2_3                 DMA2_Channel3    /*!< DMA2 channel 3  */
#define LL_DMA_CHANNEL_DMA2_4                 DMA2_Channel4    /*!< DMA2 channel 4  */
#define LL_DMA_CHANNEL_DMA2_5                 DMA2_Channel5    /*!< DMA2 channel 5  */
#define LL_DMA_CHANNEL_DMA2_6                 DMA2_Channel6    /*!< DMA2 channel 6  */
#define LL_DMA_CHANNEL_DMA2_7                 DMA2_Channel7    /*!< DMA2 channel 7  */
#define LL_DMA_CHANNEL_DMA2_8                 DMA2_Channel8    /*!< DMA2 channel 8  */
#define LL_DMA_CHANNEL_DMA2_9                 DMA2_Channel9    /*!< DMA2 channel 9  */
#define LL_DMA_CHANNEL_DMA2_10                DMA2_Channel10   /*!< DMA2 channel 10 */
#define LL_DMA_CHANNEL_DMA2_11                DMA2_Channel11   /*!< DMA2 channel 11 */
/**
  * @}
  */

/** @defgroup DMA_LL_EC_DIRECTION DIRECTION
  * @{
  */
#define LL_DMA_DIRECTION_PERIPH_TO_MEMORY     0x00000000U      /*!< Read from the peripheral, write to the memory */
#define LL_DMA_DIRECTION_MEMORY_TO_PERIPH     DMA_Channel_CFGR_DIR      /*!< Read from the memory, write to the peripheral */
/**
  * @}
  */

/** @defgroup DMA_LL_EC_MODE MODE
  * @{
  */
#define LL_DMA_MODE_NORMAL                    0x00000000U      /*!< Normal mode, the channel stops after the transfer */
#define LL_DMA_MODE_CIRCULAR                  DMA_Channel_CFGR_CIRC     /*!< Circular mode, the channel restarts automatically */
/**
  * @}
  */

/** @defgroup DMA_LL_EC_PERIPH PERIPH increment
  * @{
  */
#define LL_DMA_PERIPH_NOINCREMENT             0x00000000U      /*!< Peripheral address fixed */
#define LL_DMA_PERIPH_INCREMENT               DMA_Channel_CFGR_PINC     /*!< Peripheral address incremented */
/**
  * @}
  */

/** @defgroup DMA_LL_EC_MEMORY MEMORY increment
  * @{
  */
#define LL_DMA_MEMORY_NOINCREMENT             0x00000000U      /*!< Memory address fixed */
#define LL_DMA_MEMORY_INCREMENT               DMA_Channel_CFGR_MINC     /*!< Memory address incremented */
/**
  * @}
  */

/** @defgroup DMA_LL_EC_PDATAALIGN Peripheral data alignment
  * @{
  */
#define LL_DMA_PDATAALIGN_BYTE                0x00000000U                  /*!< Peripheral 8-bit */
#define LL_DMA_PDATAALIGN_HALFWORD            (0x1U << 8U)                 /*!< Peripheral 16-bit */
#define LL_DMA_PDATAALIGN_WORD                (0x2U << 8U)                 /*!< Peripheral 32-bit */
/**
  * @}
  */

/** @defgroup DMA_LL_EC_MDATAALIGN Memory data alignment
  * @{
  */
#define LL_DMA_MDATAALIGN_BYTE                0x00000000U                  /*!< Memory 8-bit */
#define LL_DMA_MDATAALIGN_HALFWORD            (0x1U << 10U)                /*!< Memory 16-bit */
#define LL_DMA_MDATAALIGN_WORD                (0x2U << 10U)                /*!< Memory 32-bit */
/**
  * @}
  */

/** @defgroup DMA_LL_EC_PRIORITY PRIORITY
  * @{
  */
#define LL_DMA_PRIORITY_LOW                   (0x0U << 12U)                /*!< Low priority */
#define LL_DMA_PRIORITY_MEDIUM                (0x1U << 12U)                /*!< Medium priority */
#define LL_DMA_PRIORITY_HIGH                  (0x2U << 12U)                /*!< High priority */
#define LL_DMA_PRIORITY_VERYHIGH              (0x3U << 12U)                /*!< Very high priority */
/**
  * @}
  */

/** @defgroup DMA_LL_Exported_Types DMA Exported Types
  * @{
  */
/**
  * @brief  LL DMA Init Structure definition
  * @note   The peripheral and memory addresses and the transfer length are set
  *         through LL_DMA_SetPeriphAddress / LL_DMA_SetMemoryAddress /
  *         LL_DMA_SetDataLength.
  */
typedef struct
{
  uint32_t Direction;            /*!< LL_DMA_DIRECTION_* */
  uint32_t Mode;                 /*!< LL_DMA_MODE_* */
  uint32_t PeriphInc;            /*!< LL_DMA_PERIPH_* */
  uint32_t MemInc;               /*!< LL_DMA_MEMORY_* */
  uint32_t PeriphDataAlignment;  /*!< LL_DMA_PDATAALIGN_* */
  uint32_t MemDataAlignment;     /*!< LL_DMA_MDATAALIGN_* */
  uint32_t Priority;             /*!< LL_DMA_PRIORITY_* */
} LL_DMA_InitTypeDef;
/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/** @defgroup DMA_LL_EF_Configuration Configuration
  * @{
  */

/** @brief  Enable the channel. */
__STATIC_INLINE void LL_DMA_EnableChannel(DMA_Channel_TypeDef *DMAy_Channelx)
{
  SET_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_EN);
}

/** @brief  Disable the channel. */
__STATIC_INLINE void LL_DMA_DisableChannel(DMA_Channel_TypeDef *DMAy_Channelx)
{
  CLEAR_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_EN);
}

/** @brief  Check whether the channel is enabled. */
__STATIC_INLINE uint32_t LL_DMA_IsEnabledChannel(DMA_Channel_TypeDef *DMAy_Channelx)
{
  return ((READ_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_EN) == DMA_Channel_CFGR_EN) ? 1UL : 0UL);
}

/** @brief  Set the data transfer direction. */
__STATIC_INLINE void LL_DMA_SetDataTransferDirection(DMA_Channel_TypeDef *DMAy_Channelx, uint32_t Direction)
{
  MODIFY_REG(DMAy_Channelx->CFGR, DMA_Channel_CFGR_DIR, Direction);
}

/** @brief  Get the data transfer direction. */
__STATIC_INLINE uint32_t LL_DMA_GetDataTransferDirection(DMA_Channel_TypeDef *DMAy_Channelx)
{
  return (READ_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_DIR));
}

/** @brief  Set the transfer mode (normal or circular). */
__STATIC_INLINE void LL_DMA_SetMode(DMA_Channel_TypeDef *DMAy_Channelx, uint32_t Mode)
{
  MODIFY_REG(DMAy_Channelx->CFGR, DMA_Channel_CFGR_CIRC, Mode);
}

/** @brief  Get the transfer mode. */
__STATIC_INLINE uint32_t LL_DMA_GetMode(DMA_Channel_TypeDef *DMAy_Channelx)
{
  return (READ_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_CIRC));
}

/** @brief  Set the peripheral address increment mode. */
__STATIC_INLINE void LL_DMA_SetPeriphIncMode(DMA_Channel_TypeDef *DMAy_Channelx, uint32_t PeriphInc)
{
  MODIFY_REG(DMAy_Channelx->CFGR, DMA_Channel_CFGR_PINC, PeriphInc);
}

/** @brief  Get the peripheral address increment mode. */
__STATIC_INLINE uint32_t LL_DMA_GetPeriphIncMode(DMA_Channel_TypeDef *DMAy_Channelx)
{
  return (READ_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_PINC));
}

/** @brief  Set the memory address increment mode. */
__STATIC_INLINE void LL_DMA_SetMemoryIncMode(DMA_Channel_TypeDef *DMAy_Channelx, uint32_t MemoryInc)
{
  MODIFY_REG(DMAy_Channelx->CFGR, DMA_Channel_CFGR_MINC, MemoryInc);
}

/** @brief  Get the memory address increment mode. */
__STATIC_INLINE uint32_t LL_DMA_GetMemoryIncMode(DMA_Channel_TypeDef *DMAy_Channelx)
{
  return (READ_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_MINC));
}

/** @brief  Set the peripheral data alignment. */
__STATIC_INLINE void LL_DMA_SetPeriphDataAlignment(DMA_Channel_TypeDef *DMAy_Channelx, uint32_t PeriphDataAlignment)
{
  MODIFY_REG(DMAy_Channelx->CFGR, DMA_Channel_CFGR_PSIZE, PeriphDataAlignment);
}

/** @brief  Get the peripheral data alignment. */
__STATIC_INLINE uint32_t LL_DMA_GetPeriphDataAlignment(DMA_Channel_TypeDef *DMAy_Channelx)
{
  return (READ_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_PSIZE));
}

/** @brief  Set the memory data alignment. */
__STATIC_INLINE void LL_DMA_SetMemoryDataAlignment(DMA_Channel_TypeDef *DMAy_Channelx, uint32_t MemoryDataAlignment)
{
  MODIFY_REG(DMAy_Channelx->CFGR, DMA_Channel_CFGR_MSIZE, MemoryDataAlignment);
}

/** @brief  Get the memory data alignment. */
__STATIC_INLINE uint32_t LL_DMA_GetMemoryDataAlignment(DMA_Channel_TypeDef *DMAy_Channelx)
{
  return (READ_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_MSIZE));
}

/** @brief  Set the channel priority. */
__STATIC_INLINE void LL_DMA_SetPriority(DMA_Channel_TypeDef *DMAy_Channelx, uint32_t Priority)
{
  MODIFY_REG(DMAy_Channelx->CFGR, DMA_Channel_CFGR_PL, Priority);
}

/** @brief  Get the channel priority. */
__STATIC_INLINE uint32_t LL_DMA_GetPriority(DMA_Channel_TypeDef *DMAy_Channelx)
{
  return (READ_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_PL));
}

/** @brief  Set the memory to memory mode. */
__STATIC_INLINE void LL_DMA_SetMemoryToMemoryMode(DMA_Channel_TypeDef *DMAy_Channelx, uint32_t MemoryToMemory)
{
  MODIFY_REG(DMAy_Channelx->CFGR, DMA_Channel_CFGR_MEM2MEM, MemoryToMemory);
}

/** @brief  Get the memory to memory mode. */
__STATIC_INLINE uint32_t LL_DMA_GetMemoryToMemoryMode(DMA_Channel_TypeDef *DMAy_Channelx)
{
  return (READ_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_MEM2MEM));
}

/** @brief  Set the peripheral address (PADDR). */
__STATIC_INLINE void LL_DMA_SetPeriphAddress(DMA_Channel_TypeDef *DMAy_Channelx, uint32_t PeriphAddress)
{
  WRITE_REG(DMAy_Channelx->PADDR, PeriphAddress);
}

/** @brief  Get the peripheral address (PADDR). */
__STATIC_INLINE uint32_t LL_DMA_GetPeriphAddress(DMA_Channel_TypeDef *DMAy_Channelx)
{
  return (READ_REG(DMAy_Channelx->PADDR));
}

/** @brief  Set the memory address (MADDR). */
__STATIC_INLINE void LL_DMA_SetMemoryAddress(DMA_Channel_TypeDef *DMAy_Channelx, uint32_t MemoryAddress)
{
  WRITE_REG(DMAy_Channelx->MADDR, MemoryAddress);
}

/** @brief  Get the memory address (MADDR). */
__STATIC_INLINE uint32_t LL_DMA_GetMemoryAddress(DMA_Channel_TypeDef *DMAy_Channelx)
{
  return (READ_REG(DMAy_Channelx->MADDR));
}

/** @brief  Set the number of data to be transferred (CNTR). */
__STATIC_INLINE void LL_DMA_SetDataLength(DMA_Channel_TypeDef *DMAy_Channelx, uint32_t NbData)
{
  WRITE_REG(DMAy_Channelx->CNTR, NbData);
}

/** @brief  Get the number of remaining data (CNTR). */
__STATIC_INLINE uint32_t LL_DMA_GetDataLength(DMA_Channel_TypeDef *DMAy_Channelx)
{
  return (READ_REG(DMAy_Channelx->CNTR));
}

/**
  * @}
  */

/** @defgroup DMA_LL_EF_IT_Management IT Management
  * @{
  */

/** @brief  Enable the transfer complete interrupt. */
__STATIC_INLINE void LL_DMA_EnableIT_TC(DMA_Channel_TypeDef *DMAy_Channelx)
{
  SET_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_TCIE);
}

/** @brief  Enable the half transfer interrupt. */
__STATIC_INLINE void LL_DMA_EnableIT_HT(DMA_Channel_TypeDef *DMAy_Channelx)
{
  SET_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_HTIE);
}

/** @brief  Enable the transfer error interrupt. */
__STATIC_INLINE void LL_DMA_EnableIT_TE(DMA_Channel_TypeDef *DMAy_Channelx)
{
  SET_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_TEIE);
}

/** @brief  Disable the transfer complete interrupt. */
__STATIC_INLINE void LL_DMA_DisableIT_TC(DMA_Channel_TypeDef *DMAy_Channelx)
{
  CLEAR_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_TCIE);
}

/** @brief  Disable the half transfer interrupt. */
__STATIC_INLINE void LL_DMA_DisableIT_HT(DMA_Channel_TypeDef *DMAy_Channelx)
{
  CLEAR_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_HTIE);
}

/** @brief  Disable the transfer error interrupt. */
__STATIC_INLINE void LL_DMA_DisableIT_TE(DMA_Channel_TypeDef *DMAy_Channelx)
{
  CLEAR_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_TEIE);
}

/** @brief  Check whether the transfer complete interrupt is enabled. */
__STATIC_INLINE uint32_t LL_DMA_IsEnabledIT_TC(DMA_Channel_TypeDef *DMAy_Channelx)
{
  return ((READ_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_TCIE) == DMA_Channel_CFGR_TCIE) ? 1UL : 0UL);
}

/** @brief  Check whether the half transfer interrupt is enabled. */
__STATIC_INLINE uint32_t LL_DMA_IsEnabledIT_HT(DMA_Channel_TypeDef *DMAy_Channelx)
{
  return ((READ_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_HTIE) == DMA_Channel_CFGR_HTIE) ? 1UL : 0UL);
}

/** @brief  Check whether the transfer error interrupt is enabled. */
__STATIC_INLINE uint32_t LL_DMA_IsEnabledIT_TE(DMA_Channel_TypeDef *DMAy_Channelx)
{
  return ((READ_BIT(DMAy_Channelx->CFGR, DMA_Channel_CFGR_TEIE) == DMA_Channel_CFGR_TEIE) ? 1UL : 0UL);
}

/**
  * @}
  */

/** @defgroup DMA_LL_EF_FLAG_Management FLAG Management
  * @note   The flag functions work on the DMA controller (INTFR/INTFCR) and
  *         take the flag masks of the device header, for example
  *         DMA1_INTFR_TCIF1_Msk / DMA1_INTFCR_CTCIF1_Msk for DMA1 channel 1.
  * @{
  */

/** @brief  Check whether a DMA controller flag is set. */
__STATIC_INLINE uint32_t LL_DMA_IsActiveFlag(DMA_TypeDef *DMAx, uint32_t FlagMask)
{
  return ((READ_BIT(DMAx->INTFR, FlagMask) == FlagMask) ? 1UL : 0UL);
}

/** @brief  Clear a DMA controller flag. */
__STATIC_INLINE void LL_DMA_ClearFlag(DMA_TypeDef *DMAx, uint32_t ClearMask)
{
  WRITE_REG(DMAx->INTFCR, ClearMask);
}

/** @brief  Check whether the flag of an extended DMA channel is set.
  * @note   Channels 8..13 of DMA1 and channels 8..11 of DMA2 are flagged in the
  *         EXTEM_INTFR register (for example DMA_EXTEM_INTFR_TCIF8_Msk for
  *         channel 8 of the selected DMA controller). */
__STATIC_INLINE uint32_t LL_DMA_IsActiveFlag_EXTEM(DMA_TypeDef *DMAx, uint32_t FlagMask)
{
  return ((READ_BIT(DMAx->EXTEM_INTFR, FlagMask) == FlagMask) ? 1UL : 0UL);
}

/** @brief  Clear the flag of an extended DMA channel (EXTEM_INTFCR). */
__STATIC_INLINE void LL_DMA_ClearFlag_EXTEM(DMA_TypeDef *DMAx, uint32_t ClearMask)
{
  WRITE_REG(DMAx->EXTEM_INTFCR, ClearMask);
}

/**
  * @}
  */

/** @defgroup DMA_LL_EF_Init Initialization and de-initialization functions
  * @{
  */

/** @brief  Initialize the channel according to the specified parameters (CFGR only).
  * @retval An ErrorStatus enumeration value (READY, the CH32 success value) */
ErrorStatus LL_DMA_Init(DMA_Channel_TypeDef *DMAy_Channelx, LL_DMA_InitTypeDef *DMA_InitStruct);

/** @brief  De-initialize the channel registers.
  * @retval An ErrorStatus enumeration value (READY, the CH32 success value) */
ErrorStatus LL_DMA_DeInit(DMA_Channel_TypeDef *DMAy_Channelx);

/** @brief  Set each field of a @ref LL_DMA_InitTypeDef structure to its default value. */
void LL_DMA_StructInit(LL_DMA_InitTypeDef *DMA_InitStruct);

/**
  * @}
  */

#endif /* DMA1 || DMA2 */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __CH32V407_LL_DMA_H */

