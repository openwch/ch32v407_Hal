/**
  ******************************************************************************
  * @file    ch32v407_hal_pwr.c
  * @author  MCU Application Team
  * @brief   PWR HAL module driver.
  *          This file provides firmware functions to manage the following
  *          functionalities of the CH32V407 Power Controller (PWR) peripheral:
  *           + Peripheral de-initialization and backup-domain access control
  *           + Programmable voltage detector and wake-up pin configuration
  *           + Sleep, Stop and Standby mode entry and RAM retention control
  *           + Supply voltage configuration and interrupt/event handling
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
  @verbatim
  ==============================================================================
                    ##### PWR Peripheral features #####
  ==============================================================================
  [..]
    The CH32V407 Power Controller (PWR) provides the following features:
    (+) Programmable voltage detector (PVD) with four detection levels and EXTI
        interrupt/event generation on the selected rising and/or falling edges.
    (+) Write access control for the backup domain and wake-up pin control.
    (+) Sleep, Stop and Standby low-power modes.
    (+) Main or low-power regulator selection in Stop mode, including RAM
        low-voltage operation with the low-power regulator.
    (+) Standby RAM retention with VDD or VBAT supply and normal or low-voltage
        operation for the retained RAM region.
    (+) VDD18 supply enable/disable and voltage selection, and VDDK/VDD12A trim
        configuration.
    (+) Wake-up, Standby and PVD status flag management.

                     ##### How to use this driver #####
  ==============================================================================
  [..]
    (#) Enable the PWR peripheral clock using __HAL_RCC_PWR_CLK_ENABLE().

    (#) Configure the voltage detector using HAL_PWR_ConfigPVD() and enable it
        using HAL_PWR_EnablePVD(). Select the detection level and the EXTI mode
        through the PVDLevel and Mode members of PWR_PVDTypeDef.
        (++) For interrupt mode, configure and enable PVD_IRQn in the interrupt
             controller and call HAL_PWR_PVD_IRQHandler() from the IRQ handler.
        (++) Implement HAL_PWR_PVDCallback() to handle the PVD interrupt event.
        (++) Event mode generates an EXTI event and does not itself invoke the
             interrupt callback.

    (#) Enable backup-domain write access using HAL_PWR_EnableBkUpAccess() before
        modifying protected backup-domain registers. Disable access afterwards
        using HAL_PWR_DisableBkUpAccess() when it is no longer required.

    (#) Configure the intended wake-up sources before entering a low-power mode.
        Enable the wake-up pin with HAL_PWR_EnableWakeUpPin() when required.
        Suspend the application's periodic tick before low-power entry when it
        would cause unwanted wake-ups, and resume it after returning.

    (#) Enter Sleep with HAL_PWR_EnterSLEEPMode(), or Stop with
        HAL_PWR_EnterSTOPMode(), selecting WFI or WFE as appropriate.
        (++) Sleep mode does not change the regulator configuration.
        (++) Restore the system clock after Stop before using timing-dependent
             peripherals.
        (++) HAL_PWR_EnterSTOPMode_RAM_LV() requires
             PWR_LOWPOWERREGULATOR_ON for RAM low-voltage operation.

    (#) Enter ordinary Standby using HAL_PWR_EnterSTANDBYMode(). This entry point
        explicitly selects no RAM retention. Standby wake-up normally causes
        a reset rather than returning to the instruction after the call.

    (#) Select a retained-RAM Standby entry point when RAM must be preserved:
        (++) HAL_PWR_EnterSTANDBYMode_RAM() for VDD retention.
        (++) HAL_PWR_EnterSTANDBYMode_RAM_LV() for VDD low-voltage retention.
        (++) HAL_PWR_EnterSTANDBYMode_RAM_VBAT_EN() for VBAT retention.
        (++) HAL_PWR_EnterSTANDBYMode_RAM_LV_VBAT_EN() for VBAT low-voltage retention.
        Retention applies to 0x20000000..0x20007FFF. Reserve retained objects in
        a NOLOAD section excluded from startup .bss clearing and .data copying.

    (#) Control VDD18 using HAL_PWR_EnableVDD18(), HAL_PWR_DisableVDD18() and
        HAL_PWR_ConfigVDD18(). Do not disable or change the supply while using
        PSRAM powered by VDD18.

    (#) Configure VDDK/VDD12A using HAL_PWR_ConfigVDDK() and HAL_PWR_ConfigVDD12A().
        Parameters are hardware trim codes; the driver does not infer an
        undocumented code-to-voltage or code-to-clock-frequency mapping.

    (#) Read flags using __HAL_PWR_GET_FLAG(). Clear only the wake-up and Standby
        flags using __HAL_PWR_CLEAR_FLAG(); the PVD output flag is read-only.

    (#) HAL_PWR_DeInit() resets the PWR peripheral without resetting the backup
        domain. The three Standby RAM-retention control bits are not cleared
        by the peripheral reset signal.
  @endverbatim
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_hal.h"

#ifdef HAL_PWR_MODULE_ENABLED
/** @addtogroup CH32V407_HAL_Driver
  * @{
  */
