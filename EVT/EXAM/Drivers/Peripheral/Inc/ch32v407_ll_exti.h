/**
  ******************************************************************************
  * @file    ch32v407_ll_exti.h
  * @author  MCU Application Team
  * @brief   Header file of EXTI LL module.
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
#ifndef __CH32V407_LL_EXTI_H
#define __CH32V407_LL_EXTI_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "ch32v407xx.h"

/** @addtogroup CH32V407_LL_Driver
  * @{
  */

#if defined (EXTI)

/* ========================================================================== */
/*                     CH32V407 LL EXTI implementation                        */
/* ========================================================================== */
/* CH32V407 EXTI registers:
     INTENR interrupt mask, EVENR event mask,
     RTENR  rising trigger, FTENR falling trigger,
     SWIEVR software interrupt event,
     INTFR  pending flag, cleared by writing 1.
   The lines implemented by the device are Line0..Line21 (22 lines):
     Line0..Line15 GPIO, Line16 PVD, Line17 RTC alarm, Line18 USBHS2 wakeup,
     Line19 Ethernet wakeup, Line20 USBHS1 wakeup, Line21 I3C wakeup. */

/* Private macros ------------------------------------------------------------*/
#if !defined(__STATIC_INLINE)
#define __STATIC_INLINE                       static inline
#endif /* __STATIC_INLINE */

/* Exported types ------------------------------------------------------------*/
/** @defgroup EXTI_LL_ES_INIT EXTI Exported Init structure
  * @{
  */

/**
  * @brief  LL EXTI Init Structure definition
  */
typedef struct
{
  uint32_t Line_0_31;    /*!< Specifies the EXTI lines to be enabled or disabled.
                              This parameter can be a combination of @ref EXTI_LL_EC_LINE */
  uint32_t Mode;         /*!< Specifies the mode for the selected lines.
                              This parameter can be a value of @ref EXTI_LL_EC_MODE */
  uint32_t Trigger;      /*!< Specifies the edge(s) that trigger the selected lines.
                              This parameter can be a value of @ref EXTI_LL_EC_TRIGGER */
  uint32_t LineCommand;  /*!< Specifies whether the selected lines are enabled or disabled.
                              This parameter can be a value of @ref EXTI_LL_EC_LINE_COMMAND */
} LL_EXTI_InitTypeDef;

/**
  * @}
  */

/* Exported constants --------------------------------------------------------*/
/** @defgroup EXTI_LL_EC_LINE LINE
  * @{
  */
#define LL_EXTI_LINE_0                        0x00000001U     /*!< EXTI line 0 */
#define LL_EXTI_LINE_1                        0x00000002U     /*!< EXTI line 1 */
#define LL_EXTI_LINE_2                        0x00000004U     /*!< EXTI line 2 */
#define LL_EXTI_LINE_3                        0x00000008U     /*!< EXTI line 3 */
#define LL_EXTI_LINE_4                        0x00000010U     /*!< EXTI line 4 */
#define LL_EXTI_LINE_5                        0x00000020U     /*!< EXTI line 5 */
#define LL_EXTI_LINE_6                        0x00000040U     /*!< EXTI line 6 */
#define LL_EXTI_LINE_7                        0x00000080U     /*!< EXTI line 7 */
#define LL_EXTI_LINE_8                        0x00000100U     /*!< EXTI line 8 */
#define LL_EXTI_LINE_9                        0x00000200U     /*!< EXTI line 9 */
#define LL_EXTI_LINE_10                       0x00000400U     /*!< EXTI line 10 */
#define LL_EXTI_LINE_11                       0x00000800U     /*!< EXTI line 11 */
#define LL_EXTI_LINE_12                       0x00001000U     /*!< EXTI line 12 */
#define LL_EXTI_LINE_13                       0x00002000U     /*!< EXTI line 13 */
#define LL_EXTI_LINE_14                       0x00004000U     /*!< EXTI line 14 */
#define LL_EXTI_LINE_15                       0x00008000U     /*!< EXTI line 15 */
#define LL_EXTI_LINE_16                       0x00010000U     /*!< EXTI line 16 */
#define LL_EXTI_LINE_17                       0x00020000U     /*!< EXTI line 17 */
#define LL_EXTI_LINE_18                       0x00040000U     /*!< EXTI line 18 */
#define LL_EXTI_LINE_19                       0x00080000U     /*!< EXTI line 19 */
#define LL_EXTI_LINE_20                       0x00100000U     /*!< EXTI line 20 */
#define LL_EXTI_LINE_21                       0x00200000U     /*!< EXTI line 21 */
#define LL_EXTI_LINE_NONE                     0x00000000U     /*!< No EXTI line */
#define LL_EXTI_LINE_ALL                      0x003FFFFFU     /*!< All the EXTI lines implemented by the device (EXTI0..EXTI21) */
/**
  * @}
  */

