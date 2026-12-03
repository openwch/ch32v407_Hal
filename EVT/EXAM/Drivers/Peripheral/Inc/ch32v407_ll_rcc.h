/**
  ******************************************************************************
  * @file    ch32v407_ll_rcc.h
  * @author  MCU Application Team
  * @brief   Header file of RCC LL module.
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
#ifndef __CH32V407_LL_RCC_H
#define __CH32V407_LL_RCC_H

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
/*                     CH32V407 LL RCC implementation                         */
/* ========================================================================== */

/* Exported types ------------------------------------------------------------*/
/** @defgroup RCC_LL_EC_OSC_VALUES Oscillator Values adaptation
  * @brief    Defines used to adapt values of different oscillators
  * @note     These values could be modified in the user environment according
  *           to HW set-up.
  * @{
  */
#if !defined  (HSE_VALUE)
#define HSE_VALUE               25000000U  /*!< Value of the HSE oscillator in Hz */
#endif /* HSE_VALUE */

#if !defined  (HSI_VALUE)
#define HSI_VALUE               20000000U  /*!< Value of the HSI oscillator in Hz */
#endif /* HSI_VALUE */

#if !defined  (LSE_VALUE)
#define LSE_VALUE               32768U     /*!< Value of the LSE oscillator in Hz */
#endif /* LSE_VALUE */

#if !defined  (LSI_VALUE)
#define LSI_VALUE               40000U     /*!< Value of the LSI oscillator in Hz */
#endif /* LSI_VALUE */

#if !defined  (EXTERNAL_CLOCK_VALUE)
#define EXTERNAL_CLOCK_VALUE    12288000U  /*!< Value of the external clock in Hz */
#endif /* EXTERNAL_CLOCK_VALUE */
/**
  * @}
  */

/** @defgroup RCC_LL_Exported_Types RCC Exported Types
  * @{
  */

/** @defgroup LL_ES_CLOCK_FREQ Clocks Frequency Structure
  * @{
  */

/**
  * @brief  RCC Clocks Frequency Structure
  */
typedef struct
{
  uint32_t SYSCLK_Frequency;        /*!< SYSCLK clock frequency */
  uint32_t HCLK_Frequency;          /*!< HCLK clock frequency */
  uint32_t PCLK1_Frequency;         /*!< PCLK1 clock frequency */
  uint32_t PCLK2_Frequency;         /*!< PCLK2 clock frequency */
} LL_RCC_ClocksTypeDef;

/**
  * @}
  */

/**
  * @}
  */

/* Exported constants --------------------------------------------------------*/
/** @defgroup RCC_LL_EC_CLEAR_FLAG Clear Flags Defines
  * @brief    Flags defines which can be used with LL_RCC_WriteReg function
  * @{
  */
