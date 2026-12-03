/**
  ******************************************************************************
  * @file    ch32v407_ll_tim.h
  * @author  MCU Application Team
  * @brief   Header file of TIM LL module.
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
#ifndef __CH32V407_LL_TIM_H
#define __CH32V407_LL_TIM_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "ch32v407xx.h"

/** @addtogroup CH32V407_LL_Driver
  * @{
  */

#if defined (TIM1) || defined (TIM2) || defined (TIM3) || defined (TIM4) || defined (TIM5) || defined (TIM6) || defined (TIM7) || defined (TIM8) || defined (TIM9) || defined (TIM10) || defined (TIM11) || defined (TIM12) || defined (TIM13) || defined (TIM14)

/* ========================================================================== */
/*                     CH32V407 LL TIM implementation                         */
/* ========================================================================== */
/* The CH32V407 provides 8 timers only: TIM1 and TIM8 (advanced control),
   TIM2..TIM5 (general purpose) and TIM6 and TIM7 (basic); TIM9..TIM14 do not
   exist on this device, which is why this branch is guarded by TIM1..TIM8.
   All the TIMx instances share the same bit layout. The device header provides
   the common register bit masks (TIM_CTLR1_CEN, TIM_DMAINTENR_UIE, TIM_INTFR_UIF,
   TIM_SWEVGR_UG, TIM_CCER_CC1E, TIM_BDTR_MOE, ...), which this driver uses
   directly; only the capture/compare channel configuration bits are defined
   below. Register names keep the WCH spelling
   (CTLR1/CTLR2/SMCFGR/DMAINTENR/INTFR/SWEVGR/CHCTLR1/CHCTLR2/CCER/CNT/PSC/
   ATRLR/RPTCR/CHCVR1..CHCVR4/BDTR). */

#if defined (TIM1) || defined (TIM2) || defined (TIM3) || defined (TIM4) || defined (TIM5) || defined (TIM6) || defined (TIM7) || defined (TIM8)

#if !defined(__STATIC_INLINE)
#define __STATIC_INLINE                       static inline
#endif /* __STATIC_INLINE */

/* Private constants ---------------------------------------------------------*/
/* The CTLR1 / DMAINTENR / INTFR / SWEVGR / CCER / BDTR bits are not redefined
   here: the device header provides them with the same values. Only the
   capture/compare channel configuration bits are defined below, because the
   device header spells them with an _Output / _Input infix
   (TIM_CHCTLR1_Output_CC1S) while this driver uses the flat names. */
#define TIM_CHCTLR1_CC1S                      0x0003U   /*!< bits 1:0  : CC1 channel configuration */
#define TIM_CHCTLR1_OC1FE                     0x0004U   /*!< bit 2      : output compare 1 fast enable */
#define TIM_CHCTLR1_OC1PE                     0x0008U   /*!< bit 3      : output compare 1 preload enable */
#define TIM_CHCTLR1_OC1M                      0x0070U   /*!< bits 6:4   : output compare 1 mode */
#define TIM_CHCTLR1_CC2S                      0x0300U   /*!< bits 9:8   : CC2 channel configuration */
#define TIM_CHCTLR1_OC2PE                     0x0800U   /*!< bit 11     : output compare 2 preload enable */
#define TIM_CHCTLR1_OC2M                      0x7000U   /*!< bits 14:12 : output compare 2 mode */
#define TIM_CHCTLR2_CC3S                      0x0003U   /*!< bits 1:0  : CC3 channel configuration */
#define TIM_CHCTLR2_OC3PE                     0x0008U   /*!< bit 3      : output compare 3 preload enable */
#define TIM_CHCTLR2_OC3M                      0x0070U   /*!< bits 6:4   : output compare 3 mode */
#define TIM_CHCTLR2_CC4S                      0x0300U   /*!< bits 9:8   : CC4 channel configuration */
#define TIM_CHCTLR2_OC4PE                     0x0800U   /*!< bit 11     : output compare 4 preload enable */
#define TIM_CHCTLR2_OC4M                      0x7000U   /*!< bits 14:12 : output compare 4 mode */
#define TIM_CHCTLR1_OC1CE                     0x0080U   /*!< bit 7      : output compare 1 clear enable */
#define TIM_CHCTLR1_OC2FE                     0x0400U   /*!< bit 10     : output compare 2 fast enable */
#define TIM_CHCTLR1_OC2CE                     0x8000U   /*!< bit 15     : output compare 2 clear enable */
#define TIM_CHCTLR2_OC3FE                     0x0004U   /*!< bit 2      : output compare 3 fast enable */
#define TIM_CHCTLR2_OC3CE                     0x0080U   /*!< bit 7      : output compare 3 clear enable */
#define TIM_CHCTLR2_OC4FE                     0x0400U   /*!< bit 10     : output compare 4 fast enable */
#define TIM_CHCTLR2_OC4CE                     0x8000U   /*!< bit 15     : output compare 4 clear enable */
#define TIM_CHCTLR1_IC1PSC                    0x000CU   /*!< bits 3:2   : input capture 1 prescaler */
#define TIM_CHCTLR1_IC1F                      0x00F0U   /*!< bits 7:4   : input capture 1 filter */
#define TIM_CHCTLR1_IC2PSC                    0x0C00U   /*!< bits 11:10 : input capture 2 prescaler */
#define TIM_CHCTLR1_IC2F                      0xF000U   /*!< bits 15:12 : input capture 2 filter */
#define TIM_CHCTLR2_IC3PSC                    0x000CU   /*!< bits 3:2   : input capture 3 prescaler */
#define TIM_CHCTLR2_IC3F                      0x00F0U   /*!< bits 7:4   : input capture 3 filter */
#define TIM_CHCTLR2_IC4PSC                    0x0C00U   /*!< bits 11:10 : input capture 4 prescaler */
#define TIM_CHCTLR2_IC4F                      0xF000U   /*!< bits 15:12 : input capture 4 filter */

/* Exported types ------------------------------------------------------------*/
/**
  * @brief  LL TIM Init Structure definition
  */
typedef struct
{
  uint32_t Prescaler;          /*!< Prescaler value (0..0xFFFF) */
  uint32_t CounterMode;        /*!< LL_TIM_COUNTERMODE_UP / DOWN / CENTERALIGNED1 / 2 / 3 */
  uint32_t Autoreload;         /*!< Auto reload value (0..0xFFFF) */
  uint32_t ClockDivision;      /*!< LL_TIM_CLOCKDIVISION_DIV1 / DIV2 / DIV4 */
  uint32_t RepetitionCounter;  /*!< Repetition counter value (0..0xFF), advanced timers only */
} LL_TIM_InitTypeDef;

/**
  * @brief  LL TIM Output Compare channel configuration structure definition
  */
typedef struct
{
  uint32_t OCMode;             /*!< LL_TIM_OCMODE_* */
  uint32_t OCState;            /*!< LL_TIM_OCSTATE_DISABLE / ENABLE */
  uint32_t OCNState;           /*!< LL_TIM_OCSTATE_DISABLE / ENABLE, advanced timers only */
  uint32_t CompareValue;       /*!< Compare value (0..0xFFFF) */
  uint32_t OCPolarity;         /*!< LL_TIM_OCPOLARITY_HIGH / LOW */
  uint32_t OCNPolarity;        /*!< LL_TIM_OCPOLARITY_HIGH / LOW, advanced timers only */
  uint32_t OCIdleState;        /*!< LL_TIM_OCIDLESTATE_LOW / HIGH, advanced timers only */
  uint32_t OCNIdleState;       /*!< LL_TIM_OCIDLESTATE_LOW / HIGH, advanced timers only */
} LL_TIM_OC_InitTypeDef;

/**
  * @brief  LL TIM Input Capture channel configuration structure definition
  */
typedef struct
{
  uint32_t ICPolarity;         /*!< LL_TIM_IC_POLARITY_RISING / FALLING / BOTHEDGE */
  uint32_t ICActiveInput;      /*!< LL_TIM_ACTIVEINPUT_DIRECTTI / INDIRECTTI / TRC */
  uint32_t ICPrescaler;        /*!< LL_TIM_ICPSC_DIV1 / DIV2 / DIV4 / DIV8 */
  uint32_t ICFilter;           /*!< LL_TIM_IC_FILTER_FDIV1 .. FDIV32_N8 */
} LL_TIM_IC_InitTypeDef;

/**
  * @brief  LL TIM Encoder interface configuration structure definition
  */
typedef struct
{
  uint32_t EncoderMode;        /*!< LL_TIM_ENCODERMODE_X2_TI1 / X2_TI2 / X4_TI12 */
  uint32_t IC1Polarity;        /*!< LL_TIM_IC_POLARITY_RISING / FALLING */
  uint32_t IC1ActiveInput;     /*!< LL_TIM_ACTIVEINPUT_DIRECTTI / INDIRECTTI / TRC */
  uint32_t IC1Prescaler;       /*!< LL_TIM_ICPSC_DIV1 / DIV2 / DIV4 / DIV8 */
  uint32_t IC1Filter;          /*!< LL_TIM_IC_FILTER_FDIV1 .. FDIV32_N8 */
  uint32_t IC2Polarity;        /*!< LL_TIM_IC_POLARITY_RISING / FALLING */
  uint32_t IC2ActiveInput;     /*!< LL_TIM_ACTIVEINPUT_DIRECTTI / INDIRECTTI / TRC */
  uint32_t IC2Prescaler;       /*!< LL_TIM_ICPSC_DIV1 / DIV2 / DIV4 / DIV8 */
  uint32_t IC2Filter;          /*!< LL_TIM_IC_FILTER_FDIV1 .. FDIV32_N8 */
} LL_TIM_ENCODER_InitTypeDef;

/**
  * @brief  LL TIM Hall sensor interface configuration structure definition
  */
typedef struct
{
  uint32_t IC1Polarity;        /*!< LL_TIM_IC_POLARITY_RISING / FALLING */
  uint32_t IC1Prescaler;       /*!< LL_TIM_ICPSC_DIV1 / DIV2 / DIV4 / DIV8 */
  uint32_t IC1Filter;          /*!< LL_TIM_IC_FILTER_FDIV1 .. FDIV32_N8 */
  uint32_t CommutationDelay;   /*!< Compare value for the commutation delay (0..0xFFFF) */
} LL_TIM_HALLSENSOR_InitTypeDef;

/**
  * @brief  LL TIM Break and Dead Time configuration structure definition
  */
