/**
  ******************************************************************************
  * @file    ch32v407_ll_pwr.h
  * @author  MCU Application Team
  * @brief   Header file of the CH32V407 PWR LL module.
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
#ifndef __CH32V407_LL_PWR_H
#define __CH32V407_LL_PWR_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "ch32v407xx.h"

/* The WCH core header provides RV_STATIC_INLINE instead of the CMSIS spelling. */
#ifndef __STATIC_INLINE
#define __STATIC_INLINE RV_STATIC_INLINE
#endif

/** @addtogroup CH32V407_LL_Driver
  * @{
  */

#if defined(PWR)

/** @defgroup PWR_LL PWR
  * @brief PWR Low Layer driver
  * @details
  * This module provides register-level configuration and status access. Enable
  * the PWR peripheral clock before accessing PWR registers. The caller manages
  * EXTI/PFIC wakeup sources, the RISC-V SLEEPDEEP bit and WFI/WFE instructions.
  * The datasheet requires VDD >= 3.0 V in low-power-regulator Stop or Standby.
  * No HAL configuration header, handle, callback or tick source is required.
  *
  * Parameters must be selected from the documented constants. Inline functions
  * do not validate parameters or serialize read-modify-write operations.
  * Synchronize accesses if an interrupt and foreground code share a register.
  *
  * SRAM retention and RAMLV are independent controls. SetPowerMode only modifies
  * PDDS and LPDS; it does not clear a previously selected SRAM configuration.
  * R32KSTY, R32KVBAT and RAMLV require a backup-domain reset for hardware reset;
  * they can also be configured explicitly through their enable/disable APIs.
  * LL_PWR_DeInit does not request a backup-domain reset or reset EXTEN.
  * @{
  */

/* Exported constants --------------------------------------------------------*/
/** @defgroup PWR_LL_Exported_Constants PWR Exported Constants
  * @{
  */
/** @defgroup PWR_LL_EC_CLEAR_FLAG Flags Defines
  * @{
  */
#define LL_PWR_CTLR_CSBF                       PWR_CTLR_CSBF_Msk                            /*!< Clear Standby flag. */
#define LL_PWR_CTLR_CWUF                       PWR_CTLR_CWUF_Msk                            /*!< Clear wakeup flag. */
/**
  * @}
  */

/** @defgroup PWR_LL_EC_GET_FLAG Flags Defines
  * @{
  */
#define LL_PWR_CSR_WUF                         PWR_CSR_WUF_Msk                              /*!< Wakeup flag. */
#define LL_PWR_CSR_SBF                         PWR_CSR_SBF_Msk                              /*!< Standby flag. */
#define LL_PWR_CSR_PVDO                        PWR_CSR_PVDO_Msk                             /*!< PVD output flag. */
#define LL_PWR_CSR_EWUP1                       PWR_CSR_EWUP_Msk                             /*!< Wakeup pin enable bit. */
/**
  * @}
  */

/** @defgroup PWR_LL_EC_MODE_PWR Power Mode
  * @{
  */
#define LL_PWR_MODE_STOP_MAINREGU              0x00000000U                                  /*!< Stop with main regulator ON. */
#define LL_PWR_MODE_STOP_LPREGU                PWR_CTLR_LPDS_Msk                            /*!< Stop with low-power regulator ON. */
#define LL_PWR_MODE_STANDBY                    PWR_CTLR_PDDS_Msk                            /*!< Standby. */
/**
  * @}
  */

/** @defgroup PWR_LL_EC_REGU_MODE_DS_MODE Regulator Mode In Deep Sleep Mode
  * @{
  */
#define LL_PWR_REGU_DSMODE_MAIN                0x00000000U                                  /*!< Main regulator mode in Stop. */
#define LL_PWR_REGU_DSMODE_LOW_POWER           PWR_CTLR_LPDS_Msk                            /*!< Low-power regulator mode in Stop. */
/**
  * @}
  */

/** @defgroup PWR_LL_EC_PVDLEVEL Power Voltage Detector Level
  * @{
  */
