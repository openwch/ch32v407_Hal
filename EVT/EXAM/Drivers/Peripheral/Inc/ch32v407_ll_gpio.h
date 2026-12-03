/**
  ******************************************************************************
  * @file    ch32v407_ll_gpio.h
  * @author  MCU Application Team
  * @brief   Header file of GPIO LL module.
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
#ifndef __CH32V407_LL_GPIO_H
#define __CH32V407_LL_GPIO_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "ch32v407xx.h"

/** @addtogroup CH32V407_LL_Driver
  * @{
  */

#if defined (GPIOA) || defined (GPIOB) || defined (GPIOC) || defined (GPIOD) || defined (GPIOE) || defined (GPIOF) || defined (GPIOG) || defined (GPIOH) || defined (GPIOI) || defined (GPIOJ) || defined (GPIOK)

/* The CH32V407 provides 5 GPIO ports only: GPIOA, GPIOB, GPIOC, GPIOD and
   GPIOE (GPIOF..GPIOK do not exist), which is why this branch is guarded by
   GPIOA..GPIOE. */

#if defined (GPIOA) || defined (GPIOB) || defined (GPIOC) || defined (GPIOD) || defined (GPIOE)
/* ========================================================================== */
/*                     CH32V407 LL GPIO implementation                        */
/* ========================================================================== */
/* Every CH32V407 pin is configured by one nibble of CFGLR (pins 0..7) or
   CFGHR (pins 8..15):
     bits [1:0] MODE: 00 = input, 01 = output 10 MHz,
                      10 = output 2 MHz, 11 = output 50 MHz
     bits [3:2] CNF : input     -> 00 analog, 01 floating, 10 pull-up/pull-down
                      output    -> 00 push-pull, 01 open-drain
                      alternate -> 10 push-pull, 11 open-drain
   When the pull-up/pull-down CNF is selected, the OUTDR bit gives the
   direction (1 = pull-up, 0 = pull-down). */

/* Private macros ------------------------------------------------------------*/
#if !defined(__STATIC_INLINE)
#define __STATIC_INLINE                       static inline
#endif /* __STATIC_INLINE */

/* Exported types ------------------------------------------------------------*/
/** @defgroup GPIO_LL_ES_INIT GPIO Exported Init structures
  * @{
  */

/**
  * @brief  LL GPIO Init Structure definition
  */
typedef struct
{
  uint32_t Pin;         /*!< Specifies the GPIO pins to be configured.
                             This parameter can be any value of @ref GPIO_LL_EC_PIN */
  uint32_t Mode;        /*!< Specifies the operating mode for the selected pins.
                             This parameter can be a value of @ref GPIO_LL_EC_MODE */
  uint32_t Speed;       /*!< Specifies the speed for the selected pins.
                             This parameter can be a value of @ref GPIO_LL_EC_SPEED */
  uint32_t Pull;        /*!< Specifies the pull-up or pull-down activation for the selected pins.
                             This parameter can be a value of @ref GPIO_LL_EC_PULL */
} LL_GPIO_InitTypeDef;

/**
  * @}
  */

/* Exported constants --------------------------------------------------------*/
/** @defgroup GPIO_LL_EC_PIN PIN
  * @{
  */
#define LL_GPIO_PIN_0                        GPIO_INDR_IDR0_Msk      /*!< Select pin 0 */
#define LL_GPIO_PIN_1                        GPIO_INDR_IDR1_Msk      /*!< Select pin 1 */
#define LL_GPIO_PIN_2                        GPIO_INDR_IDR2_Msk      /*!< Select pin 2 */
#define LL_GPIO_PIN_3                        GPIO_INDR_IDR3_Msk      /*!< Select pin 3 */
#define LL_GPIO_PIN_4                        GPIO_INDR_IDR4_Msk      /*!< Select pin 4 */
#define LL_GPIO_PIN_5                        GPIO_INDR_IDR5_Msk      /*!< Select pin 5 */
#define LL_GPIO_PIN_6                        GPIO_INDR_IDR6_Msk      /*!< Select pin 6 */
#define LL_GPIO_PIN_7                        GPIO_INDR_IDR7_Msk      /*!< Select pin 7 */
#define LL_GPIO_PIN_8                        GPIO_INDR_IDR8_Msk      /*!< Select pin 8 */
#define LL_GPIO_PIN_9                        GPIO_INDR_IDR9_Msk      /*!< Select pin 9 */
#define LL_GPIO_PIN_10                       GPIO_INDR_IDR10_Msk     /*!< Select pin 10 */
#define LL_GPIO_PIN_11                       GPIO_INDR_IDR11_Msk     /*!< Select pin 11 */
#define LL_GPIO_PIN_12                       GPIO_INDR_IDR12_Msk     /*!< Select pin 12 */
#define LL_GPIO_PIN_13                       GPIO_INDR_IDR13_Msk     /*!< Select pin 13 */
#define LL_GPIO_PIN_14                       GPIO_INDR_IDR14_Msk     /*!< Select pin 14 */
#define LL_GPIO_PIN_15                       GPIO_INDR_IDR15_Msk     /*!< Select pin 15 */
#define LL_GPIO_PIN_ALL                      0x0000FFFFU             /*!< Select all pins */
/**
  * @}
  */

