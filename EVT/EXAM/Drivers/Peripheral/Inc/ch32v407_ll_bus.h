/**
  ******************************************************************************
  * @file    ch32v407_ll_bus.h
  * @author  MCU Application Team
  * @brief   Header file of BUS LL module.

  @verbatim
                      ##### RCC Limitations #####
  ==============================================================================
    [..]
      A delay between an RCC peripheral clock enable and the effective peripheral
      enabling should be taken into account in order to manage the peripheral read/write
      from/to registers.
      (+) This delay depends on the peripheral mapping.
        (++) AHB & APB peripherals, 1 dummy read is necessary

    [..]
      Workarounds:
      (#) For AHB & APB peripherals, a dummy read to the peripheral register has been
          inserted in each LL_{BUS}_GRP{x}_EnableClock() function.

  @endverbatim
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2017 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file in
  * the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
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
#ifndef __CH32V407_LL_BUS_H
#define __CH32V407_LL_BUS_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "ch32v407xx.h"

/** @addtogroup CH32V407_LL_Driver
  * @{
  */

#if defined(RCC)

/* ========================================================================== */
/*                      CH32V407 LL BUS implementation                        */
/* ========================================================================== */

/* Private macros ------------------------------------------------------------*/
#if !defined(__STATIC_INLINE)
#define __STATIC_INLINE                       static inline
#endif /* __STATIC_INLINE */

/* Exported constants --------------------------------------------------------*/
/** @defgroup BUS_LL_EC_HB_GRP1_PERIPH  HB GRP1 PERIPH
  * @{
  */
#define LL_HB_GRP1_PERIPH_DMA1        RCC_HBPCENR_DMA1EN_Msk      /*!< DMA1 clock enable */
#define LL_HB_GRP1_PERIPH_DMA2        RCC_HBPCENR_DMA2EN_Msk      /*!< DMA2 clock enable */
#define LL_HB_GRP1_PERIPH_SRAM        RCC_HBPCENR_SRAMEN_Msk      /*!< SRAM clock enable */
#define LL_HB_GRP1_PERIPH_LTDC        RCC_HBPCENR_LTDCEN_Msk      /*!< LTDC clock enable */
#define LL_HB_GRP1_PERIPH_PSRAM       RCC_HBPCENR_PSRAMEN_Msk     /*!< PSRAM clock enable */
#define LL_HB_GRP1_PERIPH_I3C         RCC_HBPCENR_I3CEN_Msk       /*!< I3C clock enable */
#define LL_HB_GRP1_PERIPH_CRC         RCC_HBPCENR_CRCEN_Msk       /*!< CRC clock enable */
#define LL_HB_GRP1_PERIPH_ARGB        RCC_HBPCENR_ARGBEN_Msk      /*!< ARGB clock enable */
#define LL_HB_GRP1_PERIPH_FSMC        RCC_HBPCENR_FSMCEN_Msk      /*!< FSMC clock enable */
#define LL_HB_GRP1_PERIPH_TRNG        RCC_HBPCENR_TRNGEN_Msk      /*!< TRNG clock enable */
#define LL_HB_GRP1_PERIPH_SDIO        RCC_HBPCENR_SDIOEN_Msk      /*!< SDIO clock enable */
#define LL_HB_GRP1_PERIPH_USBHS2      RCC_HBPCENR_USBHS2EN_Msk    /*!< USBHS2 clock enable */
#define LL_HB_GRP1_PERIPH_USBHS1      RCC_HBPCENR_USBHS1EN_Msk    /*!< USBHS1 clock enable */
#define LL_HB_GRP1_PERIPH_DVP         RCC_HBPCENR_DVPEN_Msk       /*!< DVP clock enable */
#define LL_HB_GRP1_PERIPH_ETHMAC      RCC_HBPCENR_ETHMACEN_Msk    /*!< ETH MAC clock enable */
/**
  * @}
  */

/** @defgroup BUS_LL_EC_PB2_GRP1_PERIPH  PB2 GRP1 PERIPH
  * @{
  */