typedef struct
{
  uint32_t OSSRState;          /*!< LL_TIM_OSSR_DISABLE / ENABLE */
  uint32_t OSSIState;          /*!< LL_TIM_OSSI_DISABLE / ENABLE */
  uint32_t LockLevel;          /*!< LL_TIM_LOCKLEVEL_OFF / 1 / 2 / 3 */
  uint32_t DeadTime;           /*!< Dead time value (0..0xFF) */
  uint32_t BreakState;         /*!< LL_TIM_BREAK_DISABLE / ENABLE */
  uint32_t BreakPolarity;      /*!< LL_TIM_BREAK_POLARITY_LOW / HIGH */
  uint32_t AutomaticOutput;    /*!< LL_TIM_AUTOMATICOUTPUT_DISABLE / ENABLE */
} LL_TIM_BDTR_InitTypeDef;

/* Exported constants --------------------------------------------------------*/
/** @defgroup TIM_LL_EC_COUNTERMODE Counter mode
  * @{
  */
#define LL_TIM_COUNTERMODE_UP                 0x00000000U   /*!< Up counting */
#define LL_TIM_COUNTERMODE_DOWN               TIM_CTLR1_DIR /*!< Down counting */
#define LL_TIM_COUNTERMODE_CENTERALIGNED1     (0x01UL << TIM_CTLR1_CMS_Pos) /*!< Center aligned, output on compare */
#define LL_TIM_COUNTERMODE_CENTERALIGNED2     (0x02UL << TIM_CTLR1_CMS_Pos) /*!< Center aligned, output on overload */
#define LL_TIM_COUNTERMODE_CENTERALIGNED3     TIM_CTLR1_CMS_Msk             /*!< Center aligned, both */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_ONEPULSEMODE One pulse mode
  * @{
  */
#define LL_TIM_ONEPULSEMODE_REPETITIVE        0x00000000U   /*!< Repetitive mode */
#define LL_TIM_ONEPULSEMODE_SINGLE            TIM_CTLR1_OPM /*!< Single pulse mode */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_UPDATESOURCE Update event source
  * @{
  */
#define LL_TIM_UPDATESOURCE_REGULAR           0x00000000U          /*!< Update on the counter overflow/underflow */
#define LL_TIM_UPDATESOURCE_COUNTER           TIM_CTLR1_URS_Msk    /*!< Update on the counter overflow/underflow only */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_CHANNEL Channel
  * @{
  */
#define LL_TIM_CHANNEL_CH1                    TIM_CCER_CC1E     /*!< Timer input/output channel 1 */
#define LL_TIM_CHANNEL_CH1N                   TIM_CCER_CC1NE    /*!< Timer complementary output channel 1 */
#define LL_TIM_CHANNEL_CH2                    TIM_CCER_CC2E     /*!< Timer input/output channel 2 */
#define LL_TIM_CHANNEL_CH2N                   TIM_CCER_CC2NE    /*!< Timer complementary output channel 2 */
#define LL_TIM_CHANNEL_CH3                    TIM_CCER_CC3E     /*!< Timer input/output channel 3 */
#define LL_TIM_CHANNEL_CH3N                   TIM_CCER_CC3NE    /*!< Timer complementary output channel 3 */
#define LL_TIM_CHANNEL_CH4                    TIM_CCER_CC4E     /*!< Timer input/output channel 4 */ 
/**
  * @}
  */

/** @defgroup TIM_LL_EC_OCMODE Output compare mode
  * @{
  */
#define LL_TIM_OCMODE_FROZEN                  0x00000000U   /*!< OCxM = 000 */
#define LL_TIM_OCMODE_ACTIVE                  0x00000010U   /*!< OCxM = 001, active on compare match */
#define LL_TIM_OCMODE_INACTIVE                0x00000020U   /*!< OCxM = 010, inactive on compare match */
#define LL_TIM_OCMODE_TOGGLE                  0x00000030U   /*!< OCxM = 011, toggle on compare match */
#define LL_TIM_OCMODE_FORCE_INACTIVE          0x00000040U   /*!< OCxM = 100 */
#define LL_TIM_OCMODE_FORCE_ACTIVE            0x00000050U   /*!< OCxM = 101 */
#define LL_TIM_OCMODE_PWM1                    0x00000060U   /*!< OCxM = 110, PWM mode 1 */
#define LL_TIM_OCMODE_PWM2                    0x00000070U   /*!< OCxM = 111, PWM mode 2 */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_OCSTATE Output channel state
  * @{
  */
#define LL_TIM_OCSTATE_DISABLE                0x00000000U            /*!< OCxE = 0, output disabled */
#define LL_TIM_OCSTATE_ENABLE                 TIM_CCER_CC1E_Msk      /*!< OCxE = 1, output enabled */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_OCPOLARITY Output polarity
  * @{
  */
#define LL_TIM_OCPOLARITY_HIGH                0x00000000U            /*!< Active high */
#define LL_TIM_OCPOLARITY_LOW                 TIM_CCER_CC1P_Msk      /*!< Active low */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_OCIDLESTATE Output idle state (advanced timers)
  * @note   The value is aligned on the CH1 position of the CTLR2 register; the
  *         configuration functions shift it back (<<2 for CH2, <<4 for CH3 and
  *         <<6 for CH4), exactly like the ST LL driver.
  * @{
  */
#define LL_TIM_OCIDLESTATE_LOW                0x00000000U            /*!< OISx = 0 */
#define LL_TIM_OCIDLESTATE_HIGH               TIM_CTLR2_OIS1_Msk     /*!< OISx = 1 */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_IC_POLARITY Input capture polarity
  * @{
  */
#define LL_TIM_IC_POLARITY_RISING             0x00000000U                                        /*!< Rising edge */
#define LL_TIM_IC_POLARITY_FALLING            TIM_CCER_CC1P_Msk                                  /*!< Falling edge */
#define LL_TIM_IC_POLARITY_BOTHEDGE           (TIM_CCER_CC1P_Msk | TIM_CCER_CC1NP_Msk)           /*!< Both edges */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_ACTIVEINPUT Active input
  * @note   The values are aligned on the CH1/CH3 position of CHCTLR1/CHCTLR2
  *         (shifted by 16); the configuration functions shift them back
  *         (16 for CH1/CH3, 8 for CH2/CH4), exactly like the ST LL driver.
  * @{
  */
#define LL_TIM_ACTIVEINPUT_DIRECTTI           0x00010000U   /*!< ICx mapped on TIx */
#define LL_TIM_ACTIVEINPUT_INDIRECTTI         0x00020000U   /*!< ICx mapped on the other TIx of the pair */
#define LL_TIM_ACTIVEINPUT_TRC                0x00030000U   /*!< ICx mapped on the internal trigger (TRC) */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_ICPSC Input capture prescaler
  * @{
  */
#define LL_TIM_ICPSC_DIV1                     0x00000000U   /*!< Capture on every edge */
#define LL_TIM_ICPSC_DIV2                     0x00040000U   /*!< Capture every 2 events */
#define LL_TIM_ICPSC_DIV4                     0x00080000U   /*!< Capture every 4 events */
#define LL_TIM_ICPSC_DIV8                     0x000C0000U   /*!< Capture every 8 events */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_IC_FILTER Input capture filter
  * @{
  */
#define LL_TIM_IC_FILTER_FDIV1                0x00000000U   /*!< No filter, fSAMPLING = fDTS */
#define LL_TIM_IC_FILTER_FDIV1_N2             0x00100000U   /*!< fSAMPLING = fDTS, N = 2 */
#define LL_TIM_IC_FILTER_FDIV1_N4             0x00200000U   /*!< fSAMPLING = fDTS, N = 4 */
#define LL_TIM_IC_FILTER_FDIV1_N8             0x00300000U   /*!< fSAMPLING = fDTS, N = 8 */
#define LL_TIM_IC_FILTER_FDIV2_N6             0x00400000U   /*!< fSAMPLING = fDTS/2, N = 6 */
#define LL_TIM_IC_FILTER_FDIV2_N8             0x00500000U   /*!< fSAMPLING = fDTS/2, N = 8 */
#define LL_TIM_IC_FILTER_FDIV4_N6             0x00600000U   /*!< fSAMPLING = fDTS/4, N = 6 */
#define LL_TIM_IC_FILTER_FDIV4_N8             0x00700000U   /*!< fSAMPLING = fDTS/4, N = 8 */
#define LL_TIM_IC_FILTER_FDIV8_N6             0x00800000U   /*!< fSAMPLING = fDTS/8, N = 6 */
#define LL_TIM_IC_FILTER_FDIV8_N8             0x00900000U   /*!< fSAMPLING = fDTS/8, N = 8 */
#define LL_TIM_IC_FILTER_FDIV16_N5            0x00A00000U   /*!< fSAMPLING = fDTS/16, N = 5 */
#define LL_TIM_IC_FILTER_FDIV16_N6            0x00B00000U   /*!< fSAMPLING = fDTS/16, N = 6 */
#define LL_TIM_IC_FILTER_FDIV16_N8            0x00C00000U   /*!< fSAMPLING = fDTS/16, N = 8 */
#define LL_TIM_IC_FILTER_FDIV32_N5            0x00D00000U   /*!< fSAMPLING = fDTS/32, N = 5 */
#define LL_TIM_IC_FILTER_FDIV32_N6            0x00E00000U   /*!< fSAMPLING = fDTS/32, N = 6 */
#define LL_TIM_IC_FILTER_FDIV32_N8            0x00F00000U   /*!< fSAMPLING = fDTS/32, N = 8 */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_ENCODERMODE Encoder mode
  * @{
  */
#define LL_TIM_ENCODERMODE_X2_TI1             0x00000001U   /*!< SMS = 001, counter on TI1 edges */
#define LL_TIM_ENCODERMODE_X2_TI2             0x00000002U   /*!< SMS = 010, counter on TI2 edges */
#define LL_TIM_ENCODERMODE_X4_TI12            0x00000003U   /*!< SMS = 011, counter on both TI1 and TI2 edges */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_TRGO Trigger output (MMS field of the CTLR2 register)
  * @{
  */
#define LL_TIM_TRGO_RESET                     0x00000000U   /*!< MMS = 000, UG as trigger output */
#define LL_TIM_TRGO_ENABLE                    0x00000010U   /*!< MMS = 001, CEN as trigger output */
#define LL_TIM_TRGO_UPDATE                    0x00000020U   /*!< MMS = 010, update event as trigger output */
#define LL_TIM_TRGO_CC1IF                     0x00000030U   /*!< MMS = 011, OC1REF as trigger output */
#define LL_TIM_TRGO_OC1REF                    0x00000040U   /*!< MMS = 100, OC1REF as trigger output */
#define LL_TIM_TRGO_OC2REF                    0x00000050U   /*!< MMS = 101, OC2REF as trigger output */
#define LL_TIM_TRGO_OC3REF                    0x00000060U   /*!< MMS = 110, OC3REF as trigger output */
#define LL_TIM_TRGO_OC4REF                    0x00000070U   /*!< MMS = 111, OC4REF as trigger output */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_TS Trigger selection (TS field of the SMCFGR register)
  * @{
  */
#define LL_TIM_TS_ITR0                        0x00000000U   /*!< Internal trigger 0 */
#define LL_TIM_TS_ITR1                        0x00000010U   /*!< Internal trigger 1 */
#define LL_TIM_TS_ITR2                        0x00000020U   /*!< Internal trigger 2 */
#define LL_TIM_TS_ITR3                        0x00000030U   /*!< Internal trigger 3 */
#define LL_TIM_TS_TI1F_ED                     0x00000040U   /*!< TI1 edge detector */
#define LL_TIM_TS_TI1FP1                      0x00000050U   /*!< Filtered TI1 */
#define LL_TIM_TS_TI2FP2                      0x00000060U   /*!< Filtered TI2 */
#define LL_TIM_TS_ETRF                        0x00000070U   /*!< Filtered external trigger */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_SLAVEMODE Slave mode (SMS field of the SMCFGR register)
  * @{
  */
#define LL_TIM_SLAVEMODE_DISABLE              0x00000000U   /*!< Slave mode disabled */
#define LL_TIM_SLAVEMODE_RESET                0x00000004U   /*!< Reset mode */
#define LL_TIM_SLAVEMODE_GATED                0x00000005U   /*!< Gated mode */
#define LL_TIM_SLAVEMODE_TRIGGER              0x00000006U   /*!< Trigger mode */
#define LL_TIM_SLAVEMODE_COMBINED_RESETTRIGGER 0x00000007U  /*!< Combined reset + trigger mode */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_CLOCKSOURCE Clock source
  * @{
  */
#define LL_TIM_CLOCKSOURCE_INTERNAL           0x00000000U   /*!< Internal clock (ECE = 0) */
#define LL_TIM_CLOCKSOURCE_ETRMODE1           (0x4000U | 0x1000U) /*!< ETR, external clock mode 1 */
#define LL_TIM_CLOCKSOURCE_ETRMODE2           (0x4000U | 0x2000U) /*!< ETR, external clock mode 2 */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_OSSR OSSR state
  * @{
  */
#define LL_TIM_OSSR_DISABLE                   0x00000000U            /*!< Off-state, outputs disabled when inactive */
#define LL_TIM_OSSR_ENABLE                    TIM_BDTR_OSSR_Msk      /*!< Off-state, outputs run when inactive */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_OSSI OSSI state
  * @{
  */
#define LL_TIM_OSSI_DISABLE                   0x00000000U            /*!< Idle-state, outputs disabled when inactive */
#define LL_TIM_OSSI_ENABLE                    TIM_BDTR_OSSI_Msk      /*!< Idle-state, outputs idle when inactive */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_LOCKLEVEL Lock level
  * @{
  */
#define LL_TIM_LOCKLEVEL_OFF                  0x00000000U                    /*!< No write protection */
#define LL_TIM_LOCKLEVEL_1                    (0x01UL << TIM_BDTR_LOCK_Pos)  /*!< LOCK level 1 */
#define LL_TIM_LOCKLEVEL_2                    (0x02UL << TIM_BDTR_LOCK_Pos)  /*!< LOCK level 2 */
#define LL_TIM_LOCKLEVEL_3                    TIM_BDTR_LOCK_Msk              /*!< LOCK level 3 */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_BREAK Break input state
  * @{
  */
#define LL_TIM_BREAK_DISABLE                  0x00000000U            /*!< Break disabled */
#define LL_TIM_BREAK_ENABLE                   TIM_BDTR_BKE_Msk       /*!< Break enabled */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_BREAK_POLARITY Break input polarity
  * @{
  */
#define LL_TIM_BREAK_POLARITY_LOW             0x00000000U            /*!< Break input active low */
#define LL_TIM_BREAK_POLARITY_HIGH            TIM_BDTR_BKP_Msk       /*!< Break input active high */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_AUTOMATICOUTPUT Automatic output state
  * @{
  */
#define LL_TIM_AUTOMATICOUTPUT_DISABLE        0x00000000U            /*!< MOE set by software only */
#define LL_TIM_AUTOMATICOUTPUT_ENABLE         TIM_BDTR_AOE_Msk       /*!< MOE set on the next update event */
/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/** @defgroup TIM_LL_EF_Configuration Configuration
  * @{
  */

/** @brief  Enable the counter. */
__STATIC_INLINE void LL_TIM_EnableCounter(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->CTLR1, TIM_CTLR1_CEN);
}

/** @brief  Disable the counter. */
__STATIC_INLINE void LL_TIM_DisableCounter(TIM_TypeDef *TIMx)
{
  CLEAR_BIT(TIMx->CTLR1, TIM_CTLR1_CEN);
}

/** @brief  Check whether the counter is enabled. */
__STATIC_INLINE uint32_t LL_TIM_IsEnabledCounter(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->CTLR1, TIM_CTLR1_CEN) == TIM_CTLR1_CEN) ? 1UL : 0UL);
}

/** @brief  Enable the update event (clear UDIS). */
__STATIC_INLINE void LL_TIM_EnableUpdateEvent(TIM_TypeDef *TIMx)
{
  CLEAR_BIT(TIMx->CTLR1, TIM_CTLR1_UDIS);
}

/** @brief  Disable the update event (set UDIS). */
__STATIC_INLINE void LL_TIM_DisableUpdateEvent(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->CTLR1, TIM_CTLR1_UDIS);
}

/** @brief  Check whether the update event is enabled. */
__STATIC_INLINE uint32_t LL_TIM_IsEnabledUpdateEvent(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->CTLR1, TIM_CTLR1_UDIS) == TIM_CTLR1_UDIS) ? 0UL : 1UL);
}

/** @brief  Set the counting direction. */
__STATIC_INLINE void LL_TIM_SetCounterMode(TIM_TypeDef *TIMx, uint32_t CounterMode)
{
  MODIFY_REG(TIMx->CTLR1, (TIM_CTLR1_DIR | TIM_CTLR1_CMS_Msk), CounterMode);
}

/** @brief  Get the counting direction. */
__STATIC_INLINE uint32_t LL_TIM_GetCounterMode(TIM_TypeDef *TIMx)
{
  return (READ_BIT(TIMx->CTLR1, TIM_CTLR1_DIR|TIM_CTLR1_CMS));
}

/** @brief  Enable or disable the one pulse mode. */
__STATIC_INLINE void LL_TIM_SetOnePulseMode(TIM_TypeDef *TIMx, uint32_t OnePulseMode)
{
  MODIFY_REG(TIMx->CTLR1, TIM_CTLR1_OPM, OnePulseMode);
}

/** @brief  Set the counter value. */
__STATIC_INLINE void LL_TIM_SetCounter(TIM_TypeDef *TIMx, uint32_t Counter)
{
  WRITE_REG(TIMx->CNT, Counter);
}

/** @brief  Get the counter value. */
__STATIC_INLINE uint32_t LL_TIM_GetCounter(TIM_TypeDef *TIMx)
{
  return (READ_REG(TIMx->CNT));
}

/** @brief  Set the prescaler value. */
__STATIC_INLINE void LL_TIM_SetPrescaler(TIM_TypeDef *TIMx, uint32_t Prescaler)
{
  WRITE_REG(TIMx->PSC, Prescaler);
}

/** @brief  Get the prescaler value. */
__STATIC_INLINE uint32_t LL_TIM_GetPrescaler(TIM_TypeDef *TIMx)
{
  return (READ_REG(TIMx->PSC));
}

/** @brief  Set the auto reload value. */
__STATIC_INLINE void LL_TIM_SetAutoReload(TIM_TypeDef *TIMx, uint32_t AutoReload)
{
  WRITE_REG(TIMx->ATRLR, AutoReload);
}

/** @brief  Get the auto reload value. */
__STATIC_INLINE uint32_t LL_TIM_GetAutoReload(TIM_TypeDef *TIMx)
{
  return (READ_REG(TIMx->ATRLR));
}

/** @brief  Set the repetition counter value (advanced timers). */
__STATIC_INLINE void LL_TIM_SetRepetitionCounter(TIM_TypeDef *TIMx, uint32_t RepetitionCounter)
{
  WRITE_REG(TIMx->RPTCR, RepetitionCounter);
}

/** @brief  Get the repetition counter value (advanced timers). */
__STATIC_INLINE uint32_t LL_TIM_GetRepetitionCounter(TIM_TypeDef *TIMx)
{
  return (READ_REG(TIMx->RPTCR));
}

/** @brief  Enable the main outputs (set MOE). */
__STATIC_INLINE void LL_TIM_EnableAllOutputs(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->BDTR, TIM_BDTR_MOE);
}

/** @brief  Disable the main outputs (clear MOE). */
__STATIC_INLINE void LL_TIM_DisableAllOutputs(TIM_TypeDef *TIMx)
{
  CLEAR_BIT(TIMx->BDTR, TIM_BDTR_MOE);
}

/** @brief  Check whether the main outputs are enabled. */
__STATIC_INLINE uint32_t LL_TIM_IsEnabledAllOutputs(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->BDTR, TIM_BDTR_MOE) == TIM_BDTR_MOE) ? 1UL : 0UL);
}

/**
  * @}
  */

/* Private macro: translate the LL_TIM_CHANNEL_* flags into the CCER enable bits.
   The channel flags use one bit per channel (CH1..CH4 on bits 0..3, CH1N..CH3N on
   bits 4..6) while the CCER register has an irregular layout (CC1E on bit 0, CC1NE
   on bit 2, CC2E on bit 4, ...), so the translation is done channel by channel. */
#define TIM_CCER_CHANNEL_MASK(__CHANNELS__)                                        \
  (  ((((__CHANNELS__) & LL_TIM_CHANNEL_CH1)  != 0U) ? TIM_CCER_CC1E_Msk  : 0U)    \
   | ((((__CHANNELS__) & LL_TIM_CHANNEL_CH2)  != 0U) ? TIM_CCER_CC2E_Msk  : 0U)    \
   | ((((__CHANNELS__) & LL_TIM_CHANNEL_CH3)  != 0U) ? TIM_CCER_CC3E_Msk  : 0U)    \
   | ((((__CHANNELS__) & LL_TIM_CHANNEL_CH4)  != 0U) ? TIM_CCER_CC4E_Msk  : 0U)    \
   | ((((__CHANNELS__) & LL_TIM_CHANNEL_CH1N) != 0U) ? TIM_CCER_CC1NE_Msk : 0U)    \
   | ((((__CHANNELS__) & LL_TIM_CHANNEL_CH2N) != 0U) ? TIM_CCER_CC2NE_Msk : 0U)    \
   | ((((__CHANNELS__) & LL_TIM_CHANNEL_CH3N) != 0U) ? TIM_CCER_CC3NE_Msk : 0U))

/** @defgroup TIM_LL_EF_CC_Configuration Capture/compare configuration
  OCxPRELOAD @{
  */

/** @brief  Enable the capture/compare channels of the CCER register. */
__STATIC_INLINE void LL_TIM_CC_EnableChannel(TIM_TypeDef *TIMx, uint32_t Channels)
{
  SET_BIT(TIMx->CCER, TIM_CCER_CHANNEL_MASK(Channels));
}

/** @brief  Disable the capture/compare channels of the CCER register. */
__STATIC_INLINE void LL_TIM_CC_DisableChannel(TIM_TypeDef *TIMx, uint32_t Channels)
{
  CLEAR_BIT(TIMx->CCER, TIM_CCER_CHANNEL_MASK(Channels));
}

/** @brief  Set the output compare mode of one channel.
  * @param  Channel LL_TIM_CHANNEL_CH1 / CH2 / CH3 / CH4
  * @param  OCMode LL_TIM_OCMODE_* */
__STATIC_INLINE void LL_TIM_OC_SetMode(TIM_TypeDef *TIMx, uint32_t Channel, uint32_t OCMode)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    MODIFY_REG(TIMx->CHCTLR1, TIM_CHCTLR1_OC1M, OCMode);
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    MODIFY_REG(TIMx->CHCTLR1, TIM_CHCTLR1_OC2M, (OCMode << 8U));
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    MODIFY_REG(TIMx->CHCTLR2, TIM_CHCTLR2_OC3M, OCMode);
  }
  else
  {
    MODIFY_REG(TIMx->CHCTLR2, TIM_CHCTLR2_OC4M, (OCMode << 8U));
  }
}

/** @brief  Enable the output compare preload of one channel. */
__STATIC_INLINE void LL_TIM_OC_EnablePreload(TIM_TypeDef *TIMx, uint32_t Channel)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    SET_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_OC1PE);
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    SET_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_OC2PE);
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    SET_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_OC3PE);
  }
  else
  {
    SET_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_OC4PE);
  }
}

/** @brief  Disable the output compare preload of one channel. */
__STATIC_INLINE void LL_TIM_OC_DisablePreload(TIM_TypeDef *TIMx, uint32_t Channel)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    CLEAR_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_OC1PE);
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    CLEAR_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_OC2PE);
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    CLEAR_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_OC3PE);
  }
  else
  {
    CLEAR_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_OC4PE);
  }
}

