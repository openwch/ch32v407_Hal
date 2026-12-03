/**
  ******************************************************************************
  * @file    ch32v407_hal_rcc.h
  * @author  MCU Application Team
  * @brief   Header file of RCC HAL module.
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
#ifndef __CH32V407_HAL_RCC_H
#define __CH32V407_HAL_RCC_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_hal_def.h"

/* Include RCC HAL Extended module */
/* (include on top of file since RCC structures are defined in extended file) */

/** @addtogroup CH32V407_HAL_Driver
  * @{
  */

/** @addtogroup RCC
  * @{
  */

/* Exported types ------------------------------------------------------------*/
/** @defgroup RCC_Exported_Types RCC Exported Types
  * @{
  */

/**
  * @brief  CH32V407 system PLL (SYSPLL) output stage configuration structure definition
  * @note   The CH32V407 system clock is produced by the SYSPLL output stage: the source
  *         (main PLL, USBHS PLL or ETH PLL, selected by the RCC_CFGR2 SYSPLLSRC field) is
  *         divided by SYSPLLDIV and then used as SYSCLK (see @ref RCC_System_Clock_Source).
  * @note   Writing RCC_CFGR2 (as HAL_RCC_OscConfig() does for the SYSPLL) also resets the
  *         LTDC / I2S2 / I2S3 / RNG clock selection fields located in the same register.
  */

typedef struct
{
  uint32_t SYSPLLState;   /*!< The new state of the SYSPLL output stage.
                               This parameter can be a value of @ref RCC_SYSPLL_Config
                               (RCC_SYSPLL_NONE / RCC_SYSPLL_OFF / RCC_SYSPLL_ON)                 */

  uint32_t SYSPLLSource;  /*!< SYSPLL clock source (RCC_CFGR2 SYSPLLSRC field).
                               This parameter can be a value of @ref RCC_SYSPLL_Source_Config
                               (RCC_SYSPLLSOURCE_USBHSPLL / USBHSPLL_DIVMUL / ETHPLL /
                               ETHPLL_DIVMUL / PLL_DIVMUL)                                      */

  uint32_t SYSPLLDIV;     /*!< SYSPLL output divider (RCC_CFGR2 SYSPLLDIV field), applied to the
                               selected SYSPLL source. This parameter can be a value of
                               @ref RCC_SYSPLL_Div_Config
                               (RCC_SYSPLLDIV_2 .. RCC_SYSPLLDIV_8; RCC_SYSPLLDIV_NONE = 0)      */

} RCC_SYSPLLInitTypeDef;

/**
  * @brief  CH32V407 USBHS PLL configuration structure definition
  */

typedef struct
{
  uint32_t USBHSPLLState;        /*!< The new state of the USBHS PLL.
                                      This parameter can be a value of @ref RCC_USBHS_Config
                                      (RCC_USBHSPLL_NONE / RCC_USBHSPLL_OFF / RCC_USBHSPLL_ON)  */

  uint32_t USBHSSource;          /*!< USBHS PLL entry clock source (RCC_CFGR2 USBHSPLLSRC field).
                                      This parameter can be a value of RCC_USBHSSource_HSE /
                                      RCC_USBHSSource_HSI / RCC_USBHSSource_ETHPLL              */

  uint32_t USBHSPLLRefSource;    /*!< USBHS PLL reference clock (RCC_CFGR2 USBHSPLLCLK field).
                                      This parameter can be a value of
                                      RCC_USBHSPLLRefSource_25M / _20M / _24M / _32M            */
} RCC_USBHSInitTypeDef;

/**
  * @brief  CH32V407 main PLL configuration structure definition
  */

typedef struct
{
  uint32_t PLLState;      /*!< The new state of the main PLL.
                              This parameter can be a value of @ref RCC_PLL_Config
                              (RCC_PLL_NONE / RCC_PLL_OFF / RCC_PLL_ON)                             */

  uint32_t PLLSource;    /*!< Main PLL entry clock source (RCC_CFGR0 PLLSRC field).
                              This parameter can be a value of @ref RCC_PLL_Clock_Source
                              (RCC_PLLSOURCE_HSI / RCC_PLLSOURCE_HSE). 

  */

  uint32_t PLLMUL;        /*!< Main PLL multiplication factor (RCC_CFGR0 PLLMUL field).
                              This parameter can be a value of
                              @ref RCC_PLL_Multiplication_Factor (RCC_PLLMUL_8 .. RCC_PLLMUL_40).
                              @note The real factor is decoded by the PLLMULTB table in
                              ch32v407_hal_rcc.c: the field encoding is not the plain integer
                              factor for every code, so use the RCC_PLLMUL_x values              */
} RCC_PLLInitTypeDef;


/**
  * @brief  RCC Internal/External Oscillator (HSE, HSI, LSE and LSI) configuration structure
  *         definition
  * @note   The main PLL, USBHS PLL, ETH PLL and SYSPLL sub-structures are applied only when
  *         their *State field differs from the corresponding *_NONE value.
  */
typedef struct
{
  uint32_t OscillatorType;       /*!< The oscillators to be configured.
                                      This parameter can be a value of @ref RCC_Oscillator_Type
                                      (RCC_OSCILLATORTYPE_NONE / HSE / HSI / LSE / LSI)          */

  uint32_t HSEState;             /*!< The new state of the HSE.
                                      This parameter can be a value of @ref RCC_HSE_Config       */

  uint32_t LSEState;             /*!< The new state of the LSE.
                                      This parameter can be a value of @ref RCC_LSE_Config       */

  uint32_t HSIState;             /*!< The new state of the HSI.
                                      This parameter can be a value of @ref RCC_HSI_Config       */

  uint32_t HSICalibrationValue;  /*!< The HSI calibration trimming value
                                      (default is RCC_HSICALIBRATION_DEFAULT).
                                      This parameter must be a number between Min_Data = 0x00 and
                                      Max_Data = 0x1F (RCC_CTLR HSITRIM field, 5 bits)           */

  uint32_t LSIState;             /*!< The new state of the LSI.
                                      This parameter can be a value of @ref RCC_LSI_Config       */

  uint32_t ETHPLLState;          /*!< The new state of the ETH PLL.
                                      This parameter can be a value of @ref RCC_ETH_Config
                                      (RCC_ETHPLL_NONE / RCC_ETHPLL_OFF / RCC_ETHPLL_ON)         */

  RCC_PLLInitTypeDef PLL;        /*!< Main PLL configuration (RCC_CFGR0 PLLSRC / PLLMUL).
                                      Applied when PLL.PLLState != RCC_PLL_NONE                  */

  RCC_USBHSInitTypeDef USBHSPLL; /*!< USBHS PLL configuration
                                      (RCC_CFGR2 USBHSPLLSRC / USBHSPLLCLK).
                                      Applied when USBHSPLL.USBHSPLLState != RCC_USBHSPLL_NONE    */

  RCC_SYSPLLInitTypeDef SYSPLL;  /*!< SYSPLL output stage configuration
                                      (RCC_CFGR2 SYSPLLSRC / SYSPLLDIV).
                                      Applied when SYSPLL.SYSPLLState != RCC_SYSPLL_NONE          */

} RCC_OscInitTypeDef;

/**
  * @brief  RCC System, AHB and APB busses clock configuration structure definition
  */
typedef struct
{
  uint32_t ClockType;             /*!< The clock to be configured.
                                       This parameter can be a value of
                                       @ref RCC_System_Clock_Type
                                       (RCC_CLOCKTYPE_SYSCLK / HCLK / PCLK1 / PCLK2)              */

  uint32_t SYSCLKSource;          /*!< The clock source used as system clock.
                                       This parameter can be a value of
                                       @ref RCC_System_Clock_Source
                                       (RCC_SYSCLKSOURCE_HSI / HSE / SYSPLLCLK)                   */

  uint32_t AHBCLKDivider;         /*!< The AHB clock (HCLK) divider. This clock is derived from the
                                       system clock (SYSCLK). This parameter can be a value of
                                       @ref RCC_AHB_Clock_Source (RCC_SYSCLK_DIV1 .. DIV512)      */

  uint32_t APB1CLKDivider;        /*!< The APB1 clock (PCLK1) divider. This clock is derived from
                                       the AHB clock (HCLK). This parameter can be a value of
                                       @ref RCC_APB1_APB2_Clock_Source
                                       (RCC_HCLK_DIV1 / DIV2 / DIV4 / DIV8 / DIV16)               */

  uint32_t APB2CLKDivider;        /*!< The APB2 clock (PCLK2) divider. This clock is derived from
                                       the AHB clock (HCLK). This parameter can be a value of
                                       @ref RCC_APB1_APB2_Clock_Source
                                       (RCC_HCLK_DIV1 / DIV2 / DIV4 / DIV8 / DIV16)               */

} RCC_ClkInitTypeDef;



/**
  * @brief  CH32V407 LTDC clock configuration structure definition
  */
typedef struct
{
  uint32_t LTDCClockSelection;    /*!< LTDC clock source, written into the RCC_CFGR2 LTDCSRC
                                       field (RCC_LTDCCLKSOURCE_ETHPLL /
                                       RCC_LTDCCLKSOURCE_USBHSPLL)                                */

  uint32_t LTDCDIVSelection;      /*!< LTDC clock divider, written into the RCC_CFGR2 LTDCDIV
                                       field (RCC_LTDCCLKDiv_1 .. RCC_LTDCCLKDiv_64)              */
} RCC_LTDCCLKInitTypeDef;

/**
  * @brief  CH32V407 ADC clock configuration structure definition
  */
typedef struct
{
  uint32_t ADCClockSelection;     /*!< ADC clock source, written into the RCC_CFGR0 ADCSRC field
                                       through __HAL_RCC_ADC_CONFIG(); this port does not define
                                       dedicated source value macros                                 */

  uint32_t ADCCLKDIVSelection;    /*!< ADC clock divider, written into the RCC_CFGR2 ADCDIV field
                                       (RCC_ADCCLKDIV_1 ..)                                          */

  uint32_t ADCPreSelection;       /*!< ADC prescaler, written into the RCC_CFGR0 ADCPRE field
                                       (RCC_ADCPRE_2 / RCC_ADCPRE_4 / RCC_ADCPRE_6 /
                                       RCC_ADCPRE_8)                                                 */
  uint32_t ADCDutySelection;     /*!< ADC duty selection,
                                       (RCC_ADCDuty_Mode0 / RCC_ADCDuty_Mode1 / RCC_ADCDuty_Mode2 /
                                       RCC_ADCDuty_Mode3)                                                 */


} RCC_ADCCLKInitTypeDef;

/**
  * @brief  RCC extended peripheral clock sources configuration structure definition
  * @note   This structure belongs to the RCC extended interface, implemented in this port by
  *         HAL_RCCEx_PeriphCLKConfig() / HAL_RCCEx_GetPeriphCLKFreq() (no separate
  *         ch32v407_hal_rcc_ex.c file).
  */