/** @defgroup GPIO_LL_EC_MODE Mode
  * @{
  */
#define LL_GPIO_MODE_INPUT                   0x00000000U  /*!< Input mode, the pull-up/pull-down is given by LL_GPIO_InitTypeDef.Pull */
#define LL_GPIO_MODE_OUTPUT_PP               0x00000001U  /*!< Output push-pull mode */
#define LL_GPIO_MODE_OUTPUT_OD               0x00000002U  /*!< Output open-drain mode */
#define LL_GPIO_MODE_AF_PP                   0x00000003U  /*!< Alternate function push-pull mode */
#define LL_GPIO_MODE_AF_OD                   0x00000004U  /*!< Alternate function open-drain mode */
#define LL_GPIO_MODE_ANALOG                  0x00000005U  /*!< Analog input mode */
/**
  * @}
  */

/** @defgroup GPIO_LL_EC_SPEED Output speed
  * @{
  */
#define LL_GPIO_SPEED_10MHZ                  0x00000001U  /*!< Output 10 MHz (MODE = 01) */
#define LL_GPIO_SPEED_2MHZ                   0x00000002U  /*!< Output 2 MHz (MODE = 10) */
#define LL_GPIO_SPEED_50MHZ                  0x00000003U  /*!< Output 50 MHz (MODE = 11) */
/**
  * @}
  */

/** @defgroup GPIO_LL_EC_PULL Pull-up / pull-down
  * @{
  */
#define LL_GPIO_PULL_NO                      0x00000000U  /*!< Floating input */
#define LL_GPIO_PULL_UP                      0x00000001U  /*!< Pull-up */
#define LL_GPIO_PULL_DOWN                    0x00000002U  /*!< Pull-down */
/**
  * @}
  */

/** @defgroup GPIO_LL_EC_CONFIG Pin configuration nibble (CNF[1:0] | MODE[1:0])
  * @{
  */
#define LL_GPIO_CONFIG_INPUT_ANALOG          0x00000000U  /*!< CNF = 00, MODE = 00 */
#define LL_GPIO_CONFIG_INPUT_FLOAT           0x00000004U  /*!< CNF = 01, MODE = 00 */
#define LL_GPIO_CONFIG_INPUT_PULL            0x00000008U  /*!< CNF = 10, MODE = 00 */
#define LL_GPIO_CONFIG_OUTPUT_PP             0x00000000U  /*!< CNF = 00, combine with LL_GPIO_SPEED_* */
#define LL_GPIO_CONFIG_OUTPUT_OD             0x00000004U  /*!< CNF = 01, combine with LL_GPIO_SPEED_* */
#define LL_GPIO_CONFIG_AF_PP                 0x00000008U  /*!< CNF = 10, combine with LL_GPIO_SPEED_* */
#define LL_GPIO_CONFIG_AF_OD                 0x0000000CU  /*!< CNF = 11, combine with LL_GPIO_SPEED_* */
/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/** @defgroup GPIO_LL_EF_Configuration Configuration
  * @{
  */