/** @brief  Set the capture/compare value of channel 1. */
__STATIC_INLINE void LL_TIM_OC_SetCompareCH1(TIM_TypeDef *TIMx, uint32_t CompareValue)
{
  WRITE_REG(TIMx->CHCVR1, CompareValue);
}

/** @brief  Set the capture/compare value of channel 2. */
__STATIC_INLINE void LL_TIM_OC_SetCompareCH2(TIM_TypeDef *TIMx, uint32_t CompareValue)
{
  WRITE_REG(TIMx->CHCVR2, CompareValue);
}

/** @brief  Set the capture/compare value of channel 3. */
__STATIC_INLINE void LL_TIM_OC_SetCompareCH3(TIM_TypeDef *TIMx, uint32_t CompareValue)
{
  WRITE_REG(TIMx->CHCVR3, CompareValue);
}

/** @brief  Set the capture/compare value of channel 4. */
__STATIC_INLINE void LL_TIM_OC_SetCompareCH4(TIM_TypeDef *TIMx, uint32_t CompareValue)
{
  WRITE_REG(TIMx->CHCVR4, CompareValue);
}

/** @brief  Get the capture/compare value of channel 1. */
__STATIC_INLINE uint32_t LL_TIM_OC_GetCompareCH1(TIM_TypeDef *TIMx)
{
  return (READ_REG(TIMx->CHCVR1));
}