typedef struct
{
  uint32_t PeriphClockSelection;  /*!< The extended peripheral clock to be configured.
                                       This parameter can be a value of RCC_PERIPHCLK_LTDC /
                                       RCC_PERIPHCLK_RTC / RCC_PERIPHCLK_RNG / RCC_PERIPHCLK_I2S2 /
                                       RCC_PERIPHCLK_I2S3 / RCC_PERIPHCLK_ADC                    */

  RCC_LTDCCLKInitTypeDef LTDCCLK; /*!< LTDC clock source and divider; used when
                                       RCC_PERIPHCLK_LTDC is selected                             */

  RCC_ADCCLKInitTypeDef  ADCCLK;  /*!< ADC clock source, divider and prescaler; used when
                                       RCC_PERIPHCLK_ADC is selected                              */

  uint32_t I2SPLLClockSelection;  /*!< Not used by this port: HAL_RCCEx_PeriphCLKConfig() has no
                                       I2S PLL selection (field kept for ST structure
                                       compatibility)                                             */

  uint32_t I2S2ClockSelection;    /*!< I2S2 clock source, written into the RCC_CFGR2 I2S2SRC
                                       field (RCC_I2S2CLKSOURCE_ETHPLL / USBHSPLL / SYSCLK)       */

  uint32_t I2S3ClockSelection;    /*!< I2S3 clock source, written into the RCC_CFGR2 I2S3SRC
                                       field (RCC_I2S3CLKSOURCE_ETHPLL / USBHSPLL / SYSCLK)       */

  uint32_t RNGClockSelection;     /*!< RNG clock source (RCC_RNGCLKSOURCE_SYSCLK /
                                       RCC_RNGCLKSOURCE_USBHSPLL / RCC_RNGCLKSOURCE_ETHPLL)       */

  uint32_t RTCClockSelection;     /*!< RTC clock source. This parameter can be a value of
                                       @ref RCC_RTC_Clock_Source (RCC_RTCCLKSOURCE_NO_CLK / LSE /
                                       LSI / HSE_DIV128)                                          */

} RCC_PeriphCLKInitTypeDef;


/**
  * @}
  */

/* Exported constants --------------------------------------------------------*/
/* ========================================================================== */
/*                          CH32V407 RCC adaptation                           */
/* ========================================================================== */

/** @defgroup RCC_Oscillator_Type Oscillator Type  */
#define RCC_OSCILLATORTYPE_NONE            0x00000000U
#define RCC_OSCILLATORTYPE_HSE             0x00000001U
#define RCC_OSCILLATORTYPE_HSI             0x00000002U
#define RCC_OSCILLATORTYPE_LSE             0x00000004U
#define RCC_OSCILLATORTYPE_LSI             0x00000008U

/** @defgroup RCC_HSE_Config HSE Config */
#define RCC_HSE_OFF                        0x00000000U
#define RCC_HSE_ON                         RCC_CTLR_HSEON_Msk
#define RCC_HSE_BYPASS                     ((uint32_t)(RCC_CTLR_HSEBYP_Msk | RCC_CTLR_HSEON_Msk))

/** @defgroup RCC_LSE_Config LSE Config */
#define RCC_LSE_OFF                        0x00000000U
#define RCC_LSE_ON                         RCC_BDCTLR_LSEON_Msk
#define RCC_LSE_BYPASS                     ((uint32_t)(RCC_BDCTLR_LSEBYP_Msk | RCC_BDCTLR_LSEON_Msk))

/** @defgroup RCC_HSI_Config HSI Config */
#define RCC_HSI_OFF                        ((uint8_t)0x00)
#define RCC_HSI_ON                         ((uint8_t)0x01)
#define RCC_HSICALIBRATION_DEFAULT         0x10U

/** @defgroup RCC_LSI_Config LSI Config */
#define RCC_LSI_OFF                        ((uint8_t)0x00)
#define RCC_LSI_ON                         ((uint8_t)0x01)

/** @defgroup RCC_PLL_Config PLL Config */
#define RCC_PLL_NONE                       ((uint8_t)0x00)
#define RCC_PLL_OFF                        ((uint8_t)0x01)
#define RCC_PLL_ON                         ((uint8_t)0x02)

/** @defgroup RCC_PLL_Clock_Source PLL Clock Source */
#define RCC_PLLSOURCE_HSI                  0x00000000U
#define RCC_PLLSOURCE_HSE                  RCC_CFGR0_PLLSRC_Msk

#define  RCC_USBHSSource_HSE               0x00 
#define  RCC_USBHSSource_HSI               0x01 
#define  RCC_USBHSSource_ETHPLL            0x02 

#define  RCC_USBHSPLLRefSource_25M         0x00 
#define  RCC_USBHSPLLRefSource_20M         0x01 
#define  RCC_USBHSPLLRefSource_24M         0x02 
#define  RCC_USBHSPLLRefSource_32M         0x03 


/** @defgroup RCC_SYSPLL_Config PLL Config */
#define RCC_SYSPLL_NONE                   ((uint8_t)0x00)
#define RCC_SYSPLL_OFF                    ((uint8_t)0x01)
#define RCC_SYSPLL_ON                     ((uint8_t)0x02)

/** @defgroup RCC_SYSPLL_Source_Config SYSPLL Clock Source */
#define RCC_SYSPLLSOURCE_NONE                    0x00000000U
#define RCC_SYSPLLSOURCE_USBHSPLL                0x00000000U
#define RCC_SYSPLLSOURCE_USBHSPLL_DIVMUL         0x00004000U
#define RCC_SYSPLLSOURCE_ETHPLL_DIVMUL           0x00006000U
#define RCC_SYSPLLSOURCE_PLL_DIVMUL              0x0000C000U
#define RCC_SYSPLLSOURCE_ETHPLL                  0x00002000U

/** @defgroup RCC_SYSPLL_Div_Config SYSPLL Config */
#define RCC_SYSPLLDIV_NONE                       0x00000000U
#define RCC_SYSPLLDIV_2                          0x00000100U
#define RCC_SYSPLLDIV_3                          0x00000200U
#define RCC_SYSPLLDIV_4                          0x00000300U
#define RCC_SYSPLLDIV_5                          0x00000400U
#define RCC_SYSPLLDIV_6                          0x00000500U
#define RCC_SYSPLLDIV_7                          0x00000600U
#define RCC_SYSPLLDIV_8                          0x00000700U


/** @defgroup RCC_ETH_Config PLL Config */
#define RCC_ETHPLL_NONE                 ((uint8_t)0x00)
#define RCC_ETHPLL_OFF                  ((uint8_t)0x01)
#define RCC_ETHPLL_ON                   ((uint8_t)0x02)

/** @defgroup RCC_USBHS_Config PLL Config */
#define RCC_USBHSPLL_NONE                 ((uint8_t)0x00)
#define RCC_USBHSPLL_OFF                  ((uint8_t)0x01)
#define RCC_USBHSPLL_ON                   ((uint8_t)0x02)


/** @defgroup RCC_PLL_Multiplication_Factor PLL Multiplication Factor (x: 8 .. 40) */
#define RCC_PLLMUL_8                       0x00000000U
#define RCC_PLLMUL_9                       0x00020000U
#define RCC_PLLMUL_10                      0x00040000U
#define RCC_PLLMUL_11                      0x00060000U
#define RCC_PLLMUL_12                      0x00080000U
#define RCC_PLLMUL_12_5                    0x000A0000U
#define RCC_PLLMUL_13                      0x000C0000U
#define RCC_PLLMUL_13_5                    0x000E0000U
#define RCC_PLLMUL_14                      0x00100000U
#define RCC_PLLMUL_14_5                    0x00120000U
#define RCC_PLLMUL_15                      0x00140000U
#define RCC_PLLMUL_15_5                    0x00160000U
#define RCC_PLLMUL_16                      0x00180000U
#define RCC_PLLMUL_16_5                    0x001A0000U
#define RCC_PLLMUL_17                      0x001C0000U
#define RCC_PLLMUL_17_5                    0x001E0000U
#define RCC_PLLMUL_18                      0x00200000U
#define RCC_PLLMUL_18_5                    0x00220000U
#define RCC_PLLMUL_19                      0x00240000U
#define RCC_PLLMUL_19_5                    0x00260000U
#define RCC_PLLMUL_20                      0x00280000U
#define RCC_PLLMUL_21                      0x002A0000U
#define RCC_PLLMUL_22                      0x002C0000U
#define RCC_PLLMUL_24                      0x002E0000U
#define RCC_PLLMUL_26                      0x00300000U
#define RCC_PLLMUL_28                      0x00320000U
#define RCC_PLLMUL_30                      0x00340000U
#define RCC_PLLMUL_32                      0x00360000U
#define RCC_PLLMUL_34                      0x00380000U
#define RCC_PLLMUL_36                      0x003A0000U
#define RCC_PLLMUL_38                      0x003C0000U
#define RCC_PLLMUL_40                      0x003E0000U

/** @defgroup RCC_System_Clock_Type System Clock Type */
#define RCC_CLOCKTYPE_SYSCLK               0x00000001U
#define RCC_CLOCKTYPE_HCLK                 0x00000002U
#define RCC_CLOCKTYPE_PCLK1                0x00000004U
#define RCC_CLOCKTYPE_PCLK2                0x00000008U

/** @defgroup RCC_System_Clock_Source System Clock Source */
#define RCC_SYSCLKSOURCE_HSI               0x00000000U
#define RCC_SYSCLKSOURCE_HSE               0x00000001U
#define RCC_SYSCLKSOURCE_SYSPLLCLK         0x00000002U

/** @defgroup RCC_System_Clock_Source_Status System Clock Source Status */
#define RCC_SYSCLKSOURCE_STATUS_HSI        0x00000000U
#define RCC_SYSCLKSOURCE_STATUS_HSE        0x00000004U
#define RCC_SYSCLKSOURCE_STATUS_SYSPLLCLK  0x00000008U

/** @defgroup RCC_AHB_Clock_Source HB (HCLK) Clock Divider */
#define RCC_SYSCLK_DIV1                    0x00000000U
#define RCC_SYSCLK_DIV2                    0x00000080U
#define RCC_SYSCLK_DIV4                    0x00000090U
#define RCC_SYSCLK_DIV8                    0x000000A0U
#define RCC_SYSCLK_DIV16                   0x000000B0U
#define RCC_SYSCLK_DIV64                   0x000000C0U
#define RCC_SYSCLK_DIV128                  0x000000D0U
#define RCC_SYSCLK_DIV256                  0x000000E0U
#define RCC_SYSCLK_DIV512                  0x000000F0U

/** @defgroup RCC_APB1_APB2_Clock_Source PB1/PB2 Clock Divider */
#define RCC_HCLK_DIV1                      0x00000000U
#define RCC_HCLK_DIV2                      0x00000400U
#define RCC_HCLK_DIV4                      0x00000500U
#define RCC_HCLK_DIV8                      0x00000600U
#define RCC_HCLK_DIV16                     0x00000700U

/** @defgroup RCC_ADC_Clock_Divider ADC Clock Divider */
#define RCC_PCLK2_DIV2                     0x00000000U
#define RCC_PCLK2_DIV4                     0x00004000U
#define RCC_PCLK2_DIV6                     0x00008000U
#define RCC_PCLK2_DIV8                     0x0000C000U

/** @defgroup RCC_RTC_Clock_Source RTC Clock Source */
#define RCC_RTCCLKSOURCE_NO_CLK            0x00000000U
#define RCC_RTCCLKSOURCE_LSE               0x00000100U
#define RCC_RTCCLKSOURCE_LSI               0x00000200U
#define RCC_RTCCLKSOURCE_HSE_DIV128        0x00000300U

/** @defgroup RCC_MCO_Clock_Source MCO Clock Source */
#define RCC_MCO_NoClock                    ((uint8_t)0x00)
#define RCC_MCO_SYSCLK                     ((uint8_t)0x04)
#define RCC_MCO_HSI                        ((uint8_t)0x05)
#define RCC_MCO_HSE                        ((uint8_t)0x06)
#define RCC_MCO_UTMI                       ((uint8_t)0x07)
#define RCC_MCO_ETHPLL_Div8                ((uint8_t)0x08)
#define RCC_MCO_XT1                        ((uint8_t)0x0A)