#define LL_PB2_GRP1_PERIPH_AFIO       RCC_PB2PCENR_AFIOEN_Msk     /*!< AFIO clock enable */
#define LL_PB2_GRP1_PERIPH_IOPA       RCC_PB2PCENR_IOPAEN_Msk     /*!< GPIOA clock enable */
#define LL_PB2_GRP1_PERIPH_IOPB       RCC_PB2PCENR_IOPBEN_Msk     /*!< GPIOB clock enable */
#define LL_PB2_GRP1_PERIPH_IOPC       RCC_PB2PCENR_IOPCEN_Msk     /*!< GPIOC clock enable */
#define LL_PB2_GRP1_PERIPH_IOPD       RCC_PB2PCENR_IOPDEN_Msk     /*!< GPIOD clock enable */
#define LL_PB2_GRP1_PERIPH_IOPE       RCC_PB2PCENR_IOPEEN_Msk     /*!< GPIOE clock enable */
#define LL_PB2_GRP1_PERIPH_ADC1       RCC_PB2PCENR_ADC1EN_Msk     /*!< ADC1 clock enable */
#define LL_PB2_GRP1_PERIPH_ADC2       RCC_PB2PCENR_ADC2EN_Msk     /*!< ADC2 clock enable */
#define LL_PB2_GRP1_PERIPH_TIM1       RCC_PB2PCENR_TIM1EN_Msk     /*!< TIM1 clock enable */
#define LL_PB2_GRP1_PERIPH_SPI1       RCC_PB2PCENR_SPI1EN_Msk     /*!< SPI1 clock enable */
#define LL_PB2_GRP1_PERIPH_TIM8       RCC_PB2PCENR_TIM8EN_Msk     /*!< TIM8 clock enable */
#define LL_PB2_GRP1_PERIPH_USART1     RCC_PB2PCENR_USART1EN_Msk   /*!< USART1 clock enable */
/**
  * @}
  */

/** @defgroup BUS_LL_EC_PB1_GRP1_PERIPH  PB1 GRP1 PERIPH
  * @{
  */
#define LL_PB1_GRP1_PERIPH_TIM2       RCC_PB1PCENR_TIM2EN_Msk     /*!< TIM2 clock enable */
#define LL_PB1_GRP1_PERIPH_TIM3       RCC_PB1PCENR_TIM3EN_Msk     /*!< TIM3 clock enable */
#define LL_PB1_GRP1_PERIPH_TIM4       RCC_PB1PCENR_TIM4EN_Msk     /*!< TIM4 clock enable */
#define LL_PB1_GRP1_PERIPH_TIM5       RCC_PB1PCENR_TIM5EN_Msk     /*!< TIM5 clock enable */
#define LL_PB1_GRP1_PERIPH_TIM6       RCC_PB1PCENR_TIM6EN_Msk     /*!< TIM6 clock enable */
#define LL_PB1_GRP1_PERIPH_TIM7       RCC_PB1PCENR_TIM7EN_Msk     /*!< TIM7 clock enable */
#define LL_PB1_GRP1_PERIPH_USART6     RCC_PB1PCENR_USART6EN_Msk   /*!< USART6 clock enable */
#define LL_PB1_GRP1_PERIPH_USART7     RCC_PB1PCENR_USART7EN_Msk   /*!< USART7 clock enable */
#define LL_PB1_GRP1_PERIPH_USART8     RCC_PB1PCENR_USART8EN_Msk   /*!< USART8 clock enable */
#define LL_PB1_GRP1_PERIPH_USART9     RCC_PB1PCENR_USART9EN_Msk   /*!< USART9 clock enable */
#define LL_PB1_GRP1_PERIPH_USART10    RCC_PB1PCENR_USART10EN_Msk  /*!< USART10 clock enable */
#define LL_PB1_GRP1_PERIPH_WWDG       RCC_PB1PCENR_WWDGEN_Msk     /*!< WWDG clock enable */
#define LL_PB1_GRP1_PERIPH_SPI2       RCC_PB1PCENR_SPI2EN_Msk     /*!< SPI2 clock enable */
#define LL_PB1_GRP1_PERIPH_SPI3       RCC_PB1PCENR_SPI3EN_Msk     /*!< SPI3 clock enable */
#define LL_PB1_GRP1_PERIPH_USART2     RCC_PB1PCENR_USART2EN_Msk   /*!< USART2 clock enable */
#define LL_PB1_GRP1_PERIPH_USART3     RCC_PB1PCENR_USART3EN_Msk   /*!< USART3 clock enable */
#define LL_PB1_GRP1_PERIPH_USART4     RCC_PB1PCENR_USART4EN_Msk   /*!< USART4 clock enable */
#define LL_PB1_GRP1_PERIPH_USART5     RCC_PB1PCENR_USART5EN_Msk   /*!< USART5 clock enable */
#define LL_PB1_GRP1_PERIPH_I2C        RCC_PB1PCENR_I2CEN_Msk      /*!< I2C clock enable */
#define LL_PB1_GRP1_PERIPH_CAN1       RCC_PB1PCENR_CAN1EN_Msk     /*!< CAN1 clock enable */
#define LL_PB1_GRP1_PERIPH_BKP        RCC_PB1PCENR_BKPEN_Msk      /*!< BKP clock enable */
#define LL_PB1_GRP1_PERIPH_PWR        RCC_PB1PCENR_PWREN_Msk      /*!< PWR clock enable */
#define LL_PB1_GRP1_PERIPH_DAC        RCC_PB1PCENR_DACEN_Msk      /*!< DAC clock enable */
/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/** @defgroup BUS_LL_EF_HB_GRP1 HB GRP1
  * @{
  */