/** @brief  Get the capture/compare value of channel 2. */
__STATIC_INLINE uint32_t LL_TIM_OC_GetCompareCH2(TIM_TypeDef *TIMx)
{
  return (READ_REG(TIMx->CHCVR2));
}

/** @brief  Get the capture/compare value of channel 3. */
__STATIC_INLINE uint32_t LL_TIM_OC_GetCompareCH3(TIM_TypeDef *TIMx)
{
  return (READ_REG(TIMx->CHCVR3));
}

/** @brief  Get the capture/compare value of channel 4. */
__STATIC_INLINE uint32_t LL_TIM_OC_GetCompareCH4(TIM_TypeDef *TIMx)
{
  return (READ_REG(TIMx->CHCVR4));
}

/**
  * @}
  */

/** @defgroup TIM_LL_EF_IT_Management IT management
  * @{
  */

/** @brief  Enable the update interrupt. */
__STATIC_INLINE void LL_TIM_EnableIT_UPDATE(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_UIE);
}

/** @brief  Disable the update interrupt. */
__STATIC_INLINE void LL_TIM_DisableIT_UPDATE(TIM_TypeDef *TIMx)
{
  CLEAR_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_UIE);
}

/** @brief  Check whether the update interrupt is enabled. */
__STATIC_INLINE uint32_t LL_TIM_IsEnabledIT_UPDATE(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_UIE) == TIM_DMAINTENR_UIE) ? 1UL : 0UL);
}

/** @brief  Enable the capture/compare 1 interrupt. */
__STATIC_INLINE void LL_TIM_EnableIT_CC1(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_CC1IE);
}

/** @brief  Disable the capture/compare 1 interrupt. */
__STATIC_INLINE void LL_TIM_DisableIT_CC1(TIM_TypeDef *TIMx)
{
  CLEAR_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_CC1IE);
}

/** @brief  Check whether the capture/compare 1 interrupt is enabled. */
__STATIC_INLINE uint32_t LL_TIM_IsEnabledIT_CC1(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_CC1IE) == TIM_DMAINTENR_CC1IE) ? 1UL : 0UL);
}

/**
  * @}
  */

/** @defgroup TIM_LL_EF_FLAG_Management FLAG management
  * @note   On this device the INTFR flags are cleared by writing 0.
  * @{
  */

/** @brief  Check whether the update interrupt flag is set. */
__STATIC_INLINE uint32_t LL_TIM_IsActiveFlag_UPDATE(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->INTFR, TIM_INTFR_UIF) == TIM_INTFR_UIF) ? 1UL : 0UL);
}

/** @brief  Check whether the capture/compare 1 interrupt flag is set. */
__STATIC_INLINE uint32_t LL_TIM_IsActiveFlag_CC1(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->INTFR, TIM_INTFR_CC1IF) == TIM_INTFR_CC1IF) ? 1UL : 0UL);
}

/** @brief  Clear the update interrupt flag. */
__STATIC_INLINE void LL_TIM_ClearFlag_UPDATE(TIM_TypeDef *TIMx)
{
  WRITE_REG(TIMx->INTFR, ~TIM_INTFR_UIF);
}

/** @brief  Clear the capture/compare 1 interrupt flag. */
__STATIC_INLINE void LL_TIM_ClearFlag_CC1(TIM_TypeDef *TIMx)
{
  WRITE_REG(TIMx->INTFR, ~TIM_INTFR_CC1IF);
}

/**
  * @}
  */

/** @defgroup TIM_LL_EF_Event_Management Event management
  * @{
  */

/** @brief  Generate an update event (load the prescaler and the auto reload values). */
__STATIC_INLINE void LL_TIM_GenerateEvent_UPDATE(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->SWEVGR, TIM_SWEVGR_UG);
}

/**
  * @}
  */

/* TIM_CTLR1_ARPE and TIM_CTLR1_CKD are provided by the device header --------*/

/** @defgroup TIM_LL_EC_CLOCKDIVISION Clock division
  * @{
  */
#define LL_TIM_CLOCKDIVISION_DIV1             0x00000000U   /*!< tDTS = tCK_INT */
#define LL_TIM_CLOCKDIVISION_DIV2             0x00000100U   /*!< tDTS = 2 x tCK_INT */
#define LL_TIM_CLOCKDIVISION_DIV4             0x00000200U   /*!< tDTS = 4 x tCK_INT */
/**
  * @}
  */

/** @defgroup TIM_LL_EF_ARR_Management Auto reload preload and clock division
  * @{
  */

/** @brief  Enable the auto reload preload. */
__STATIC_INLINE void LL_TIM_EnableARPreload(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->CTLR1, TIM_CTLR1_ARPE);
}

/** @brief  Disable the auto reload preload. */
__STATIC_INLINE void LL_TIM_DisableARPreload(TIM_TypeDef *TIMx)
{
  CLEAR_BIT(TIMx->CTLR1, TIM_CTLR1_ARPE);
}

/** @brief  Check whether the auto reload preload is enabled. */
__STATIC_INLINE uint32_t LL_TIM_IsEnabledARPreload(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->CTLR1, TIM_CTLR1_ARPE) == TIM_CTLR1_ARPE) ? 1UL : 0UL);
}

/** @brief  Set the clock division (used by the digital filters of the input channels). */
__STATIC_INLINE void LL_TIM_SetClockDivision(TIM_TypeDef *TIMx, uint32_t ClockDivision)
{
  MODIFY_REG(TIMx->CTLR1, TIM_CTLR1_CKD, ClockDivision);
}

/** @brief  Get the clock division. */
__STATIC_INLINE uint32_t LL_TIM_GetClockDivision(TIM_TypeDef *TIMx)
{
  return (READ_BIT(TIMx->CTLR1, TIM_CTLR1_CKD));
}

/**
  * @}
  */

/** @defgroup TIM_LL_EF_IT_Management_All IT management for every source
  * @note   The CCxIE and CCxIF bits share the same position as
  *         LL_TIM_CHANNEL_CHx (bit 0 for CH1, bit 1 for CH2, bit 2 for CH3 and
  *         bit 3 for CH4), so the channel parameter is used directly as mask.
  * @{
  */

/** @brief  Enable the capture/compare interrupt of one channel.
  * @param  Channel LL_TIM_CHANNEL_CH1 / CH2 / CH3 / CH4 */
__STATIC_INLINE void LL_TIM_EnableIT_CC(TIM_TypeDef *TIMx, uint32_t Channel)
{
  SET_BIT(TIMx->DMAINTENR, (Channel & 0x0000000FU) << 1);
}

/** @brief  Disable the capture/compare interrupt of one channel. */
__STATIC_INLINE void LL_TIM_DisableIT_CC(TIM_TypeDef *TIMx, uint32_t Channel)
{
  CLEAR_BIT(TIMx->DMAINTENR, (Channel & 0x0000000FU) << 1);
}

/** @brief  Check whether the capture/compare interrupt of one channel is enabled. */
__STATIC_INLINE uint32_t LL_TIM_IsEnabledIT_CC(TIM_TypeDef *TIMx, uint32_t Channel)
{
  uint32_t mask = (Channel & 0x0000000FU) << 1;
  return ((READ_BIT(TIMx->DMAINTENR, mask) == mask) ? 1UL : 0UL);
}