/** @defgroup EXTI_LL_EC_MODE Mode
  * @{
  */
#define LL_EXTI_MODE_IT                       0x00000000U     /*!< Interrupt mode */
#define LL_EXTI_MODE_EVENT                    0x00000001U     /*!< Event mode */
/**
  * @}
  */

/** @defgroup EXTI_LL_EC_TRIGGER Trigger
  * @{
  */
#define LL_EXTI_TRIGGER_NONE                  0x00000000U     /*!< No edge triggers the line */
#define LL_EXTI_TRIGGER_RISING                0x00000001U     /*!< Rising edge triggers the line */
#define LL_EXTI_TRIGGER_FALLING               0x00000002U     /*!< Falling edge triggers the line */
#define LL_EXTI_TRIGGER_RISING_FALLING        0x00000003U     /*!< Both edges trigger the line */
/**
  * @}
  */

/** @defgroup EXTI_LL_EC_LINE_COMMAND Line command
  * @{
  */
#define LL_EXTI_LINE_DISABLE                  0x00000000U     /*!< Disable the selected lines */
#define LL_EXTI_LINE_ENABLE                   0x00000001U     /*!< Enable the selected lines */
/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/** @defgroup EXTI_LL_EF_Configuration Configuration
  * @{
  */

/**
  * @brief  Enable the interrupt on the selected lines.
  * @param  Lines This parameter can be a combination of @ref EXTI_LL_EC_LINE
  * @retval None
  */
__STATIC_INLINE void LL_EXTI_EnableIT_0_31(uint32_t Lines)
{
  SET_BIT(EXTI->INTENR, Lines);
}

/**
  * @brief  Disable the interrupt on the selected lines.
  * @param  Lines This parameter can be a combination of @ref EXTI_LL_EC_LINE
  * @retval None
  */
__STATIC_INLINE void LL_EXTI_DisableIT_0_31(uint32_t Lines)
{
  CLEAR_BIT(EXTI->INTENR, Lines);
}

/**
  * @brief  Check whether the interrupt is enabled on the selected lines.
  * @param  Lines This parameter can be a combination of @ref EXTI_LL_EC_LINE
  * @retval 1 if all the selected interrupts are enabled, 0 otherwise
  */
__STATIC_INLINE uint32_t LL_EXTI_IsEnabledIT_0_31(uint32_t Lines)
{
  return ((READ_BIT(EXTI->INTENR, Lines) == Lines) ? 1UL : 0UL);
}

/**
  * @brief  Enable the event on the selected lines.
  * @param  Lines This parameter can be a combination of @ref EXTI_LL_EC_LINE
  * @retval None
  */
__STATIC_INLINE void LL_EXTI_EnableEvent_0_31(uint32_t Lines)
{
  SET_BIT(EXTI->EVENR, Lines);
}

/**
  * @brief  Disable the event on the selected lines.
  * @param  Lines This parameter can be a combination of @ref EXTI_LL_EC_LINE
  * @retval None
  */
__STATIC_INLINE void LL_EXTI_DisableEvent_0_31(uint32_t Lines)
{
  CLEAR_BIT(EXTI->EVENR, Lines);
}

/**
  * @brief  Check whether the event is enabled on the selected lines.
  * @param  Lines This parameter can be a combination of @ref EXTI_LL_EC_LINE
  * @retval 1 if all the selected events are enabled, 0 otherwise
  */
__STATIC_INLINE uint32_t LL_EXTI_IsEnabledEvent_0_31(uint32_t Lines)
{
  return ((READ_BIT(EXTI->EVENR, Lines) == Lines) ? 1UL : 0UL);
}

/**
  * @brief  Enable the rising edge trigger on the selected lines.
  * @param  Lines This parameter can be a combination of @ref EXTI_LL_EC_LINE
  * @retval None
  */
__STATIC_INLINE void LL_EXTI_EnableRisingTrig_0_31(uint32_t Lines)
{
  SET_BIT(EXTI->RTENR, Lines);
}

/**
  * @brief  Disable the rising edge trigger on the selected lines.
  * @param  Lines This parameter can be a combination of @ref EXTI_LL_EC_LINE
  * @retval None
  */