/** @addtogroup PWR
  * @{
  */

/* Exported functions --------------------------------------------------------*/
/**
  * @brief  Reset the PWR peripheral.
  * @note   Peripheral reset leaves R32KSTY, R32KVBAT and RAMLV unchanged.
  *         This function does not reset the backup domain.
  * @retval None
  */
void HAL_PWR_DeInit(void)
{
  __HAL_RCC_PWR_FORCE_RESET();
  __HAL_RCC_PWR_RELEASE_RESET();
}

/**
  * @brief  Enable write access to the backup domain.
  * @retval None
  */
void HAL_PWR_EnableBkUpAccess(void)
{
  SET_BIT(PWR->CTLR, PWR_CTLR_DBP_Msk);
}

/**
  * @brief  Disable write access to the backup domain.
  * @retval None
  */
void HAL_PWR_DisableBkUpAccess(void)
{
  CLEAR_BIT(PWR->CTLR, PWR_CTLR_DBP_Msk);
}

/**
  * @brief  Enable PVD.
  * @retval None
  */
void HAL_PWR_EnablePVD(void)
{
  SET_BIT(PWR->CTLR, PWR_CTLR_PVDE_Msk);
}

/**
  * @brief  Disable PVD.
  * @retval None
  */
void HAL_PWR_DisablePVD(void)
{
  CLEAR_BIT(PWR->CTLR, PWR_CTLR_PVDE_Msk);
}

/**
  * @brief  Enable the standby wake-up pin.
  * @param  WakeUpPinx PWR_WAKEUP_PIN1.
  * @retval None
  */
void HAL_PWR_EnableWakeUpPin(uint32_t WakeUpPinx)
{
  assert_param(IS_PWR_WAKEUP_PIN(WakeUpPinx));
  SET_BIT(PWR->CSR, WakeUpPinx);
}

/**
  * @brief  Disable the standby wake-up pin.
  * @param  WakeUpPinx PWR_WAKEUP_PIN1.
  * @retval None
  */
void HAL_PWR_DisableWakeUpPin(uint32_t WakeUpPinx)
{
  assert_param(IS_PWR_WAKEUP_PIN(WakeUpPinx));
  CLEAR_BIT(PWR->CSR, WakeUpPinx);
}

/**
  * @brief  Configure the PVD threshold and EXTI line 16.
  * @param  sConfigPVD Pointer to the PVD configuration.
  * @retval None
  */