/** @brief  Enable the commutation interrupt. */
__STATIC_INLINE void LL_TIM_EnableIT_COM(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_COMIE);
}

/** @brief  Disable the commutation interrupt. */
__STATIC_INLINE void LL_TIM_DisableIT_COM(TIM_TypeDef *TIMx)
{
  CLEAR_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_COMIE);
}

/** @brief  Check whether the commutation interrupt is enabled. */
__STATIC_INLINE uint32_t LL_TIM_IsEnabledIT_COM(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_COMIE) == TIM_DMAINTENR_COMIE) ? 1UL : 0UL);
}

/** @brief  Enable the trigger interrupt. */
__STATIC_INLINE void LL_TIM_EnableIT_TRIG(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_TIE);
}

/** @brief  Disable the trigger interrupt. */
__STATIC_INLINE void LL_TIM_DisableIT_TRIG(TIM_TypeDef *TIMx)
{
  CLEAR_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_TIE);
}

/** @brief  Check whether the trigger interrupt is enabled. */
__STATIC_INLINE uint32_t LL_TIM_IsEnabledIT_TRIG(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_TIE) == TIM_DMAINTENR_TIE) ? 1UL : 0UL);
}

/** @brief  Enable the break interrupt. */
__STATIC_INLINE void LL_TIM_EnableIT_BRK(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_BIE);
}

/** @brief  Disable the break interrupt. */
__STATIC_INLINE void LL_TIM_DisableIT_BRK(TIM_TypeDef *TIMx)
{
  CLEAR_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_BIE);
}

/** @brief  Check whether the break interrupt is enabled. */
__STATIC_INLINE uint32_t LL_TIM_IsEnabledIT_BRK(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_BIE) == TIM_DMAINTENR_BIE) ? 1UL : 0UL);
}

/**
  * @}
  */

/** @defgroup TIM_LL_EF_FLAG_Management_All FLAG management for every source
  * @{
  */

/** @brief  Check whether the capture/compare flag of one channel is set.
  * @param  Channel LL_TIM_CHANNEL_CH1 / CH2 / CH3 / CH4 */
__STATIC_INLINE uint32_t LL_TIM_IsActiveFlag_CC(TIM_TypeDef *TIMx, uint32_t Channel)
{
  uint32_t mask = (Channel & 0x0000000FU) << 1;
  return ((READ_BIT(TIMx->INTFR, mask) == mask) ? 1UL : 0UL);
}

/** @brief  Clear the capture/compare flag of one channel (the flags are cleared by writing 0). */
__STATIC_INLINE void LL_TIM_ClearFlag_CC(TIM_TypeDef *TIMx, uint32_t Channel)
{
  WRITE_REG(TIMx->INTFR, ~((Channel & 0x0000000FU) << 1));
}

/** @brief  Check whether the commutation flag is set. */
__STATIC_INLINE uint32_t LL_TIM_IsActiveFlag_COM(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->INTFR, TIM_INTFR_COMIF) == TIM_INTFR_COMIF) ? 1UL : 0UL);
}

/** @brief  Clear the commutation flag. */
__STATIC_INLINE void LL_TIM_ClearFlag_COM(TIM_TypeDef *TIMx)
{
  WRITE_REG(TIMx->INTFR, ~TIM_INTFR_COMIF);
}

/** @brief  Check whether the trigger flag is set. */
__STATIC_INLINE uint32_t LL_TIM_IsActiveFlag_TRIG(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->INTFR, TIM_INTFR_TIF) == TIM_INTFR_TIF) ? 1UL : 0UL);
}

/** @brief  Clear the trigger flag. */
__STATIC_INLINE void LL_TIM_ClearFlag_TRIG(TIM_TypeDef *TIMx)
{
  WRITE_REG(TIMx->INTFR, ~TIM_INTFR_TIF);
}

/** @brief  Check whether the break flag is set. */
__STATIC_INLINE uint32_t LL_TIM_IsActiveFlag_BRK(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->INTFR, TIM_INTFR_BIF) == TIM_INTFR_BIF) ? 1UL : 0UL);
}

/** @brief  Clear the break flag. */
__STATIC_INLINE void LL_TIM_ClearFlag_BRK(TIM_TypeDef *TIMx)
{
  WRITE_REG(TIMx->INTFR, ~TIM_INTFR_BIF);
}

/**
  * @}
  */

/** @defgroup TIM_LL_EF_CC_State Capture/compare channel state
  * @{
  */

/** @brief  Check whether all the selected capture/compare channels are enabled.
  * @param  Channels combination of LL_TIM_CHANNEL_CH1 / CH2 / CH3 / CH4 / CH1N / CH2N / CH3N */
__STATIC_INLINE uint32_t LL_TIM_CC_IsEnabledChannel(TIM_TypeDef *TIMx, uint32_t Channels)
{
  uint32_t mask = TIM_CCER_CHANNEL_MASK(Channels);

  return ((READ_BIT(TIMx->CCER, mask) == mask) ? 1UL : 0UL);
}

/**
  * @}
  */

/** @defgroup TIM_LL_EF_OC_Configuration Output compare configuration
  * @{
  */

/** @brief  Get the output compare mode of one channel.
  * @param  Channel LL_TIM_CHANNEL_CH1 / CH2 / CH3 / CH4 */
__STATIC_INLINE uint32_t LL_TIM_OC_GetMode(TIM_TypeDef *TIMx, uint32_t Channel)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    return (READ_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_OC1M));
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    return (READ_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_OC2M) >> 8U);
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    return (READ_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_OC3M));
  }
  else
  {
    return (READ_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_OC4M) >> 8U);
  }
}

/** @brief  Check whether the output compare preload of one channel is enabled. */
__STATIC_INLINE uint32_t LL_TIM_OC_IsEnabledPreload(TIM_TypeDef *TIMx, uint32_t Channel)
{
  uint32_t tmpreg;
  uint32_t mask;

  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    mask = TIM_CHCTLR1_OC1PE;
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    mask = TIM_CHCTLR1_OC2PE;
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    mask = TIM_CHCTLR2_OC3PE;
  }
  else
  {
    mask = TIM_CHCTLR2_OC4PE;
  }

  tmpreg = ((Channel == LL_TIM_CHANNEL_CH1) || (Channel == LL_TIM_CHANNEL_CH2)) ? READ_REG(TIMx->CHCTLR1) : READ_REG(TIMx->CHCTLR2);

  return ((READ_BIT(tmpreg, mask) == mask) ? 1UL : 0UL);
}

/** @brief  Enable the fast mode of one output compare channel (OCxFE). */
__STATIC_INLINE void LL_TIM_OC_EnableFast(TIM_TypeDef *TIMx, uint32_t Channel)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    SET_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_OC1FE);
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    SET_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_OC2FE);
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    SET_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_OC3FE);
  }
  else
  {
    SET_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_OC4FE);
  }
}

/** @brief  Disable the fast mode of one output compare channel (OCxFE). */
__STATIC_INLINE void LL_TIM_OC_DisableFast(TIM_TypeDef *TIMx, uint32_t Channel)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    CLEAR_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_OC1FE);
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    CLEAR_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_OC2FE);
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    CLEAR_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_OC3FE);
  }
  else
  {
    CLEAR_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_OC4FE);
  }
}

/** @brief  Check whether the fast mode of one output compare channel is enabled. */
__STATIC_INLINE uint32_t LL_TIM_OC_IsEnabledFast(TIM_TypeDef *TIMx, uint32_t Channel)
{
  uint32_t tmpreg;
  uint32_t mask;

  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    mask = TIM_CHCTLR1_OC1FE;
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    mask = TIM_CHCTLR1_OC2FE;
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    mask = TIM_CHCTLR2_OC3FE;
  }
  else
  {
    mask = TIM_CHCTLR2_OC4FE;
  }

  tmpreg = ((Channel == LL_TIM_CHANNEL_CH1) || (Channel == LL_TIM_CHANNEL_CH2)) ? READ_REG(TIMx->CHCTLR1) : READ_REG(TIMx->CHCTLR2);

  return ((READ_BIT(tmpreg, mask) == mask) ? 1UL : 0UL);
}

/** @brief  Enable the clear mode of one output compare channel (OCxCE). */
__STATIC_INLINE void LL_TIM_OC_EnableClear(TIM_TypeDef *TIMx, uint32_t Channel)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    SET_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_OC1CE);
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    SET_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_OC2CE);
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    SET_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_OC3CE);
  }
  else
  {
    SET_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_OC4CE);
  }
}

/** @brief  Disable the clear mode of one output compare channel (OCxCE). */
__STATIC_INLINE void LL_TIM_OC_DisableClear(TIM_TypeDef *TIMx, uint32_t Channel)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    CLEAR_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_OC1CE);
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    CLEAR_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_OC2CE);
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    CLEAR_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_OC3CE);
  }
  else
  {
    CLEAR_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_OC4CE);
  }
}

/** @brief  Check whether the clear mode of one output compare channel is enabled. */
__STATIC_INLINE uint32_t LL_TIM_OC_IsEnabledClear(TIM_TypeDef *TIMx, uint32_t Channel)
{
  uint32_t tmpreg;
  uint32_t mask;

  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    mask = TIM_CHCTLR1_OC1CE;
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    mask = TIM_CHCTLR1_OC2CE;
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    mask = TIM_CHCTLR2_OC3CE;
  }
  else
  {
    mask = TIM_CHCTLR2_OC4CE;
  }

  tmpreg = ((Channel == LL_TIM_CHANNEL_CH1) || (Channel == LL_TIM_CHANNEL_CH2)) ? READ_REG(TIMx->CHCTLR1) : READ_REG(TIMx->CHCTLR2);

  return ((READ_BIT(tmpreg, mask) == mask) ? 1UL : 0UL);
}

/** @brief  Set the polarity of one output compare channel.
  * @param  OCPolarity LL_TIM_OCPOLARITY_HIGH / LL_TIM_OCPOLARITY_LOW */
__STATIC_INLINE void LL_TIM_OC_SetPolarity(TIM_TypeDef *TIMx, uint32_t Channel, uint32_t OCPolarity)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    MODIFY_REG(TIMx->CCER, TIM_CCER_CC1P_Msk, OCPolarity);
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    MODIFY_REG(TIMx->CCER, TIM_CCER_CC2P_Msk, (OCPolarity << 4U));
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    MODIFY_REG(TIMx->CCER, TIM_CCER_CC3P_Msk, (OCPolarity << 8U));
  }
  else
  {
    MODIFY_REG(TIMx->CCER, TIM_CCER_CC4P_Msk, (OCPolarity << 12U));
  }
}