__STATIC_INLINE void LL_EXTI_DisableRisingTrig_0_31(uint32_t Lines)
{
  CLEAR_BIT(EXTI->RTENR, Lines);
}

/**
  * @brief  Check whether the rising edge trigger is enabled on the selected lines.
  * @param  Lines This parameter can be a combination of @ref EXTI_LL_EC_LINE
  * @retval 1 if the rising edge trigger is enabled on all the selected lines, 0 otherwise
  */
__STATIC_INLINE uint32_t LL_EXTI_IsEnabledRisingTrig_0_31(uint32_t Lines)
{
  return ((READ_BIT(EXTI->RTENR, Lines) == Lines) ? 1UL : 0UL);
}

/**
  * @brief  Enable the falling edge trigger on the selected lines.
  * @param  Lines This parameter can be a combination of @ref EXTI_LL_EC_LINE
  * @retval None
  */
__STATIC_INLINE void LL_EXTI_EnableFallingTrig_0_31(uint32_t Lines)
{
  SET_BIT(EXTI->FTENR, Lines);
}

/**
  * @brief  Disable the falling edge trigger on the selected lines.
  * @param  Lines This parameter can be a combination of @ref EXTI_LL_EC_LINE
  * @retval None
  */
__STATIC_INLINE void LL_EXTI_DisableFallingTrig_0_31(uint32_t Lines)
{
  CLEAR_BIT(EXTI->FTENR, Lines);
}

/**
  * @brief  Check whether the falling edge trigger is enabled on the selected lines.
  * @param  Lines This parameter can be a combination of @ref EXTI_LL_EC_LINE
  * @retval 1 if the falling edge trigger is enabled on all the selected lines, 0 otherwise
  */
__STATIC_INLINE uint32_t LL_EXTI_IsEnabledFallingTrig_0_31(uint32_t Lines)
{
  return ((READ_BIT(EXTI->FTENR, Lines) == Lines) ? 1UL : 0UL);
}

/**
  * @brief  Generate a software interrupt on the selected lines.
  * @param  Lines This parameter can be a combination of @ref EXTI_LL_EC_LINE
  * @retval None
  */
__STATIC_INLINE void LL_EXTI_GenerateSWI_0_31(uint32_t Lines)
{
  SET_BIT(EXTI->SWIEVR, Lines);
}

/**
  * @}
  */

/** @defgroup EXTI_LL_EF_FLAG_Management FLAG Management
  * @{
  */

/**
  * @brief  Check whether the selected lines are pending.
  * @param  Lines This parameter can be a combination of @ref EXTI_LL_EC_LINE
  * @retval 1 if all the selected lines are pending, 0 otherwise
  */
__STATIC_INLINE uint32_t LL_EXTI_IsActiveFlag_0_31(uint32_t Lines)
{
  return ((READ_BIT(EXTI->INTFR, Lines) == Lines) ? 1UL : 0UL);
}

/**
  * @brief  Clear the pending flags of the selected lines.
  * @param  Lines This parameter can be a combination of @ref EXTI_LL_EC_LINE
  * @retval None
  */
__STATIC_INLINE void LL_EXTI_ClearFlag_0_31(uint32_t Lines)
{
  WRITE_REG(EXTI->INTFR, Lines);
}

/**
  * @}
  */

/** @defgroup EXTI_LL_EF_Init Initialization and de-initialization functions
  * @{
  */

/**
  * @brief  Initialize the EXTI lines according to the specified parameters.
  * @param  EXTI_InitStruct pointer to a @ref LL_EXTI_InitTypeDef structure
  * @retval An ErrorStatus enumeration value (READY, the CH32 success value)
  */
ErrorStatus LL_EXTI_Init(LL_EXTI_InitTypeDef *EXTI_InitStruct);

/**
  * @brief  De-initialize the EXTI registers.
  * @retval An ErrorStatus enumeration value (READY, the CH32 success value)
  */
ErrorStatus LL_EXTI_DeInit(void);

/**
  * @brief  Set each field of a @ref LL_EXTI_InitTypeDef structure to its default value.
  * @param  EXTI_InitStruct pointer to a @ref LL_EXTI_InitTypeDef structure
  * @retval None
  */
void LL_EXTI_StructInit(LL_EXTI_InitTypeDef *EXTI_InitStruct);

/**
  * @}
  */


#endif /* EXTI */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __CH32V407_LL_EXTI_H */