/**
  * @brief  Write the configuration nibble (CNF and MODE) of the selected pins.
  * @param  GPIOx GPIO Port
  * @param  PinMask This parameter can be a combination of the following values:
  *         @arg @ref LL_GPIO_PIN_x
  * @param  Config configuration nibble, a combination of the CNF value and of
  *         the MODE value, for example:
  *         @arg @ref LL_GPIO_CONFIG_INPUT_FLOAT
  *         @arg @ref LL_GPIO_CONFIG_INPUT_PULL
  *         @arg @ref LL_GPIO_CONFIG_OUTPUT_PP | @ref LL_GPIO_SPEED_50MHZ
  *         @arg @ref LL_GPIO_CONFIG_AF_PP | @ref LL_GPIO_SPEED_50MHZ
  * @retval None
  */
__STATIC_INLINE void LL_GPIO_SetPinConfig(GPIO_TypeDef *GPIOx, uint32_t PinMask, uint32_t Config)
{
  uint32_t position = 0U;
  __IO uint32_t *configregister;
  uint32_t registeroffset;

  while ((PinMask >> position) != 0U)
  {
    if ((PinMask & (1UL << position)) != 0U)
    {
      configregister = (position < 8U) ? &GPIOx->CFGLR : &GPIOx->CFGHR;
      registeroffset = ((position < 8U) ? position : (position - 8U)) << 2U;
      MODIFY_REG((*configregister),
                 ((GPIO_CFGLR_MODE0_Msk | GPIO_CFGLR_CNF0_Msk) << registeroffset),
                 ((Config & 0x0FU) << registeroffset));
    }
    position++;
  }
}

/**
  * @brief  Configure the pull-up or pull-down of the selected input pins.
  * @param  GPIOx GPIO Port
  * @param  PinMask This parameter can be a combination of the following values:
  *         @arg @ref LL_GPIO_PIN_x
  * @param  Pull This parameter can be one of the following values:
  *         @arg @ref LL_GPIO_PULL_NO
  *         @arg @ref LL_GPIO_PULL_UP
  *         @arg @ref LL_GPIO_PULL_DOWN
  * @retval None
  */
__STATIC_INLINE void LL_GPIO_SetPinPull(GPIO_TypeDef *GPIOx, uint32_t PinMask, uint32_t Pull)
{
  if (Pull == LL_GPIO_PULL_NO)
  {
    LL_GPIO_SetPinConfig(GPIOx, PinMask, LL_GPIO_CONFIG_INPUT_FLOAT);
  }
  else
  {
    LL_GPIO_SetPinConfig(GPIOx, PinMask, LL_GPIO_CONFIG_INPUT_PULL);
    if (Pull == LL_GPIO_PULL_UP)
    {
      SET_BIT(GPIOx->BSHR, PinMask);
    }
    else
    {
      SET_BIT(GPIOx->BCR, PinMask);
    }
  }
}

/**
  * @}
  */

/** @defgroup GPIO_LL_EF_Data_Access Data Access
  * @{
  */

/**
  * @brief  Read the input data register of the port.
  * @param  GPIOx GPIO Port
  * @retval Port input value
  */
__STATIC_INLINE uint32_t LL_GPIO_ReadInputPort(GPIO_TypeDef *GPIOx)
{
  return (uint32_t)(READ_REG(GPIOx->INDR));
}

/**
  * @brief  Read the output data register of the port.
  * @param  GPIOx GPIO Port
  * @retval Port output value
  */
__STATIC_INLINE uint32_t LL_GPIO_ReadOutputPort(GPIO_TypeDef *GPIOx)
{
  return (uint32_t)(READ_REG(GPIOx->OUTDR));
}

/**
  * @brief  Check whether the selected input pins are set.
  * @param  GPIOx GPIO Port
  * @param  PinMask This parameter can be a combination of the following values:
  *         @arg @ref LL_GPIO_PIN_x
  * @retval 1 if all the selected pins are set, 0 otherwise
  */
__STATIC_INLINE uint32_t LL_GPIO_IsInputPinSet(GPIO_TypeDef *GPIOx, uint32_t PinMask)
{
  return ((READ_REG(GPIOx->INDR) & PinMask) == PinMask) ? 1UL : 0UL;
}

/**
  * @brief  Check whether the selected output pins are set.
  * @param  GPIOx GPIO Port
  * @param  PinMask This parameter can be a combination of the following values:
  *         @arg @ref LL_GPIO_PIN_x
  * @retval 1 if all the selected pins are set, 0 otherwise
  */