/** @defgroup RCC_Interrupt RCC Interrupts */
#define RCC_IT_LSIRDY                      ((uint8_t)0x01)
#define RCC_IT_LSERDY                      ((uint8_t)0x02)
#define RCC_IT_HSIRDY                      ((uint8_t)0x04)
#define RCC_IT_HSERDY                      ((uint8_t)0x08)
#define RCC_IT_CSS                         ((uint8_t)0x80)

/** @defgroup RCC_Flag RCC Flags (register selector << 5 | bit position) */
#define RCC_FLAG_HSIRDY                    ((uint8_t)0x21)
#define RCC_FLAG_HSERDY                    ((uint8_t)0x31)
#define RCC_FLAG_PLLRDY                    ((uint8_t)0x39)
#define RCC_FLAG_LSERDY                    ((uint8_t)0x41)
#define RCC_FLAG_LSIRDY                    ((uint8_t)0x61)
#define RCC_FLAG_PINRST                    ((uint8_t)0x7A)
#define RCC_FLAG_PORRST                    ((uint8_t)0x7B)
#define RCC_FLAG_SFTRST                    ((uint8_t)0x7C)
#define RCC_FLAG_IWDGRST                   ((uint8_t)0x7D)
#define RCC_FLAG_WWDGRST                   ((uint8_t)0x7E)
#define RCC_FLAG_LPWRRST                   ((uint8_t)0x7F)

#define RCC_MCO1SOURCE_NOCLOCK             0x00000000U
#define RCC_MCO1SOURCE_SYSCLK              0x04000000U
#define RCC_MCO1SOURCE_HSI                 0x05000000U
#define RCC_MCO1SOURCE_HSE                 0x06000000U
#define RCC_MCO1SOURCE_UTMI                0x07000000U
#define RCC_MCO1SOURCE_ETHPLL_Div8         0x08000000U
#define RCC_MCO1SOURCE_XT1                 0x0A000000U


#define RCC_PERIPHCLK_LTDC             0x00000001U
#define RCC_PERIPHCLK_RTC              0x00000002U
#define RCC_PERIPHCLK_RNG              0x00000004U
#define RCC_PERIPHCLK_I2S2             0x00000008U
#define RCC_PERIPHCLK_I2S3             0x00000010U
#define RCC_PERIPHCLK_ADC              0x00000020U 

#define RCC_LTDCCLKSOURCE_ETHPLL       0x00000000U
#define RCC_LTDCCLKSOURCE_USBHSPLL     0x00000040U


#define RCC_RNGCLKSOURCE_ETHPLL        0x00080080U
#define RCC_RNGCLKSOURCE_USBHSPLL      0x00080000U
#define RCC_RNGCLKSOURCE_SYSCLK        0x00000000U

#define RCC_I2S2CLKSOURCE_ETHPLL       0x00020080U
#define RCC_I2S2CLKSOURCE_USBHSPLL     0x00020000U
#define RCC_I2S2CLKSOURCE_SYSCLK       0x00000000U

#define RCC_I2S3CLKSOURCE_ETHPLL       0x00040080U
#define RCC_I2S3CLKSOURCE_USBHSPLL     0x00040000U
#define RCC_I2S3CLKSOURCE_SYSCLK       0x00000000U

#define RCC_LTDCCLKDiv_1               0x00000000U
#define RCC_LTDCCLKDiv_2               0x00000001U
#define RCC_LTDCCLKDiv_3               0x00000002U
#define RCC_LTDCCLKDiv_4               0x00000003U
#define RCC_LTDCCLKDiv_5               0x00000004U
#define RCC_LTDCCLKDiv_6               0x00000005U
#define RCC_LTDCCLKDiv_7               0x00000006U
#define RCC_LTDCCLKDiv_8               0x00000007U
#define RCC_LTDCCLKDiv_9               0x00000008U
#define RCC_LTDCCLKDiv_10               0x00000009U
#define RCC_LTDCCLKDiv_11               0x0000000AU
#define RCC_LTDCCLKDiv_12               0x0000000BU
#define RCC_LTDCCLKDiv_13               0x0000000CU
#define RCC_LTDCCLKDiv_14               0x0000000DU
#define RCC_LTDCCLKDiv_15               0x0000000EU
#define RCC_LTDCCLKDiv_16               0x0000000FU
#define RCC_LTDCCLKDiv_17               0x00000010U
#define RCC_LTDCCLKDiv_18               0x00000011U
#define RCC_LTDCCLKDiv_19               0x00000012U
#define RCC_LTDCCLKDiv_20               0x00000013U
#define RCC_LTDCCLKDiv_21               0x00000014U
#define RCC_LTDCCLKDiv_22               0x00000015U
#define RCC_LTDCCLKDiv_23               0x00000016U
#define RCC_LTDCCLKDiv_24               0x00000017U
#define RCC_LTDCCLKDiv_25               0x00000018U
#define RCC_LTDCCLKDiv_26               0x00000019U
#define RCC_LTDCCLKDiv_27               0x0000001AU
#define RCC_LTDCCLKDiv_28               0x0000001BU
#define RCC_LTDCCLKDiv_29               0x0000001CU
#define RCC_LTDCCLKDiv_30               0x0000001DU
#define RCC_LTDCCLKDiv_31               0x0000001EU
#define RCC_LTDCCLKDiv_32               0x0000001FU
#define RCC_LTDCCLKDiv_33               0x00000020U
#define RCC_LTDCCLKDiv_34               0x00000021U
#define RCC_LTDCCLKDiv_35               0x00000022U
#define RCC_LTDCCLKDiv_36               0x00000023U
#define RCC_LTDCCLKDiv_37               0x00000024U
#define RCC_LTDCCLKDiv_38               0x00000025U
#define RCC_LTDCCLKDiv_39               0x00000026U
#define RCC_LTDCCLKDiv_40               0x00000027U
#define RCC_LTDCCLKDiv_41               0x00000028U
#define RCC_LTDCCLKDiv_42               0x00000029U
#define RCC_LTDCCLKDiv_43               0x0000002AU
#define RCC_LTDCCLKDiv_44               0x0000002BU
#define RCC_LTDCCLKDiv_45               0x0000002CU
#define RCC_LTDCCLKDiv_46               0x0000002DU
#define RCC_LTDCCLKDiv_47               0x0000002EU
#define RCC_LTDCCLKDiv_48               0x0000002FU
#define RCC_LTDCCLKDiv_49               0x00000030U
#define RCC_LTDCCLKDiv_50               0x00000031U
#define RCC_LTDCCLKDiv_51               0x00000032U
#define RCC_LTDCCLKDiv_52               0x00000033U
#define RCC_LTDCCLKDiv_53               0x00000034U
#define RCC_LTDCCLKDiv_54               0x00000035U
#define RCC_LTDCCLKDiv_55               0x00000036U
#define RCC_LTDCCLKDiv_56               0x00000037U
#define RCC_LTDCCLKDiv_57               0x00000038U
#define RCC_LTDCCLKDiv_58               0x00000039U
#define RCC_LTDCCLKDiv_59               0x0000003AU
#define RCC_LTDCCLKDiv_60               0x0000003BU
#define RCC_LTDCCLKDiv_61               0x0000003CU
#define RCC_LTDCCLKDiv_62               0x0000003DU
#define RCC_LTDCCLKDiv_63               0x0000003EU
#define RCC_LTDCCLKDiv_64               0x0000003FU

#define RCC_ADCPRE_2                    0x00000000U
#define RCC_ADCPRE_4                    0x00004000U
#define RCC_ADCPRE_6                    0x00008000U
#define RCC_ADCPRE_8                    0x0000C000U

#define RCC_ADCCLKDIV_1               0x00000000U
#define RCC_ADCCLKDIV_2               0x00000001U
#define RCC_ADCCLKDIV_3               0x00000002U
#define RCC_ADCCLKDIV_4               0x00000003U
#define RCC_ADCCLKDIV_5               0x00000004U
#define RCC_ADCCLKDIV_6               0x00000005U
#define RCC_ADCCLKDIV_7               0x00000006U
#define RCC_ADCCLKDIV_8               0x00000007U
#define RCC_ADCCLKDIV_9               0x00000008U
#define RCC_ADCCLKDIV_10               0x00000009U
#define RCC_ADCCLKDIV_11               0x0000000AU
#define RCC_ADCCLKDIV_12               0x0000000BU
#define RCC_ADCCLKDIV_13               0x0000000CU
#define RCC_ADCCLKDIV_14               0x0000000DU
#define RCC_ADCCLKDIV_15               0x0000000EU
#define RCC_ADCCLKDIV_16               0x0000000FU
#define RCC_ADCCLKDIV_17               0x00000010U
#define RCC_ADCCLKDIV_18               0x00000011U
#define RCC_ADCCLKDIV_19               0x00000012U
#define RCC_ADCCLKDIV_20               0x00000013U
#define RCC_ADCCLKDIV_21               0x00000014U
#define RCC_ADCCLKDIV_22               0x00000015U
#define RCC_ADCCLKDIV_23               0x00000016U
#define RCC_ADCCLKDIV_24               0x00000017U
#define RCC_ADCCLKDIV_25               0x00000018U
#define RCC_ADCCLKDIV_26               0x00000019U
#define RCC_ADCCLKDIV_27               0x0000001AU
#define RCC_ADCCLKDIV_28               0x0000001BU
#define RCC_ADCCLKDIV_29               0x0000001CU
#define RCC_ADCCLKDIV_30               0x0000001DU
#define RCC_ADCCLKDIV_31               0x0000001EU
#define RCC_ADCCLKDIV_32               0x0000001FU

#define RCC_ADCDuty_Mode0              0x00000000U
#define RCC_ADCDuty_Mode1              0x20000000U
#define RCC_ADCDuty_Mode2              0x40000000U
#define RCC_ADCDuty_Mode3              0x60000000U

#define RCC_ADCCLKSOURCE_USBHSPLL      0x10000000U 
#define RCC_ADCCLKSOURCE_HCLK          0x00000000U 


/** @defgroup RCC_MCO_Index MCO Index
  * @{
  */
#define RCC_MCO1                         0x00000000U
#define RCC_MCO                          RCC_MCO1               /*!< MCO1 to be compliant with other families with 2 MCOs*/

/**
  * @}
  */

/** @defgroup RCC_MCOx_Clock_Prescaler MCO Clock Prescaler
  * @{
  */
#define RCC_MCODIV_1                    0x00000000U

/* ------------------------- Internal helper macros ------------------------ */
#define __HAL_RCC_HB_CLK_ENABLE(__PERIPH__)       SET_BIT(RCC->HBPCENR, (__PERIPH__))
#define __HAL_RCC_HB_CLK_DISABLE(__PERIPH__)      CLEAR_BIT(RCC->HBPCENR, (__PERIPH__))
#define __HAL_RCC_HB_IS_CLK_ENABLED(__PERIPH__)   (READ_BIT(RCC->HBPCENR, (__PERIPH__)) != 0U)
#define __HAL_RCC_HB_IS_CLK_DISABLED(__PERIPH__)  (READ_BIT(RCC->HBPCENR, (__PERIPH__)) == 0U)
#define __HAL_RCC_HB_FORCE_RESET(__PERIPH__)      SET_BIT(RCC->HBRSTR, (__PERIPH__))
#define __HAL_RCC_HB_RELEASE_RESET(__PERIPH__)    CLEAR_BIT(RCC->HBRSTR, (__PERIPH__))