/** @brief  Get the polarity of one output compare channel. */
__STATIC_INLINE uint32_t LL_TIM_OC_GetPolarity(TIM_TypeDef *TIMx, uint32_t Channel)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    return (READ_BIT(TIMx->CCER, TIM_CCER_CC1P_Msk));
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    return (READ_BIT(TIMx->CCER, TIM_CCER_CC2P_Msk) >> 4U);
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    return (READ_BIT(TIMx->CCER, TIM_CCER_CC3P_Msk) >> 8U);
  }
  else
  {
    return (READ_BIT(TIMx->CCER, TIM_CCER_CC4P_Msk) >> 12U);
  }
}

/** @brief  Set the idle state of one output compare channel (advanced timers).
  * @param  IdleState LL_TIM_OCIDLESTATE_LOW / LL_TIM_OCIDLESTATE_HIGH */
__STATIC_INLINE void LL_TIM_OC_SetIdleState(TIM_TypeDef *TIMx, uint32_t Channel, uint32_t IdleState)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    MODIFY_REG(TIMx->CTLR2, TIM_CTLR2_OIS1_Msk, IdleState);
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    MODIFY_REG(TIMx->CTLR2, TIM_CTLR2_OIS2_Msk, (IdleState << 2U));
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    MODIFY_REG(TIMx->CTLR2, TIM_CTLR2_OIS3_Msk, (IdleState << 4U));
  }
  else
  {
    MODIFY_REG(TIMx->CTLR2, TIM_CTLR2_OIS4_Msk, (IdleState << 6U));
  }
}

/** @brief  Get the idle state of one output compare channel (advanced timers). */
__STATIC_INLINE uint32_t LL_TIM_OC_GetIdleState(TIM_TypeDef *TIMx, uint32_t Channel)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    return (READ_BIT(TIMx->CTLR2, TIM_CTLR2_OIS1_Msk));
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    return (READ_BIT(TIMx->CTLR2, TIM_CTLR2_OIS2_Msk) >> 2U);
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    return (READ_BIT(TIMx->CTLR2, TIM_CTLR2_OIS3_Msk) >> 4U);
  }
  else
  {
    return (READ_BIT(TIMx->CTLR2, TIM_CTLR2_OIS4_Msk) >> 6U);
  }
}

/**
  * @}
  */

/** @defgroup TIM_LL_EF_IC_Configuration Input capture configuration
  * @{
  */

/** @brief  Set the polarity of one input capture channel.
  * @param  ICPolarity LL_TIM_IC_POLARITY_RISING / FALLING / BOTHEDGE */
__STATIC_INLINE void LL_TIM_IC_SetPolarity(TIM_TypeDef *TIMx, uint32_t Channel, uint32_t ICPolarity)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    MODIFY_REG(TIMx->CCER, (TIM_CCER_CC1P_Msk | TIM_CCER_CC1NP_Msk), ICPolarity);
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    MODIFY_REG(TIMx->CCER, (TIM_CCER_CC2P_Msk | TIM_CCER_CC2NP_Msk), (ICPolarity << 4U));
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    MODIFY_REG(TIMx->CCER, (TIM_CCER_CC3P_Msk | TIM_CCER_CC3NP_Msk), (ICPolarity << 8U));
  }
  else
  {
    MODIFY_REG(TIMx->CCER, TIM_CCER_CC4P_Msk, (ICPolarity << 12U));
  }
}

/** @brief  Get the polarity of one input capture channel. */
__STATIC_INLINE uint32_t LL_TIM_IC_GetPolarity(TIM_TypeDef *TIMx, uint32_t Channel)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    return (READ_BIT(TIMx->CCER, (TIM_CCER_CC1P_Msk | TIM_CCER_CC1NP_Msk)));
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    return (READ_BIT(TIMx->CCER, (TIM_CCER_CC2P_Msk | TIM_CCER_CC2NP_Msk)) >> 4U);
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    return (READ_BIT(TIMx->CCER, (TIM_CCER_CC3P_Msk | TIM_CCER_CC3NP_Msk)) >> 8U);
  }
  else
  {
    return (READ_BIT(TIMx->CCER, TIM_CCER_CC4P_Msk) >> 12U);
  }
}

/** @brief  Select the active input of one input capture channel.
  * @param  ICActiveInput LL_TIM_ACTIVEINPUT_DIRECTTI / INDIRECTTI / TRC */
__STATIC_INLINE void LL_TIM_IC_SetActiveInput(TIM_TypeDef *TIMx, uint32_t Channel, uint32_t ICActiveInput)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    MODIFY_REG(TIMx->CHCTLR1, TIM_CHCTLR1_CC1S, (ICActiveInput >> 16U));
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    MODIFY_REG(TIMx->CHCTLR1, TIM_CHCTLR1_CC2S, (ICActiveInput >> 8U));
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    MODIFY_REG(TIMx->CHCTLR2, TIM_CHCTLR2_CC3S, (ICActiveInput >> 16U));
  }
  else
  {
    MODIFY_REG(TIMx->CHCTLR2, TIM_CHCTLR2_CC4S, (ICActiveInput >> 8U));
  }
}

/** @brief  Get the active input of one input capture channel. */
__STATIC_INLINE uint32_t LL_TIM_IC_GetActiveInput(TIM_TypeDef *TIMx, uint32_t Channel)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    return (READ_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_CC1S) << 16U);
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    return (READ_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_CC2S) << 8U);
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    return (READ_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_CC3S) << 16U);
  }
  else
  {
    return (READ_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_CC4S) << 8U);
  }
}

/** @brief  Set the capture prescaler of one input capture channel.
  * @param  ICPrescaler LL_TIM_ICPSC_DIV1 / DIV2 / DIV4 / DIV8 */
__STATIC_INLINE void LL_TIM_IC_SetPrescaler(TIM_TypeDef *TIMx, uint32_t Channel, uint32_t ICPrescaler)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    MODIFY_REG(TIMx->CHCTLR1, TIM_CHCTLR1_IC1PSC, (ICPrescaler >> 16U));
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    MODIFY_REG(TIMx->CHCTLR1, TIM_CHCTLR1_IC2PSC, (ICPrescaler >> 8U));
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    MODIFY_REG(TIMx->CHCTLR2, TIM_CHCTLR2_IC3PSC, (ICPrescaler >> 16U));
  }
  else
  {
    MODIFY_REG(TIMx->CHCTLR2, TIM_CHCTLR2_IC4PSC, (ICPrescaler >> 8U));
  }
}

/** @brief  Get the capture prescaler of one input capture channel. */
__STATIC_INLINE uint32_t LL_TIM_IC_GetPrescaler(TIM_TypeDef *TIMx, uint32_t Channel)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    return (READ_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_IC1PSC) << 16U);
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    return (READ_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_IC2PSC) << 8U);
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    return (READ_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_IC3PSC) << 16U);
  }
  else
  {
    return (READ_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_IC4PSC) << 8U);
  }
}

/** @brief  Set the input filter of one input capture channel.
  * @param  ICFilter LL_TIM_IC_FILTER_FDIV1 .. LL_TIM_IC_FILTER_FDIV32_N8 */
__STATIC_INLINE void LL_TIM_IC_SetFilter(TIM_TypeDef *TIMx, uint32_t Channel, uint32_t ICFilter)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    MODIFY_REG(TIMx->CHCTLR1, TIM_CHCTLR1_IC1F, (ICFilter >> 16U));
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    MODIFY_REG(TIMx->CHCTLR1, TIM_CHCTLR1_IC2F, (ICFilter >> 8U));
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    MODIFY_REG(TIMx->CHCTLR2, TIM_CHCTLR2_IC3F, (ICFilter >> 16U));
  }
  else
  {
    MODIFY_REG(TIMx->CHCTLR2, TIM_CHCTLR2_IC4F, (ICFilter >> 8U));
  }
}

/** @brief  Get the input filter of one input capture channel. */
__STATIC_INLINE uint32_t LL_TIM_IC_GetFilter(TIM_TypeDef *TIMx, uint32_t Channel)
{
  if (Channel == LL_TIM_CHANNEL_CH1)
  {
    return (READ_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_IC1F) << 16U);
  }
  else if (Channel == LL_TIM_CHANNEL_CH2)
  {
    return (READ_BIT(TIMx->CHCTLR1, TIM_CHCTLR1_IC2F) << 8U);
  }
  else if (Channel == LL_TIM_CHANNEL_CH3)
  {
    return (READ_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_IC3F) << 16U);
  }
  else
  {
    return (READ_BIT(TIMx->CHCTLR2, TIM_CHCTLR2_IC4F) << 8U);
  }
}

/** @brief  Get the capture value of channel 1. */
__STATIC_INLINE uint32_t LL_TIM_IC_GetCaptureCH1(TIM_TypeDef *TIMx)
{
  return (READ_REG(TIMx->CHCVR1));
}

/** @brief  Get the capture value of channel 2. */
__STATIC_INLINE uint32_t LL_TIM_IC_GetCaptureCH2(TIM_TypeDef *TIMx)
{
  return (READ_REG(TIMx->CHCVR2));
}

/** @brief  Get the capture value of channel 3. */
__STATIC_INLINE uint32_t LL_TIM_IC_GetCaptureCH3(TIM_TypeDef *TIMx)
{
  return (READ_REG(TIMx->CHCVR3));
}

/** @brief  Get the capture value of channel 4. */
__STATIC_INLINE uint32_t LL_TIM_IC_GetCaptureCH4(TIM_TypeDef *TIMx)
{
  return (READ_REG(TIMx->CHCVR4));
}

/**
  * @}
  */

/** @defgroup TIM_LL_EC_ETR_POLARITY External trigger polarity
  * @{
  */