__STATIC_INLINE uint32_t LL_GPIO_IsOutputPinSet(GPIO_TypeDef *GPIOx, uint32_t PinMask)
{
  return ((READ_REG(GPIOx->OUTDR) & PinMask) == PinMask) ? 1UL : 0UL;
}

/**
  * @brief  Write the output data register of the port.
  * @param  GPIOx GPIO Port
  * @param  PortValue value to be written into the output data register
  * @retval None
  */
__STATIC_INLINE void LL_GPIO_WriteOutputPort(GPIO_TypeDef *GPIOx, uint32_t PortValue)
{
  WRITE_REG(GPIOx->OUTDR, PortValue);
}

/**
  * @brief  Set the selected output pins.
  * @param  GPIOx GPIO Port
  * @param  PinMask This parameter can be a combination of the following values:
  *         @arg @ref LL_GPIO_PIN_x
  * @retval None
  */
__STATIC_INLINE void LL_GPIO_SetOutputPin(GPIO_TypeDef *GPIOx, uint32_t PinMask)
{
  WRITE_REG(GPIOx->BSHR, PinMask);
}

/**
  * @brief  Reset the selected output pins.
  * @param  GPIOx GPIO Port
  * @param  PinMask This parameter can be a combination of the following values:
  *         @arg @ref LL_GPIO_PIN_x
  * @retval None
  */
__STATIC_INLINE void LL_GPIO_ResetOutputPin(GPIO_TypeDef *GPIOx, uint32_t PinMask)
{
  WRITE_REG(GPIOx->BCR, PinMask);
}

/**
  * @brief  Toggle the selected output pins.
  * @param  GPIOx GPIO Port
  * @param  PinMask This parameter can be a combination of the following values:
  *         @arg @ref LL_GPIO_PIN_x
  * @retval None
  */
__STATIC_INLINE void LL_GPIO_TogglePin(GPIO_TypeDef *GPIOx, uint32_t PinMask)
{
  uint32_t outdr = READ_REG(GPIOx->OUTDR);

  /* BSHR bits [15:0] set the pins, bits [31:16] reset them */
  WRITE_REG(GPIOx->BSHR, ((~outdr) & PinMask) | ((outdr & PinMask) << 16U));
}

/**
  * @}
  */

/** @defgroup GPIO_LL_EF_Init Initialization and de-initialization functions
  * @{
  */

/** @defgroup GPIO_LL_EF_Remap Pin remapping (AFIO)
  * @note   The AFIO clock must be enabled before using these functions:
  *         LL_PB2_EnableClock(LL_PB2_PERIPH_AFIO).
  * @{
  */

/** @brief  Enable a single bit remapping of AFIO->PCFR1.
  * @param  RemapPin the remap bit to be set. Available options (single bit):
  *         @arg AFIO_PCFR1_SPI1_RM_Msk          (0x00000001U) SPI1 remap
  *         @arg AFIO_PCFR1_I2C_RM_Msk           (0x00000002U) I2C1 remap
  *         @arg AFIO_PCFR1_USART2_RM_Msk        (0x00000008U) USART2 remap
  *         @arg AFIO_PCFR1_TIM4_RM_Msk          (0x00001000U) TIM4 remap
  *         @arg AFIO_PCFR1_PD0PD1_RM_Msk        (0x00008000U) PD0/PD1 remap
  *         @arg AFIO_PCFR1_TIM5CH4_RM_Msk       (0x00010000U) TIM5 channel 4 remap
  *         @arg AFIO_PCFR1_ADC1_ETRGINJ_RM_Msk  (0x00020000U) ADC1 injected trigger remap
  *         @arg AFIO_PCFR1_ADC1_ETRGREG_RM_Msk  (0x00040000U) ADC1 regular trigger remap
  *         @arg AFIO_PCFR1_ADC2_ETRGINJ_RM_Msk  (0x00080000U) ADC2 injected trigger remap
  *         @arg AFIO_PCFR1_ADC2_ETRGREG_RM_Msk  (0x00100000U) ADC2 regular trigger remap
  *         @arg AFIO_PCFR1_SPI3_RM_Msk          (0x10000000U) SPI3 remap
  *         @arg AFIO_PCFR1_TIM2ITR1_RM_Msk      (0x20000000U) TIM2 ITR1 remap
  *         @arg AFIO_PCFR1_PTP_PPS_RM_Msk       (0x40000000U) ETH PTP PPS remap
  *         @arg AFIO_PCFR1_ETHPHY_LED_RM_Msk    (0x80000000U) ETH PHY LED remap
  * @note   Same semantics as AFIO_REMAP_ENABLE() of the HAL layer. */