#define __HAL_RCC_PB2_CLK_ENABLE(__PERIPH__)      SET_BIT(RCC->PB2PCENR, (__PERIPH__))
#define __HAL_RCC_PB2_CLK_DISABLE(__PERIPH__)     CLEAR_BIT(RCC->PB2PCENR, (__PERIPH__))
#define __HAL_RCC_PB2_IS_CLK_ENABLED(__PERIPH__)  (READ_BIT(RCC->PB2PCENR, (__PERIPH__)) != 0U)
#define __HAL_RCC_PB2_IS_CLK_DISABLED(__PERIPH__) (READ_BIT(RCC->PB2PCENR, (__PERIPH__)) == 0U)
#define __HAL_RCC_PB2_FORCE_RESET(__PERIPH__)     SET_BIT(RCC->PB2PRSTR, (__PERIPH__))
#define __HAL_RCC_PB2_RELEASE_RESET(__PERIPH__)   CLEAR_BIT(RCC->PB2PRSTR, (__PERIPH__))

#define __HAL_RCC_PB1_CLK_ENABLE(__PERIPH__)      SET_BIT(RCC->PB1PCENR, (__PERIPH__))
#define __HAL_RCC_PB1_CLK_DISABLE(__PERIPH__)     CLEAR_BIT(RCC->PB1PCENR, (__PERIPH__))
#define __HAL_RCC_PB1_IS_CLK_ENABLED(__PERIPH__)  (READ_BIT(RCC->PB1PCENR, (__PERIPH__)) != 0U)
#define __HAL_RCC_PB1_IS_CLK_DISABLED(__PERIPH__) (READ_BIT(RCC->PB1PCENR, (__PERIPH__)) == 0U)
#define __HAL_RCC_PB1_FORCE_RESET(__PERIPH__)     SET_BIT(RCC->PB1PRSTR, (__PERIPH__))
#define __HAL_RCC_PB1_RELEASE_RESET(__PERIPH__)   CLEAR_BIT(RCC->PB1PRSTR, (__PERIPH__))

/* CH32V407 has no peripheral low power clock gating register; keep the API. */
#define __HAL_RCC_HB_CLK_SLEEP_ENABLE(__PERIPH__)   do { (void)(__PERIPH__); } while(0U)
#define __HAL_RCC_HB_CLK_SLEEP_DISABLE(__PERIPH__)  do { (void)(__PERIPH__); } while(0U)
#define __HAL_RCC_PB2_CLK_SLEEP_ENABLE(__PERIPH__)  do { (void)(__PERIPH__); } while(0U)
#define __HAL_RCC_PB2_CLK_SLEEP_DISABLE(__PERIPH__) do { (void)(__PERIPH__); } while(0U)
#define __HAL_RCC_PB1_CLK_SLEEP_ENABLE(__PERIPH__)  do { (void)(__PERIPH__); } while(0U)
#define __HAL_RCC_PB1_CLK_SLEEP_DISABLE(__PERIPH__) do { (void)(__PERIPH__); } while(0U)

/** @defgroup RCC_HB_Peripherals HB Peripheral Clock Enable Disable */
#define __HAL_RCC_DMA1_CLK_ENABLE()          __HAL_RCC_HB_CLK_ENABLE(RCC_HBPCENR_DMA1EN_Msk)
#define __HAL_RCC_DMA1_CLK_DISABLE()         __HAL_RCC_HB_CLK_DISABLE(RCC_HBPCENR_DMA1EN_Msk)
#define __HAL_RCC_DMA1_IS_CLK_ENABLED()      __HAL_RCC_HB_IS_CLK_ENABLED(RCC_HBPCENR_DMA1EN_Msk)
#define __HAL_RCC_DMA1_IS_CLK_DISABLED()     __HAL_RCC_HB_IS_CLK_DISABLED(RCC_HBPCENR_DMA1EN_Msk)
#define __HAL_RCC_DMA1_CLK_SLEEP_ENABLE()    __HAL_RCC_HB_CLK_SLEEP_ENABLE(RCC_HBPCENR_DMA1EN_Msk)
#define __HAL_RCC_DMA1_CLK_SLEEP_DISABLE()   __HAL_RCC_HB_CLK_SLEEP_DISABLE(RCC_HBPCENR_DMA1EN_Msk)

#define __HAL_RCC_DMA2_CLK_ENABLE()          __HAL_RCC_HB_CLK_ENABLE(RCC_HBPCENR_DMA2EN_Msk)
#define __HAL_RCC_DMA2_CLK_DISABLE()         __HAL_RCC_HB_CLK_DISABLE(RCC_HBPCENR_DMA2EN_Msk)
#define __HAL_RCC_DMA2_IS_CLK_ENABLED()      __HAL_RCC_HB_IS_CLK_ENABLED(RCC_HBPCENR_DMA2EN_Msk)
#define __HAL_RCC_DMA2_IS_CLK_DISABLED()     __HAL_RCC_HB_IS_CLK_DISABLED(RCC_HBPCENR_DMA2EN_Msk)
#define __HAL_RCC_DMA2_CLK_SLEEP_ENABLE()    __HAL_RCC_HB_CLK_SLEEP_ENABLE(RCC_HBPCENR_DMA2EN_Msk)
#define __HAL_RCC_DMA2_CLK_SLEEP_DISABLE()   __HAL_RCC_HB_CLK_SLEEP_DISABLE(RCC_HBPCENR_DMA2EN_Msk)

#define __HAL_RCC_SRAM_CLK_ENABLE()          __HAL_RCC_HB_CLK_ENABLE(RCC_HBPCENR_SRAMEN_Msk)
#define __HAL_RCC_SRAM_CLK_DISABLE()         __HAL_RCC_HB_CLK_DISABLE(RCC_HBPCENR_SRAMEN_Msk)
#define __HAL_RCC_CRC_CLK_ENABLE()           __HAL_RCC_HB_CLK_ENABLE(RCC_HBPCENR_CRCEN_Msk)
#define __HAL_RCC_CRC_CLK_DISABLE()          __HAL_RCC_HB_CLK_DISABLE(RCC_HBPCENR_CRCEN_Msk)
#define __HAL_RCC_LTDC_CLK_ENABLE()          __HAL_RCC_HB_CLK_ENABLE(RCC_HBPCENR_LTDCEN_Msk)
#define __HAL_RCC_LTDC_CLK_DISABLE()         __HAL_RCC_HB_CLK_DISABLE(RCC_HBPCENR_LTDCEN_Msk)
#define __HAL_RCC_LTDC_FORCE_RESET()         __HAL_RCC_HB_FORCE_RESET(RCC_HBRSTR_LTDCRST_Msk)
#define __HAL_RCC_LTDC_RELEASE_RESET()       __HAL_RCC_HB_RELEASE_RESET(RCC_HBRSTR_LTDCRST_Msk)
#define __HAL_RCC_PSRAM_CLK_ENABLE()         __HAL_RCC_HB_CLK_ENABLE(RCC_HBPCENR_PSRAMEN_Msk)
#define __HAL_RCC_PSRAM_CLK_DISABLE()        __HAL_RCC_HB_CLK_DISABLE(RCC_HBPCENR_PSRAMEN_Msk)
#define __HAL_RCC_PSRAM_FORCE_RESET()        __HAL_RCC_HB_FORCE_RESET(RCC_HBRSTR_PSRAMRST_Msk)
#define __HAL_RCC_PSRAM_RELEASE_RESET()      __HAL_RCC_HB_RELEASE_RESET(RCC_HBRSTR_PSRAMRST_Msk)
#define __HAL_RCC_I3C_CLK_ENABLE()           __HAL_RCC_HB_CLK_ENABLE(RCC_HBPCENR_I3CEN_Msk)
#define __HAL_RCC_I3C_CLK_DISABLE()          __HAL_RCC_HB_CLK_DISABLE(RCC_HBPCENR_I3CEN_Msk)
#define __HAL_RCC_I3C_FORCE_RESET()          __HAL_RCC_HB_FORCE_RESET(RCC_HBRSTR_I3CRST_Msk)
#define __HAL_RCC_I3C_RELEASE_RESET()        __HAL_RCC_HB_RELEASE_RESET(RCC_HBRSTR_I3CRST_Msk)
#define __HAL_RCC_ARGB_CLK_ENABLE()          __HAL_RCC_HB_CLK_ENABLE(RCC_HBPCENR_ARGBEN_Msk)
#define __HAL_RCC_ARGB_CLK_DISABLE()         __HAL_RCC_HB_CLK_DISABLE(RCC_HBPCENR_ARGBEN_Msk)
#define __HAL_RCC_ARGB_FORCE_RESET()         __HAL_RCC_HB_FORCE_RESET(RCC_HBRSTR_ARGBRST_Msk)
#define __HAL_RCC_ARGB_RELEASE_RESET()       __HAL_RCC_HB_RELEASE_RESET(RCC_HBRSTR_ARGBRST_Msk)
#define __HAL_RCC_FSMC_CLK_ENABLE()          __HAL_RCC_HB_CLK_ENABLE(RCC_HBPCENR_FSMCEN_Msk)
#define __HAL_RCC_FSMC_CLK_DISABLE()         __HAL_RCC_HB_CLK_DISABLE(RCC_HBPCENR_FSMCEN_Msk)
/* @note CH32V407-PORT: RNG clock gate bit is named RCC_HBPCENR_TRNGEN_Msk
   on the CH32V407 (the previous RCC_HBPCENR_RNGEN_Msk does not exist). */
#define __HAL_RCC_RNG_CLK_ENABLE()           __HAL_RCC_HB_CLK_ENABLE(RCC_HBPCENR_TRNGEN_Msk)
#define __HAL_RCC_RNG_CLK_DISABLE()          __HAL_RCC_HB_CLK_DISABLE(RCC_HBPCENR_TRNGEN_Msk)
#define __HAL_RCC_SDIO_CLK_ENABLE()          __HAL_RCC_HB_CLK_ENABLE(RCC_HBPCENR_SDIOEN_Msk)
#define __HAL_RCC_SDIO_CLK_DISABLE()         __HAL_RCC_HB_CLK_DISABLE(RCC_HBPCENR_SDIOEN_Msk)
#define __HAL_RCC_USBHS1_CLK_ENABLE()        __HAL_RCC_HB_CLK_ENABLE(RCC_HBPCENR_USBHS1EN_Msk)
#define __HAL_RCC_USBHS1_CLK_DISABLE()       __HAL_RCC_HB_CLK_DISABLE(RCC_HBPCENR_USBHS1EN_Msk)
#define __HAL_RCC_USBHS1_FORCE_RESET()       __HAL_RCC_HB_FORCE_RESET(RCC_HBRSTR_USBHS1RST_Msk)
#define __HAL_RCC_USBHS1_RELEASE_RESET()     __HAL_RCC_HB_RELEASE_RESET(RCC_HBRSTR_USBHS1RST_Msk)
#define __HAL_RCC_USBHS2_CLK_ENABLE()        __HAL_RCC_HB_CLK_ENABLE(RCC_HBPCENR_USBHS2EN_Msk)
#define __HAL_RCC_USBHS2_CLK_DISABLE()       __HAL_RCC_HB_CLK_DISABLE(RCC_HBPCENR_USBHS2EN_Msk)
#define __HAL_RCC_USBHS2_FORCE_RESET()       __HAL_RCC_HB_FORCE_RESET(RCC_HBRSTR_USBHS2RST_Msk)
#define __HAL_RCC_USBHS2_RELEASE_RESET()     __HAL_RCC_HB_RELEASE_RESET(RCC_HBRSTR_USBHS2RST_Msk)
#define __HAL_RCC_DVP_CLK_ENABLE()           __HAL_RCC_HB_CLK_ENABLE(RCC_HBPCENR_DVPEN_Msk)
#define __HAL_RCC_DVP_CLK_DISABLE()          __HAL_RCC_HB_CLK_DISABLE(RCC_HBPCENR_DVPEN_Msk)
#define __HAL_RCC_DVP_FORCE_RESET()          __HAL_RCC_HB_FORCE_RESET(RCC_HBRSTR_DVPRST_Msk)
#define __HAL_RCC_DVP_RELEASE_RESET()        __HAL_RCC_HB_RELEASE_RESET(RCC_HBRSTR_DVPRST_Msk)
#define __HAL_RCC_ETHMAC_CLK_ENABLE()        __HAL_RCC_HB_CLK_ENABLE(RCC_HBPCENR_ETHMACEN_Msk)
#define __HAL_RCC_ETHMAC_CLK_DISABLE()       __HAL_RCC_HB_CLK_DISABLE(RCC_HBPCENR_ETHMACEN_Msk)
#define __HAL_RCC_ETHMAC_FORCE_RESET()       __HAL_RCC_HB_FORCE_RESET(RCC_HBRSTR_ETHMACRST_Msk)
#define __HAL_RCC_ETHMAC_RELEASE_RESET()     __HAL_RCC_HB_RELEASE_RESET(RCC_HBRSTR_ETHMACRST_Msk)