/** @brief  Enable the HB (AHB) peripheral clock(s). */
__STATIC_INLINE void LL_HB_GRP1_EnableClock(uint32_t Periphs) { SET_BIT(RCC->HBPCENR, Periphs); }
/** @brief  Disable the HB (AHB) peripheral clock(s). */
__STATIC_INLINE void LL_HB_GRP1_DisableClock(uint32_t Periphs) { CLEAR_BIT(RCC->HBPCENR, Periphs); }
/** @brief  Check whether the HB (AHB) peripheral clock(s) is/are enabled. */
__STATIC_INLINE uint32_t LL_HB_GRP1_IsEnabledClock(uint32_t Periphs)
{
  return ((READ_BIT(RCC->HBPCENR, Periphs) == Periphs) ? 1UL : 0UL);
}
/** @brief  Force the reset of the HB (AHB) peripheral(s). */
__STATIC_INLINE void LL_HB_GRP1_ForceReset(uint32_t Periphs) { SET_BIT(RCC->HBRSTR, Periphs); }
/** @brief  Release the reset of the HB (AHB) peripheral(s). */
__STATIC_INLINE void LL_HB_GRP1_ReleaseReset(uint32_t Periphs) { CLEAR_BIT(RCC->HBRSTR, Periphs); }
/**
  * @}
  */

/** @defgroup BUS_LL_EF_PB2_GRP1 PB2 GRP1
  * @{
  */
/** @brief  Enable the PB2 (APB2) peripheral clock(s). */
__STATIC_INLINE void LL_PB2_GRP1_EnableClock(uint32_t Periphs) { SET_BIT(RCC->PB2PCENR, Periphs); }
/** @brief  Disable the PB2 (APB2) peripheral clock(s). */
__STATIC_INLINE void LL_PB2_GRP1_DisableClock(uint32_t Periphs) { CLEAR_BIT(RCC->PB2PCENR, Periphs); }
/** @brief  Check whether the PB2 (APB2) peripheral clock(s) is/are enabled. */
__STATIC_INLINE uint32_t LL_PB2_GRP1_IsEnabledClock(uint32_t Periphs)
{
  return ((READ_BIT(RCC->PB2PCENR, Periphs) == Periphs) ? 1UL : 0UL);
}
/** @brief  Force the reset of the PB2 (APB2) peripheral(s). */
__STATIC_INLINE void LL_PB2_GRP1_ForceReset(uint32_t Periphs) { SET_BIT(RCC->PB2PRSTR, Periphs); }
/** @brief  Release the reset of the PB2 (APB2) peripheral(s). */
__STATIC_INLINE void LL_PB2_GRP1_ReleaseReset(uint32_t Periphs) { CLEAR_BIT(RCC->PB2PRSTR, Periphs); }
/**
  * @}
  */

/** @defgroup BUS_LL_EF_PB1_GRP1 PB1 GRP1
  * @{
  */
/** @brief  Enable the PB1 (APB1) peripheral clock(s). */
__STATIC_INLINE void LL_PB1_GRP1_EnableClock(uint32_t Periphs) { SET_BIT(RCC->PB1PCENR, Periphs); }
/** @brief  Disable the PB1 (APB1) peripheral clock(s). */
__STATIC_INLINE void LL_PB1_GRP1_DisableClock(uint32_t Periphs) { CLEAR_BIT(RCC->PB1PCENR, Periphs); }
/** @brief  Check whether the PB1 (APB1) peripheral clock(s) is/are enabled. */
__STATIC_INLINE uint32_t LL_PB1_GRP1_IsEnabledClock(uint32_t Periphs)
{
  return ((READ_BIT(RCC->PB1PCENR, Periphs) == Periphs) ? 1UL : 0UL);
}
/** @brief  Force the reset of the PB1 (APB1) peripheral(s). */
__STATIC_INLINE void LL_PB1_GRP1_ForceReset(uint32_t Periphs) { SET_BIT(RCC->PB1PRSTR, Periphs); }
/** @brief  Release the reset of the PB1 (APB1) peripheral(s). */
__STATIC_INLINE void LL_PB1_GRP1_ReleaseReset(uint32_t Periphs) { CLEAR_BIT(RCC->PB1PRSTR, Periphs); }
/**
  * @}
  */

#endif /* defined(RCC) */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __CH32V407_LL_BUS_H */