__STATIC_INLINE void LL_GPIO_RemapEnable(uint32_t RemapPin)
{
  AFIO->PCFR1 |= RemapPin;
}

/** @brief  Disable a single bit remapping of AFIO->PCFR1.
  * @param  RemapPin the remap bit to be cleared, the available options are the
  *         same as for LL_GPIO_RemapEnable() (AFIO_PCFR1_SPI1_RM_Msk,
  *         AFIO_PCFR1_I2C_RM_Msk, AFIO_PCFR1_USART2_RM_Msk,
  *         AFIO_PCFR1_TIM4_RM_Msk, AFIO_PCFR1_PD0PD1_RM_Msk,
  *         AFIO_PCFR1_TIM5CH4_RM_Msk, AFIO_PCFR1_ADC1_ETRGINJ_RM_Msk,
  *         AFIO_PCFR1_ADC1_ETRGREG_RM_Msk, AFIO_PCFR1_ADC2_ETRGINJ_RM_Msk,
  *         AFIO_PCFR1_ADC2_ETRGREG_RM_Msk, AFIO_PCFR1_SPI3_RM_Msk,
  *         AFIO_PCFR1_TIM2ITR1_RM_Msk, AFIO_PCFR1_PTP_PPS_RM_Msk,
  *         AFIO_PCFR1_ETHPHY_LED_RM_Msk)
  * @note   Same semantics as AFIO_REMAP_DISABLE() of the HAL layer. */
__STATIC_INLINE void LL_GPIO_RemapDisable(uint32_t RemapPin)
{
  AFIO->PCFR1 &= ~RemapPin;
}

/** @brief  Write a multi bit remapping field of AFIO->PCFR1.
  * @param  RemapPin the value to be written. Available options (value + mask):
  *         @arg AFIO_MAPR_USART1_REMAP_NOREMAP (0x00000000U) / AFIO_MAPR_USART1_REMAP_REMAP1 (0x00000004U)
  *              with AFIO_PCFR1_USART1_RM_Msk          (0x00000004U)
  *         @arg AFIO_MAPR_USART3_REMAP_NOREMAP (0x00000000U) / AFIO_MAPR_USART3_REMAP_REMAP1 (0x00000010U) /
  *              AFIO_MAPR_USART3_REMAP_REMAP2 (0x00000020U) / AFIO_MAPR_USART3_REMAP_REMAP3 (0x00000030U)
  *              with AFIO_PCFR1_USART3_RM_Msk          (0x00000030U)
  *         @arg AFIO_MAPR_TIM1_REMAP_NOREMAP  (0x00000000U) / AFIO_MAPR_TIM1_REMAP_REMAP1 (0x00000040U) /
  *              AFIO_MAPR_TIM1_REMAP_REMAP2 (0x000000C0U)
  *              with AFIO_PCFR1_TIM1_RM_Msk            (0x000000C0U)
  *         @arg AFIO_MAPR_TIM2_REMAP_NOREMAP  (0x00000000U) / AFIO_MAPR_TIM2_REMAP_REMAP1 (0x00000100U) /
  *              AFIO_MAPR_TIM2_REMAP_REMAP2 (0x00000200U) / AFIO_MAPR_TIM2_REMAP_REMAP3 (0x00000300U)
  *              with AFIO_PCFR1_TIM2_RM_Msk            (0x00000300U)
  *         @arg AFIO_MAPR_TIM3_REMAP_NOREMAP  (0x00000000U) / AFIO_MAPR_TIM3_REMAP_REMAP1 (0x00000800U) /
  *              AFIO_MAPR_TIM3_REMAP_REMAP2 (0x00000C00U)
  *              with AFIO_PCFR1_TIM3_RM_Msk            (0x00000C00U)
  *         @arg AFIO_MAPR_CAN1_REMAP_NOREMAP  (0x00000000U) / AFIO_MAPR_CAN1_REMAP_REMAP1 (0x00004000U) /
  *              AFIO_MAPR_CAN1_REMAP_REMAP2 (0x00006000U)
  *              with AFIO_PCFR1_CAN1_RM_Msk            (0x00006000U)
  *         @arg AFIO_MAPR_SWJ_CFG_RESET       (0x00000000U) / AFIO_MAPR_SWJ_CFG_DISABLE (0x04000000U)
  *              with AFIO_MAPR_SWJ_CFG_Msk             (0x07000000U)
  * @param  RemapPinMask the field mask of the selected option
  * @note   Same semantics as AFIO_REMAP_PARTIAL() of the HAL layer. */