#define LL_PWR_PVDLEVEL_0                      (0UL << PWR_CTLR_PLS_Pos)                    /*!< 2.85 V rising / 2.81 V falling. */
#define LL_PWR_PVDLEVEL_1                      (1UL << PWR_CTLR_PLS_Pos)                    /*!< 2.94 V rising / 2.90 V falling. */
#define LL_PWR_PVDLEVEL_2                      (2UL << PWR_CTLR_PLS_Pos)                    /*!< 3.04 V rising / 3.00 V falling. */
#define LL_PWR_PVDLEVEL_3                      (3UL << PWR_CTLR_PLS_Pos)                    /*!< 3.14 V rising / 3.10 V falling. */
/**
  * @}
  */

/** @defgroup PWR_LL_EC_WAKEUP_PIN Wakeup Pin
  * @{
  */
#define LL_PWR_WAKEUP_PIN1                     PWR_CSR_EWUP_Msk                             /*!< WKUP pin. */
/**
  * @}
  */

/** @defgroup PWR_LL_EC_VDD18_LEVEL VDD18 Level
  * @{
  */
#define LL_PWR_VDD18_LEVEL_0                   0x00000000U                                  /*!< VDD18 = 1.8 V. */
#define LL_PWR_VDD18_LEVEL_1                   EXTEND_CTR_LDO18_ADJ_Msk              /*!< VDD18 = 1.9 V. */
/**
  * @}
  */

/** @defgroup PWR_LL_EC_VDDK_LEVEL VDDK Raw Trim Code
  * @{
  */
#define LL_PWR_VDDK_LEVEL_0                    (0UL << PWR_CTLR_LDO_VDDK_Pos)               /*!< Raw trim code 0. */
#define LL_PWR_VDDK_LEVEL_1                    (1UL << PWR_CTLR_LDO_VDDK_Pos)               /*!< Raw trim code 1. */
#define LL_PWR_VDDK_LEVEL_2                    (2UL << PWR_CTLR_LDO_VDDK_Pos)               /*!< Raw trim code 2. */
#define LL_PWR_VDDK_LEVEL_3                    (3UL << PWR_CTLR_LDO_VDDK_Pos)               /*!< Raw trim code 3. Reset value. */
#define LL_PWR_VDDK_LEVEL_4                    (4UL << PWR_CTLR_LDO_VDDK_Pos)               /*!< Raw trim code 4. */
#define LL_PWR_VDDK_LEVEL_5                    (5UL << PWR_CTLR_LDO_VDDK_Pos)               /*!< Raw trim code 5. */
#define LL_PWR_VDDK_LEVEL_6                    (6UL << PWR_CTLR_LDO_VDDK_Pos)               /*!< Raw trim code 6. */
#define LL_PWR_VDDK_LEVEL_7                    (7UL << PWR_CTLR_LDO_VDDK_Pos)               /*!< Raw trim code 7. */
/**
  * @}
  */

/** @defgroup PWR_LL_EC_VDD12A_LEVEL VDD12A Raw Trim Code
  * @{
  */
#define LL_PWR_VDD12A_LEVEL_0                  (0UL << PWR_CTLR_LDO_VDD12A_Pos)             /*!< Raw trim code 0. */
#define LL_PWR_VDD12A_LEVEL_1                  (1UL << PWR_CTLR_LDO_VDD12A_Pos)             /*!< Raw trim code 1. */
#define LL_PWR_VDD12A_LEVEL_2                  (2UL << PWR_CTLR_LDO_VDD12A_Pos)             /*!< Raw trim code 2. */
#define LL_PWR_VDD12A_LEVEL_3                  (3UL << PWR_CTLR_LDO_VDD12A_Pos)             /*!< Raw trim code 3. Reset value. */
#define LL_PWR_VDD12A_LEVEL_4                  (4UL << PWR_CTLR_LDO_VDD12A_Pos)             /*!< Raw trim code 4. */
#define LL_PWR_VDD12A_LEVEL_5                  (5UL << PWR_CTLR_LDO_VDD12A_Pos)             /*!< Raw trim code 5. */
#define LL_PWR_VDD12A_LEVEL_6                  (6UL << PWR_CTLR_LDO_VDD12A_Pos)             /*!< Raw trim code 6. */
#define LL_PWR_VDD12A_LEVEL_7                  (7UL << PWR_CTLR_LDO_VDD12A_Pos)             /*!< Raw trim code 7. */
/**
  * @}
  */