void HAL_PWR_ConfigPVD(PWR_PVDTypeDef *sConfigPVD)
{
  assert_param(sConfigPVD != NULL);
  if (sConfigPVD == NULL)
  {
    return;
  }
  assert_param(IS_PWR_PVD_LEVEL(sConfigPVD->PVDLevel));
  assert_param(IS_PWR_PVD_MODE(sConfigPVD->Mode));
  MODIFY_REG(PWR->CTLR, PWR_CTLR_PLS_Msk, sConfigPVD->PVDLevel);
  __HAL_PWR_PVD_EXTI_DISABLE_IT();
  __HAL_PWR_PVD_EXTI_DISABLE_EVENT();
  __HAL_PWR_PVD_EXTI_DISABLE_RISING_EDGE();
  __HAL_PWR_PVD_EXTI_DISABLE_FALLING_EDGE();
  if ((sConfigPVD->Mode & 0x00010000U) != 0U)
  {
    __HAL_PWR_PVD_EXTI_ENABLE_IT();
  }
  if ((sConfigPVD->Mode & 0x00020000U) != 0U)
  {
    __HAL_PWR_PVD_EXTI_ENABLE_EVENT();
  }
  if ((sConfigPVD->Mode & 0x00000001U) != 0U)
  {
    __HAL_PWR_PVD_EXTI_ENABLE_RISING_EDGE();
  }
  if ((sConfigPVD->Mode & 0x00000002U) != 0U)
  {
    __HAL_PWR_PVD_EXTI_ENABLE_FALLING_EDGE();
  }
}

/**
  * @brief  Handle the PVD interrupt.
  * @retval None
  */
void HAL_PWR_PVD_IRQHandler(void)
{
  if ((__HAL_PWR_PVD_EXTI_GET_FLAG() != 0U) && (READ_BIT(EXTI->INTENR, PWR_PVD_EXTI_LINE) != 0U))
  {
    __HAL_PWR_PVD_EXTI_CLEAR_FLAG();
    HAL_PWR_PVDCallback();
  }
}

/**
  * @brief  PVD callback.
  * @retval None
  */
__weak void HAL_PWR_PVDCallback(void)
{
  /* This function can be implemented in the user application. */
}

/**
  * @brief  Enter Sleep mode.
  * @param  SLEEPEntry PWR_SLEEPENTRY_WFI or PWR_SLEEPENTRY_WFE.
  * @retval None
  */
void HAL_PWR_EnterSLEEPMode(uint8_t SLEEPEntry)
{
  assert_param(IS_PWR_SLEEP_ENTRY(SLEEPEntry));
  CLEAR_BIT(NVIC->SCTLR, PFIC_SCTLR_SLEEPDEEP_Msk);
  CLEAR_BIT(PWR->CTLR, PWR_CTLR_PDDS_Msk);
  if (SLEEPEntry == PWR_SLEEPENTRY_WFI)
  {
    __WFI();
  }
  else
  {
    __WFE();
  }
}

/**
  * @brief  Enter Stop mode.
  * @note   Restore the system clock after wake-up. RAMLV is explicitly selected on each entry.
  * @param  Regulator PWR_MAINREGULATOR_ON or PWR_LOWPOWERREGULATOR_ON.
  * @param  STOPEntry PWR_STOPENTRY_WFI or PWR_STOPENTRY_WFE.
  * @retval None
  */
void HAL_PWR_EnterSTOPMode(uint32_t Regulator, uint8_t STOPEntry)
{
  assert_param(IS_PWR_REGULATOR(Regulator));
  assert_param(IS_PWR_STOP_ENTRY(STOPEntry));
  MODIFY_REG(PWR->CTLR, PWR_CTLR_PDDS_Msk | PWR_CTLR_LPDS_Msk | PWR_CTLR_RAMLV_Msk, Regulator);
  SET_BIT(NVIC->SCTLR, PFIC_SCTLR_SLEEPDEEP_Msk);
  if (STOPEntry == PWR_STOPENTRY_WFI)
  {
    __WFI();
  }
  else
  {
    __WFE();
  }
  CLEAR_BIT(NVIC->SCTLR, PFIC_SCTLR_SLEEPDEEP_Msk);
}

/**
  * @brief  Enter Standby mode without RAM retention.
  * @note   R32KSTY, R32KVBAT and RAMLV are cleared to select no RAM retention.
  * @retval None
  */
