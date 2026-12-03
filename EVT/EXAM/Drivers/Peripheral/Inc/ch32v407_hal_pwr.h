/**
  ******************************************************************************
  * @file    ch32v407_hal_pwr.h
  * @author  MCU Application Team
  * @brief   Header file of the CH32V407 PWR HAL module.
  *          This file contains the exported types, constants, macros and
  *          function prototypes of the PWR HAL driver.
  *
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
  *   Register accesses and low-power entry follow the CH32V407 reference manual
  *   and WCH core intrinsics. ST HAL conventions are used with CH32V407-specific
  *   parameters and RAM-retention and supply-control interfaces.
  *   Adaptations: Copyright (c) 2026 Adapt-HAL-V407-MRRS-AI.
  ******************************************************************************
  */

#ifndef __CH32V407_HAL_PWR_H
#define __CH32V407_HAL_PWR_H
#ifdef __cplusplus
extern "C" {
#endif
#include "ch32v407_hal_def.h"

/** @addtogroup CH32V407_HAL_Driver
  * @{
  */
/** @defgroup PWR PWR
  * @brief PWR HAL module driver
  * @{
  */
/* Exported types ------------------------------------------------------------*/
typedef struct
{
  uint32_t PVDLevel; /*!< Detection level, @ref PWR_PVD_LEVEL_0 through LEVEL_3. */
  uint32_t Mode;     /*!< EXTI interrupt/event and edge selection. */
} PWR_PVDTypeDef;

/* Exported constants --------------------------------------------------------*/
#define PWR_PVD_LEVEL_0                     0x00000000U               /*!< Typical rising 2.85 V / falling 2.81 V. */
#define PWR_PVD_LEVEL_1                     (1UL << PWR_CTLR_PLS_Pos) /*!< Typical rising/falling 2.94 V / 2.90 V. */
#define PWR_PVD_LEVEL_2                     (2UL << PWR_CTLR_PLS_Pos) /*!< Typical rising/falling 3.04 V / 3.00 V. */
#define PWR_PVD_LEVEL_3                     PWR_CTLR_PLS_Msk          /*!< Typical rising/falling 3.14 V / 3.10 V. */
#define PWR_MAINREGULATOR_ON                0x00000000U
#define PWR_LOWPOWERREGULATOR_ON            PWR_CTLR_LPDS_Msk
#define PWR_SLEEPENTRY_WFI                  0x01U
#define PWR_SLEEPENTRY_WFE                  0x02U
#define PWR_STOPENTRY_WFI                   0x01U
#define PWR_STOPENTRY_WFE                   0x02U
#define PWR_WAKEUP_PIN1                     PWR_CSR_EWUP_Msk
#define PWR_FLAG_WU                         PWR_CSR_WUF_Msk
#define PWR_FLAG_SB                         PWR_CSR_SBF_Msk
#define PWR_FLAG_PVDO                       PWR_CSR_PVDO_Msk
#define PWR_PVD_MODE_NORMAL                 0x00000000U
#define PWR_PVD_MODE_IT_RISING              0x00010001U
#define PWR_PVD_MODE_IT_FALLING             0x00010002U
#define PWR_PVD_MODE_IT_RISING_FALLING      0x00010003U
#define PWR_PVD_MODE_EVENT_RISING           0x00020001U
#define PWR_PVD_MODE_EVENT_FALLING          0x00020002U
#define PWR_PVD_MODE_EVENT_RISING_FALLING   0x00020003U
#define PWR_PVD_EXTI_LINE                   EXTI_INTENR_MR16_Msk

/* CH32V407 supply voltage selection -----------------------------------------*/
#define PWR_VDD18_LEVEL_0       0x00000000U                     /*!< 1.8 V. */
#define PWR_VDD18_LEVEL_1       EXTEND_CTR_LDO18_ADJ_Msk /*!< 1.9 V. */
#define PWR_VDDK_LEVEL_0        (0UL << PWR_CTLR_LDO_VDDK_Pos)
#define PWR_VDDK_LEVEL_1        (1UL << PWR_CTLR_LDO_VDDK_Pos)
#define PWR_VDDK_LEVEL_2        (2UL << PWR_CTLR_LDO_VDDK_Pos)
#define PWR_VDDK_LEVEL_3        (3UL << PWR_CTLR_LDO_VDDK_Pos)
#define PWR_VDDK_LEVEL_4        (4UL << PWR_CTLR_LDO_VDDK_Pos)
#define PWR_VDDK_LEVEL_5        (5UL << PWR_CTLR_LDO_VDDK_Pos)
#define PWR_VDDK_LEVEL_6        (6UL << PWR_CTLR_LDO_VDDK_Pos)
#define PWR_VDDK_LEVEL_7        (7UL << PWR_CTLR_LDO_VDDK_Pos)
#define PWR_VDD12A_LEVEL_0      (0UL << PWR_CTLR_LDO_VDD12A_Pos)
#define PWR_VDD12A_LEVEL_1      (1UL << PWR_CTLR_LDO_VDD12A_Pos)
#define PWR_VDD12A_LEVEL_2      (2UL << PWR_CTLR_LDO_VDD12A_Pos)
#define PWR_VDD12A_LEVEL_3      (3UL << PWR_CTLR_LDO_VDD12A_Pos)
#define PWR_VDD12A_LEVEL_4      (4UL << PWR_CTLR_LDO_VDD12A_Pos)
#define PWR_VDD12A_LEVEL_5      (5UL << PWR_CTLR_LDO_VDD12A_Pos)
#define PWR_VDD12A_LEVEL_6      (6UL << PWR_CTLR_LDO_VDD12A_Pos)
#define PWR_VDD12A_LEVEL_7      (7UL << PWR_CTLR_LDO_VDD12A_Pos)

/* Exported macros -----------------------------------------------------------*/
/**
  * @brief  Check a PWR status flag.
  * @param  __FLAG__ PWR_FLAG_WU, PWR_FLAG_SB or PWR_FLAG_PVDO.
  * @retval Nonzero if the selected flag is set, zero otherwise.
  */
#define __HAL_PWR_GET_FLAG(__FLAG__)                ((PWR->CSR & (__FLAG__)) == (__FLAG__))
/**
  * @brief  Clear the wakeup and/or Standby flag.
  * @param  __FLAG__ PWR_FLAG_WU, PWR_FLAG_SB or their bitwise combination.
  * @note   PWR_FLAG_PVDO is read-only and must not be passed to this macro.
  * @retval None
  */
#define __HAL_PWR_CLEAR_FLAG(__FLAG__)              SET_BIT(PWR->CTLR, ((__FLAG__) << 2U))
#define __HAL_PWR_PVD_EXTI_ENABLE_IT()              SET_BIT(EXTI->INTENR, EXTI_INTENR_MR16_Msk)
#define __HAL_PWR_PVD_EXTI_DISABLE_IT()             CLEAR_BIT(EXTI->INTENR, EXTI_INTENR_MR16_Msk)
#define __HAL_PWR_PVD_EXTI_ENABLE_EVENT()           SET_BIT(EXTI->EVENR, EXTI_EVENR_MR16_Msk)
#define __HAL_PWR_PVD_EXTI_DISABLE_EVENT()          CLEAR_BIT(EXTI->EVENR, EXTI_EVENR_MR16_Msk)
#define __HAL_PWR_PVD_EXTI_ENABLE_RISING_EDGE()     SET_BIT(EXTI->RTENR, EXTI_RTENR_TR16_Msk)
#define __HAL_PWR_PVD_EXTI_DISABLE_RISING_EDGE()    CLEAR_BIT(EXTI->RTENR, EXTI_RTENR_TR16_Msk)
#define __HAL_PWR_PVD_EXTI_ENABLE_FALLING_EDGE()    SET_BIT(EXTI->FTENR, EXTI_FTENR_TR16_Msk)
#define __HAL_PWR_PVD_EXTI_DISABLE_FALLING_EDGE()   CLEAR_BIT(EXTI->FTENR, EXTI_FTENR_TR16_Msk)
#define __HAL_PWR_PVD_EXTI_GET_FLAG()               READ_BIT(EXTI->INTFR, EXTI_INTFR_IF16_Msk)
#define __HAL_PWR_PVD_EXTI_CLEAR_FLAG()             WRITE_REG(EXTI->INTFR, EXTI_INTFR_IF16_Msk)
#define __HAL_PWR_PVD_EXTI_GENERATE_SWIT()          SET_BIT(EXTI->SWIEVR, EXTI_SWIEVR_SWIER16_Msk)
#define IS_PWR_PVD_LEVEL(LEVEL)                     (((LEVEL) & ~PWR_CTLR_PLS_Msk) == 0U)
#define IS_PWR_REGULATOR(REG)                       (((REG) == PWR_MAINREGULATOR_ON) || ((REG) == PWR_LOWPOWERREGULATOR_ON))
#define IS_PWR_STOP_ENTRY(ENTRY)                    (((ENTRY) == PWR_STOPENTRY_WFI) || ((ENTRY) == PWR_STOPENTRY_WFE))
#define IS_PWR_SLEEP_ENTRY(ENTRY)                   IS_PWR_STOP_ENTRY(ENTRY)
#define IS_PWR_WAKEUP_PIN(PIN)                      ((PIN) == PWR_WAKEUP_PIN1)
#define IS_PWR_PVD_MODE(MODE)                                                                                          \
(((MODE) == PWR_PVD_MODE_NORMAL) || ((MODE) == PWR_PVD_MODE_IT_RISING) || ((MODE) == PWR_PVD_MODE_IT_FALLING) ||     \
 ((MODE) == PWR_PVD_MODE_IT_RISING_FALLING) || ((MODE) == PWR_PVD_MODE_EVENT_RISING) ||                              \
 ((MODE) == PWR_PVD_MODE_EVENT_FALLING) || ((MODE) == PWR_PVD_MODE_EVENT_RISING_FALLING))

/* Exported functions --------------------------------------------------------*/
void HAL_PWR_DeInit(void);
void HAL_PWR_EnableBkUpAccess(void);
void HAL_PWR_DisableBkUpAccess(void);
void HAL_PWR_EnablePVD(void);
void HAL_PWR_DisablePVD(void);
void HAL_PWR_EnableWakeUpPin(uint32_t WakeUpPinx);
void HAL_PWR_DisableWakeUpPin(uint32_t WakeUpPinx);
void HAL_PWR_ConfigPVD(PWR_PVDTypeDef *sConfigPVD);
void HAL_PWR_PVD_IRQHandler(void);
void HAL_PWR_PVDCallback(void);
void HAL_PWR_EnterSLEEPMode(uint8_t SLEEPEntry);
void HAL_PWR_EnterSTOPMode(uint32_t Regulator, uint8_t STOPEntry);
void HAL_PWR_EnterSTANDBYMode(void);
void HAL_PWR_EnableVDD18(void);
void HAL_PWR_DisableVDD18(void);
void HAL_PWR_EnterSTOPMode_RAM_LV(uint32_t Regulator, uint8_t STOPEntry);
void HAL_PWR_EnterSTANDBYMode_RAM(void);
void HAL_PWR_EnterSTANDBYMode_RAM_LV(void);
void HAL_PWR_EnterSTANDBYMode_RAM_VBAT_EN(void);
void HAL_PWR_EnterSTANDBYMode_RAM_LV_VBAT_EN(void);
void HAL_PWR_ConfigVDD18(uint32_t Level);
void HAL_PWR_ConfigVDDK(uint32_t Level);
void HAL_PWR_ConfigVDD12A(uint32_t Level);

/** @} */
/** @} */
#ifdef __cplusplus
}
#endif
#endif /* __CH32V407_HAL_PWR_H */