/** @defgroup RCC_PB2_Peripherals PB2 Peripheral Clock Enable Disable */
#define __HAL_RCC_AFIO_CLK_ENABLE()          __HAL_RCC_PB2_CLK_ENABLE(RCC_PB2PCENR_AFIOEN_Msk)
#define __HAL_RCC_AFIO_CLK_DISABLE()         __HAL_RCC_PB2_CLK_DISABLE(RCC_PB2PCENR_AFIOEN_Msk)
#define __HAL_RCC_AFIO_FORCE_RESET()         __HAL_RCC_PB2_FORCE_RESET(RCC_PB2PRSTR_AFIORST_Msk)
#define __HAL_RCC_AFIO_RELEASE_RESET()       __HAL_RCC_PB2_RELEASE_RESET(RCC_PB2PRSTR_AFIORST_Msk)

#define __HAL_RCC_GPIOA_CLK_ENABLE()         __HAL_RCC_PB2_CLK_ENABLE(RCC_PB2PCENR_IOPAEN_Msk)
#define __HAL_RCC_GPIOA_CLK_DISABLE()        __HAL_RCC_PB2_CLK_DISABLE(RCC_PB2PCENR_IOPAEN_Msk)
#define __HAL_RCC_GPIOA_IS_CLK_ENABLED()     __HAL_RCC_PB2_IS_CLK_ENABLED(RCC_PB2PCENR_IOPAEN_Msk)
#define __HAL_RCC_GPIOA_IS_CLK_DISABLED()    __HAL_RCC_PB2_IS_CLK_DISABLED(RCC_PB2PCENR_IOPAEN_Msk)
#define __HAL_RCC_GPIOA_FORCE_RESET()        __HAL_RCC_PB2_FORCE_RESET(RCC_PB2PRSTR_IOPARST_Msk)
#define __HAL_RCC_GPIOA_RELEASE_RESET()      __HAL_RCC_PB2_RELEASE_RESET(RCC_PB2PRSTR_IOPARST_Msk)
#define __HAL_RCC_GPIOA_CLK_SLEEP_ENABLE()   __HAL_RCC_PB2_CLK_SLEEP_ENABLE(RCC_PB2PCENR_IOPAEN_Msk)
#define __HAL_RCC_GPIOA_CLK_SLEEP_DISABLE()  __HAL_RCC_PB2_CLK_SLEEP_DISABLE(RCC_PB2PCENR_IOPAEN_Msk)

#define __HAL_RCC_GPIOB_CLK_ENABLE()         __HAL_RCC_PB2_CLK_ENABLE(RCC_PB2PCENR_IOPBEN_Msk)
#define __HAL_RCC_GPIOB_CLK_DISABLE()        __HAL_RCC_PB2_CLK_DISABLE(RCC_PB2PCENR_IOPBEN_Msk)
#define __HAL_RCC_GPIOB_IS_CLK_ENABLED()     __HAL_RCC_PB2_IS_CLK_ENABLED(RCC_PB2PCENR_IOPBEN_Msk)
#define __HAL_RCC_GPIOB_IS_CLK_DISABLED()    __HAL_RCC_PB2_IS_CLK_DISABLED(RCC_PB2PCENR_IOPBEN_Msk)
#define __HAL_RCC_GPIOB_FORCE_RESET()        __HAL_RCC_PB2_FORCE_RESET(RCC_PB2PRSTR_IOPBRST_Msk)
#define __HAL_RCC_GPIOB_RELEASE_RESET()      __HAL_RCC_PB2_RELEASE_RESET(RCC_PB2PRSTR_IOPBRST_Msk)
#define __HAL_RCC_GPIOB_CLK_SLEEP_ENABLE()   __HAL_RCC_PB2_CLK_SLEEP_ENABLE(RCC_PB2PCENR_IOPBEN_Msk)
#define __HAL_RCC_GPIOB_CLK_SLEEP_DISABLE()  __HAL_RCC_PB2_CLK_SLEEP_DISABLE(RCC_PB2PCENR_IOPBEN_Msk)

#define __HAL_RCC_GPIOC_CLK_ENABLE()         __HAL_RCC_PB2_CLK_ENABLE(RCC_PB2PCENR_IOPCEN_Msk)
#define __HAL_RCC_GPIOC_CLK_DISABLE()        __HAL_RCC_PB2_CLK_DISABLE(RCC_PB2PCENR_IOPCEN_Msk)
#define __HAL_RCC_GPIOC_IS_CLK_ENABLED()     __HAL_RCC_PB2_IS_CLK_ENABLED(RCC_PB2PCENR_IOPCEN_Msk)
#define __HAL_RCC_GPIOC_IS_CLK_DISABLED()    __HAL_RCC_PB2_IS_CLK_DISABLED(RCC_PB2PCENR_IOPCEN_Msk)
#define __HAL_RCC_GPIOC_FORCE_RESET()        __HAL_RCC_PB2_FORCE_RESET(RCC_PB2PRSTR_IOPCRST_Msk)
#define __HAL_RCC_GPIOC_RELEASE_RESET()      __HAL_RCC_PB2_RELEASE_RESET(RCC_PB2PRSTR_IOPCRST_Msk)
#define __HAL_RCC_GPIOC_CLK_SLEEP_ENABLE()   __HAL_RCC_PB2_CLK_SLEEP_ENABLE(RCC_PB2PCENR_IOPCEN_Msk)
#define __HAL_RCC_GPIOC_CLK_SLEEP_DISABLE()  __HAL_RCC_PB2_CLK_SLEEP_DISABLE(RCC_PB2PCENR_IOPCEN_Msk)

#define __HAL_RCC_GPIOD_CLK_ENABLE()         __HAL_RCC_PB2_CLK_ENABLE(RCC_PB2PCENR_IOPDEN_Msk)
#define __HAL_RCC_GPIOD_CLK_DISABLE()        __HAL_RCC_PB2_CLK_DISABLE(RCC_PB2PCENR_IOPDEN_Msk)
#define __HAL_RCC_GPIOD_IS_CLK_ENABLED()     __HAL_RCC_PB2_IS_CLK_ENABLED(RCC_PB2PCENR_IOPDEN_Msk)
#define __HAL_RCC_GPIOD_IS_CLK_DISABLED()    __HAL_RCC_PB2_IS_CLK_DISABLED(RCC_PB2PCENR_IOPDEN_Msk)
#define __HAL_RCC_GPIOD_FORCE_RESET()        __HAL_RCC_PB2_FORCE_RESET(RCC_PB2PRSTR_IOPDRST_Msk)
#define __HAL_RCC_GPIOD_RELEASE_RESET()      __HAL_RCC_PB2_RELEASE_RESET(RCC_PB2PRSTR_IOPDRST_Msk)
#define __HAL_RCC_GPIOD_CLK_SLEEP_ENABLE()   __HAL_RCC_PB2_CLK_SLEEP_ENABLE(RCC_PB2PCENR_IOPDEN_Msk)
#define __HAL_RCC_GPIOD_CLK_SLEEP_DISABLE()  __HAL_RCC_PB2_CLK_SLEEP_DISABLE(RCC_PB2PCENR_IOPDEN_Msk)

#define __HAL_RCC_GPIOE_CLK_ENABLE()         __HAL_RCC_PB2_CLK_ENABLE(RCC_PB2PCENR_IOPEEN_Msk)
#define __HAL_RCC_GPIOE_CLK_DISABLE()        __HAL_RCC_PB2_CLK_DISABLE(RCC_PB2PCENR_IOPEEN_Msk)
#define __HAL_RCC_GPIOE_IS_CLK_ENABLED()     __HAL_RCC_PB2_IS_CLK_ENABLED(RCC_PB2PCENR_IOPEEN_Msk)
#define __HAL_RCC_GPIOE_IS_CLK_DISABLED()    __HAL_RCC_PB2_IS_CLK_DISABLED(RCC_PB2PCENR_IOPEEN_Msk)
#define __HAL_RCC_GPIOE_FORCE_RESET()        __HAL_RCC_PB2_FORCE_RESET(RCC_PB2PRSTR_IOPERST_Msk)
#define __HAL_RCC_GPIOE_RELEASE_RESET()      __HAL_RCC_PB2_RELEASE_RESET(RCC_PB2PRSTR_IOPERST_Msk)
#define __HAL_RCC_GPIOE_CLK_SLEEP_ENABLE()   __HAL_RCC_PB2_CLK_SLEEP_ENABLE(RCC_PB2PCENR_IOPEEN_Msk)
#define __HAL_RCC_GPIOE_CLK_SLEEP_DISABLE()  __HAL_RCC_PB2_CLK_SLEEP_DISABLE(RCC_PB2PCENR_IOPEEN_Msk)

#define __HAL_RCC_ADC1_CLK_ENABLE()          __HAL_RCC_PB2_CLK_ENABLE(RCC_PB2PCENR_ADC1EN_Msk)
#define __HAL_RCC_ADC1_CLK_DISABLE()         __HAL_RCC_PB2_CLK_DISABLE(RCC_PB2PCENR_ADC1EN_Msk)
#define __HAL_RCC_ADC1_FORCE_RESET()         __HAL_RCC_PB2_FORCE_RESET(RCC_PB2PRSTR_ADC1RST_Msk)
#define __HAL_RCC_ADC1_RELEASE_RESET()       __HAL_RCC_PB2_RELEASE_RESET(RCC_PB2PRSTR_ADC1RST_Msk)
#define __HAL_RCC_ADC2_CLK_ENABLE()          __HAL_RCC_PB2_CLK_ENABLE(RCC_PB2PCENR_ADC2EN_Msk)
#define __HAL_RCC_ADC2_CLK_DISABLE()         __HAL_RCC_PB2_CLK_DISABLE(RCC_PB2PCENR_ADC2EN_Msk)
#define __HAL_RCC_ADC2_FORCE_RESET()         __HAL_RCC_PB2_FORCE_RESET(RCC_PB2PRSTR_ADC2RST_Msk)
#define __HAL_RCC_ADC2_RELEASE_RESET()       __HAL_RCC_PB2_RELEASE_RESET(RCC_PB2PRSTR_ADC2RST_Msk)