#define LL_TIM_ETR_POLARITY_NONINVERTED       0x00000000U            /*!< ETR is active high */
#define LL_TIM_ETR_POLARITY_INVERTED          TIM_SMCFGR_ETP_Msk     /*!< ETR is active low */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_ETR_PRESCALER External trigger prescaler
  * @{
  */
#define LL_TIM_ETR_PRESCALER_DIV1             0x00000000U            /*!< ETR prescaler OFF */
#define LL_TIM_ETR_PRESCALER_DIV2             (0x01UL << TIM_SMCFGR_ETPS_Pos) /*!< ETR / 2 */
#define LL_TIM_ETR_PRESCALER_DIV4             (0x02UL << TIM_SMCFGR_ETPS_Pos) /*!< ETR / 4 */
#define LL_TIM_ETR_PRESCALER_DIV8             TIM_SMCFGR_ETPS_Msk            /*!< ETR / 8 */
/**
  * @}
  */

/** @defgroup TIM_LL_EC_ETR_FILTER External trigger filter
  * @{
  */
#define LL_TIM_ETR_FILTER_FDIV1               0x00000000U   /*!< No filter, fSAMPLING = fDTS */
#define LL_TIM_ETR_FILTER_FDIV1_N2            0x00000100U   /*!< fSAMPLING = fDTS, N = 2 */
#define LL_TIM_ETR_FILTER_FDIV1_N4            0x00000200U   /*!< fSAMPLING = fDTS, N = 4 */
#define LL_TIM_ETR_FILTER_FDIV1_N8            0x00000300U   /*!< fSAMPLING = fDTS, N = 8 */
#define LL_TIM_ETR_FILTER_FDIV2_N6            0x00000400U   /*!< fSAMPLING = fDTS/2, N = 6 */
#define LL_TIM_ETR_FILTER_FDIV2_N8            0x00000500U   /*!< fSAMPLING = fDTS/2, N = 8 */
#define LL_TIM_ETR_FILTER_FDIV4_N6            0x00000600U   /*!< fSAMPLING = fDTS/4, N = 6 */
#define LL_TIM_ETR_FILTER_FDIV4_N8            0x00000700U   /*!< fSAMPLING = fDTS/4, N = 8 */
#define LL_TIM_ETR_FILTER_FDIV8_N6            0x00000800U   /*!< fSAMPLING = fDTS/8, N = 6 */
#define LL_TIM_ETR_FILTER_FDIV8_N8            0x00000900U   /*!< fSAMPLING = fDTS/8, N = 8 */
#define LL_TIM_ETR_FILTER_FDIV16_N5           0x00000A00U   /*!< fSAMPLING = fDTS/16, N = 5 */
#define LL_TIM_ETR_FILTER_FDIV16_N6           0x00000B00U   /*!< fSAMPLING = fDTS/16, N = 6 */
#define LL_TIM_ETR_FILTER_FDIV16_N8           0x00000C00U   /*!< fSAMPLING = fDTS/16, N = 8 */
#define LL_TIM_ETR_FILTER_FDIV32_N5           0x00000D00U   /*!< fSAMPLING = fDTS/32, N = 5 */
#define LL_TIM_ETR_FILTER_FDIV32_N6           0x00000E00U   /*!< fSAMPLING = fDTS/32, N = 6 */
#define LL_TIM_ETR_FILTER_FDIV32_N8           0x00000F00U   /*!< fSAMPLING = fDTS/32, N = 8 */
/**
  * @}
  */

/** @defgroup TIM_LL_EF_Encoder_And_Hall Encoder interface and Hall sensor
  * @{
  */

/** @brief  Set the encoder mode of the slave mode controller (SMS field).
  * @param  EncoderMode LL_TIM_ENCODERMODE_X2_TI1 / X2_TI2 / X4_TI12 */
__STATIC_INLINE void LL_TIM_SetEncoderMode(TIM_TypeDef *TIMx, uint32_t EncoderMode)
{
  MODIFY_REG(TIMx->SMCFGR, TIM_SMCFGR_SMS_Msk, EncoderMode);
}

/** @brief  Get the encoder mode of the slave mode controller (SMS field). */
__STATIC_INLINE uint32_t LL_TIM_GetEncoderMode(TIM_TypeDef *TIMx)
{
  return (READ_BIT(TIMx->SMCFGR, TIM_SMCFGR_SMS_Msk));
}

/** @brief  Enable the Hall sensor interface (CH1, CH2 and CH3 are XORed to TI1). */
__STATIC_INLINE void LL_TIM_EnableHallSensor(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->CTLR2, TIM_CTLR2_TI1S_Msk);
}

/** @brief  Disable the Hall sensor interface. */
__STATIC_INLINE void LL_TIM_DisableHallSensor(TIM_TypeDef *TIMx)
{
  CLEAR_BIT(TIMx->CTLR2, TIM_CTLR2_TI1S_Msk);
}

/** @brief  Check whether the Hall sensor interface is enabled. */
__STATIC_INLINE uint32_t LL_TIM_IsEnabledHallSensor(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->CTLR2, TIM_CTLR2_TI1S_Msk) == TIM_CTLR2_TI1S_Msk) ? 1UL : 0UL);
}

/** @brief  Trigger a commutation event (generates an update event). */
__STATIC_INLINE void LL_TIM_SetCommutationEvent(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->SWEVGR, TIM_SWEVGR_UG);
}

/**
  * @}
  */

/** @defgroup TIM_LL_EF_Trigger_Slave_Clock Trigger, slave mode, clock and ETR
  * @{
  */

/** @brief  Select the trigger input (TS field).
  * @param  TriggerInput LL_TIM_TS_ITR0 .. LL_TIM_TS_ETRF */
__STATIC_INLINE void LL_TIM_SetTriggerInput(TIM_TypeDef *TIMx, uint32_t TriggerInput)
{
  MODIFY_REG(TIMx->SMCFGR, TIM_SMCFGR_TS_Msk, TriggerInput);
}

/** @brief  Get the selected trigger input (TS field). */
__STATIC_INLINE uint32_t LL_TIM_GetTriggerInput(TIM_TypeDef *TIMx)
{
  return (READ_BIT(TIMx->SMCFGR, TIM_SMCFGR_TS_Msk));
}

/** @brief  Set the slave mode (SMS field).
  * @param  SlaveMode LL_TIM_SLAVEMODE_DISABLE / RESET / GATED / TRIGGER / COMBINED_RESETTRIGGER */
__STATIC_INLINE void LL_TIM_SetSlaveMode(TIM_TypeDef *TIMx, uint32_t SlaveMode)
{
  MODIFY_REG(TIMx->SMCFGR, TIM_SMCFGR_SMS_Msk, SlaveMode);
}

/** @brief  Get the slave mode (SMS field). */
__STATIC_INLINE uint32_t LL_TIM_GetSlaveMode(TIM_TypeDef *TIMx)
{
  return (READ_BIT(TIMx->SMCFGR, TIM_SMCFGR_SMS_Msk));
}

/** @brief  Select the clock source (ECE and ETPS fields).
  * @param  ClockSource LL_TIM_CLOCKSOURCE_INTERNAL / ETRMODE1 / ETRMODE2 */
__STATIC_INLINE void LL_TIM_SetClockSource(TIM_TypeDef *TIMx, uint32_t ClockSource)
{
  MODIFY_REG(TIMx->SMCFGR, (TIM_SMCFGR_ECE_Msk | TIM_SMCFGR_ETPS_Msk), ClockSource);
}

/** @brief  Get the selected clock source (ECE and ETPS fields). */
__STATIC_INLINE uint32_t LL_TIM_GetClockSource(TIM_TypeDef *TIMx)
{
  return (READ_BIT(TIMx->SMCFGR, (TIM_SMCFGR_ECE_Msk | TIM_SMCFGR_ETPS_Msk)));
}

/** @brief  Configure the external trigger input (ETP, ETPS and ETF fields).
  * @param  ETRPolarity LL_TIM_ETR_POLARITY_NONINVERTED / INVERTED
  * @param  ETRPrescaler LL_TIM_ETR_PRESCALER_DIV1 / DIV2 / DIV4 / DIV8
  * @param  ETRFilter LL_TIM_ETR_FILTER_FDIV1 .. LL_TIM_ETR_FILTER_FDIV32_N8 */
__STATIC_INLINE void LL_TIM_ConfigETR(TIM_TypeDef *TIMx, uint32_t ETRPolarity, uint32_t ETRPrescaler, uint32_t ETRFilter)
{
  MODIFY_REG(TIMx->SMCFGR, (TIM_SMCFGR_ETP_Msk | TIM_SMCFGR_ETPS_Msk | TIM_SMCFGR_ETF_Msk),
             (ETRPolarity | ETRPrescaler | ETRFilter));
}

/** @brief  Enable the master/slave mode (MSM). */
__STATIC_INLINE void LL_TIM_EnableMasterSlaveMode(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->SMCFGR, TIM_SMCFGR_MSM_Msk);
}

/** @brief  Disable the master/slave mode (MSM). */
__STATIC_INLINE void LL_TIM_DisableMasterSlaveMode(TIM_TypeDef *TIMx)
{
  CLEAR_BIT(TIMx->SMCFGR, TIM_SMCFGR_MSM_Msk);
}

/** @brief  Check whether the master/slave mode is enabled. */
__STATIC_INLINE uint32_t LL_TIM_IsEnabledMasterSlaveMode(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->SMCFGR, TIM_SMCFGR_MSM_Msk) == TIM_SMCFGR_MSM_Msk) ? 1UL : 0UL);
}

/** @brief  Set the trigger output of the master mode (MMS field).
  * @param  TriggerOutput LL_TIM_TRGO_RESET / ENABLE / UPDATE / CC1IF / OC1REF / OC2REF / OC3REF / OC4REF */
__STATIC_INLINE void LL_TIM_SetTriggerOutput(TIM_TypeDef *TIMx, uint32_t TriggerOutput)
{
  MODIFY_REG(TIMx->CTLR2, TIM_CTLR2_MMS_Msk, TriggerOutput);
}

/** @brief  Get the trigger output of the master mode (MMS field). */
__STATIC_INLINE uint32_t LL_TIM_GetTriggerOutput(TIM_TypeDef *TIMx)
{
  return (READ_BIT(TIMx->CTLR2, TIM_CTLR2_MMS_Msk));
}

/**
  * @}
  */

/** @defgroup TIM_LL_EF_UpdateSource Update event source
  * @{
  */

/** @brief  Select the update event source (URS).
  * @param  UpdateSource LL_TIM_UPDATESOURCE_REGULAR / LL_TIM_UPDATESOURCE_COUNTER */
__STATIC_INLINE void LL_TIM_SetUpdateSource(TIM_TypeDef *TIMx, uint32_t UpdateSource)
{
  MODIFY_REG(TIMx->CTLR1, TIM_CTLR1_URS_Msk, UpdateSource);
}

/** @brief  Get the update event source (URS). */
__STATIC_INLINE uint32_t LL_TIM_GetUpdateSource(TIM_TypeDef *TIMx)
{
  return (READ_BIT(TIMx->CTLR1, TIM_CTLR1_URS_Msk));
}

/**
  * @}
  */

/** @defgroup TIM_LL_EF_DMA_Management DMA management
  * @{
  */

/** @brief  Enable the update DMA request (UDE). */
__STATIC_INLINE void LL_TIM_EnableDMAReq_UPDATE(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_UDE_Msk);
}

/** @brief  Disable the update DMA request (UDE). */
__STATIC_INLINE void LL_TIM_DisableDMAReq_UPDATE(TIM_TypeDef *TIMx)
{
  CLEAR_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_UDE_Msk);
}

/** @brief  Check whether the update DMA request is enabled. */
__STATIC_INLINE uint32_t LL_TIM_IsEnabledDMAReq_UPDATE(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_UDE_Msk) == TIM_DMAINTENR_UDE_Msk) ? 1UL : 0UL);
}