__STATIC_INLINE void LL_GPIO_RemapPartial(uint32_t RemapPin, uint32_t RemapPinMask)
{
  uint32_t tmpreg = AFIO->PCFR1;

  tmpreg &= ~RemapPinMask;
  tmpreg |= RemapPin;
  AFIO->PCFR1 = tmpreg;
}

/** @brief  Enable a single bit remapping of AFIO->PCFR2.
  * @param  RemapPin the remap bit to be set. Available options (single bit):
  *         @arg AFIO_PCFR2_FSMC_RM_Msk      (0x00000001U) FSMC remap
  *         @arg AFIO_PCFR2_TIM8_RM_Msk      (0x00000004U) TIM8 remap
  *         @arg AFIO_PCFR2_FSMC_NADV_Msk    (0x00000400U) FSMC NADV remap
  *         @arg AFIO_PCFR2_LTDC_RM_Msk      (0x00000800U) LTDC remap
  *         @arg AFIO_PCFR2_SDIO_RM_Msk      (0x00001000U) SDIO remap
  *         @arg AFIO_PCFR2_DVP_RM_Msk       (0x00002000U) DVP remap
  *         @arg AFIO_PCFR2_I3C_RM_Msk       (0x00004000U) I3C remap
  *         @arg AFIO_PCFR2_USART1_RM1_Msk   (0x04000000U) USART1 second remap bit
  * @note   Same semantics as AFIO_REMAP2_ENABLE() of the HAL layer. */
__STATIC_INLINE void LL_GPIO_Remap2Enable(uint32_t RemapPin)
{
  AFIO->PCFR2 |= RemapPin;
}

/** @brief  Disable a single bit remapping of AFIO->PCFR2.
  * @param  RemapPin the remap bit to be cleared, the available options are the
  *         same as for LL_GPIO_Remap2Enable() (AFIO_PCFR2_FSMC_RM_Msk,
  *         AFIO_PCFR2_TIM8_RM_Msk, AFIO_PCFR2_FSMC_NADV_Msk,
  *         AFIO_PCFR2_LTDC_RM_Msk, AFIO_PCFR2_SDIO_RM_Msk, AFIO_PCFR2_DVP_RM_Msk,
  *         AFIO_PCFR2_I3C_RM_Msk, AFIO_PCFR2_USART1_RM1_Msk)
  * @note   Same semantics as AFIO_REMAP2_DISABLE() of the HAL layer. */
__STATIC_INLINE void LL_GPIO_Remap2Disable(uint32_t RemapPin)
{
  AFIO->PCFR2 &= ~RemapPin;
}