#define __HAL_RCC_TIM1_CLK_ENABLE()          __HAL_RCC_PB2_CLK_ENABLE(RCC_PB2PCENR_TIM1EN_Msk)
#define __HAL_RCC_TIM1_CLK_DISABLE()         __HAL_RCC_PB2_CLK_DISABLE(RCC_PB2PCENR_TIM1EN_Msk)
#define __HAL_RCC_TIM1_FORCE_RESET()         __HAL_RCC_PB2_FORCE_RESET(RCC_PB2PRSTR_TIM1RST_Msk)
#define __HAL_RCC_TIM1_RELEASE_RESET()       __HAL_RCC_PB2_RELEASE_RESET(RCC_PB2PRSTR_TIM1RST_Msk)
#define __HAL_RCC_SPI1_CLK_ENABLE()          __HAL_RCC_PB2_CLK_ENABLE(RCC_PB2PCENR_SPI1EN_Msk)
#define __HAL_RCC_SPI1_CLK_DISABLE()         __HAL_RCC_PB2_CLK_DISABLE(RCC_PB2PCENR_SPI1EN_Msk)
#define __HAL_RCC_SPI1_FORCE_RESET()         __HAL_RCC_PB2_FORCE_RESET(RCC_PB2PRSTR_SPI1RST_Msk)
#define __HAL_RCC_SPI1_RELEASE_RESET()       __HAL_RCC_PB2_RELEASE_RESET(RCC_PB2PRSTR_SPI1RST_Msk)
#define __HAL_RCC_TIM8_CLK_ENABLE()          __HAL_RCC_PB2_CLK_ENABLE(RCC_PB2PCENR_TIM8EN_Msk)
#define __HAL_RCC_TIM8_CLK_DISABLE()         __HAL_RCC_PB2_CLK_DISABLE(RCC_PB2PCENR_TIM8EN_Msk)
#define __HAL_RCC_TIM8_FORCE_RESET()         __HAL_RCC_PB2_FORCE_RESET(RCC_PB2PRSTR_TIM8RST_Msk)
#define __HAL_RCC_TIM8_RELEASE_RESET()       __HAL_RCC_PB2_RELEASE_RESET(RCC_PB2PRSTR_TIM8RST_Msk)
#define __HAL_RCC_USART1_CLK_ENABLE()        __HAL_RCC_PB2_CLK_ENABLE(RCC_PB2PCENR_USART1EN_Msk)
#define __HAL_RCC_USART1_CLK_DISABLE()       __HAL_RCC_PB2_CLK_DISABLE(RCC_PB2PCENR_USART1EN_Msk)
#define __HAL_RCC_USART1_IS_CLK_ENABLED()    __HAL_RCC_PB2_IS_CLK_ENABLED(RCC_PB2PCENR_USART1EN_Msk)
#define __HAL_RCC_USART1_IS_CLK_DISABLED()   __HAL_RCC_PB2_IS_CLK_DISABLED(RCC_PB2PCENR_USART1EN_Msk)
#define __HAL_RCC_USART1_FORCE_RESET()       __HAL_RCC_PB2_FORCE_RESET(RCC_PB2PRSTR_USART1RST_Msk)
#define __HAL_RCC_USART1_RELEASE_RESET()     __HAL_RCC_PB2_RELEASE_RESET(RCC_PB2PRSTR_USART1RST_Msk)
#define __HAL_RCC_USART1_CLK_SLEEP_ENABLE()  __HAL_RCC_PB2_CLK_SLEEP_ENABLE(RCC_PB2PCENR_USART1EN_Msk)
#define __HAL_RCC_USART1_CLK_SLEEP_DISABLE() __HAL_RCC_PB2_CLK_SLEEP_DISABLE(RCC_PB2PCENR_USART1EN_Msk)

/** @defgroup RCC_PB1_Peripherals PB1 Peripheral Clock Enable Disable */
#define __HAL_RCC_TIM2_CLK_ENABLE()          __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_TIM2EN_Msk)
#define __HAL_RCC_TIM2_CLK_DISABLE()         __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_TIM2EN_Msk)
#define __HAL_RCC_TIM2_FORCE_RESET()         __HAL_RCC_PB1_FORCE_RESET(RCC_PB1PRSTR_TIM2RST_Msk)
#define __HAL_RCC_TIM2_RELEASE_RESET()       __HAL_RCC_PB1_RELEASE_RESET(RCC_PB1PRSTR_TIM2RST_Msk)
#define __HAL_RCC_TIM3_CLK_ENABLE()          __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_TIM3EN_Msk)
#define __HAL_RCC_TIM3_CLK_DISABLE()         __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_TIM3EN_Msk)
#define __HAL_RCC_TIM3_FORCE_RESET()         __HAL_RCC_PB1_FORCE_RESET(RCC_PB1PRSTR_TIM3RST_Msk)
#define __HAL_RCC_TIM3_RELEASE_RESET()       __HAL_RCC_PB1_RELEASE_RESET(RCC_PB1PRSTR_TIM3RST_Msk)
#define __HAL_RCC_TIM4_CLK_ENABLE()          __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_TIM4EN_Msk)
#define __HAL_RCC_TIM4_CLK_DISABLE()         __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_TIM4EN_Msk)
#define __HAL_RCC_TIM5_CLK_ENABLE()          __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_TIM5EN_Msk)
#define __HAL_RCC_TIM5_CLK_DISABLE()         __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_TIM5EN_Msk)
#define __HAL_RCC_TIM6_CLK_ENABLE()          __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_TIM6EN_Msk)
#define __HAL_RCC_TIM6_CLK_DISABLE()         __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_TIM6EN_Msk)
#define __HAL_RCC_TIM7_CLK_ENABLE()          __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_TIM7EN_Msk)
#define __HAL_RCC_TIM7_CLK_DISABLE()         __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_TIM7EN_Msk)

#define __HAL_RCC_USART2_CLK_ENABLE()        __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_USART2EN_Msk)
#define __HAL_RCC_USART2_CLK_DISABLE()       __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_USART2EN_Msk)
#define __HAL_RCC_USART2_FORCE_RESET()       __HAL_RCC_PB1_FORCE_RESET(RCC_PB1PRSTR_USART2RST_Msk)
#define __HAL_RCC_USART2_RELEASE_RESET()     __HAL_RCC_PB1_RELEASE_RESET(RCC_PB1PRSTR_USART2RST_Msk)
#define __HAL_RCC_USART3_CLK_ENABLE()        __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_USART3EN_Msk)
#define __HAL_RCC_USART3_CLK_DISABLE()       __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_USART3EN_Msk)
#define __HAL_RCC_USART4_CLK_ENABLE()        __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_USART4EN_Msk)
#define __HAL_RCC_USART4_CLK_DISABLE()       __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_USART4EN_Msk)
#define __HAL_RCC_USART5_CLK_ENABLE()        __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_USART5EN_Msk)
#define __HAL_RCC_USART5_CLK_DISABLE()       __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_USART5EN_Msk)
#define __HAL_RCC_USART6_CLK_ENABLE()        __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_USART6EN_Msk)
#define __HAL_RCC_USART6_CLK_DISABLE()       __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_USART6EN_Msk)
#define __HAL_RCC_USART7_CLK_ENABLE()        __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_USART7EN_Msk)
#define __HAL_RCC_USART7_CLK_DISABLE()       __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_USART7EN_Msk)
#define __HAL_RCC_USART8_CLK_ENABLE()        __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_USART8EN_Msk)
#define __HAL_RCC_USART8_CLK_DISABLE()       __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_USART8EN_Msk)
#define __HAL_RCC_USART9_CLK_ENABLE()        __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_USART9EN_Msk)
#define __HAL_RCC_USART9_CLK_DISABLE()       __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_USART9EN_Msk)
#define __HAL_RCC_USART10_CLK_ENABLE()       __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_USART10EN_Msk)
#define __HAL_RCC_USART10_CLK_DISABLE()      __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_USART10EN_Msk)

#define __HAL_RCC_WWDG_CLK_ENABLE()          __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_WWDGEN_Msk)
#define __HAL_RCC_WWDG_CLK_DISABLE()         __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_WWDGEN_Msk)
#define __HAL_RCC_WWDG_FORCE_RESET()         __HAL_RCC_PB1_FORCE_RESET(RCC_PB1PRSTR_WWDGRST_Msk)
#define __HAL_RCC_WWDG_RELEASE_RESET()       __HAL_RCC_PB1_RELEASE_RESET(RCC_PB1PRSTR_WWDGRST_Msk)
#define __HAL_RCC_SPI2_CLK_ENABLE()          __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_SPI2EN_Msk)
#define __HAL_RCC_SPI2_CLK_DISABLE()         __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_SPI2EN_Msk)
#define __HAL_RCC_SPI3_CLK_ENABLE()          __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_SPI3EN_Msk)
#define __HAL_RCC_SPI3_CLK_DISABLE()         __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_SPI3EN_Msk)
#define __HAL_RCC_I2C1_CLK_ENABLE()          __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_I2CEN_Msk)
#define __HAL_RCC_I2C1_CLK_DISABLE()         __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_I2CEN_Msk)
#define __HAL_RCC_I2C1_FORCE_RESET()         __HAL_RCC_PB1_FORCE_RESET(RCC_PB1PRSTR_I2CRST_Msk)
#define __HAL_RCC_I2C1_RELEASE_RESET()       __HAL_RCC_PB1_RELEASE_RESET(RCC_PB1PRSTR_I2CRST_Msk)
#define __HAL_RCC_CAN1_CLK_ENABLE()          __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_CAN1EN_Msk)
#define __HAL_RCC_CAN1_CLK_DISABLE()         __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_CAN1EN_Msk)
#define __HAL_RCC_CAN1_FORCE_RESET()         __HAL_RCC_PB1_FORCE_RESET(RCC_PB1PRSTR_CAN1RST_Msk)
#define __HAL_RCC_CAN1_RELEASE_RESET()       __HAL_RCC_PB1_RELEASE_RESET(RCC_PB1PRSTR_CAN1RST_Msk)
#define __HAL_RCC_BKP_CLK_ENABLE()           __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_BKPEN_Msk)
#define __HAL_RCC_BKP_CLK_DISABLE()          __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_BKPEN_Msk)
#define __HAL_RCC_BKP_FORCE_RESET()          __HAL_RCC_PB1_FORCE_RESET(RCC_PB1PRSTR_BKPRST_Msk)
#define __HAL_RCC_BKP_RELEASE_RESET()        __HAL_RCC_PB1_RELEASE_RESET(RCC_PB1PRSTR_BKPRST_Msk)
#define __HAL_RCC_PWR_CLK_ENABLE()           __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_PWREN_Msk)
#define __HAL_RCC_PWR_CLK_DISABLE()          __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_PWREN_Msk)
#define __HAL_RCC_PWR_FORCE_RESET()          __HAL_RCC_PB1_FORCE_RESET(RCC_PB1PRSTR_PWRRST_Msk)
#define __HAL_RCC_PWR_RELEASE_RESET()        __HAL_RCC_PB1_RELEASE_RESET(RCC_PB1PRSTR_PWRRST_Msk)
#define __HAL_RCC_PWR_IS_CLK_ENABLED()       __HAL_RCC_PB1_IS_CLK_ENABLED(RCC_PB1PCENR_PWREN_Msk)
#define __HAL_RCC_PWR_IS_CLK_DISABLED()      __HAL_RCC_PB1_IS_CLK_DISABLED(RCC_PB1PCENR_PWREN_Msk)
#define __HAL_RCC_DAC_CLK_ENABLE()           __HAL_RCC_PB1_CLK_ENABLE(RCC_PB1PCENR_DACEN_Msk)
#define __HAL_RCC_DAC_CLK_DISABLE()          __HAL_RCC_PB1_CLK_DISABLE(RCC_PB1PCENR_DACEN_Msk)
#define __HAL_RCC_DAC_FORCE_RESET()          __HAL_RCC_PB1_FORCE_RESET(RCC_PB1PRSTR_DACRST_Msk)
#define __HAL_RCC_DAC_RELEASE_RESET()        __HAL_RCC_PB1_RELEASE_RESET(RCC_PB1PRSTR_DACRST_Msk)