void HAL_PWR_EnterSTANDBYMode(void)
{
  MODIFY_REG(PWR->CTLR, PWR_CTLR_R32KSTY_Msk | PWR_CTLR_R32KVBAT_Msk | PWR_CTLR_RAMLV_Msk | PWR_CTLR_LPDS_Msk,
             PWR_CTLR_PDDS_Msk | PWR_CTLR_CWUF_Msk);
  SET_BIT(NVIC->SCTLR, PFIC_SCTLR_SLEEPDEEP_Msk);
  __WFI();
}

/**
  * @brief  Enable VDD18.
  * @retval None
  */
void HAL_PWR_EnableVDD18(void)
{
  SET_BIT(PWR->CTLR, PWR_CTLR_LDO18_EN_Msk);
}

/**
  * @brief  Disable VDD18.
  * @retval None
  */
void HAL_PWR_DisableVDD18(void)
{
  CLEAR_BIT(PWR->CTLR, PWR_CTLR_LDO18_EN_Msk);
}

/**
  * @brief  Enter Stop mode with RAM low-voltage retention.
  * @note   Restore the system clock after wake-up. RAMLV is explicitly selected on each entry.
  * @param  Regulator Must be PWR_LOWPOWERREGULATOR_ON.
  * @param  STOPEntry PWR_STOPENTRY_WFI or PWR_STOPENTRY_WFE.
  * @retval None
  */
void HAL_PWR_EnterSTOPMode_RAM_LV(uint32_t Regulator, uint8_t STOPEntry)
{
  assert_param(IS_PWR_REGULATOR(Regulator));
  assert_param(IS_PWR_STOP_ENTRY(STOPEntry));
  assert_param(Regulator == PWR_LOWPOWERREGULATOR_ON);
  MODIFY_REG(PWR->CTLR, PWR_CTLR_PDDS_Msk | PWR_CTLR_LPDS_Msk | PWR_CTLR_RAMLV_Msk, Regulator | PWR_CTLR_RAMLV_Msk);
  SET_BIT(NVIC->SCTLR, PFIC_SCTLR_SLEEPDEEP_Msk);
  if (STOPEntry == PWR_STOPENTRY_WFI)
  {
    __WFI();
  }
  else
  {
    __WFE();
  }
  CLEAR_BIT(NVIC->SCTLR, PFIC_SCTLR_SLEEPDEEP_Msk);
}

/**
  * @brief  Enter Standby mode with normal-voltage SRAM retention from VDD.
  * @note   Retention is explicitly selected; retained RAM must also be excluded from startup zero initialization.
  * @retval None
  */
void HAL_PWR_EnterSTANDBYMode_RAM(void)
{
  MODIFY_REG(PWR->CTLR, PWR_CTLR_R32KSTY_Msk | PWR_CTLR_R32KVBAT_Msk | PWR_CTLR_RAMLV_Msk | PWR_CTLR_LPDS_Msk,
             PWR_CTLR_PDDS_Msk | PWR_CTLR_CWUF_Msk | PWR_CTLR_R32KSTY_Msk);
  SET_BIT(NVIC->SCTLR, PFIC_SCTLR_SLEEPDEEP_Msk);
  __WFI();
}

/**
  * @brief  Enter Standby mode with low-voltage SRAM retention from VDD.
  * @note   Retention is explicitly selected; retained RAM must also be excluded from startup zero initialization..
  * @retval None
  */
void HAL_PWR_EnterSTANDBYMode_RAM_LV(void)
{
  MODIFY_REG(PWR->CTLR, PWR_CTLR_R32KSTY_Msk | PWR_CTLR_R32KVBAT_Msk | PWR_CTLR_RAMLV_Msk | PWR_CTLR_LPDS_Msk,
             PWR_CTLR_PDDS_Msk | PWR_CTLR_CWUF_Msk | PWR_CTLR_R32KSTY_Msk | PWR_CTLR_RAMLV_Msk | PWR_CTLR_LPDS_Msk);
  SET_BIT(NVIC->SCTLR, PFIC_SCTLR_SLEEPDEEP_Msk);
  __WFI();
}