/**
  * @}
  */

/* Exported macro ------------------------------------------------------------*/
/** @defgroup PWR_LL_Exported_Macros PWR Exported Macros
  * @{
  */
/** @defgroup PWR_LL_EM_WRITE_READ Common Write and Read Register Macros
  * @{
  */

/**
  * @brief  Write a value in a PWR register.
  * @note   This is a raw write. The caller must respect reserved bits, read-only
  *         fields and write-one-to-clear commands in the selected register.
  * @param  __REG__ Register to be written: CTLR or CSR.
  * @param  __VALUE__ Value to be written in the register.
  * @retval None
  */
#define LL_PWR_WriteReg(__REG__, __VALUE__) WRITE_REG(PWR->__REG__, (__VALUE__))

/**
  * @brief  Read a value in a PWR register.
  * @param  __REG__ Register to be read: CTLR or CSR.
  * @retval Register value
  */
#define LL_PWR_ReadReg(__REG__) READ_REG(PWR->__REG__)

/**
  * @}
  */
/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/** @defgroup PWR_LL_Exported_Functions PWR Exported Functions
  * @{
  */
/** @defgroup PWR_LL_EF_Configuration Configuration
  * @{
  */
/**
  * @brief  Enable write access to the backup domain.
  * @rmtoll CTLR         DBP         LL_PWR_EnableBkUpAccess
  * @retval None
  */
__STATIC_INLINE void LL_PWR_EnableBkUpAccess(void)
{
  SET_BIT(PWR->CTLR, PWR_CTLR_DBP_Msk);
}

/**
  * @brief  Disable write access to the backup domain.
  * @rmtoll CTLR         DBP         LL_PWR_DisableBkUpAccess
  * @retval None
  */
__STATIC_INLINE void LL_PWR_DisableBkUpAccess(void)
{
  CLEAR_BIT(PWR->CTLR, PWR_CTLR_DBP_Msk);
}

/**
  * @brief  Check if write access to the backup domain is enabled.
  * @rmtoll CTLR         DBP         LL_PWR_IsEnabledBkUpAccess
  * @retval State of bit (1 or 0).
  */