#define __HAL_RCC_LTDC_CONFIG(__LTDCCLKSOURCE__) \
                  WRITE_REG(RCC->CFGR2, (((READ_REG(RCC->CFGR2)) & (~(RCC_CFGR2_LTDCSRC_Msk))) | (__LTDCCLKSOURCE__)))

#define __HAL_RCC_LTDCCLKDiv_CONFIG(__LTDCCLKDiv__) \
                  WRITE_REG(RCC->CFGR2, (((READ_REG(RCC->CFGR2)) & (~(RCC_CFGR2_LTDCDIV_Msk))) | (__LTDCCLKDiv__)))

#define __HAL_RCC_I2S2_CONFIG(__I2S2CLKSOURCE__) \
                  WRITE_REG(RCC->CFGR2, (((READ_REG(RCC->CFGR2)) & (~(RCC_CFGR2_I2S2SRC_Msk))) | (__I2S2CLKSOURCE__)))  

#define __HAL_RCC_I2S3_CONFIG(__I2S3CLKSOURCE__) \
                  WRITE_REG(RCC->CFGR2, (((READ_REG(RCC->CFGR2)) & (~(RCC_CFGR2_I2S3SRC_Msk))) | (__I2S3CLKSOURCE__)))   

#define __HAL_RCC_RNG_CONFIG(__RNGCLKSOURCE__) \
                  WRITE_REG(RCC->CFGR2, (((READ_REG(RCC->CFGR2)) & (~(RCC_CFGR2_RNGSRC_Msk))) | (__RNGCLKSOURCE__)))                                                          

#define __HAL_RCC_ADC_CONFIG(__ADCCLKSOURCE__) \
                  WRITE_REG(RCC->CFGR0, (((READ_REG(RCC->CFGR0)) & (~(RCC_CFGR0_ADCSRC_Msk))) | (__ADCCLKSOURCE__)))                                                          

#define __HAL_RCC_ADCPRE_CONFIG(__ADCPRECFG__) \
                  WRITE_REG(RCC->CFGR0, (((READ_REG(RCC->CFGR0)) & (~(RCC_CFGR0_ADCPRE_Msk))) | (__ADCPRECFG__)))                                                          

#define __HAL_RCC_ADCCLKDIV_CONFIG(__ADCCLKDIV__) \
                  WRITE_REG(RCC->CFGR3, (((READ_REG(RCC->CFGR3)) & (~(RCC_CFGR3_ADC_CLKDIV_Msk))) | (__ADCCLKDIV__)))                                                          

#define __HAL_RCC_ADCDuty_CONFIG(__ADCDuty__) \
                  WRITE_REG(RCC->CFGR0, (((READ_REG(RCC->CFGR0)) & (~(RCC_CFGR0_ADC_DUTY_SEL_Msk))) | (__ADCDuty__)))                                                          



/* The whole bus reset helpers are provided by the CH32V407 naming aliases below */

/** @defgroup RCC_HSI_Configuration HSI Configuration */
#define __HAL_RCC_HSI_ENABLE()               SET_BIT(RCC->CTLR, RCC_CTLR_HSION_Msk)
#define __HAL_RCC_HSI_DISABLE()              CLEAR_BIT(RCC->CTLR, RCC_CTLR_HSION_Msk)
#define __HAL_RCC_HSI_CALIBRATIONVALUE_ADJUST(__HSICalibrationValue__) \
  MODIFY_REG(RCC->CTLR, RCC_CTLR_HSITRIM_Msk, \
             (uint32_t)(__HSICalibrationValue__) << RCC_CTLR_HSITRIM_Pos)

/** @defgroup RCC_LSI_Configuration LSI Configuration */
#define __HAL_RCC_LSI_ENABLE()               SET_BIT(RCC->RSTSCKR, RCC_RSTSCKR_LSION_Msk)
#define __HAL_RCC_LSI_DISABLE()              CLEAR_BIT(RCC->RSTSCKR, RCC_RSTSCKR_LSION_Msk)

/** @defgroup RCC_HSE_Configuration HSE Configuration */
#define __HAL_RCC_HSE_CONFIG(__STATE__)                      \
  do {                                                       \
    if ((__STATE__) == RCC_HSE_ON)                           \
    {                                                        \
      SET_BIT(RCC->CTLR, RCC_CTLR_HSEON_Msk);                \
    }                                                        \
    else if ((__STATE__) == RCC_HSE_BYPASS)                  \
    {                                                        \
      SET_BIT(RCC->CTLR, RCC_CTLR_HSEBYP_Msk);               \
      SET_BIT(RCC->CTLR, RCC_CTLR_HSEON_Msk);                \
    }                                                        \
    else                                                     \
    {                                                        \
      CLEAR_BIT(RCC->CTLR, RCC_CTLR_HSEON_Msk);              \
      CLEAR_BIT(RCC->CTLR, RCC_CTLR_HSEBYP_Msk);             \
    }                                                        \
  } while(0U)

/** @defgroup RCC_LSE_Configuration LSE Configuration */
#define __HAL_RCC_LSE_CONFIG(__STATE__)                      \
  do {                                                       \
    if ((__STATE__) == RCC_LSE_ON)                           \
    {                                                        \
      SET_BIT(RCC->BDCTLR, RCC_BDCTLR_LSEON_Msk);            \
    }                                                        \
    else if ((__STATE__) == RCC_LSE_BYPASS)                  \
    {                                                        \
      SET_BIT(RCC->BDCTLR, RCC_BDCTLR_LSEBYP_Msk);           \
      SET_BIT(RCC->BDCTLR, RCC_BDCTLR_LSEON_Msk);            \
    }                                                        \
    else                                                     \
    {                                                        \
      CLEAR_BIT(RCC->BDCTLR, RCC_BDCTLR_LSEON_Msk);          \
      CLEAR_BIT(RCC->BDCTLR, RCC_BDCTLR_LSEBYP_Msk);         \
    }                                                        \
  } while(0U)

/** @defgroup RCC_CSS_Configuration CSS Configuration
  * @{
  */

/** @brief  Macros to enable or disable the Clock Security System (CSS).
  * @note   If a failure is detected on the HSE oscillator clock, this oscillator
  *         is automatically disabled and an interrupt is generated to inform the
  *         software about the failure (Clock Security System Interrupt, CSSI),
  *         allowing the MCU to perform rescue operations.
  */
#define __HAL_RCC_CSS_ENABLE()               SET_BIT(RCC->CTLR, RCC_CTLR_CSSON_Msk)
#define __HAL_RCC_CSS_DISABLE()              CLEAR_BIT(RCC->CTLR, RCC_CTLR_CSSON_Msk)
/**
  * @}
  */

/** @defgroup RCC_Internal_RTC_Clock_Configuration RTC Clock Configuration */
#define __HAL_RCC_RTC_ENABLE()               SET_BIT(RCC->BDCTLR, RCC_BDCTLR_RTCEN_Msk)
#define __HAL_RCC_RTC_DISABLE()              CLEAR_BIT(RCC->BDCTLR, RCC_BDCTLR_RTCEN_Msk)
#define __HAL_RCC_RTC_CONFIG(__RTCCLKSource__) \
  MODIFY_REG(RCC->BDCTLR, RCC_BDCTLR_RTCSEL_Msk, (__RTCCLKSource__))
#define __HAL_RCC_GET_RTC_SOURCE()           (READ_BIT(RCC->BDCTLR, RCC_BDCTLR_RTCSEL_Msk))
#define __HAL_RCC_BACKUPRESET_FORCE()        SET_BIT(RCC->BDCTLR, RCC_BDCTLR_BDRST_Msk)
#define __HAL_RCC_BACKUPRESET_RELEASE()      CLEAR_BIT(RCC->BDCTLR, RCC_BDCTLR_BDRST_Msk)

/** @defgroup RCC_PLL_Configuration PLL Configuration */
#define __HAL_RCC_PLL_ENABLE()               SET_BIT(RCC->CTLR, RCC_CTLR_PLLON_Msk)
#define __HAL_RCC_PLL_DISABLE()              CLEAR_BIT(RCC->CTLR, RCC_CTLR_PLLON_Msk)
#define __HAL_RCC_SYSPLL_ENABLE()               SET_BIT(RCC->CFGR2, RCC_CFGR2_SYSPLL_GATE_Msk)
#define __HAL_RCC_SYSPLL_DISABLE()              CLEAR_BIT(RCC->CFGR2, RCC_CFGR2_SYSPLL_GATE_Msk)
#define __HAL_RCC_USBHSPLL_ENABLE()               SET_BIT(RCC->CTLR, RCC_CTLR_USBHS_PLLON_Msk)
#define __HAL_RCC_USBHSPLL_DISABLE()              CLEAR_BIT(RCC->CTLR, RCC_CTLR_USBHS_PLLON_Msk)
#define __HAL_RCC_ETHHSPLL_ENABLE()               SET_BIT(RCC->CTLR, RCC_CTLR_ETH_PLLON_Msk)
#define __HAL_RCC_ETHHSPLL_DISABLE()              CLEAR_BIT(RCC->CTLR, RCC_CTLR_ETH_PLLON_Msk)

#define __HAL_RCC_PLL_PLLSOURCE_CONFIG(__PLLSOURCE__) \
  MODIFY_REG(RCC->CFGR0, RCC_CFGR0_PLLSRC_Msk, (__PLLSOURCE__))
#define __HAL_RCC_PLL_PLLM_CONFIG(__PLLM__) \
  MODIFY_REG(RCC->CFGR0, RCC_CFGR0_PLLMUL_Msk, (__PLLM__))

/** @defgroup RCC_Get_Clock_source Get Clock Source */
#define __HAL_RCC_SYSCLK_CONFIG(__RCC_SYSCLKSOURCE__) \
  MODIFY_REG(RCC->CFGR0, RCC_CFGR0_SW_Msk, (__RCC_SYSCLKSOURCE__))
#define __HAL_RCC_GET_SYSPLL_SOURCE()        (RCC->CFGR2 & RCC_CFGR2_SYSPLLSRC_Msk)
#define __HAL_RCC_GET_USBHSPLL_SOURCE()        (RCC->CFGR2 & RCC_CFGR2_USBHSPLLSRC_Msk)
#define __HAL_RCC_GET_SYSCLK_SOURCE()        (RCC->CFGR0 & RCC_CFGR0_SWS_Msk)
#define __HAL_RCC_GET_PLL_OSCSOURCE()        (RCC->CFGR0 & RCC_CFGR0_PLLSRC_Msk)
#define __HAL_RCC_GET_RTC_HSE_PRESCALER()    (RCC_RTCCLKSOURCE_HSE_DIV128)