/** @brief  Write a multi bit remapping field of AFIO->PCFR2.
  * @param  RemapPin the value to be written. Available options (value + mask):
  *         @arg AFIO_MAPR_USART4_REMAP_NOREMAP  (0x00000000U) / AFIO_MAPR_USART4_REMAP_REMAP1  (0x00010000U) /
  *              AFIO_MAPR_USART4_REMAP_REMAP2  (0x00020000U)
  *              with AFIO_PCFR2_USART4_RM_Msk        (0x00030000U)
  *         @arg AFIO_MAPR_USART5_REMAP_NOREMAP  (0x00000000U) / AFIO_MAPR_USART5_REMAP_REMAP1  (0x00040000U) /
  *              AFIO_MAPR_USART5_REMAP_REMAP2  (0x00080000U)
  *              with AFIO_PCFR2_USART5_RM_Msk        (0x000C0000U)
  *         @arg AFIO_MAPR_USART6_REMAP_NOREMAP  (0x00000000U) / AFIO_MAPR_USART6_REMAP_REMAP1  (0x00100000U) /
  *              AFIO_MAPR_USART6_REMAP_REMAP2  (0x00200000U) / AFIO_MAPR_USART6_REMAP_REMAP3 (0x00300000U)
  *              with AFIO_PCFR2_USART6_RM_Msk        (0x00300000U)
  *         @arg AFIO_MAPR_USART7_REMAP_NOREMAP  (0x00000000U) / AFIO_MAPR_USART7_REMAP_REMAP1  (0x00400000U) /
  *              AFIO_MAPR_USART7_REMAP_REMAP2  (0x00800000U) / AFIO_MAPR_USART7_REMAP_REMAP3 (0x00C00000U)
  *              with AFIO_PCFR2_USART7_RM_Msk        (0x00C00000U)
  *         @arg AFIO_MAPR_USART8_REMAP_NOREMAP  (0x00000000U) / AFIO_MAPR_USART8_REMAP_REMAP1  (0x01000000U) /
  *              AFIO_MAPR_USART8_REMAP_REMAP2  (0x02000000U)
  *              with AFIO_PCFR2_USART8_RM_Msk        (0x03000000U)
  *         @arg AFIO_MAPR_USART9_REMAP_NOREMAP  (0x00000000U) / AFIO_MAPR_USART9_REMAP_REMAP1  (0x10000000U) /
  *              AFIO_MAPR_USART9_REMAP_REMAP2  (0x20000000U)
  *              with AFIO_PCFR2_USART9_RM_Msk        (0x30000000U)
  *         @arg AFIO_MAPR_USART10_REMAP_NOREMAP (0x00000000U) / AFIO_MAPR_USART10_REMAP_REMAP1 (0x40000000U) /
  *              AFIO_MAPR_USART10_REMAP_REMAP2 (0x80000000U)
  *              with AFIO_PCFR2_USART10_RM_Msk       (0xC0000000U)
  * @param  RemapPinMask the field mask of the selected option
  * @note   Same semantics as AFIO_REMAP2_PARTIAL() of the HAL layer. */
__STATIC_INLINE void LL_GPIO_Remap2Partial(uint32_t RemapPin, uint32_t RemapPinMask)
{
  uint32_t tmpreg = AFIO->PCFR2;

  tmpreg &= ~RemapPinMask;
  tmpreg |= RemapPin;
  AFIO->PCFR2 = tmpreg;
}

/**
  * @}
  */

/** @defgroup GPIO_LL_EF_Init Initialization and de-initialization functions
  * @{
  */

/**
  * @brief  De-initialize the GPIOx registers (every pin as floating input).
  * @param  GPIOx GPIO Port
  * @retval An ErrorStatus enumeration value:
  *          - READY: GPIO registers are de-initialized
  *          - NoREADY: not applicable
  */
ErrorStatus LL_GPIO_DeInit(GPIO_TypeDef *GPIOx);

/**
  * @brief  Initialize the GPIOx pins according to the specified parameters.
  * @param  GPIOx GPIO Port
  * @param  GPIO_InitStruct pointer to a @ref LL_GPIO_InitTypeDef structure
  * @retval An ErrorStatus enumeration value:
  *          - READY: GPIO registers are initialized
  *          - NoREADY: not applicable
  */
ErrorStatus LL_GPIO_Init(GPIO_TypeDef *GPIOx, LL_GPIO_InitTypeDef *GPIO_InitStruct);

/**
  * @brief  Set each field of a @ref LL_GPIO_InitTypeDef structure to its default value.
  * @param  GPIO_InitStruct pointer to a @ref LL_GPIO_InitTypeDef structure
  * @retval None
  */
void LL_GPIO_StructInit(LL_GPIO_InitTypeDef *GPIO_InitStruct);

/**
  * @}
  */



#endif /* GPIOA || GPIOB || GPIOC || GPIOD || GPIOE */

#endif /* defined (GPIOA) || defined (GPIOB) || defined (GPIOC) || defined (GPIOD) || defined (GPIOE) || defined (GPIOF) || defined (GPIOG) || defined (GPIOH) || defined (GPIOI) || defined (GPIOJ) || defined (GPIOK) */
/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __CH32V407_LL_GPIO_H */