#define LL_RCC_INTR_LSIRDYC               RCC_INTR_LSIRDYC_Msk   /*!< LSI Ready Interrupt Clear */
#define LL_RCC_INTR_LSERDYC               RCC_INTR_LSERDYC_Msk   /*!< LSE Ready Interrupt Clear */
#define LL_RCC_INTR_HSIRDYC               RCC_INTR_HSIRDYC_Msk   /*!< HSI Ready Interrupt Clear */
#define LL_RCC_INTR_HSERDYC               RCC_INTR_HSERDYC_Msk   /*!< HSE Ready Interrupt Clear */
#define LL_RCC_INTR_CSSC                  RCC_INTR_CSSC_Msk      /*!< Clock Security System Interrupt Clear */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_GET_FLAG Get Flags Defines
  * @brief    Flags defines which can be used with LL_RCC_ReadReg function
  * @{
  */
#define LL_RCC_INTR_LSIRDYF               RCC_INTR_LSIRDYF_Msk   /*!< LSI Ready Interrupt flag */
#define LL_RCC_INTR_LSERDYF               RCC_INTR_LSERDYF_Msk   /*!< LSE Ready Interrupt flag */
#define LL_RCC_INTR_HSIRDYF               RCC_INTR_HSIRDYF_Msk   /*!< HSI Ready Interrupt flag */
#define LL_RCC_INTR_HSERDYF               RCC_INTR_HSERDYF_Msk   /*!< HSE Ready Interrupt flag */
#define LL_RCC_INTR_CSSF                  RCC_INTR_CSSF_Msk      /*!< Clock Security System Interrupt flag */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_IT IT Defines
  * @brief    IT defines which can be used with LL_RCC_ReadReg and
  *           LL_RCC_WriteReg functions
  * @{
  */
#define LL_RCC_INTR_LSIRDYIE              RCC_INTR_LSIRDYIE_Msk  /*!< LSI Ready Interrupt Enable */
#define LL_RCC_INTR_LSERDYIE              RCC_INTR_LSERDYIE_Msk  /*!< LSE Ready Interrupt Enable */
#define LL_RCC_INTR_HSIRDYIE              RCC_INTR_HSIRDYIE_Msk  /*!< HSI Ready Interrupt Enable */
#define LL_RCC_INTR_HSERDYIE              RCC_INTR_HSERDYIE_Msk  /*!< HSE Ready Interrupt Enable */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_OSCILLATOR Oscillator Configuration
  * @{
  */
#define LL_RCC_HSE_OFF                    0x00000000U                   /*!< HSE oscillator OFF */
#define LL_RCC_HSE_ON                     RCC_CTLR_HSEON_Msk            /*!< HSE oscillator ON */
#define LL_RCC_HSE_BYPASS                 (RCC_CTLR_HSEBYP_Msk | RCC_CTLR_HSEON_Msk) /*!< HSE oscillator bypassed with an external clock */

#define LL_RCC_HSI_OFF                    0x00000000U                   /*!< HSI oscillator OFF */
#define LL_RCC_HSI_ON                     RCC_CTLR_HSION_Msk            /*!< HSI oscillator ON */

#define LL_RCC_HSI_CALIBRATION_DEFAULT    0x10U                         /*!< Default HSI calibration trimming value */

#define LL_RCC_LSE_OFF                    0x00000000U                   /*!< LSE oscillator OFF */
#define LL_RCC_LSE_ON                     RCC_BDCTLR_LSEON_Msk          /*!< LSE oscillator ON */
#define LL_RCC_LSE_BYPASS                 (RCC_BDCTLR_LSEBYP_Msk | RCC_BDCTLR_LSEON_Msk) /*!< LSE oscillator bypassed with an external clock */

#define LL_RCC_LSI_OFF                    0x00000000U                   /*!< LSI oscillator OFF */
#define LL_RCC_LSI_ON                     RCC_RSTSCKR_LSION_Msk         /*!< LSI oscillator ON */

#define LL_RCC_USBHSPLL_OFF               0x00000000U                   /*!< USBHS PLL OFF */
#define LL_RCC_USBHSPLL_ON                RCC_CTLR_USBHS_PLLON_Msk      /*!< USBHS PLL ON */

#define LL_RCC_ETHPLL_OFF                 0x00000000U                   /*!< ETH PLL OFF */
#define LL_RCC_ETHPLL_ON                  RCC_CTLR_ETH_PLLON_Msk        /*!< ETH PLL ON */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_USBHSPLL_REF USBHS PLL Reference Clock
  * @{
  */
#define LL_RCC_USBHSPLL_REFCLK_25M        0x00000000U                          /*!< 25 MHz USBHS PLL reference */
#define LL_RCC_USBHSPLL_REFCLK_20M        (0x1U << RCC_CFGR2_USBHSPLLCLK_Pos)  /*!< 20 MHz USBHS PLL reference */
#define LL_RCC_USBHSPLL_REFCLK_24M        (0x2U << RCC_CFGR2_USBHSPLLCLK_Pos)  /*!< 24 MHz USBHS PLL reference */
#define LL_RCC_USBHSPLL_REFCLK_32M        (0x3U << RCC_CFGR2_USBHSPLLCLK_Pos)  /*!< 32 MHz USBHS PLL reference */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_SYSCLK_SOURCE System Clock Source (CFGR0 SW)
  * @{
  */
#define LL_RCC_SYS_CLKSOURCE_HSI          0x00000000U                   /*!< HSI selected as system clock */
#define LL_RCC_SYS_CLKSOURCE_HSE          0x00000001U                   /*!< HSE selected as system clock */
#define LL_RCC_SYS_CLKSOURCE_SYSPLL       0x00000002U                   /*!< System PLL selected as system clock */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_SYSCLK_SOURCE_STATUS System Clock Source Status (CFGR0 SWS)
  * @{
  */
#define LL_RCC_SYS_CLKSOURCE_STATUS_HSI   0x00000000U                             /*!< HSI used as system clock */
#define LL_RCC_SYS_CLKSOURCE_STATUS_HSE   (0x1U << RCC_CFGR0_SWS_Pos)             /*!< HSE used as system clock */
#define LL_RCC_SYS_CLKSOURCE_STATUS_SYSPLL (0x2U << RCC_CFGR0_SWS_Pos)            /*!< System PLL used as system clock */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_SYSCLK_DIV SYSCLK Divider (CFGR0 HPRE)
  * @{
  */
#define LL_RCC_SYSCLK_DIV_1               0x00000000U
#define LL_RCC_SYSCLK_DIV_2               (0x8U << RCC_CFGR0_HPRE_Pos)  /*!< 0x00000080 */
#define LL_RCC_SYSCLK_DIV_4               (0x9U << RCC_CFGR0_HPRE_Pos)  /*!< 0x00000090 */
#define LL_RCC_SYSCLK_DIV_8               (0xAU << RCC_CFGR0_HPRE_Pos)  /*!< 0x000000A0 */
#define LL_RCC_SYSCLK_DIV_16              (0xBU << RCC_CFGR0_HPRE_Pos)  /*!< 0x000000B0 */
#define LL_RCC_SYSCLK_DIV_64              (0xCU << RCC_CFGR0_HPRE_Pos)  /*!< 0x000000C0 */
#define LL_RCC_SYSCLK_DIV_128             (0xDU << RCC_CFGR0_HPRE_Pos)  /*!< 0x000000D0 */
#define LL_RCC_SYSCLK_DIV_256             (0xEU << RCC_CFGR0_HPRE_Pos)  /*!< 0x000000E0 */
#define LL_RCC_SYSCLK_DIV_512             (0xFU << RCC_CFGR0_HPRE_Pos)  /*!< 0x000000F0 */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_APB1_DIV PB1 (APB1) Divider (CFGR0 PPRE1)
  * @{
  */
#define LL_RCC_APB1_DIV_1                 0x00000000U
#define LL_RCC_APB1_DIV_2                 (0x4U << RCC_CFGR0_PPRE1_Pos)  /*!< 0x00000400 */
#define LL_RCC_APB1_DIV_4                 (0x5U << RCC_CFGR0_PPRE1_Pos)  /*!< 0x00000500 */
#define LL_RCC_APB1_DIV_8                 (0x6U << RCC_CFGR0_PPRE1_Pos)  /*!< 0x00000600 */
#define LL_RCC_APB1_DIV_16                (0x7U << RCC_CFGR0_PPRE1_Pos)  /*!< 0x00000700 */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_APB2_DIV PB2 (APB2) Divider (CFGR0 PPRE2)
  * @{
  */
#define LL_RCC_APB2_DIV_1                 0x00000000U
#define LL_RCC_APB2_DIV_2                 (0x4U << RCC_CFGR0_PPRE2_Pos)  /*!< 0x00002000 */
#define LL_RCC_APB2_DIV_4                 (0x5U << RCC_CFGR0_PPRE2_Pos)  /*!< 0x00002800 */
#define LL_RCC_APB2_DIV_8                 (0x6U << RCC_CFGR0_PPRE2_Pos)  /*!< 0x00003000 */
#define LL_RCC_APB2_DIV_16                (0x7U << RCC_CFGR0_PPRE2_Pos)  /*!< 0x00003800 */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_ADC_DIV ADC Prescaler (CFGR0 ADCPRE)
  * @{
  */
#define LL_RCC_ADC_DIV_2                  (0x0U << RCC_CFGR0_ADCPRE_Pos)  /*!< 0x00000000 */
#define LL_RCC_ADC_DIV_4                  (0x1U << RCC_CFGR0_ADCPRE_Pos)  /*!< 0x00004000 */
#define LL_RCC_ADC_DIV_6                  (0x2U << RCC_CFGR0_ADCPRE_Pos)  /*!< 0x00008000 */
#define LL_RCC_ADC_DIV_8                  (0x3U << RCC_CFGR0_ADCPRE_Pos)  /*!< 0x0000C000 */

/** @defgroup RCC_LL_ADC Duty (CFGR0 ADCDuty)
  * @{
  */
#define LL_RCC_ADC_ADCDutyMode0           (0x0U << RCC_CFGR0_ADC_DUTY_SEL_Pos)  /*!< 0x00000000 */
#define LL_RCC_ADC_ADCDutyMode1           (0x1U << RCC_CFGR0_ADC_DUTY_SEL_Pos)  /*!< 0x20000000 */
#define LL_RCC_ADC_ADCDutyMode2           (0x2U << RCC_CFGR0_ADC_DUTY_SEL_Pos)  /*!< 0x40000000 */
#define LL_RCC_ADC_ADCDutyMode3           (0x3U << RCC_CFGR0_ADC_DUTY_SEL_Pos)  /*!< 0x60000000 */

/** @defgroup RCC_LL_ADC Clock Source (CFGR0 ADCDuty)
  * @{
  */
#define LL_RCC_ADC_CLKSOURCE_HCLK           (0x0U << RCC_CFGR0_ADCSRC_Pos)  /*!< 0x00000000 */
#define LL_RCC_ADC_CLKSOURCE_USBHSPLL_Div   (0x1U << RCC_CFGR0_ADCSRC_Pos)  /*!< 0x10000000 */


/**
  * @}
  */
  

/** @defgroup RCC_LL_EC_MCO1SOURCE MCO Clock Source (CFGR0 MCO)
  * @{
  */
#define LL_RCC_MCO1SOURCE_NOCLOCK         0x00000000U                   /*!< MCO output disabled */
#define LL_RCC_MCO1SOURCE_SYSCLK          0x04000000U                   /*!< SYSCLK selected as MCO source */
#define LL_RCC_MCO1SOURCE_HSI             0x05000000U                   /*!< HSI selected as MCO source */
#define LL_RCC_MCO1SOURCE_HSE             0x06000000U                   /*!< HSE selected as MCO source */
#define LL_RCC_MCO1SOURCE_UTMI            0x07000000U                   /*!< USBHS PHY clock selected as MCO source */
#define LL_RCC_MCO1SOURCE_ETHPLL_DIV8     0x08000000U                   /*!< ETH PLL / 8 selected as MCO source */
#define LL_RCC_MCO1SOURCE_XT1             0x0A000000U                   /*!< External XT1 clock selected as MCO source */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_PLLSOURCE Main PLL Clock Source (CFGR0 PLLSRC)
  * @{
  */
#define LL_RCC_PLLSOURCE_HSI              0x00000000U                   /*!< HSI selected as main PLL source */
#define LL_RCC_PLLSOURCE_HSE              RCC_CFGR0_PLLSRC_Msk          /*!< HSE selected as main PLL source */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_PLL_MUL Main PLL Multiplication Factor (CFGR0 PLLMUL)
  * @note     Values x_5 are the fractional factors; the PLL output is
  *           multiplied by x and divided by 2 afterwards.
  * @{
  */
#define LL_RCC_PLL_MUL_8                  (0x00U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_9                  (0x01U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_10                 (0x02U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_11                 (0x03U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_12                 (0x04U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_12_5               (0x05U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_13                 (0x06U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_13_5               (0x07U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_14                 (0x08U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_14_5               (0x09U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_15                 (0x0AU << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_15_5               (0x0BU << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_16                 (0x0CU << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_16_5               (0x0DU << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_17                 (0x0EU << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_17_5               (0x0FU << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_18                 (0x10U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_18_5               (0x11U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_19                 (0x12U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_19_5               (0x13U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_20                 (0x14U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_21                 (0x15U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_22                 (0x16U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_24                 (0x17U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_26                 (0x18U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_28                 (0x19U << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_30                 (0x1AU << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_32                 (0x1BU << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_34                 (0x1CU << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_36                 (0x1DU << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_38                 (0x1EU << RCC_CFGR0_PLLMUL_Pos)
#define LL_RCC_PLL_MUL_40                 (0x1FU << RCC_CFGR0_PLLMUL_Pos)
/**
  * @}
  */

/** @defgroup RCC_LL_EC_SYSPLL_SOURCE System PLL Clock Source (CFGR2 SYSPLLSRC)
  * @{
  */
#define LL_RCC_SYSPLLSOURCE_USBHSPLL      0x00000000U                          /*!< USBHS PLL used as system PLL source */
#define LL_RCC_SYSPLLSOURCE_ETHPLL        (0x1U << RCC_CFGR2_SYSPLLSRC_Pos)    /*!< ETH PLL used as system PLL source */
#define LL_RCC_SYSPLLSOURCE_USBHSPLL_DIVMUL (0x2U << RCC_CFGR2_SYSPLLSRC_Pos)  /*!< USBHS PLL used as system PLL source */
#define LL_RCC_SYSPLLSOURCE_ETHPLL_DIVMUL (0x3U << RCC_CFGR2_SYSPLLSRC_Pos)    /*!< ETH PLL used as system PLL source */
#define LL_RCC_SYSPLLSOURCE_PLL_DIVMUL    (0x6U << RCC_CFGR2_SYSPLLSRC_Pos)    /*!< Main PLL used as system PLL source */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_SYSPLL_DIV System PLL Output Divider (CFGR2 SYSPLLDIV)
  * @{
  */
#define LL_RCC_SYSPLL_DIV_1               0x00000000U
#define LL_RCC_SYSPLL_DIV_2               (0x1U << RCC_CFGR2_SYSPLLDIV_Pos)
#define LL_RCC_SYSPLL_DIV_3               (0x2U << RCC_CFGR2_SYSPLLDIV_Pos)
#define LL_RCC_SYSPLL_DIV_4               (0x3U << RCC_CFGR2_SYSPLLDIV_Pos)
#define LL_RCC_SYSPLL_DIV_5               (0x4U << RCC_CFGR2_SYSPLLDIV_Pos)
#define LL_RCC_SYSPLL_DIV_6               (0x5U << RCC_CFGR2_SYSPLLDIV_Pos)
#define LL_RCC_SYSPLL_DIV_7               (0x6U << RCC_CFGR2_SYSPLLDIV_Pos)
#define LL_RCC_SYSPLL_DIV_8               (0x7U << RCC_CFGR2_SYSPLLDIV_Pos)
/**
  * @}
  */

/** @defgroup RCC_LL_EC_RTC_CLKSOURCE RTC Clock Source (BDCTLR RTCSEL)
  * @{
  */
#define LL_RCC_RTC_CLKSOURCE_NONE         0x00000000U                   /*!< No clock used as RTC clock */
#define LL_RCC_RTC_CLKSOURCE_LSE          0x00000100U                   /*!< LSE used as RTC clock */
#define LL_RCC_RTC_CLKSOURCE_LSI          0x00000200U                   /*!< LSI used as RTC clock */
#define LL_RCC_RTC_CLKSOURCE_HSE_DIV128   0x00000300U                   /*!< HSE divided by 128 used as RTC clock */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_LTDC_CLKSOURCE LTDC Clock Source (CFGR2 LTDCSRC)
  * @{
  */
#define LL_RCC_LTDC_CLKSOURCE_ETHPLL      0x00000000U                   /*!< ETH PLL used as LTDC clock */
#define LL_RCC_LTDC_CLKSOURCE_USBHSPLL    RCC_CFGR2_LTDCSRC_Msk         /*!< USBHS PLL used as LTDC clock */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_RNG_CLKSOURCE RNG Clock Source
  * @{
  */
#define LL_RCC_RNG_CLKSOURCE_SYSCLK       0x00000000U                   /*!< SYSCLK used as RNG clock */
#define LL_RCC_RNG_CLKSOURCE_USBHSPLL     0x00080000U                   /*!< USBHS PLL used as RNG clock */
#define LL_RCC_RNG_CLKSOURCE_ETHPLL       0x00080080U                   /*!< ETH PLL used as RNG clock */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_I2S2_CLKSOURCE I2S2 Clock Source
  * @{
  */
#define LL_RCC_I2S2_CLKSOURCE_SYSCLK      0x00000000U                   /*!< SYSCLK used as I2S2 clock */
#define LL_RCC_I2S2_CLKSOURCE_USBHSPLL    0x00020000U                   /*!< USBHS PLL used as I2S2 clock */
#define LL_RCC_I2S2_CLKSOURCE_ETHPLL      0x00020080U                   /*!< ETH PLL used as I2S2 clock */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_I2S3_CLKSOURCE I2S3 Clock Source
  * @{
  */
#define LL_RCC_I2S3_CLKSOURCE_SYSCLK      0x00000000U                   /*!< SYSCLK used as I2S3 clock */
#define LL_RCC_I2S3_CLKSOURCE_USBHSPLL    0x00040000U                   /*!< USBHS PLL used as I2S3 clock */
#define LL_RCC_I2S3_CLKSOURCE_ETHPLL      0x00040080U                   /*!< ETH PLL used as I2S3 clock */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_PERIPH_HB HB (AHB) Peripherals
  * @{
  */
#define LL_HB_PERIPH_DMA1                 RCC_HBPCENR_DMA1EN_Msk        /*!< DMA1 clock enable */
#define LL_HB_PERIPH_DMA2                 RCC_HBPCENR_DMA2EN_Msk        /*!< DMA2 clock enable */
#define LL_HB_PERIPH_SRAM                 RCC_HBPCENR_SRAMEN_Msk        /*!< SRAM clock enable */
#define LL_HB_PERIPH_LTDC                 RCC_HBPCENR_LTDCEN_Msk        /*!< LTDC clock enable */
#define LL_HB_PERIPH_PSRAM                RCC_HBPCENR_PSRAMEN_Msk       /*!< PSRAM clock enable */
#define LL_HB_PERIPH_I3C                  RCC_HBPCENR_I3CEN_Msk         /*!< I3C clock enable */
#define LL_HB_PERIPH_CRC                  RCC_HBPCENR_CRCEN_Msk         /*!< CRC clock enable */
#define LL_HB_PERIPH_ARGB                 RCC_HBPCENR_ARGBEN_Msk        /*!< ARGB clock enable */
#define LL_HB_PERIPH_FSMC                 RCC_HBPCENR_FSMCEN_Msk        /*!< FSMC clock enable */
#define LL_HB_PERIPH_TRNG                 RCC_HBPCENR_TRNGEN_Msk        /*!< TRNG clock enable */
#define LL_HB_PERIPH_SDIO                 RCC_HBPCENR_SDIOEN_Msk        /*!< SDIO clock enable */
#define LL_HB_PERIPH_USBHS2               RCC_HBPCENR_USBHS2EN_Msk      /*!< USBHS2 clock enable */
#define LL_HB_PERIPH_USBHS1               RCC_HBPCENR_USBHS1EN_Msk      /*!< USBHS1 clock enable */
#define LL_HB_PERIPH_DVP                  RCC_HBPCENR_DVPEN_Msk         /*!< DVP clock enable */
#define LL_HB_PERIPH_ETHMAC               RCC_HBPCENR_ETHMACEN_Msk      /*!< ETH MAC clock enable */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_RESET_HB HB (AHB) Peripherals Reset
  * @{
  */
#define LL_HB_RESET_LTDC                  RCC_HBRSTR_LTDCRST_Msk       /*!< LTDC reset */
#define LL_HB_RESET_PSRAM                 RCC_HBRSTR_PSRAMRST_Msk      /*!< PSRAM reset */
#define LL_HB_RESET_I3C                   RCC_HBRSTR_I3CRST_Msk        /*!< I3C reset */
#define LL_HB_RESET_ARGB                  RCC_HBRSTR_ARGBRST_Msk       /*!< ARGB reset */
#define LL_HB_RESET_USBHS2                RCC_HBRSTR_USBHS2RST_Msk     /*!< USBHS2 reset */
#define LL_HB_RESET_USBHS1                RCC_HBRSTR_USBHS1RST_Msk     /*!< USBHS1 reset */
#define LL_HB_RESET_DVP                   RCC_HBRSTR_DVPRST_Msk        /*!< DVP reset */
#define LL_HB_RESET_ETHMAC                RCC_HBRSTR_ETHMACRST_Msk     /*!< ETH MAC reset */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_PERIPH_PB2 PB2 (APB2) Peripherals
  * @{
  */
#define LL_PB2_PERIPH_AFIO                 RCC_PB2PCENR_AFIOEN_Msk     /*!< AFIO clock enable */
#define LL_PB2_PERIPH_IOPA                 RCC_PB2PCENR_IOPAEN_Msk     /*!< GPIOA clock enable */
#define LL_PB2_PERIPH_IOPB                 RCC_PB2PCENR_IOPBEN_Msk     /*!< GPIOB clock enable */
#define LL_PB2_PERIPH_IOPC                 RCC_PB2PCENR_IOPCEN_Msk     /*!< GPIOC clock enable */
#define LL_PB2_PERIPH_IOPD                 RCC_PB2PCENR_IOPDEN_Msk     /*!< GPIOD clock enable */
#define LL_PB2_PERIPH_IOPE                 RCC_PB2PCENR_IOPEEN_Msk     /*!< GPIOE clock enable */
#define LL_PB2_PERIPH_ADC1                 RCC_PB2PCENR_ADC1EN_Msk     /*!< ADC1 clock enable */
#define LL_PB2_PERIPH_ADC2                 RCC_PB2PCENR_ADC2EN_Msk     /*!< ADC2 clock enable */
#define LL_PB2_PERIPH_TIM1                 RCC_PB2PCENR_TIM1EN_Msk     /*!< TIM1 clock enable */
#define LL_PB2_PERIPH_SPI1                 RCC_PB2PCENR_SPI1EN_Msk     /*!< SPI1 clock enable */
#define LL_PB2_PERIPH_TIM8                 RCC_PB2PCENR_TIM8EN_Msk     /*!< TIM8 clock enable */
#define LL_PB2_PERIPH_USART1               RCC_PB2PCENR_USART1EN_Msk   /*!< USART1 clock enable */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_RESET_PB2 PB2 (APB2) Peripherals Reset
  * @{
  */
#define LL_PB2_RESET_AFIO                  RCC_PB2PRSTR_AFIORST_Msk    /*!< AFIO reset */
#define LL_PB2_RESET_IOPA                  RCC_PB2PRSTR_IOPARST_Msk    /*!< GPIOA reset */
#define LL_PB2_RESET_IOPB                  RCC_PB2PRSTR_IOPBRST_Msk    /*!< GPIOB reset */
#define LL_PB2_RESET_IOPC                  RCC_PB2PRSTR_IOPCRST_Msk    /*!< GPIOC reset */
#define LL_PB2_RESET_IOPD                  RCC_PB2PRSTR_IOPDRST_Msk    /*!< GPIOD reset */
#define LL_PB2_RESET_IOPE                  RCC_PB2PRSTR_IOPERST_Msk    /*!< GPIOE reset */
#define LL_PB2_RESET_ADC1                  RCC_PB2PRSTR_ADC1RST_Msk    /*!< ADC1 reset */
#define LL_PB2_RESET_ADC2                  RCC_PB2PRSTR_ADC2RST_Msk    /*!< ADC2 reset */
#define LL_PB2_RESET_TIM1                  RCC_PB2PRSTR_TIM1RST_Msk    /*!< TIM1 reset */
#define LL_PB2_RESET_SPI1                  RCC_PB2PRSTR_SPI1RST_Msk    /*!< SPI1 reset */
#define LL_PB2_RESET_TIM8                  RCC_PB2PRSTR_TIM8RST_Msk    /*!< TIM8 reset */
#define LL_PB2_RESET_USART1                RCC_PB2PRSTR_USART1RST_Msk  /*!< USART1 reset */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_PERIPH_PB1 PB1 (APB1) Peripherals
  * @{
  */
#define LL_PB1_PERIPH_TIM2                 RCC_PB1PCENR_TIM2EN_Msk     /*!< TIM2 clock enable */
#define LL_PB1_PERIPH_TIM3                 RCC_PB1PCENR_TIM3EN_Msk     /*!< TIM3 clock enable */
#define LL_PB1_PERIPH_TIM4                 RCC_PB1PCENR_TIM4EN_Msk     /*!< TIM4 clock enable */
#define LL_PB1_PERIPH_TIM5                 RCC_PB1PCENR_TIM5EN_Msk     /*!< TIM5 clock enable */
#define LL_PB1_PERIPH_TIM6                 RCC_PB1PCENR_TIM6EN_Msk     /*!< TIM6 clock enable */
#define LL_PB1_PERIPH_TIM7                 RCC_PB1PCENR_TIM7EN_Msk     /*!< TIM7 clock enable */
#define LL_PB1_PERIPH_USART6               RCC_PB1PCENR_USART6EN_Msk   /*!< USART6 clock enable */
#define LL_PB1_PERIPH_USART7               RCC_PB1PCENR_USART7EN_Msk   /*!< USART7 clock enable */
#define LL_PB1_PERIPH_USART8               RCC_PB1PCENR_USART8EN_Msk   /*!< USART8 clock enable */
#define LL_PB1_PERIPH_USART9               RCC_PB1PCENR_USART9EN_Msk   /*!< USART9 clock enable */
#define LL_PB1_PERIPH_USART10              RCC_PB1PCENR_USART10EN_Msk  /*!< USART10 clock enable */
#define LL_PB1_PERIPH_WWDG                 RCC_PB1PCENR_WWDGEN_Msk     /*!< WWDG clock enable */
#define LL_PB1_PERIPH_SPI2                 RCC_PB1PCENR_SPI2EN_Msk     /*!< SPI2 clock enable */
#define LL_PB1_PERIPH_SPI3                 RCC_PB1PCENR_SPI3EN_Msk     /*!< SPI3 clock enable */
#define LL_PB1_PERIPH_USART2               RCC_PB1PCENR_USART2EN_Msk   /*!< USART2 clock enable */
#define LL_PB1_PERIPH_USART3               RCC_PB1PCENR_USART3EN_Msk   /*!< USART3 clock enable */
#define LL_PB1_PERIPH_USART4               RCC_PB1PCENR_USART4EN_Msk   /*!< USART4 clock enable */
#define LL_PB1_PERIPH_USART5               RCC_PB1PCENR_USART5EN_Msk   /*!< USART5 clock enable */
#define LL_PB1_PERIPH_I2C                  RCC_PB1PCENR_I2CEN_Msk      /*!< I2C clock enable */
#define LL_PB1_PERIPH_CAN1                 RCC_PB1PCENR_CAN1EN_Msk     /*!< CAN1 clock enable */
#define LL_PB1_PERIPH_BKP                  RCC_PB1PCENR_BKPEN_Msk      /*!< BKP clock enable */
#define LL_PB1_PERIPH_PWR                  RCC_PB1PCENR_PWREN_Msk      /*!< PWR clock enable */
#define LL_PB1_PERIPH_DAC                  RCC_PB1PCENR_DACEN_Msk      /*!< DAC clock enable */
/**
  * @}
  */

/** @defgroup RCC_LL_EC_RESET_PB1 PB1 (APB1) Peripherals Reset
  * @{
  */
#define LL_PB1_RESET_TIM2                  RCC_PB1PRSTR_TIM2RST_Msk   /*!< TIM2 reset */
#define LL_PB1_RESET_TIM3                  RCC_PB1PRSTR_TIM3RST_Msk   /*!< TIM3 reset */
#define LL_PB1_RESET_TIM4                  RCC_PB1PRSTR_TIM4RST_Msk   /*!< TIM4 reset */
#define LL_PB1_RESET_TIM5                  RCC_PB1PRSTR_TIM5RST_Msk   /*!< TIM5 reset */
#define LL_PB1_RESET_TIM6                  RCC_PB1PRSTR_TIM6RST_Msk   /*!< TIM6 reset */
#define LL_PB1_RESET_TIM7                  RCC_PB1PRSTR_TIM7RST_Msk   /*!< TIM7 reset */
#define LL_PB1_RESET_USART6                RCC_PB1PRSTR_USART6RST_Msk /*!< USART6 reset */
#define LL_PB1_RESET_USART7                RCC_PB1PRSTR_USART7RST_Msk /*!< USART7 reset */
#define LL_PB1_RESET_USART8                RCC_PB1PRSTR_USART8RST_Msk /*!< USART8 reset */
#define LL_PB1_RESET_USART9                RCC_PB1PRSTR_USART9RST_Msk /*!< USART9 reset */
#define LL_PB1_RESET_USART10               RCC_PB1PRSTR_USART10RST_Msk /*!< USART10 reset */
#define LL_PB1_RESET_WWDG                  RCC_PB1PRSTR_WWDGRST_Msk   /*!< WWDG reset */
#define LL_PB1_RESET_SPI2                  RCC_PB1PRSTR_SPI2RST_Msk   /*!< SPI2 reset */
#define LL_PB1_RESET_SPI3                  RCC_PB1PRSTR_SPI3RST_Msk   /*!< SPI3 reset */
#define LL_PB1_RESET_USART2                RCC_PB1PRSTR_USART2RST_Msk /*!< USART2 reset */
#define LL_PB1_RESET_USART3                RCC_PB1PRSTR_USART3RST_Msk /*!< USART3 reset */
#define LL_PB1_RESET_USART4                RCC_PB1PRSTR_USART4RST_Msk /*!< USART4 reset */
#define LL_PB1_RESET_USART5                RCC_PB1PRSTR_USART5RST_Msk /*!< USART5 reset */
#define LL_PB1_RESET_I2C                   RCC_PB1PRSTR_I2CRST_Msk    /*!< I2C reset */
#define LL_PB1_RESET_CAN1                  RCC_PB1PRSTR_CAN1RST_Msk   /*!< CAN1 reset */
#define LL_PB1_RESET_BKP                   RCC_PB1PRSTR_BKPRST_Msk    /*!< BKP reset */
#define LL_PB1_RESET_PWR                   RCC_PB1PRSTR_PWRRST_Msk    /*!< PWR reset */
#define LL_PB1_RESET_DAC                   RCC_PB1PRSTR_DACRST_Msk    /*!< DAC reset */
/**
  * @}
  */

/* Exported macro ------------------------------------------------------------*/
/** @brief  Write to an RCC register */
#define LL_RCC_WriteReg(__REG__, __VALUE__)   WRITE_REG(RCC->__REG__, (__VALUE__))
/** @brief  Read an RCC register */
#define LL_RCC_ReadReg(__REG__)               READ_REG(RCC->__REG__)

/** @brief  Inline specifier used by the LL API.
  * @note   The WCH device headers do not provide __STATIC_INLINE, so it is
  *         defined here when the toolchain or the device header does not. */
#if !defined(__STATIC_INLINE)
#define __STATIC_INLINE                       static inline
#endif /* __STATIC_INLINE */

/* Exported functions --------------------------------------------------------*/
/** @defgroup RCC_LL_EF_Configuration RCC Configuration
  * @{
  */

/**
  * @brief  Enable the HSE oscillator.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_HSE_Enable(void)
{
  SET_BIT(RCC->CTLR, RCC_CTLR_HSEON_Msk);
}

/**
  * @brief  Disable the HSE oscillator.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_HSE_Disable(void)
{
  CLEAR_BIT(RCC->CTLR, RCC_CTLR_HSEON_Msk);
}

/**
  * @brief  Check whether the HSE oscillator is ready.
  * @retval State of the HSERDY bit (1 or 0)
  */
__STATIC_INLINE uint32_t LL_RCC_HSE_IsReady(void)
{
  return ((READ_BIT(RCC->CTLR, RCC_CTLR_HSERDY_Msk) == RCC_CTLR_HSERDY_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Enable the HSE bypass (an external clock drives the HSE pin).
  * @retval None
  */
__STATIC_INLINE void LL_RCC_HSE_EnableBypass(void)
{
  SET_BIT(RCC->CTLR, RCC_CTLR_HSEBYP_Msk);
}

/**
  * @brief  Disable the HSE bypass.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_HSE_DisableBypass(void)
{
  CLEAR_BIT(RCC->CTLR, RCC_CTLR_HSEBYP_Msk);
}

/**
  * @brief  Check whether the HSE bypass is enabled.
  * @retval State of the HSEBYP bit (1 or 0)
  */
__STATIC_INLINE uint32_t LL_RCC_HSE_IsBypassEnabled(void)
{
  return ((READ_BIT(RCC->CTLR, RCC_CTLR_HSEBYP_Msk) == RCC_CTLR_HSEBYP_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Enable the HSI oscillator.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_HSI_Enable(void)
{
  SET_BIT(RCC->CTLR, RCC_CTLR_HSION_Msk);
}

/**
  * @brief  Disable the HSI oscillator.
  * @note   The HSI must not be disabled while it is used as system clock.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_HSI_Disable(void)
{
  CLEAR_BIT(RCC->CTLR, RCC_CTLR_HSION_Msk);
}

/**
  * @brief  Check whether the HSI oscillator is ready.
  * @retval State of the HSIRDY bit (1 or 0)
  */
__STATIC_INLINE uint32_t LL_RCC_HSI_IsReady(void)
{
  return ((READ_BIT(RCC->CTLR, RCC_CTLR_HSIRDY_Msk) == RCC_CTLR_HSIRDY_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Set the HSI calibration trimming value.
  * @param  TrimValue between Min_Data = 0 and Max_Data = 31
  * @retval None
  */
__STATIC_INLINE void LL_RCC_HSI_SetCalibTrimming(uint32_t TrimValue)
{
  MODIFY_REG(RCC->CTLR, RCC_CTLR_HSITRIM_Msk, TrimValue << RCC_CTLR_HSITRIM_Pos);
}

/**
  * @brief  Get the HSI calibration trimming value.
  * @retval The HSI calibration trimming value
  */
__STATIC_INLINE uint32_t LL_RCC_HSI_GetCalibTrimming(void)
{
  return (READ_BIT(RCC->CTLR, RCC_CTLR_HSITRIM_Msk) >> RCC_CTLR_HSITRIM_Pos);
}

/**
  * @brief  Get the HSI calibration value.
  * @retval The HSI calibration value given by the factory
  */
__STATIC_INLINE uint32_t LL_RCC_HSI_GetCalibration(void)
{
  return (READ_BIT(RCC->CTLR, RCC_CTLR_HSICAL_Msk) >> RCC_CTLR_HSICAL_Pos);
}

/**
  * @brief  Enable the LSE oscillator.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_LSE_Enable(void)
{
  SET_BIT(RCC->BDCTLR, RCC_BDCTLR_LSEON_Msk);
}

/**
  * @brief  Disable the LSE oscillator.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_LSE_Disable(void)
{
  CLEAR_BIT(RCC->BDCTLR, RCC_BDCTLR_LSEON_Msk);
}

/**
  * @brief  Check whether the LSE oscillator is ready.
  * @retval State of the LSERDY bit (1 or 0)
  */
__STATIC_INLINE uint32_t LL_RCC_LSE_IsReady(void)
{
  return ((READ_BIT(RCC->BDCTLR, RCC_BDCTLR_LSERDY_Msk) == RCC_BDCTLR_LSERDY_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Enable the LSE bypass (an external clock drives the LSE pin).
  * @retval None
  */
__STATIC_INLINE void LL_RCC_LSE_EnableBypass(void)
{
  SET_BIT(RCC->BDCTLR, RCC_BDCTLR_LSEBYP_Msk);
}

/**
  * @brief  Disable the LSE bypass.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_LSE_DisableBypass(void)
{
  CLEAR_BIT(RCC->BDCTLR, RCC_BDCTLR_LSEBYP_Msk);
}

/**
  * @brief  Check whether the LSE bypass is enabled.
  * @retval State of the LSEBYP bit (1 or 0)
  */
__STATIC_INLINE uint32_t LL_RCC_LSE_IsBypassEnabled(void)
{
  return ((READ_BIT(RCC->BDCTLR, RCC_BDCTLR_LSEBYP_Msk) == RCC_BDCTLR_LSEBYP_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Enable the LSI oscillator.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_LSI_Enable(void)
{
  SET_BIT(RCC->RSTSCKR, RCC_RSTSCKR_LSION_Msk);
}

/**
  * @brief  Disable the LSI oscillator.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_LSI_Disable(void)
{
  CLEAR_BIT(RCC->RSTSCKR, RCC_RSTSCKR_LSION_Msk);
}

/**
  * @brief  Check whether the LSI oscillator is ready.
  * @retval State of the LSIRDY bit (1 or 0)
  */
__STATIC_INLINE uint32_t LL_RCC_LSI_IsReady(void)
{
  return ((READ_BIT(RCC->RSTSCKR, RCC_RSTSCKR_LSIRDY_Msk) == RCC_RSTSCKR_LSIRDY_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Enable the USBHS PLL.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_USBHSPLL_Enable(void)
{
  SET_BIT(RCC->CTLR, RCC_CTLR_USBHS_PLLON_Msk);
}

/**
  * @brief  Disable the USBHS PLL.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_USBHSPLL_Disable(void)
{
  CLEAR_BIT(RCC->CTLR, RCC_CTLR_USBHS_PLLON_Msk);
}

/**
  * @brief  Check whether the USBHS PLL is ready.
  * @retval State of the USBHS_PLLRDY bit (1 or 0)
  */
__STATIC_INLINE uint32_t LL_RCC_USBHSPLL_IsReady(void)
{
  return ((READ_BIT(RCC->CTLR, RCC_CTLR_USBHS_PLLRDY_Msk) == RCC_CTLR_USBHS_PLLRDY_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Set the USBHS PLL reference clock.
  * @param  RefClock This parameter can be one of the following values:
  *         @arg @ref LL_RCC_USBHSPLL_REFCLK_25M
  *         @arg @ref LL_RCC_USBHSPLL_REFCLK_20M
  *         @arg @ref LL_RCC_USBHSPLL_REFCLK_24M
  *         @arg @ref LL_RCC_USBHSPLL_REFCLK_32M
  * @retval None
  */
__STATIC_INLINE void LL_RCC_USBHSPLL_SetRefClock(uint32_t RefClock)
{
  MODIFY_REG(RCC->CFGR2, RCC_CFGR2_USBHSPLLCLK_Msk, RefClock);
}

/**
  * @brief  Get the USBHS PLL reference clock.
  * @retval Returned value can be one of the following values:
  *         @arg @ref LL_RCC_USBHSPLL_REFCLK_25M
  *         @arg @ref LL_RCC_USBHSPLL_REFCLK_20M
  *         @arg @ref LL_RCC_USBHSPLL_REFCLK_24M
  *         @arg @ref LL_RCC_USBHSPLL_REFCLK_32M
  */
__STATIC_INLINE uint32_t LL_RCC_USBHSPLL_GetRefClock(void)
{
  return (READ_BIT(RCC->CFGR2, RCC_CFGR2_USBHSPLLCLK_Msk));
}

/**
  * @brief  Set the USBHS PLL clock source (CFGR2 USBHSPLLSRC).
  * @param  Source value written into the USBHSPLLSRC field
  * @retval None
  */
__STATIC_INLINE void LL_RCC_USBHSPLL_SetSource(uint32_t Source)
{
  MODIFY_REG(RCC->CFGR2, RCC_CFGR2_USBHSPLLSRC_Msk, Source);
}

/**
  * @brief  Get the USBHS PLL clock source (CFGR2 USBHSPLLSRC).
  * @retval The USBHSPLLSRC field value
  */
__STATIC_INLINE uint32_t LL_RCC_USBHSPLL_GetSource(void)
{
  return (READ_BIT(RCC->CFGR2, RCC_CFGR2_USBHSPLLSRC_Msk));
}

/**
  * @brief  Enable the ETH PLL.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_ETHPLL_Enable(void)
{
  SET_BIT(RCC->CTLR, RCC_CTLR_ETH_PLLON_Msk);
}

/**
  * @brief  Disable the ETH PLL.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_ETHPLL_Disable(void)
{
  CLEAR_BIT(RCC->CTLR, RCC_CTLR_ETH_PLLON_Msk);
}

/**
  * @brief  Check whether the ETH PLL is ready.
  * @retval State of the ETH_PLLRDY bit (1 or 0)
  */
__STATIC_INLINE uint32_t LL_RCC_ETHPLL_IsReady(void)
{
  return ((READ_BIT(RCC->CTLR, RCC_CTLR_ETH_PLLRDY_Msk) == RCC_CTLR_ETH_PLLRDY_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Enable the UTMI1 (USBHS PHY) clock.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_UTMI1_Enable(void)
{
  SET_BIT(RCC->CFGR2, RCC_CFGR2_UTMI1ON_Msk);
}

/**
  * @brief  Disable the UTMI1 (USBHS PHY) clock.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_UTMI1_Disable(void)
{
  CLEAR_BIT(RCC->CFGR2, RCC_CFGR2_UTMI1ON_Msk);
}

/**
  * @brief  Enable the UTMI2 (USBHS PHY) clock.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_UTMI2_Enable(void)
{
  SET_BIT(RCC->CFGR2, RCC_CFGR2_UTMI2ON_Msk);
}

/**
  * @brief  Disable the UTMI2 (USBHS PHY) clock.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_UTMI2_Disable(void)
{
  CLEAR_BIT(RCC->CFGR2, RCC_CFGR2_UTMI2ON_Msk);
}

/**
  * @brief  Enable the main PLL.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_PLL_Enable(void)
{
  SET_BIT(RCC->CTLR, RCC_CTLR_PLLON_Msk);
}

/**
  * @brief  Disable the main PLL.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_PLL_Disable(void)
{
  CLEAR_BIT(RCC->CTLR, RCC_CTLR_PLLON_Msk);
}

/**
  * @brief  Check whether the main PLL is ready.
  * @retval State of the PLLRDY bit (1 or 0)
  */
__STATIC_INLINE uint32_t LL_RCC_PLL_IsReady(void)
{
  return ((READ_BIT(RCC->CTLR, RCC_CTLR_PLLRDY_Msk) == RCC_CTLR_PLLRDY_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Set the main PLL clock source.
  * @param  PLLSource This parameter can be one of the following values:
  *         @arg @ref LL_RCC_PLLSOURCE_HSI
  *         @arg @ref LL_RCC_PLLSOURCE_HSE
  * @retval None
  */
__STATIC_INLINE void LL_RCC_PLL_SetMainSource(uint32_t PLLSource)
{
  MODIFY_REG(RCC->CFGR0, RCC_CFGR0_PLLSRC_Msk, PLLSource);
}

/**
  * @brief  Get the main PLL clock source.
  * @retval Returned value can be one of the following values:
  *         @arg @ref LL_RCC_PLLSOURCE_HSI
  *         @arg @ref LL_RCC_PLLSOURCE_HSE
  */
__STATIC_INLINE uint32_t LL_RCC_PLL_GetMainSource(void)
{
  return (READ_BIT(RCC->CFGR0, RCC_CFGR0_PLLSRC_Msk));
}

/**
  * @brief  Set the main PLL multiplication factor.
  * @param  Multiplier This parameter can be one of the following values:
  *         @arg @ref LL_RCC_PLL_MUL_8 ... @ref LL_RCC_PLL_MUL_40
  *         (the LL_RCC_PLL_MUL_x_5 values select a fractional factor)
  * @retval None
  */
__STATIC_INLINE void LL_RCC_PLL_SetMultiplier(uint32_t Multiplier)
{
  MODIFY_REG(RCC->CFGR0, RCC_CFGR0_PLLMUL_Msk, Multiplier);
}

/**
  * @brief  Get the main PLL multiplication factor.
  * @retval The PLLMUL field value
  */
__STATIC_INLINE uint32_t LL_RCC_PLL_GetMultiplier(void)
{
  return (READ_BIT(RCC->CFGR0, RCC_CFGR0_PLLMUL_Msk));
}

/**
  * @brief  Enable the system PLL (release the SYSPLL gate).
  * @retval None
  */
__STATIC_INLINE void LL_RCC_SYSPLL_Enable(void)
{
  SET_BIT(RCC->CFGR2, RCC_CFGR2_SYSPLL_GATE_Msk);
}

/**
  * @brief  Disable the system PLL (gate the SYSPLL output).
  * @retval None
  */
__STATIC_INLINE void LL_RCC_SYSPLL_Disable(void)
{
  CLEAR_BIT(RCC->CFGR2, RCC_CFGR2_SYSPLL_GATE_Msk);
}

/**
  * @brief  Check whether the system PLL gate is released.
  * @retval State of the SYSPLL_GATE bit (1 or 0)
  */
__STATIC_INLINE uint32_t LL_RCC_SYSPLL_IsEnabled(void)
{
  return ((READ_BIT(RCC->CFGR2, RCC_CFGR2_SYSPLL_GATE_Msk) == RCC_CFGR2_SYSPLL_GATE_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Set the system PLL clock source.
  * @param  SYSPLLSource This parameter can be one of the following values:
  *         @arg @ref LL_RCC_SYSPLLSOURCE_USBHSPLL
  *         @arg @ref LL_RCC_SYSPLLSOURCE_ETHPLL
  *         @arg @ref LL_RCC_SYSPLLSOURCE_USBHSPLL_DIVMUL
  *         @arg @ref LL_RCC_SYSPLLSOURCE_ETHPLL_DIVMUL
  *         @arg @ref LL_RCC_SYSPLLSOURCE_PLL_DIVMUL
  * @retval None
  */
__STATIC_INLINE void LL_RCC_SYSPLL_SetSource(uint32_t SYSPLLSource)
{
  MODIFY_REG(RCC->CFGR2, RCC_CFGR2_SYSPLLSRC_Msk, SYSPLLSource);
}

/**
  * @brief  Get the system PLL clock source.
  * @retval Returned value can be one of the following values:
  *         @arg @ref LL_RCC_SYSPLLSOURCE_USBHSPLL
  *         @arg @ref LL_RCC_SYSPLLSOURCE_ETHPLL
  *         @arg @ref LL_RCC_SYSPLLSOURCE_USBHSPLL_DIVMUL
  *         @arg @ref LL_RCC_SYSPLLSOURCE_ETHPLL_DIVMUL
  *         @arg @ref LL_RCC_SYSPLLSOURCE_PLL_DIVMUL
  */
__STATIC_INLINE uint32_t LL_RCC_SYSPLL_GetSource(void)
{
  return (READ_BIT(RCC->CFGR2, RCC_CFGR2_SYSPLLSRC_Msk));
}

/**
  * @brief  Set the system PLL output divider.
  * @param  Divider This parameter can be one of the following values:
  *         @arg @ref LL_RCC_SYSPLL_DIV_1 ... @ref LL_RCC_SYSPLL_DIV_8
  * @retval None
  */
__STATIC_INLINE void LL_RCC_SYSPLL_SetDivider(uint32_t Divider)
{
  MODIFY_REG(RCC->CFGR2, RCC_CFGR2_SYSPLLDIV_Msk, Divider);
}

/**
  * @brief  Get the system PLL output divider.
  * @retval Returned value can be one of the following values:
  *         @arg @ref LL_RCC_SYSPLL_DIV_1 ... @ref LL_RCC_SYSPLL_DIV_8
  */
__STATIC_INLINE uint32_t LL_RCC_SYSPLL_GetDivider(void)
{
  return (READ_BIT(RCC->CFGR2, RCC_CFGR2_SYSPLLDIV_Msk));
}

/**
  * @brief  Enable the RTC clock.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_EnableRTC(void)
{
  SET_BIT(RCC->BDCTLR, RCC_BDCTLR_RTCEN_Msk);
}

/**
  * @brief  Disable the RTC clock.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_DisableRTC(void)
{
  CLEAR_BIT(RCC->BDCTLR, RCC_BDCTLR_RTCEN_Msk);
}

/**
  * @brief  Check whether the RTC clock is enabled.
  * @retval State of the RTCEN bit (1 or 0)
  */
__STATIC_INLINE uint32_t LL_RCC_IsEnabledRTC(void)
{
  return ((READ_BIT(RCC->BDCTLR, RCC_BDCTLR_RTCEN_Msk) == RCC_BDCTLR_RTCEN_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Set the RTC clock source.
  * @note   The RTC clock source can only be changed after a backup domain reset.
  * @param  RTCClockSource This parameter can be one of the following values:
  *         @arg @ref LL_RCC_RTC_CLKSOURCE_NONE
  *         @arg @ref LL_RCC_RTC_CLKSOURCE_LSE
  *         @arg @ref LL_RCC_RTC_CLKSOURCE_LSI
  *         @arg @ref LL_RCC_RTC_CLKSOURCE_HSE_DIV128
  * @retval None
  */
__STATIC_INLINE void LL_RCC_SetRTCClockSource(uint32_t RTCClockSource)
{
  MODIFY_REG(RCC->BDCTLR, RCC_BDCTLR_RTCSEL_Msk, RTCClockSource);
}

/**
  * @brief  Get the RTC clock source.
  * @retval Returned value can be one of the following values:
  *         @arg @ref LL_RCC_RTC_CLKSOURCE_NONE
  *         @arg @ref LL_RCC_RTC_CLKSOURCE_LSE
  *         @arg @ref LL_RCC_RTC_CLKSOURCE_LSI
  *         @arg @ref LL_RCC_RTC_CLKSOURCE_HSE_DIV128
  */
__STATIC_INLINE uint32_t LL_RCC_GetRTCClockSource(void)
{
  return (READ_BIT(RCC->BDCTLR, RCC_BDCTLR_RTCSEL_Msk));
}

/**
  * @brief  Set the LTDC clock source.
  * @param  LTDCClockSource This parameter can be one of the following values:
  *         @arg @ref LL_RCC_LTDC_CLKSOURCE_ETHPLL
  *         @arg @ref LL_RCC_LTDC_CLKSOURCE_USBHSPLL
  * @retval None
  */
__STATIC_INLINE void LL_RCC_SetLTDCClockSource(uint32_t LTDCClockSource)
{
  MODIFY_REG(RCC->CFGR2, RCC_CFGR2_LTDCSRC_Msk, LTDCClockSource);
}

/**
  * @brief  Get the LTDC clock source.
  * @retval Returned value can be one of the following values:
  *         @arg @ref LL_RCC_LTDC_CLKSOURCE_ETHPLL
  *         @arg @ref LL_RCC_LTDC_CLKSOURCE_USBHSPLL
  */
__STATIC_INLINE uint32_t LL_RCC_GetLTDCClockSource(void)
{
  return (READ_BIT(RCC->CFGR2, RCC_CFGR2_LTDCSRC_Msk));
}

/**
  * @brief  Set the LTDC clock divider (CFGR2 LTDCDIV).
  * @param  Divider value written into the LTDCDIV field
  * @retval None
  */
__STATIC_INLINE void LL_RCC_SetLTDCClockDivider(uint32_t Divider)
{
  MODIFY_REG(RCC->CFGR2, RCC_CFGR2_LTDCDIV_Msk, Divider);
}

/**
  * @brief  Get the LTDC clock divider (CFGR2 LTDCDIV).
  * @retval The LTDCDIV field value
  */
__STATIC_INLINE uint32_t LL_RCC_GetLTDCClockDivider(void)
{
  return (READ_BIT(RCC->CFGR2, RCC_CFGR2_LTDCDIV_Msk));
}

/**
  * @brief  Set the RNG clock source.
  * @param  RNGClockSource This parameter can be one of the following values:
  *         @arg @ref LL_RCC_RNG_CLKSOURCE_SYSCLK
  *         @arg @ref LL_RCC_RNG_CLKSOURCE_USBHSPLL
  *         @arg @ref LL_RCC_RNG_CLKSOURCE_ETHPLL
  * @retval None
  */
__STATIC_INLINE void LL_RCC_SetRNGClockSource(uint32_t RNGClockSource)
{
  MODIFY_REG(RCC->CFGR2, (RCC_CFGR2_RNGSRC_Msk | RCC_CFGR2_I2SPLLSRC_Msk), RNGClockSource);
}

/**
  * @brief  Get the RNG clock source.
  * @retval Returned value can be one of the following values:
  *         @arg @ref LL_RCC_RNG_CLKSOURCE_SYSCLK
  *         @arg @ref LL_RCC_RNG_CLKSOURCE_USBHSPLL
  *         @arg @ref LL_RCC_RNG_CLKSOURCE_ETHPLL
  */
__STATIC_INLINE uint32_t LL_RCC_GetRNGClockSource(void)
{
  return (READ_BIT(RCC->CFGR2, (RCC_CFGR2_RNGSRC_Msk | RCC_CFGR2_I2SPLLSRC_Msk)));
}

/**
  * @brief  Set the I2S2 clock source.
  * @param  I2S2ClockSource This parameter can be one of the following values:
  *         @arg @ref LL_RCC_I2S2_CLKSOURCE_SYSCLK
  *         @arg @ref LL_RCC_I2S2_CLKSOURCE_USBHSPLL
  *         @arg @ref LL_RCC_I2S2_CLKSOURCE_ETHPLL
  * @retval None
  */
__STATIC_INLINE void LL_RCC_SetI2S2ClockSource(uint32_t I2S2ClockSource)
{
  MODIFY_REG(RCC->CFGR2, (RCC_CFGR2_I2S2SRC_Msk | RCC_CFGR2_I2SPLLSRC_Msk), I2S2ClockSource);
}

/**
  * @brief  Get the I2S2 clock source.
  * @retval Returned value can be one of the following values:
  *         @arg @ref LL_RCC_I2S2_CLKSOURCE_SYSCLK
  *         @arg @ref LL_RCC_I2S2_CLKSOURCE_USBHSPLL
  *         @arg @ref LL_RCC_I2S2_CLKSOURCE_ETHPLL
  */
__STATIC_INLINE uint32_t LL_RCC_GetI2S2ClockSource(void)
{
  return (READ_BIT(RCC->CFGR2, (RCC_CFGR2_I2S2SRC_Msk | RCC_CFGR2_I2SPLLSRC_Msk)));
}

/**
  * @brief  Set the I2S3 clock source.
  * @param  I2S3ClockSource This parameter can be one of the following values:
  *         @arg @ref LL_RCC_I2S3_CLKSOURCE_SYSCLK
  *         @arg @ref LL_RCC_I2S3_CLKSOURCE_USBHSPLL
  *         @arg @ref LL_RCC_I2S3_CLKSOURCE_ETHPLL
  * @retval None
  */
__STATIC_INLINE void LL_RCC_SetI2S3ClockSource(uint32_t I2S3ClockSource)
{
  MODIFY_REG(RCC->CFGR2, (RCC_CFGR2_I2S3SRC_Msk | RCC_CFGR2_I2SPLLSRC_Msk), I2S3ClockSource);
}

/**
  * @brief  Get the I2S3 clock source.
  * @retval Returned value can be one of the following values:
  *         @arg @ref LL_RCC_I2S3_CLKSOURCE_SYSCLK
  *         @arg @ref LL_RCC_I2S3_CLKSOURCE_USBHSPLL
  *         @arg @ref LL_RCC_I2S3_CLKSOURCE_ETHPLL
  */
__STATIC_INLINE uint32_t LL_RCC_GetI2S3ClockSource(void)
{
  return (READ_BIT(RCC->CFGR2, (RCC_CFGR2_I2S3SRC_Msk | RCC_CFGR2_I2SPLLSRC_Msk)));
}

/**
  * @brief  Set the system clock source.
  * @param  ClkSource This parameter can be one of the following values:
  *         @arg @ref LL_RCC_SYS_CLKSOURCE_HSI
  *         @arg @ref LL_RCC_SYS_CLKSOURCE_HSE
  *         @arg @ref LL_RCC_SYS_CLKSOURCE_SYSPLL
  * @retval None
  */
__STATIC_INLINE void LL_RCC_SetSysClkSource(uint32_t ClkSource)
{
  MODIFY_REG(RCC->CFGR0, RCC_CFGR0_SW_Msk, ClkSource);
}

/**
  * @brief  Get the system clock source.
  * @retval Returned value can be one of the following values:
  *         @arg @ref LL_RCC_SYS_CLKSOURCE_STATUS_HSI
  *         @arg @ref LL_RCC_SYS_CLKSOURCE_STATUS_HSE
  *         @arg @ref LL_RCC_SYS_CLKSOURCE_STATUS_SYSPLL
  */
__STATIC_INLINE uint32_t LL_RCC_GetSysClkSource(void)
{
  return (READ_BIT(RCC->CFGR0, RCC_CFGR0_SWS_Msk));
}

/**
  * @brief  Set the AHB prescaler (HB clock divider).
  * @param  Prescaler This parameter can be one of the following values:
  *         @arg @ref LL_RCC_SYSCLK_DIV_1 ... @ref LL_RCC_SYSCLK_DIV_512
  * @retval None
  */
__STATIC_INLINE void LL_RCC_SetAHBPrescaler(uint32_t Prescaler)
{
  MODIFY_REG(RCC->CFGR0, RCC_CFGR0_HPRE_Msk, Prescaler);
}

/**
  * @brief  Get the AHB prescaler (HB clock divider).
  * @retval Returned value can be one of the following values:
  *         @arg @ref LL_RCC_SYSCLK_DIV_1 ... @ref LL_RCC_SYSCLK_DIV_512
  */
__STATIC_INLINE uint32_t LL_RCC_GetAHBPrescaler(void)
{
  return (READ_BIT(RCC->CFGR0, RCC_CFGR0_HPRE_Msk));
}

/**
  * @brief  Set the APB1 prescaler (PB1 clock divider).
  * @param  Prescaler This parameter can be one of the following values:
  *         @arg @ref LL_RCC_APB1_DIV_1 ... @ref LL_RCC_APB1_DIV_16
  * @retval None
  */
__STATIC_INLINE void LL_RCC_SetAPB1Prescaler(uint32_t Prescaler)
{
  MODIFY_REG(RCC->CFGR0, RCC_CFGR0_PPRE1_Msk, Prescaler);
}

/**
  * @brief  Get the APB1 prescaler (PB1 clock divider).
  * @retval Returned value can be one of the following values:
  *         @arg @ref LL_RCC_APB1_DIV_1 ... @ref LL_RCC_APB1_DIV_16
  */
__STATIC_INLINE uint32_t LL_RCC_GetAPB1Prescaler(void)
{
  return (READ_BIT(RCC->CFGR0, RCC_CFGR0_PPRE1_Msk));
}

/**
  * @brief  Set the APB2 prescaler (PB2 clock divider).
  * @param  Prescaler This parameter can be one of the following values:
  *         @arg @ref LL_RCC_APB2_DIV_1 ... @ref LL_RCC_APB2_DIV_16
  * @retval None
  */
__STATIC_INLINE void LL_RCC_SetAPB2Prescaler(uint32_t Prescaler)
{
  MODIFY_REG(RCC->CFGR0, RCC_CFGR0_PPRE2_Msk, Prescaler);
}

/**
  * @brief  Get the APB2 prescaler (PB2 clock divider).
  * @retval Returned value can be one of the following values:
  *         @arg @ref LL_RCC_APB2_DIV_1 ... @ref LL_RCC_APB2_DIV_16
  */
__STATIC_INLINE uint32_t LL_RCC_GetAPB2Prescaler(void)
{
  return (READ_BIT(RCC->CFGR0, RCC_CFGR0_PPRE2_Msk));
}

/**
  * @brief  Set the ADC clock source.
  * @param  I2S2ClockSource This parameter can be one of the following values:
  *         @arg @ref LL_RCC_ADC_CLKSOURCE_HCLK
  *         @arg @ref LL_RCC_ADC_CLKSOURCE_USBHSPLL_Div
  * @retval None
  */
__STATIC_INLINE void LL_RCC_SetADCClockSource(uint32_t ADCClockSource)
{
  MODIFY_REG(RCC->CFGR0, RCC_CFGR0_ADCPRE_Msk, ADCClockSource);
}

/**
  * @brief  Get the ADC clock source.
  * @retval Returned value can be one of the following values:
  *         @arg @ref LL_RCC_ADC_CLKSOURCE_HCLK
  *         @arg @ref LL_RCC_ADC_CLKSOURCE_USBHSPLL_Div
  */
__STATIC_INLINE uint32_t LL_RCC_GetADCClockSource(void)
{
  return (READ_BIT(RCC->CFGR0, RCC_CFGR0_ADCPRE_Msk));
}

/**
  * @brief  Set the ADC clock Duty.
  * @param  I2S2ClockSource This parameter can be one of the following values:
  *         @arg @ref LL_RCC_ADC_ADCDutyMode0
  *         @arg @ref LL_RCC_ADC_ADCDutyMode1
  *         @arg @ref LL_RCC_ADC_ADCDutyMode2
  *         @arg @ref LL_RCC_ADC_ADCDutyMode3
  * @retval None
  */
__STATIC_INLINE void LL_RCC_ConfigADCDuty(uint32_t ADCDutyMode)
{
  MODIFY_REG(RCC->CFGR0, RCC_CFGR0_ADC_DUTY_SEL_Msk, ADCDutyMode);
}

/**
  * @brief  Get the ADC clock Duty.
  * @retval Returned value can be one of the following values:
  *         @arg @ref LL_RCC_ADC_ADCDutyMode0
  *         @arg @ref LL_RCC_ADC_ADCDutyMode1
  *         @arg @ref LL_RCC_ADC_ADCDutyMode2
  *         @arg @ref LL_RCC_ADC_ADCDutyMode3
  */
__STATIC_INLINE uint32_t LL_RCC_GetADCDutyConfig(void)
{
  return (READ_BIT(RCC->CFGR0, RCC_CFGR0_ADC_DUTY_SEL_Msk));
}

/**
  * @brief  Set the ADC prescaler.
  * @param  Prescaler This parameter can be one of the following values:
  *         @arg @ref LL_RCC_ADC_DIV_2
  *         @arg @ref LL_RCC_ADC_DIV_4
  *         @arg @ref LL_RCC_ADC_DIV_6
  *         @arg @ref LL_RCC_ADC_DIV_8
  * @retval None
  */
__STATIC_INLINE void LL_RCC_SetADCPrescaler(uint32_t Prescaler)
{
  MODIFY_REG(RCC->CFGR0, RCC_CFGR0_ADCPRE_Msk, Prescaler);
}

/**
  * @brief  Get the ADC prescaler.
  * @retval Returned value can be one of the following values:
  *         @arg @ref LL_RCC_ADC_DIV_2
  *         @arg @ref LL_RCC_ADC_DIV_4
  *         @arg @ref LL_RCC_ADC_DIV_6
  *         @arg @ref LL_RCC_ADC_DIV_8
  */
__STATIC_INLINE uint32_t LL_RCC_GetADCPrescaler(void)
{
  return (READ_BIT(RCC->CFGR0, RCC_CFGR0_ADCPRE_Msk));
}

/**
  * @brief  Configure the MCO output.
  * @param  MCOxSource This parameter can be one of the following values:
  *         @arg @ref LL_RCC_MCO1SOURCE_NOCLOCK
  *         @arg @ref LL_RCC_MCO1SOURCE_SYSCLK
  *         @arg @ref LL_RCC_MCO1SOURCE_HSI
  *         @arg @ref LL_RCC_MCO1SOURCE_HSE
  *         @arg @ref LL_RCC_MCO1SOURCE_UTMI
  *         @arg @ref LL_RCC_MCO1SOURCE_ETHPLL_DIV8
  *         @arg @ref LL_RCC_MCO1SOURCE_XT1
  * @retval None
  */
__STATIC_INLINE void LL_RCC_ConfigMCO(uint32_t MCOxSource)
{
  MODIFY_REG(RCC->CFGR0, RCC_CFGR0_MCO_Msk, MCOxSource);
}

/**
  * @brief  Get the MCO output configuration.
  * @retval Returned value can be one of the following values:
  *         @arg @ref LL_RCC_MCO1SOURCE_NOCLOCK
  *         @arg @ref LL_RCC_MCO1SOURCE_SYSCLK
  *         @arg @ref LL_RCC_MCO1SOURCE_HSI
  *         @arg @ref LL_RCC_MCO1SOURCE_HSE
  *         @arg @ref LL_RCC_MCO1SOURCE_UTMI
  *         @arg @ref LL_RCC_MCO1SOURCE_ETHPLL_DIV8
  *         @arg @ref LL_RCC_MCO1SOURCE_XT1
  */
__STATIC_INLINE uint32_t LL_RCC_GetMCO(void)
{
  return (READ_BIT(RCC->CFGR0, RCC_CFGR0_MCO_Msk));
}

/**
  * @}
  */

/** @defgroup RCC_LL_EF_Clock_Enable_Disable Clock Enable/Disable
  * @note   The CH32V407 divides its peripherals over the HB (AHB), PB2 (APB2)
  *         and PB1 (APB1) buses, each one having its own clock enable and
  *         reset register.
  * @{
  */

/**
  * @brief  Enable the HB (AHB) peripheral clock(s).
  * @param  Periphs This parameter can be a combination of the following values:
  *         @arg @ref LL_HB_PERIPH_DMA1 ... @ref LL_HB_PERIPH_ETHMAC
  * @retval None
  */
__STATIC_INLINE void LL_HB_EnableClock(uint32_t Periphs)
{
  SET_BIT(RCC->HBPCENR, Periphs);
}

/**
  * @brief  Disable the HB (AHB) peripheral clock(s).
  * @param  Periphs This parameter can be a combination of the following values:
  *         @arg @ref LL_HB_PERIPH_DMA1 ... @ref LL_HB_PERIPH_ETHMAC
  * @retval None
  */
__STATIC_INLINE void LL_HB_DisableClock(uint32_t Periphs)
{
  CLEAR_BIT(RCC->HBPCENR, Periphs);
}

/**
  * @brief  Check whether the HB (AHB) peripheral clock(s) is/are enabled.
  * @param  Periphs This parameter can be a combination of the following values:
  *         @arg @ref LL_HB_PERIPH_DMA1 ... @ref LL_HB_PERIPH_ETHMAC
  * @retval 1 if at least one of the requested clocks is enabled, 0 otherwise
  */
__STATIC_INLINE uint32_t LL_HB_IsEnabledClock(uint32_t Periphs)
{
  return ((READ_BIT(RCC->HBPCENR, Periphs) == Periphs) ? 1UL : 0UL);
}

/**
  * @brief  Force the reset of the HB (AHB) peripheral(s).
  * @param  Periphs This parameter can be a combination of the following values:
  *         @arg @ref LL_HB_RESET_LTDC ... @ref LL_HB_RESET_ETHMAC
  * @retval None
  */
__STATIC_INLINE void LL_HB_EnableReset(uint32_t Periphs)
{
  SET_BIT(RCC->HBRSTR, Periphs);
}

/**
  * @brief  Release the reset of the HB (AHB) peripheral(s).
  * @param  Periphs This parameter can be a combination of the following values:
  *         @arg @ref LL_HB_RESET_LTDC ... @ref LL_HB_RESET_ETHMAC
  * @retval None
  */
__STATIC_INLINE void LL_HB_DisableReset(uint32_t Periphs)
{
  CLEAR_BIT(RCC->HBRSTR, Periphs);
}

/**
  * @brief  Check whether the HB (AHB) peripheral(s) reset is/are asserted.
  * @param  Periphs This parameter can be a combination of the following values:
  *         @arg @ref LL_HB_RESET_LTDC ... @ref LL_HB_RESET_ETHMAC
  * @retval 1 if the reset is asserted, 0 otherwise
  */
__STATIC_INLINE uint32_t LL_HB_IsResetEnabled(uint32_t Periphs)
{
  return ((READ_BIT(RCC->HBRSTR, Periphs) != 0U) ? 1UL : 0UL);
}

/**
  * @brief  Enable the PB2 (APB2) peripheral clock(s).
  * @param  Periphs This parameter can be a combination of the following values:
  *         @arg @ref LL_PB2_PERIPH_AFIO ... @ref LL_PB2_PERIPH_USART1
  * @retval None
  */
__STATIC_INLINE void LL_PB2_EnableClock(uint32_t Periphs)
{
  SET_BIT(RCC->PB2PCENR, Periphs);
}

/**
  * @brief  Disable the PB2 (APB2) peripheral clock(s).
  * @param  Periphs This parameter can be a combination of the following values:
  *         @arg @ref LL_PB2_PERIPH_AFIO ... @ref LL_PB2_PERIPH_USART1
  * @retval None
  */
__STATIC_INLINE void LL_PB2_DisableClock(uint32_t Periphs)
{
  CLEAR_BIT(RCC->PB2PCENR, Periphs);
}

/**
  * @brief  Check whether the PB2 (APB2) peripheral clock(s) is/are enabled.
  * @param  Periphs This parameter can be a combination of the following values:
  *         @arg @ref LL_PB2_PERIPH_AFIO ... @ref LL_PB2_PERIPH_USART1
  * @retval 1 if all the requested clocks are enabled, 0 otherwise
  */
__STATIC_INLINE uint32_t LL_PB2_IsEnabledClock(uint32_t Periphs)
{
  return ((READ_BIT(RCC->PB2PCENR, Periphs) == Periphs) ? 1UL : 0UL);
}

/**
  * @brief  Force the reset of the PB2 (APB2) peripheral(s).
  * @param  Periphs This parameter can be a combination of the following values:
  *         @arg @ref LL_PB2_RESET_AFIO ... @ref LL_PB2_RESET_USART1
  * @retval None
  */
__STATIC_INLINE void LL_PB2_EnableReset(uint32_t Periphs)
{
  SET_BIT(RCC->PB2PRSTR, Periphs);
}

/**
  * @brief  Release the reset of the PB2 (APB2) peripheral(s).
  * @param  Periphs This parameter can be a combination of the following values:
  *         @arg @ref LL_PB2_RESET_AFIO ... @ref LL_PB2_RESET_USART1
  * @retval None
  */
__STATIC_INLINE void LL_PB2_DisableReset(uint32_t Periphs)
{
  CLEAR_BIT(RCC->PB2PRSTR, Periphs);
}

/**
  * @brief  Check whether the PB2 (APB2) peripheral(s) reset is/are asserted.
  * @param  Periphs This parameter can be a combination of the following values:
  *         @arg @ref LL_PB2_RESET_AFIO ... @ref LL_PB2_RESET_USART1
  * @retval 1 if the reset is asserted, 0 otherwise
  */
__STATIC_INLINE uint32_t LL_PB2_IsResetEnabled(uint32_t Periphs)
{
  return ((READ_BIT(RCC->PB2PRSTR, Periphs) != 0U) ? 1UL : 0UL);
}

/**
  * @brief  Enable the PB1 (APB1) peripheral clock(s).
  * @param  Periphs This parameter can be a combination of the following values:
  *         @arg @ref LL_PB1_PERIPH_TIM2 ... @ref LL_PB1_PERIPH_DAC
  * @retval None
  */
__STATIC_INLINE void LL_PB1_EnableClock(uint32_t Periphs)
{
  SET_BIT(RCC->PB1PCENR, Periphs);
}

/**
  * @brief  Disable the PB1 (APB1) peripheral clock(s).
  * @param  Periphs This parameter can be a combination of the following values:
  *         @arg @ref LL_PB1_PERIPH_TIM2 ... @ref LL_PB1_PERIPH_DAC
  * @retval None
  */
__STATIC_INLINE void LL_PB1_DisableClock(uint32_t Periphs)
{
  CLEAR_BIT(RCC->PB1PCENR, Periphs);
}

/**
  * @brief  Check whether the PB1 (APB1) peripheral clock(s) is/are enabled.
  * @param  Periphs This parameter can be a combination of the following values:
  *         @arg @ref LL_PB1_PERIPH_TIM2 ... @ref LL_PB1_PERIPH_DAC
  * @retval 1 if all the requested clocks are enabled, 0 otherwise
  */
__STATIC_INLINE uint32_t LL_PB1_IsEnabledClock(uint32_t Periphs)
{
  return ((READ_BIT(RCC->PB1PCENR, Periphs) == Periphs) ? 1UL : 0UL);
}

/**
  * @brief  Force the reset of the PB1 (APB1) peripheral(s).
  * @param  Periphs This parameter can be a combination of the following values:
  *         @arg @ref LL_PB1_RESET_TIM2 ... @ref LL_PB1_RESET_DAC
  * @retval None
  */
__STATIC_INLINE void LL_PB1_EnableReset(uint32_t Periphs)
{
  SET_BIT(RCC->PB1PRSTR, Periphs);
}

/**
  * @brief  Release the reset of the PB1 (APB1) peripheral(s).
  * @param  Periphs This parameter can be a combination of the following values:
  *         @arg @ref LL_PB1_RESET_TIM2 ... @ref LL_PB1_RESET_DAC
  * @retval None
  */
__STATIC_INLINE void LL_PB1_DisableReset(uint32_t Periphs)
{
  CLEAR_BIT(RCC->PB1PRSTR, Periphs);
}

/**
  * @brief  Check whether the PB1 (APB1) peripheral(s) reset is/are asserted.
  * @param  Periphs This parameter can be a combination of the following values:
  *         @arg @ref LL_PB1_RESET_TIM2 ... @ref LL_PB1_RESET_DAC
  * @retval 1 if the reset is asserted, 0 otherwise
  */
__STATIC_INLINE uint32_t LL_PB1_IsResetEnabled(uint32_t Periphs)
{
  return ((READ_BIT(RCC->PB1PRSTR, Periphs) != 0U) ? 1UL : 0UL);
}

/**
  * @}
  */

/** @defgroup RCC_LL_EF_FLAG_Management FLAG Management
  * @{
  */

/**
  * @brief  Check whether the HSI Ready interrupt flag is set.
  * @retval State of the HSIRDYF flag (1 or 0)
  */
__STATIC_INLINE uint32_t LL_RCC_IsActiveFlag_HSIRDY(void)
{
  return ((READ_BIT(RCC->INTR, RCC_INTR_HSIRDYF_Msk) == RCC_INTR_HSIRDYF_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Check whether the HSE Ready interrupt flag is set.
  * @retval State of the HSERDYF flag (1 or 0)
  */
__STATIC_INLINE uint32_t LL_RCC_IsActiveFlag_HSERDY(void)
{
  return ((READ_BIT(RCC->INTR, RCC_INTR_HSERDYF_Msk) == RCC_INTR_HSERDYF_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Check whether the LSI Ready interrupt flag is set.
  * @retval State of the LSIRDYF flag (1 or 0)
  */
__STATIC_INLINE uint32_t LL_RCC_IsActiveFlag_LSIRDY(void)
{
  return ((READ_BIT(RCC->INTR, RCC_INTR_LSIRDYF_Msk) == RCC_INTR_LSIRDYF_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Check whether the LSE Ready interrupt flag is set.
  * @retval State of the LSERDYF flag (1 or 0)
  */
__STATIC_INLINE uint32_t LL_RCC_IsActiveFlag_LSERDY(void)
{
  return ((READ_BIT(RCC->INTR, RCC_INTR_LSERDYF_Msk) == RCC_INTR_LSERDYF_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Check whether the Clock Security System interrupt flag is set.
  * @retval State of the CSSF flag (1 or 0)
  */
__STATIC_INLINE uint32_t LL_RCC_IsActiveFlag_CSS(void)
{
  return ((READ_BIT(RCC->INTR, RCC_INTR_CSSF_Msk) == RCC_INTR_CSSF_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Clear the HSI Ready interrupt flag.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_ClearFlag_HSIRDY(void)
{
  SET_BIT(RCC->INTR, RCC_INTR_HSIRDYC_Msk);
}

/**
  * @brief  Clear the HSE Ready interrupt flag.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_ClearFlag_HSERDY(void)
{
  SET_BIT(RCC->INTR, RCC_INTR_HSERDYC_Msk);
}

/**
  * @brief  Clear the LSI Ready interrupt flag.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_ClearFlag_LSIRDY(void)
{
  SET_BIT(RCC->INTR, RCC_INTR_LSIRDYC_Msk);
}

/**
  * @brief  Clear the LSE Ready interrupt flag.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_ClearFlag_LSERDY(void)
{
  SET_BIT(RCC->INTR, RCC_INTR_LSERDYC_Msk);
}

/**
  * @brief  Clear the Clock Security System interrupt flag.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_ClearFlag_CSS(void)
{
  SET_BIT(RCC->INTR, RCC_INTR_CSSC_Msk);
}

/**
  * @}
  */

/** @defgroup RCC_LL_EF_IT_Management IT Management
  * @{
  */

/**
  * @brief  Enable the HSI Ready interrupt.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_EnableIT_HSIRDY(void)
{
  SET_BIT(RCC->INTR, RCC_INTR_HSIRDYIE_Msk);
}

/**
  * @brief  Enable the HSE Ready interrupt.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_EnableIT_HSERDY(void)
{
  SET_BIT(RCC->INTR, RCC_INTR_HSERDYIE_Msk);
}

/**
  * @brief  Enable the LSI Ready interrupt.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_EnableIT_LSIRDY(void)
{
  SET_BIT(RCC->INTR, RCC_INTR_LSIRDYIE_Msk);
}

/**
  * @brief  Enable the LSE Ready interrupt.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_EnableIT_LSERDY(void)
{
  SET_BIT(RCC->INTR, RCC_INTR_LSERDYIE_Msk);
}

/**
  * @brief  Disable the HSI Ready interrupt.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_DisableIT_HSIRDY(void)
{
  CLEAR_BIT(RCC->INTR, RCC_INTR_HSIRDYIE_Msk);
}

/**
  * @brief  Disable the HSE Ready interrupt.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_DisableIT_HSERDY(void)
{
  CLEAR_BIT(RCC->INTR, RCC_INTR_HSERDYIE_Msk);
}

/**
  * @brief  Disable the LSI Ready interrupt.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_DisableIT_LSIRDY(void)
{
  CLEAR_BIT(RCC->INTR, RCC_INTR_LSIRDYIE_Msk);
}

/**
  * @brief  Disable the LSE Ready interrupt.
  * @retval None
  */
__STATIC_INLINE void LL_RCC_DisableIT_LSERDY(void)
{
  CLEAR_BIT(RCC->INTR, RCC_INTR_LSERDYIE_Msk);
}

/**
  * @brief  Check whether the HSI Ready interrupt is enabled.
  * @retval 1 if the interrupt is enabled, 0 otherwise
  */
__STATIC_INLINE uint32_t LL_RCC_IsEnabledIT_HSIRDY(void)
{
  return ((READ_BIT(RCC->INTR, RCC_INTR_HSIRDYIE_Msk) == RCC_INTR_HSIRDYIE_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Check whether the HSE Ready interrupt is enabled.
  * @retval 1 if the interrupt is enabled, 0 otherwise
  */
__STATIC_INLINE uint32_t LL_RCC_IsEnabledIT_HSERDY(void)
{
  return ((READ_BIT(RCC->INTR, RCC_INTR_HSERDYIE_Msk) == RCC_INTR_HSERDYIE_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Check whether the LSI Ready interrupt is enabled.
  * @retval 1 if the interrupt is enabled, 0 otherwise
  */
__STATIC_INLINE uint32_t LL_RCC_IsEnabledIT_LSIRDY(void)
{
  return ((READ_BIT(RCC->INTR, RCC_INTR_LSIRDYIE_Msk) == RCC_INTR_LSIRDYIE_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Check whether the LSE Ready interrupt is enabled.
  * @retval 1 if the interrupt is enabled, 0 otherwise
  */
__STATIC_INLINE uint32_t LL_RCC_IsEnabledIT_LSERDY(void)
{
  return ((READ_BIT(RCC->INTR, RCC_INTR_LSERDYIE_Msk) == RCC_INTR_LSERDYIE_Msk) ? 1UL : 0UL);
}

/**
  * @}
  */

/** @defgroup RCC_LL_EF_Get_Freq Get System and Peripheral clocks frequencies
  * @{
  */
/**
  * @brief  Helper macro to calculate the HCLK frequency
  * @note   __AHB_PRESCALER__ is the HPRE field value returned by
  *         LL_RCC_GetAHBPrescaler().
  * @retval HCLK frequency (in Hz)
  */
#define __LL_RCC_CALC_HCLK_FREQ(__SYSCLK_FREQ__, __AHB_PRESCALER__) \
  ((__SYSCLK_FREQ__) >> AHBPrescTable[((__AHB_PRESCALER__) & RCC_CFGR0_HPRE_Msk) >> RCC_CFGR0_HPRE_Pos])

/**
  * @brief  Helper macro to calculate the PCLK1 frequency
  * @note   __APB_PRESCALER__ is the PPRE1 field value returned by
  *         LL_RCC_GetAPB1Prescaler().
  * @retval PCLK1 frequency (in Hz)
  */
#define __LL_RCC_CALC_PCLK1_FREQ(__HCLK_FREQ__, __APB_PRESCALER__) \
  ((__HCLK_FREQ__) >> APBPrescTable[((__APB_PRESCALER__) & RCC_CFGR0_PPRE1_Msk) >> RCC_CFGR0_PPRE1_Pos])

/**
  * @brief  Helper macro to calculate the PCLK2 frequency
  * @note   __APB_PRESCALER__ is the PPRE2 field value returned by
  *         LL_RCC_GetAPB2Prescaler().
  * @retval PCLK2 frequency (in Hz)
  */
#define __LL_RCC_CALC_PCLK2_FREQ(__HCLK_FREQ__, __APB_PRESCALER__) \
  ((__HCLK_FREQ__) >> APBPrescTable[((__APB_PRESCALER__) & RCC_CFGR0_PPRE2_Msk) >> RCC_CFGR0_PPRE2_Pos])

/**
  * @brief  Return the frequencies of different on chip clocks; SYSCLK, HCLK,
  *         PCLK1 and PCLK2.
  * @note   Each time SYSCLK, HCLK, PCLK1 and/or PCLK2 clock changes, this
  *         function must be called to update structure fields.
  * @param  RCC_Clocks pointer to a @ref LL_RCC_ClocksTypeDef structure which
  *         will hold the clocks frequencies
  * @retval None
  */
void LL_RCC_GetSystemClocksFreq(LL_RCC_ClocksTypeDef *RCC_Clocks);

/**
  * @brief  Reset the RCC clock configuration to the default reset state.
  * @retval An ErrorStatus enumeration value
  */
ErrorStatus LL_RCC_DeInit(void);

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

#endif /* __CH32V407_LL_RCC_H */