/** @defgroup RCC_Flags_Interrupts_Management Flags Interrupts Management */
#define __HAL_RCC_CLEAR_IT(__INTERRUPT__)    (RCC->INTR = (uint32_t)(__INTERRUPT__) << 16U)
#define __HAL_RCC_GET_IT(__INTERRUPT__)      ((RCC->INTR & (uint32_t)(__INTERRUPT__)) == (uint32_t)(__INTERRUPT__))
#define __HAL_RCC_GET_FLAG(__FLAG__)         (((((__FLAG__) >> 5U) == 1U) ? RCC->CTLR :  \
                                               ((((__FLAG__) >> 5U) == 2U) ? RCC->BDCTLR : RCC->RSTSCKR)) \
                                              & (1UL << ((__FLAG__) & 0x1FU)))
#define __HAL_RCC_GET_PLLFLAG()           (RCC->CTLR & 0x2000000UL)
#define __HAL_RCC_GET_SYSPLLFLAG()        (RCC->CFGR2 & 0x1000UL)
#define __HAL_RCC_GET_USBHSPLLFLAG()      (RCC->CTLR & 0x200000UL)
#define __HAL_RCC_GET_ETHPLLFLAG()        (RCC->CTLR & 0x800000UL)

#define __HAL_RCC_CLEAR_RESET_FLAGS()        SET_BIT(RCC->RSTSCKR, RCC_RSTSCKR_RMVF_Msk)
#define __HAL_RCC_GET_RESET_FLAGS()          (RCC->RSTSCKR)

/** @defgroup RCC_MCO_Configuration MCO Configuration */
#define __HAL_RCC_MCO_CONFIG(__RCC_MCO__) \
  MODIFY_REG(RCC->CFGR0, RCC_CFGR0_MCO_Msk, ((uint32_t)(__RCC_MCO__) << RCC_CFGR0_MCO_Pos))

/** @defgroup RCC_Bus_Reset_Compatibility CH32V407 whole bus reset naming compatibility */
#define __HAL_RCC_APB1_FORCE_RESET()         SET_BIT(RCC->PB1PRSTR, 0x3EFFFBFFU)
#define __HAL_RCC_APB1_RELEASE_RESET()       CLEAR_BIT(RCC->PB1PRSTR, 0x3EFFFBFFU)
#define __HAL_RCC_APB2_FORCE_RESET()         SET_BIT(RCC->PB2PRSTR, 0x00007FF5U)
#define __HAL_RCC_APB2_RELEASE_RESET()       CLEAR_BIT(RCC->PB2PRSTR, 0x00007FF5U)
#define __HAL_RCC_AHB1_FORCE_RESET()         SET_BIT(RCC->HBRSTR, 0x00007F98U)
#define __HAL_RCC_AHB1_RELEASE_RESET()       CLEAR_BIT(RCC->HBRSTR, 0x00007F98U)
/* CH32V407 has no separate AHB2/AHB3 buses */
#define __HAL_RCC_AHB2_FORCE_RESET()
#define __HAL_RCC_AHB2_RELEASE_RESET()
#define __HAL_RCC_AHB3_FORCE_RESET()
#define __HAL_RCC_AHB3_RELEASE_RESET()

/** @defgroup RCC_SYSCFG_Compatibility CH32V407 has no SYSCFG (AFIO is always clocked) */
#define __HAL_RCC_SYSCFG_CLK_ENABLE()
#define __HAL_RCC_SYSCFG_CLK_DISABLE()
#define __HAL_RCC_SYSCFG_FORCE_RESET()
#define __HAL_RCC_SYSCFG_RELEASE_RESET()

#define IS_RCC_PERIPHCLOCK(__SELECTION__)  \
               ((((__SELECTION__) & RCC_PERIPHCLK_RTC) == RCC_PERIPHCLK_RTC)  || \
                (((__SELECTION__) & RCC_PERIPHCLK_ADC) == RCC_PERIPHCLK_ADC)  || \
                (((__SELECTION__) & RCC_PERIPHCLK_LTDC) == RCC_PERIPHCLK_LTDC)  || \
                (((__SELECTION__) & RCC_PERIPHCLK_I2S2) == RCC_PERIPHCLK_I2S2)  || \
                (((__SELECTION__) & RCC_PERIPHCLK_I2S3) == RCC_PERIPHCLK_I2S3)  || \
                (((__SELECTION__) & RCC_PERIPHCLK_RNG) == RCC_PERIPHCLK_RNG))

/* Exported functions --------------------------------------------------------*/
/** @addtogroup RCC_Exported_Functions
  * @{
 */

/** @addtogroup RCC_Exported_Functions_Group1
  * @{
  */
/* Initialization and de-initialization functions  ******************************/
HAL_StatusTypeDef HAL_RCC_DeInit(void);
HAL_StatusTypeDef HAL_RCC_OscConfig(const RCC_OscInitTypeDef *RCC_OscInitStruct);
HAL_StatusTypeDef HAL_RCC_ClockConfig(const RCC_ClkInitTypeDef *RCC_ClkInitStruct, uint32_t FLatency);
/**
  * @}
  */

/** @addtogroup RCC_Exported_Functions_Group2
  * @{
  */
/* Peripheral Control functions  ************************************************/
void     HAL_RCC_MCOConfig(uint32_t RCC_MCOx, uint32_t RCC_MCOSource, uint32_t RCC_MCODiv);
void     HAL_RCC_EnableCSS(void);
void     HAL_RCC_DisableCSS(void);
uint32_t HAL_RCC_GetSysClockFreq(void);
uint32_t HAL_RCC_GetHCLKFreq(void);
uint32_t HAL_RCC_GetPCLK1Freq(void);
uint32_t HAL_RCC_GetPCLK2Freq(void);
void     HAL_RCC_GetOscConfig(RCC_OscInitTypeDef *RCC_OscInitStruct);
void     HAL_RCC_GetClockConfig(RCC_ClkInitTypeDef *RCC_ClkInitStruct, uint32_t *pFLatency);

/* Extended Peripheral Control functions  ***************************************/
HAL_StatusTypeDef HAL_RCCEx_PeriphCLKConfig(RCC_PeriphCLKInitTypeDef *PeriphClkInit);
uint32_t HAL_RCCEx_GetPeriphCLKFreq(uint32_t PeriphClk);

/* CSS NMI IRQ handler */
void HAL_RCC_NMI_IRQHandler(void);

/* User Callbacks in non blocking mode (IT mode) */
void HAL_RCC_CSSCallback(void);

/**
  * @}
  */

/**
  * @}
  */

/* Private types -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private constants ---------------------------------------------------------*/
/** @defgroup RCC_Private_Constants RCC Private Constants
  * @{
  */

/** @defgroup RCC_BitAddress_AliasRegion RCC BitAddress AliasRegion
  * @brief RCC registers bit address in the alias region
  * @{
  */


#define RCC_DBP_TIMEOUT_VALUE      2U
#define RCC_LSE_TIMEOUT_VALUE      LSE_STARTUP_TIMEOUT

#define HSE_TIMEOUT_VALUE          HSE_STARTUP_TIMEOUT
#define HSI_TIMEOUT_VALUE          2U  /* 2 ms */
#define LSI_TIMEOUT_VALUE          2U  /* 2 ms */
#define CLOCKSWITCH_TIMEOUT_VALUE  5000U /* 5 s */

/**
  * @}
  */

/**
  * @}
  */

/* Private macros ------------------------------------------------------------*/
/** @defgroup RCC_Private_Macros RCC Private Macros
  * @{
  */

/** @defgroup RCC_IS_RCC_Definitions RCC Private macros to check input parameters
  * @{
  */
#define IS_RCC_OSCILLATORTYPE(OSCILLATOR) ((OSCILLATOR) <= 15U)

#define IS_RCC_HSE(HSE) (((HSE) == RCC_HSE_OFF) || ((HSE) == RCC_HSE_ON) || \
                         ((HSE) == RCC_HSE_BYPASS))

#define IS_RCC_LSE(LSE) (((LSE) == RCC_LSE_OFF) || ((LSE) == RCC_LSE_ON) || \
                         ((LSE) == RCC_LSE_BYPASS))

#define IS_RCC_HSI(HSI) (((HSI) == RCC_HSI_OFF) || ((HSI) == RCC_HSI_ON))

#define IS_RCC_LSI(LSI) (((LSI) == RCC_LSI_OFF) || ((LSI) == RCC_LSI_ON))

#define IS_RCC_PLL(PLL) (((PLL) == RCC_PLL_NONE) ||((PLL) == RCC_PLL_OFF) || ((PLL) == RCC_PLL_ON))

#define IS_RCC_PLLSOURCE(SOURCE) (((SOURCE) == RCC_PLLSOURCE_HSI) || \
                                  ((SOURCE) == RCC_PLLSOURCE_HSE))

#define IS_RCC_SYSCLKSOURCE(SOURCE) (((SOURCE) == RCC_SYSCLKSOURCE_HSI) || \
                                     ((SOURCE) == RCC_SYSCLKSOURCE_HSE) || \
                                     ((SOURCE) == RCC_SYSCLKSOURCE_SYSPLLCLK))

#define IS_RCC_RTCCLKSOURCE(__SOURCE__) (((__SOURCE__) == RCC_RTCCLKSOURCE_LSE) || \
                                         ((__SOURCE__) == RCC_RTCCLKSOURCE_LSI) || \
                                         ((__SOURCE__) == RCC_RTCCLKSOURCE_HSE_DIV128))

#define IS_RCC_HCLK(HCLK) (((HCLK) == RCC_SYSCLK_DIV1)   || ((HCLK) == RCC_SYSCLK_DIV2)   || \
                           ((HCLK) == RCC_SYSCLK_DIV4)   || ((HCLK) == RCC_SYSCLK_DIV8)   || \
                           ((HCLK) == RCC_SYSCLK_DIV16)  || ((HCLK) == RCC_SYSCLK_DIV64)  || \
                           ((HCLK) == RCC_SYSCLK_DIV128) || ((HCLK) == RCC_SYSCLK_DIV256) || \
                           ((HCLK) == RCC_SYSCLK_DIV512))

#define IS_RCC_CLOCKTYPE(CLK) ((1U <= (CLK)) && ((CLK) <= 15U))

#define IS_RCC_PCLK(PCLK) (((PCLK) == RCC_HCLK_DIV1) || ((PCLK) == RCC_HCLK_DIV2) || \
                           ((PCLK) == RCC_HCLK_DIV4) || ((PCLK) == RCC_HCLK_DIV8) || \
                           ((PCLK) == RCC_HCLK_DIV16))

#define IS_RCC_MCO(MCOx) ((MCOx) == RCC_MCO)

#define IS_RCC_MCO1SOURCE(SOURCE) (((SOURCE) == RCC_MCO1SOURCE_SYSCLK)  || ((SOURCE) == RCC_MCO1SOURCE_HSI) \
                                   || ((SOURCE) == RCC_MCO1SOURCE_HSE)     || ((SOURCE) == RCC_MCO1SOURCE_UTMI) \
                                   || ((SOURCE) == RCC_MCO1SOURCE_XT1)     || ((SOURCE) == RCC_MCO1SOURCE_ETHPLL_Div8) \
                                   || ((SOURCE) == RCC_MCO1SOURCE_NOCLOCK))


#define IS_RCC_MCODIV(__DIV__) (((__DIV__) == RCC_MCODIV_1))
#define IS_RCC_CALIBRATION_VALUE(VALUE) ((VALUE) <= 0x1FU)

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __CH32V407_HAL_RCC_H */