/** @brief  Enable the capture/compare 1 DMA request (CC1DE). */
__STATIC_INLINE void LL_TIM_EnableDMAReq_CC1(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_CC1DE_Msk);
}

/** @brief  Disable the capture/compare 1 DMA request (CC1DE). */
__STATIC_INLINE void LL_TIM_DisableDMAReq_CC1(TIM_TypeDef *TIMx)
{
  CLEAR_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_CC1DE_Msk);
}

/** @brief  Check whether the capture/compare 1 DMA request is enabled. */
__STATIC_INLINE uint32_t LL_TIM_IsEnabledDMAReq_CC1(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_CC1DE_Msk) == TIM_DMAINTENR_CC1DE_Msk) ? 1UL : 0UL);
}

/** @brief  Enable the capture/compare 2 DMA request (CC2DE). */
__STATIC_INLINE void LL_TIM_EnableDMAReq_CC2(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_CC2DE_Msk);
}

/** @brief  Disable the capture/compare 2 DMA request (CC2DE). */
__STATIC_INLINE void LL_TIM_DisableDMAReq_CC2(TIM_TypeDef *TIMx)
{
  CLEAR_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_CC2DE_Msk);
}

/** @brief  Check whether the capture/compare 2 DMA request is enabled. */
__STATIC_INLINE uint32_t LL_TIM_IsEnabledDMAReq_CC2(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_CC2DE_Msk) == TIM_DMAINTENR_CC2DE_Msk) ? 1UL : 0UL);
}

/** @brief  Enable the capture/compare 3 DMA request (CC3DE). */
__STATIC_INLINE void LL_TIM_EnableDMAReq_CC3(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_CC3DE_Msk);
}

/** @brief  Disable the capture/compare 3 DMA request (CC3DE). */
__STATIC_INLINE void LL_TIM_DisableDMAReq_CC3(TIM_TypeDef *TIMx)
{
  CLEAR_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_CC3DE_Msk);
}

/** @brief  Check whether the capture/compare 3 DMA request is enabled. */
__STATIC_INLINE uint32_t LL_TIM_IsEnabledDMAReq_CC3(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_CC3DE_Msk) == TIM_DMAINTENR_CC3DE_Msk) ? 1UL : 0UL);
}

/** @brief  Enable the capture/compare 4 DMA request (CC4DE). */
__STATIC_INLINE void LL_TIM_EnableDMAReq_CC4(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_CC4DE_Msk);
}

/** @brief  Disable the capture/compare 4 DMA request (CC4DE). */
__STATIC_INLINE void LL_TIM_DisableDMAReq_CC4(TIM_TypeDef *TIMx)
{
  CLEAR_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_CC4DE_Msk);
}

/** @brief  Check whether the capture/compare 4 DMA request is enabled. */
__STATIC_INLINE uint32_t LL_TIM_IsEnabledDMAReq_CC4(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_CC4DE_Msk) == TIM_DMAINTENR_CC4DE_Msk) ? 1UL : 0UL);
}

/** @brief  Enable the commutation DMA request (COMDE). */
__STATIC_INLINE void LL_TIM_EnableDMAReq_COM(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_COMDE_Msk);
}

/** @brief  Disable the commutation DMA request (COMDE). */
__STATIC_INLINE void LL_TIM_DisableDMAReq_COM(TIM_TypeDef *TIMx)
{
  CLEAR_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_COMDE_Msk);
}

/** @brief  Check whether the commutation DMA request is enabled. */
__STATIC_INLINE uint32_t LL_TIM_IsEnabledDMAReq_COM(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_COMDE_Msk) == TIM_DMAINTENR_COMDE_Msk) ? 1UL : 0UL);
}

/** @brief  Enable the trigger DMA request (TDE). */
__STATIC_INLINE void LL_TIM_EnableDMAReq_TRIG(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_TDE_Msk);
}

/** @brief  Disable the trigger DMA request (TDE). */
__STATIC_INLINE void LL_TIM_DisableDMAReq_TRIG(TIM_TypeDef *TIMx)
{
  CLEAR_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_TDE_Msk);
}

/** @brief  Check whether the trigger DMA request is enabled. */
__STATIC_INLINE uint32_t LL_TIM_IsEnabledDMAReq_TRIG(TIM_TypeDef *TIMx)
{
  return ((READ_BIT(TIMx->DMAINTENR, TIM_DMAINTENR_TDE_Msk) == TIM_DMAINTENR_TDE_Msk) ? 1UL : 0UL);
}

/**
  * @}
  */

/** @defgroup TIM_LL_EF_Event_Management_All Event management for every source
  * @{
  */

/** @brief  Generate a capture/compare event on channel 1 (CC1G). */
__STATIC_INLINE void LL_TIM_GenerateEvent_CC1(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->SWEVGR, TIM_SWEVGR_CC1G_Msk);
}

/** @brief  Generate a capture/compare event on channel 2 (CC2G). */
__STATIC_INLINE void LL_TIM_GenerateEvent_CC2(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->SWEVGR, TIM_SWEVGR_CC2G_Msk);
}

/** @brief  Generate a capture/compare event on channel 3 (CC3G). */
__STATIC_INLINE void LL_TIM_GenerateEvent_CC3(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->SWEVGR, TIM_SWEVGR_CC3G_Msk);
}

/** @brief  Generate a capture/compare event on channel 4 (CC4G). */
__STATIC_INLINE void LL_TIM_GenerateEvent_CC4(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->SWEVGR, TIM_SWEVGR_CC4G_Msk);
}

/** @brief  Generate a commutation event (COMG). */
__STATIC_INLINE void LL_TIM_GenerateEvent_COM(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->SWEVGR, TIM_SWEVGR_COMG_Msk);
}

/** @brief  Generate a trigger event (TG). */
__STATIC_INLINE void LL_TIM_GenerateEvent_TRIG(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->SWEVGR, TIM_SWEVGR_TG_Msk);
}

/** @brief  Generate a break event (BG). */
__STATIC_INLINE void LL_TIM_GenerateEvent_BRK(TIM_TypeDef *TIMx)
{
  SET_BIT(TIMx->SWEVGR, TIM_SWEVGR_BG_Msk);
}

/**
  * @}
  */

/** @defgroup TIM_LL_EF_Init Initialization and de-initialization functions
  * @{
  */

/** @brief  Initialize the time base unit according to the specified parameters.
  * @retval An ErrorStatus enumeration value (READY, the CH32 success value) */
ErrorStatus LL_TIM_Init(TIM_TypeDef *TIMx, LL_TIM_InitTypeDef *TIM_InitStruct);

/** @brief  De-initialize the timer registers.
  * @retval An ErrorStatus enumeration value (READY, the CH32 success value) */
ErrorStatus LL_TIM_DeInit(TIM_TypeDef *TIMx);

/** @brief  Set each field of a @ref LL_TIM_InitTypeDef structure to its default value. */
void LL_TIM_StructInit(LL_TIM_InitTypeDef *TIM_InitStruct);

/** @brief  Configure one output channel (mode, compare value, polarity, state and, for
  *         the advanced timers, the complementary output and the idle states).
  * @param  Channel LL_TIM_CHANNEL_CH1 / CH2 / CH3 / CH4
  * @retval An ErrorStatus enumeration value (SUCCESS or ERROR) */
ErrorStatus LL_TIM_OC_Init(TIM_TypeDef *TIMx, uint32_t Channel, LL_TIM_OC_InitTypeDef *TIM_OC_InitStruct);

/** @brief  Set each field of a @ref LL_TIM_OC_InitTypeDef structure to its default value. */
void LL_TIM_OC_StructInit(LL_TIM_OC_InitTypeDef *TIM_OC_InitStruct);

/** @brief  Configure one input channel (polarity, active input, prescaler and filter).
  * @param  Channel LL_TIM_CHANNEL_CH1 / CH2 / CH3 / CH4
  * @retval An ErrorStatus enumeration value (SUCCESS or ERROR) */
ErrorStatus LL_TIM_IC_Init(TIM_TypeDef *TIMx, uint32_t Channel, LL_TIM_IC_InitTypeDef *TIM_IC_InitStruct);

/** @brief  Set each field of a @ref LL_TIM_IC_InitTypeDef structure to its default value. */
void LL_TIM_IC_StructInit(LL_TIM_IC_InitTypeDef *TIM_IC_InitStruct);

/** @brief  Configure the encoder interface (TI1 and TI2 inputs, encoder mode).
  * @retval An ErrorStatus enumeration value (SUCCESS or ERROR) */
ErrorStatus LL_TIM_ENCODER_Init(TIM_TypeDef *TIMx, LL_TIM_ENCODER_InitTypeDef *TIM_EncoderInitStruct);

/** @brief  Set each field of a @ref LL_TIM_ENCODER_InitTypeDef structure to its default value. */
void LL_TIM_ENCODER_StructInit(LL_TIM_ENCODER_InitTypeDef *TIM_EncoderInitStruct);

/** @brief  Configure the Hall sensor interface (XOR of CH1/CH2/CH3 on TI1, slave mode
  *         reset on TI1F_ED, channel 2 in PWM mode 2 for the commutation delay).
  * @retval An ErrorStatus enumeration value (SUCCESS or ERROR) */
ErrorStatus LL_TIM_HALLSENSOR_Init(TIM_TypeDef *TIMx, LL_TIM_HALLSENSOR_InitTypeDef *TIM_HallSensorInitStruct);

/** @brief  Set each field of a @ref LL_TIM_HALLSENSOR_InitTypeDef structure to its default value. */
void LL_TIM_HALLSENSOR_StructInit(LL_TIM_HALLSENSOR_InitTypeDef *TIM_HallSensorInitStruct);

/** @brief  Configure the break and the dead time feature (TIM1 and TIM8 only).
  * @retval An ErrorStatus enumeration value (SUCCESS or ERROR) */
ErrorStatus LL_TIM_BDTR_Init(TIM_TypeDef *TIMx, LL_TIM_BDTR_InitTypeDef *TIM_BDTRInitStruct);

/** @brief  Set each field of a @ref LL_TIM_BDTR_InitTypeDef structure to its default value. */
void LL_TIM_BDTR_StructInit(LL_TIM_BDTR_InitTypeDef *TIM_BDTRInitStruct);

/**
  * @}
  */

#endif /* TIM1 || TIM2 || TIM3 || TIM4 || TIM5 || TIM6 || TIM7 || TIM8 */

#endif /* TIM1 || TIM2 || TIM3 || TIM4 || TIM5 || TIM6 || TIM7 || TIM8 || TIM9 || TIM10 || TIM11 || TIM12 || TIM13 || TIM14 */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __CH32V407_LL_TIM_H */