__STATIC_INLINE uint32_t LL_PWR_IsEnabledBkUpAccess(void)
{
  return ((READ_BIT(PWR->CTLR, PWR_CTLR_DBP_Msk) == PWR_CTLR_DBP_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Set the regulator operating mode in Stop mode.
  * @note   LPDS is effective when PDDS = 0. PDDS and RAMLV are not modified.
  * @rmtoll CTLR         LPDS         LL_PWR_SetRegulModeDS
  * @param  RegulMode This parameter can be one of the following values:
  *          @arg @ref LL_PWR_REGU_DSMODE_MAIN
  *          @arg @ref LL_PWR_REGU_DSMODE_LOW_POWER
  * @retval None
  */
__STATIC_INLINE void LL_PWR_SetRegulModeDS(uint32_t RegulMode)
{
  MODIFY_REG(PWR->CTLR, PWR_CTLR_LPDS_Msk, RegulMode);
}

/**
  * @brief  Get the regulator operating mode selected for Stop mode.
  * @rmtoll CTLR         LPDS         LL_PWR_GetRegulModeDS
  * @retval A value of @ref PWR_LL_EC_REGU_MODE_DS_MODE.
  */
__STATIC_INLINE uint32_t LL_PWR_GetRegulModeDS(void)
{
  return READ_BIT(PWR->CTLR, PWR_CTLR_LPDS_Msk);
}

/**
  * @brief  Select the power mode to use when the CPU enters deep sleep.
  * @note   This function only configures PDDS and LPDS. It does not execute WFI/WFE
  *         or configure the PFIC SLEEPDEEP bit or wakeup sources.
  * @note   RAMLV, R32KSTY and R32KVBAT are preserved. Configure them explicitly
  *         when switching between SRAM retention or voltage settings.
  * @rmtoll CTLR         PDDS / LPDS         LL_PWR_SetPowerMode
  * @param  PDMode This parameter can be one of the following values:
  *          @arg @ref LL_PWR_MODE_STOP_MAINREGU
  *          @arg @ref LL_PWR_MODE_STOP_LPREGU
  *          @arg @ref LL_PWR_MODE_STANDBY
  * @retval None
  */
__STATIC_INLINE void LL_PWR_SetPowerMode(uint32_t PDMode)
{
  MODIFY_REG(PWR->CTLR, PWR_CTLR_PDDS_Msk | PWR_CTLR_LPDS_Msk, PDMode);
}

/**
  * @brief  Get the selected PDDS and LPDS bits.
  * @note   If another API sets LPDS while PDDS = 1, both bits are returned.
  *         LPDS has no regulator-mode effect in Standby.
  * @rmtoll CTLR         PDDS / LPDS         LL_PWR_GetPowerMode
  * @retval Raw PDDS and LPDS bit combination.
  */
__STATIC_INLINE uint32_t LL_PWR_GetPowerMode(void)
{
  return READ_BIT(PWR->CTLR, PWR_CTLR_PDDS_Msk | PWR_CTLR_LPDS_Msk);
}

/**
  * @brief  Set the power voltage detector threshold.
  * @rmtoll CTLR         PLS         LL_PWR_SetPVDLevel
  * @param  PVDLevel This parameter can be one of the following values:
  *          @arg @ref LL_PWR_PVDLEVEL_0
  *          @arg @ref LL_PWR_PVDLEVEL_1
  *          @arg @ref LL_PWR_PVDLEVEL_2
  *          @arg @ref LL_PWR_PVDLEVEL_3
  * @retval None
  */
__STATIC_INLINE void LL_PWR_SetPVDLevel(uint32_t PVDLevel)
{
  MODIFY_REG(PWR->CTLR, PWR_CTLR_PLS_Msk, PVDLevel);
}

/**
  * @brief  Get the power voltage detector threshold selection.
  * @rmtoll CTLR         PLS         LL_PWR_GetPVDLevel
  * @retval A value of @ref PWR_LL_EC_PVDLEVEL.
  */
__STATIC_INLINE uint32_t LL_PWR_GetPVDLevel(void)
{
  return READ_BIT(PWR->CTLR, PWR_CTLR_PLS_Msk);
}

/**
  * @brief  Enable the power voltage detector.
  * @note   PWR_CTLR_PVDE_Msk is the device-header spelling of PVDE (bit 4).
  *         EXTI line 16 and PFIC configuration are managed by the caller.
  * @rmtoll CTLR         PVDE         LL_PWR_EnablePVD
  * @retval None
  */
__STATIC_INLINE void LL_PWR_EnablePVD(void)
{
  SET_BIT(PWR->CTLR, PWR_CTLR_PVDE_Msk);
}

/**
  * @brief  Disable the power voltage detector.
  * @note   PWR_CTLR_PVDE_Msk is the device-header spelling of PVDE (bit 4).
  *         EXTI line 16 and PFIC configuration are managed by the caller.
  * @rmtoll CTLR         PVDE         LL_PWR_DisablePVD
  * @retval None
  */
__STATIC_INLINE void LL_PWR_DisablePVD(void)
{
  CLEAR_BIT(PWR->CTLR, PWR_CTLR_PVDE_Msk);
}

/**
  * @brief  Check if the power voltage detector is enabled.
  * @note   PWR_CTLR_PVDE_Msk is the device-header spelling of PVDE (bit 4).
  *         EXTI line 16 and PFIC configuration are managed by the caller.
  * @rmtoll CTLR         PVDE         LL_PWR_IsEnabledPVD
  * @retval State of bit (1 or 0).
  */
__STATIC_INLINE uint32_t LL_PWR_IsEnabledPVD(void)
{
  return ((READ_BIT(PWR->CTLR, PWR_CTLR_PVDE_Msk) == PWR_CTLR_PVDE_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Enable the wakeup pin.
  * @note   When enabled, WKUP is forced to input pull-down for Standby wakeup.
  * @rmtoll CSR         EWUP         LL_PWR_EnableWakeUpPin
  * @param  WakeUpPin This parameter must be @ref LL_PWR_WAKEUP_PIN1.
  * @retval None
  */
__STATIC_INLINE void LL_PWR_EnableWakeUpPin(uint32_t WakeUpPin)
{
  SET_BIT(PWR->CSR, WakeUpPin);
}

/**
  * @brief  Disable the wakeup pin.
  * @note   When enabled, WKUP is forced to input pull-down for Standby wakeup.
  * @rmtoll CSR         EWUP         LL_PWR_DisableWakeUpPin
  * @param  WakeUpPin This parameter must be @ref LL_PWR_WAKEUP_PIN1.
  * @retval None
  */
__STATIC_INLINE void LL_PWR_DisableWakeUpPin(uint32_t WakeUpPin)
{
  CLEAR_BIT(PWR->CSR, WakeUpPin);
}

/**
  * @brief  Check if the wakeup pin is enabled.
  * @rmtoll CSR         EWUP         LL_PWR_IsEnabledWakeUpPin
  * @param  WakeUpPin This parameter must be @ref LL_PWR_WAKEUP_PIN1.
  * @retval State of bit (1 or 0).
  */
__STATIC_INLINE uint32_t LL_PWR_IsEnabledWakeUpPin(uint32_t WakeUpPin)
{
  return ((READ_BIT(PWR->CSR, WakeUpPin) == WakeUpPin) ? 1UL : 0UL);
}

/**
  * @brief  Enable 32-Kbyte SRAM retention in Standby with VDD supply.
  * @note   The retained SRAM is located at 0x20000000 to 0x20007FFF.
  *         R32KVBAT and RAMLV are independent and are not modified.
  * @rmtoll CTLR         R32KSTY         LL_PWR_EnableSRAMRetention
  * @retval None
  */
__STATIC_INLINE void LL_PWR_EnableSRAMRetention(void)
{
  SET_BIT(PWR->CTLR, PWR_CTLR_R32KSTY_Msk);
}

/**
  * @brief  Disable 32-Kbyte SRAM retention in Standby with VDD supply.
  * @note   The retained SRAM is located at 0x20000000 to 0x20007FFF.
  *         R32KVBAT and RAMLV are independent and are not modified.
  * @rmtoll CTLR         R32KSTY         LL_PWR_DisableSRAMRetention
  * @retval None
  */
__STATIC_INLINE void LL_PWR_DisableSRAMRetention(void)
{
  CLEAR_BIT(PWR->CTLR, PWR_CTLR_R32KSTY_Msk);
}

/**
  * @brief  Check if 32-Kbyte SRAM retention in Standby with VDD supply is enabled.
  * @note   The retained SRAM is located at 0x20000000 to 0x20007FFF.
  *         R32KVBAT and RAMLV are independent and are not modified.
  * @rmtoll CTLR         R32KSTY         LL_PWR_IsEnabledSRAMRetention
  * @retval State of bit (1 or 0).
  */
__STATIC_INLINE uint32_t LL_PWR_IsEnabledSRAMRetention(void)
{
  return ((READ_BIT(PWR->CTLR, PWR_CTLR_R32KSTY_Msk) == PWR_CTLR_R32KSTY_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Enable 32-Kbyte SRAM retention in Standby with VBAT supply.
  * @note   The retained SRAM is located at 0x20000000 to 0x20007FFF.
  *         R32KSTY and RAMLV are independent and are not modified.
  * @rmtoll CTLR         R32KVBAT         LL_PWR_EnableSRAMRetentionVBAT
  * @retval None
  */
__STATIC_INLINE void LL_PWR_EnableSRAMRetentionVBAT(void)
{
  SET_BIT(PWR->CTLR, PWR_CTLR_R32KVBAT_Msk);
}

/**
  * @brief  Disable 32-Kbyte SRAM retention in Standby with VBAT supply.
  * @note   The retained SRAM is located at 0x20000000 to 0x20007FFF.
  *         R32KSTY and RAMLV are independent and are not modified.
  * @rmtoll CTLR         R32KVBAT         LL_PWR_DisableSRAMRetentionVBAT
  * @retval None
  */
__STATIC_INLINE void LL_PWR_DisableSRAMRetentionVBAT(void)
{
  CLEAR_BIT(PWR->CTLR, PWR_CTLR_R32KVBAT_Msk);
}

/**
  * @brief  Check if 32-Kbyte SRAM retention in Standby with VBAT supply is enabled.
  * @note   The retained SRAM is located at 0x20000000 to 0x20007FFF.
  *         R32KSTY and RAMLV are independent and are not modified.
  * @rmtoll CTLR         R32KVBAT         LL_PWR_IsEnabledSRAMRetentionVBAT
  * @retval State of bit (1 or 0).
  */
__STATIC_INLINE uint32_t LL_PWR_IsEnabledSRAMRetentionVBAT(void)
{
  return ((READ_BIT(PWR->CTLR, PWR_CTLR_R32KVBAT_Msk) == PWR_CTLR_R32KVBAT_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Enable the SRAM low-voltage control.
  * @note   The reference manual specifies that RAMLV is effective with LPDS = 1.
  *         For Stop mode, select LL_PWR_MODE_STOP_LPREGU before enabling RAMLV.
  * @note   The WCH Standby RAM_LV routines also set this bit. This API only
  *         controls RAMLV and does not infer additional Standby regulator behavior.
  * @rmtoll CTLR         RAMLV         LL_PWR_EnableSRAMLowVoltage
  * @retval None
  */
__STATIC_INLINE void LL_PWR_EnableSRAMLowVoltage(void)
{
  SET_BIT(PWR->CTLR, PWR_CTLR_RAMLV_Msk);
}

/**
  * @brief  Disable the SRAM low-voltage control.
  * @note   The reference manual specifies that RAMLV is effective with LPDS = 1.
  *         For Stop mode, select LL_PWR_MODE_STOP_LPREGU before enabling RAMLV.
  * @note   The WCH Standby RAM_LV routines also set this bit. This API only
  *         controls RAMLV and does not infer additional Standby regulator behavior.
  * @rmtoll CTLR         RAMLV         LL_PWR_DisableSRAMLowVoltage
  * @retval None
  */
__STATIC_INLINE void LL_PWR_DisableSRAMLowVoltage(void)
{
  CLEAR_BIT(PWR->CTLR, PWR_CTLR_RAMLV_Msk);
}

/**
  * @brief  Check if the SRAM low-voltage control is enabled.
  * @note   The reference manual specifies that RAMLV is effective with LPDS = 1.
  *         For Stop mode, select LL_PWR_MODE_STOP_LPREGU before enabling RAMLV.
  * @note   The WCH Standby RAM_LV routines also set this bit. This API only
  *         controls RAMLV and does not infer additional Standby regulator behavior.
  * @rmtoll CTLR         RAMLV         LL_PWR_IsEnabledSRAMLowVoltage
  * @retval State of bit (1 or 0).
  */
__STATIC_INLINE uint32_t LL_PWR_IsEnabledSRAMLowVoltage(void)
{
  return ((READ_BIT(PWR->CTLR, PWR_CTLR_RAMLV_Msk) == PWR_CTLR_RAMLV_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Enable the VDD18 supply.
  * @note   This controls the dedicated supply bit exposed by the WCH PWR library.
  *         Its presence does not imply that CH32V407 contains integrated PSRAM.
  * @rmtoll CTLR         LDO18_EN         LL_PWR_EnableVDD18
  * @retval None
  */
__STATIC_INLINE void LL_PWR_EnableVDD18(void)
{
  SET_BIT(PWR->CTLR, PWR_CTLR_LDO18_EN_Msk);
}

/**
  * @brief  Disable the VDD18 supply.
  * @note   This controls the dedicated supply bit exposed by the WCH PWR library.
  *         Its presence does not imply that CH32V407 contains integrated PSRAM.
  * @rmtoll CTLR         LDO18_EN         LL_PWR_DisableVDD18
  * @retval None
  */
__STATIC_INLINE void LL_PWR_DisableVDD18(void)
{
  CLEAR_BIT(PWR->CTLR, PWR_CTLR_LDO18_EN_Msk);
}

/**
  * @brief  Check if the VDD18 supply is enabled.
  * @note   This controls the dedicated supply bit exposed by the WCH PWR library.
  *         Its presence does not imply that CH32V407 contains integrated PSRAM.
  * @rmtoll CTLR         LDO18_EN         LL_PWR_IsEnabledVDD18
  * @retval State of bit (1 or 0).
  */
__STATIC_INLINE uint32_t LL_PWR_IsEnabledVDD18(void)
{
  return ((READ_BIT(PWR->CTLR, PWR_CTLR_LDO18_EN_Msk) == PWR_CTLR_LDO18_EN_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Set the VDD18 voltage selection.
  * @note   EXTEN uses the HB clock. LL_PWR_DeInit does not reset this register.
  *         LKUPRST is written as zero so an existing LOCKUP reset flag is preserved.
  * @rmtoll EXTEN_CTR         LDO18_ADJ         LL_PWR_SetVDD18Level
  * @param  Level This parameter can be one of the following values:
  *          @arg @ref LL_PWR_VDD18_LEVEL_0
  *          @arg @ref LL_PWR_VDD18_LEVEL_1
  * @retval None
  */
__STATIC_INLINE void LL_PWR_SetVDD18Level(uint32_t Level)
{
  /* Do not echo the write-one-to-clear LOCKUP reset flag. */
  MODIFY_REG(EXTEND->CTR,
             EXTEND_CTR_LDO18_ADJ_Msk | EXTEND_CTR_LKUPRST_Msk, Level);
}

/**
  * @brief  Get the VDD18 voltage selection.
  * @rmtoll EXTEN_CTR         LDO18_ADJ         LL_PWR_GetVDD18Level
  * @retval A value of @ref PWR_LL_EC_VDD18_LEVEL.
  */
__STATIC_INLINE uint32_t LL_PWR_GetVDD18Level(void)
{
  return READ_BIT(EXTEND->CTR, EXTEND_CTR_LDO18_ADJ_Msk);
}

/**
  * @brief  Set the raw trim code of the digital core supply.
  * @note   The reset trim code is 3. Datasheet V1.3 table 3-2 specifies a maximum
  *         HCLK of 200 MHz for code 3. Code 4 allows 240 MHz only for commercial
  *         applications with TA <= 70 deg C and adequate heat dissipation.
  *         No complete code-to-voltage table is provided. This function neither
  *         changes clocks nor validates the application's operating conditions.
  * @rmtoll CTLR         LDO_VDDK         LL_PWR_SetVDDKLevel
  * @param  Level This parameter can be one of the following values:
  *          @arg @ref LL_PWR_VDDK_LEVEL_0
  *          @arg @ref LL_PWR_VDDK_LEVEL_1
  *          @arg @ref LL_PWR_VDDK_LEVEL_2
  *          @arg @ref LL_PWR_VDDK_LEVEL_3
  *          @arg @ref LL_PWR_VDDK_LEVEL_4
  *          @arg @ref LL_PWR_VDDK_LEVEL_5
  *          @arg @ref LL_PWR_VDDK_LEVEL_6
  *          @arg @ref LL_PWR_VDDK_LEVEL_7
  * @retval None
  */
__STATIC_INLINE void LL_PWR_SetVDDKLevel(uint32_t Level)
{
  MODIFY_REG(PWR->CTLR, PWR_CTLR_LDO_VDDK_Msk, Level);
}

/**
  * @brief  Get the raw trim code of the digital core supply.
  * @rmtoll CTLR         LDO_VDDK         LL_PWR_GetVDDKLevel
  * @retval An encoded value of @ref PWR_LL_EC_VDDK_LEVEL (not a voltage).
  */
__STATIC_INLINE uint32_t LL_PWR_GetVDDKLevel(void)
{
  return READ_BIT(PWR->CTLR, PWR_CTLR_LDO_VDDK_Msk);
}

/**
  * @brief  Set the raw trim code of the internal analog supply.
  * @note   The register reset trim code is 3. The reference manual does not
  *         specify a voltage/frequency mapping for these codes. Use only a
  *         manufacturer-qualified setting for the application.
  * @rmtoll CTLR         LDO_VDD12A         LL_PWR_SetVDD12ALevel
  * @param  Level This parameter can be one of the following values:
  *          @arg @ref LL_PWR_VDD12A_LEVEL_0
  *          @arg @ref LL_PWR_VDD12A_LEVEL_1
  *          @arg @ref LL_PWR_VDD12A_LEVEL_2
  *          @arg @ref LL_PWR_VDD12A_LEVEL_3
  *          @arg @ref LL_PWR_VDD12A_LEVEL_4
  *          @arg @ref LL_PWR_VDD12A_LEVEL_5
  *          @arg @ref LL_PWR_VDD12A_LEVEL_6
  *          @arg @ref LL_PWR_VDD12A_LEVEL_7
  * @retval None
  */
__STATIC_INLINE void LL_PWR_SetVDD12ALevel(uint32_t Level)
{
  MODIFY_REG(PWR->CTLR, PWR_CTLR_LDO_VDD12A_Msk, Level);
}

/**
  * @brief  Get the raw trim code of the internal analog supply.
  * @rmtoll CTLR         LDO_VDD12A         LL_PWR_GetVDD12ALevel
  * @retval An encoded value of @ref PWR_LL_EC_VDD12A_LEVEL (not a voltage).
  */
__STATIC_INLINE uint32_t LL_PWR_GetVDD12ALevel(void)
{
  return READ_BIT(PWR->CTLR, PWR_CTLR_LDO_VDD12A_Msk);
}

/**
  * @}
  */

/** @defgroup PWR_LL_EF_FLAG_Management FLAG Management
  * @{
  */
/**
  * @brief  Get the wakeup flag.
  * @rmtoll CSR         WUF         LL_PWR_IsActiveFlag_WU
  * @retval State of bit (1 or 0).
  */
__STATIC_INLINE uint32_t LL_PWR_IsActiveFlag_WU(void)
{
  return ((READ_BIT(PWR->CSR, PWR_CSR_WUF_Msk) == PWR_CSR_WUF_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Get the Standby flag.
  * @rmtoll CSR         SBF         LL_PWR_IsActiveFlag_SB
  * @retval State of bit (1 or 0).
  */
__STATIC_INLINE uint32_t LL_PWR_IsActiveFlag_SB(void)
{
  return ((READ_BIT(PWR->CSR, PWR_CSR_SBF_Msk) == PWR_CSR_SBF_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Get the PVD output flag.
  * @note   Valid only when PVD is enabled. A value of 1 indicates that the
  *         monitored supply is below the selected threshold.
  * @rmtoll CSR         PVDO         LL_PWR_IsActiveFlag_PVDO
  * @retval State of bit (1 or 0).
  */
__STATIC_INLINE uint32_t LL_PWR_IsActiveFlag_PVDO(void)
{
  return ((READ_BIT(PWR->CSR, PWR_CSR_PVDO_Msk) == PWR_CSR_PVDO_Msk) ? 1UL : 0UL);
}

/**
  * @brief  Clear the Standby flag.
  * @note   CWUF and CSBF read as zero. Writing one issues the clear command.
  * @rmtoll CTLR         CSBF         LL_PWR_ClearFlag_SB
  * @retval None
  */
__STATIC_INLINE void LL_PWR_ClearFlag_SB(void)
{
  SET_BIT(PWR->CTLR, PWR_CTLR_CSBF_Msk);
}

/**
  * @brief  Clear the wakeup flag.
  * @note   CWUF and CSBF read as zero. Writing one issues the clear command.
  * @note   The hardware clears WUF after two system clock cycles.
  * @rmtoll CTLR         CWUF         LL_PWR_ClearFlag_WU
  * @retval None
  */
__STATIC_INLINE void LL_PWR_ClearFlag_WU(void)
{
  SET_BIT(PWR->CTLR, PWR_CTLR_CWUF_Msk);
}

/**
  * @}
  */

#if defined(USE_FULL_LL_DRIVER)
/** @defgroup PWR_LL_EF_Init Initialization and De-initialization
  * @{
  */
ErrorStatus LL_PWR_DeInit(void);
/**
  * @}
  */
#endif /* USE_FULL_LL_DRIVER */

/**
  * @}
  */
/**
  * @}
  */
#endif /* defined(PWR) */
/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __CH32V407_LL_PWR_H */