/**
  * @brief  Enter Standby mode with normal-voltage SRAM retention from VBAT.
  * @note   Retention is explicitly selected; retained RAM must also be excluded from startup zero initialization.
  * @retval None
  */
void HAL_PWR_EnterSTANDBYMode_RAM_VBAT_EN(void)
{
  MODIFY_REG(PWR->CTLR, PWR_CTLR_R32KSTY_Msk | PWR_CTLR_R32KVBAT_Msk | PWR_CTLR_RAMLV_Msk | PWR_CTLR_LPDS_Msk,
             PWR_CTLR_PDDS_Msk | PWR_CTLR_CWUF_Msk | PWR_CTLR_R32KVBAT_Msk);
  SET_BIT(NVIC->SCTLR, PFIC_SCTLR_SLEEPDEEP_Msk);
  __WFI();
}

/**
  * @brief  Enter Standby mode with low-voltage SRAM retention from VBAT.
  * @note   Retention is explicitly selected; retained RAM must also be excluded from startup zero initialization.
  * @retval None
  */
void HAL_PWR_EnterSTANDBYMode_RAM_LV_VBAT_EN(void)
{
  MODIFY_REG(PWR->CTLR, PWR_CTLR_R32KSTY_Msk | PWR_CTLR_R32KVBAT_Msk | PWR_CTLR_RAMLV_Msk | PWR_CTLR_LPDS_Msk,
             PWR_CTLR_PDDS_Msk | PWR_CTLR_CWUF_Msk | PWR_CTLR_R32KVBAT_Msk | PWR_CTLR_RAMLV_Msk | PWR_CTLR_LPDS_Msk);
  SET_BIT(NVIC->SCTLR, PFIC_SCTLR_SLEEPDEEP_Msk);
  __WFI();
}

/**
  * @brief  Configure the PSRAM supply voltage.
  * @param  Level PWR_VDD18_LEVEL_0 (1.8 V) or PWR_VDD18_LEVEL_1 (1.9 V).
  * @retval None
  */
void HAL_PWR_ConfigVDD18(uint32_t Level)
{
  assert_param((Level == PWR_VDD18_LEVEL_0) || (Level == PWR_VDD18_LEVEL_1));
  /* Do not echo the write-one-to-clear LOCKUP reset flag. */
  MODIFY_REG(EXTEND->CTR, EXTEND_CTR_LDO18_ADJ_Msk | EXTEND_CTR_LKUPRST_Msk, Level);
}

/**
  * @brief  Configure the digital core trim code.
  * @note   Raw trim code only; no undocumented code-to-voltage or frequency mapping is assumed.
  * @param  Level PWR_VDDK_LEVEL_0 through PWR_VDDK_LEVEL_7.
  * @retval None
  */
void HAL_PWR_ConfigVDDK(uint32_t Level)
{
  assert_param((Level & ~PWR_CTLR_LDO_VDDK_Msk) == 0U);
  MODIFY_REG(PWR->CTLR, PWR_CTLR_LDO_VDDK_Msk, Level);
}

/**
  * @brief  Configure the internal analog supply trim code.
  * @note   Raw trim code only; no undocumented code-to-voltage or frequency mapping is assumed.
  * @param  Level PWR_VDD12A_LEVEL_0 through PWR_VDD12A_LEVEL_7.
  * @retval None
  */
void HAL_PWR_ConfigVDD12A(uint32_t Level)
{
  assert_param((Level & ~PWR_CTLR_LDO_VDD12A_Msk) == 0U);
  MODIFY_REG(PWR->CTLR, PWR_CTLR_LDO_VDD12A_Msk, Level);
}

/** @} */
/** @} */
#endif /* HAL_PWR_MODULE_ENABLED */
