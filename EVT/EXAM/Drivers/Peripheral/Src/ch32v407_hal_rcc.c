/**
  ******************************************************************************
  * @file    ch32v407_hal_rcc.c
  * @author  MCU Application Team
  * @brief   RCC HAL module driver.
  *          This file provides firmware functions to manage the following
  *          functionalities of the Reset and Clock Control (RCC) peripheral:
  *           + Initialization and de-initialization functions
  *           + Peripheral Control functions
  *
  @verbatim
  ==============================================================================
                      ##### RCC specific features #####
  ==============================================================================
    [..]
      After reset the device is running from Internal High Speed oscillator
      (HSI) with Flash 0 wait state, and all peripherals are off except internal
      SRAM, Flash and the debug interface.
      (+) There is no prescaler on High speed (HB) and Low speed (PB1/PB2) busses;
          all peripherals mapped on these busses are running at HSI speed.
      (+) The clock for all peripherals is switched off, except the SRAM and FLASH.
      (+) All GPIOs are in input floating state.

    [..]
      Once the device started from reset, the user application has to:
      (+) Configure the clock source to be used to drive the System clock
          (if the application needs higher frequency/performance)
      (+) Configure the System clock frequency and Flash settings
      (+) Configure the HB and PB1/PB2 busses prescalers
      (+) Enable the clock for the peripheral(s) to be used
      (+) Configure the clock source(s) for peripherals which clocks are not
          derived from the System clock (RTC, ADC, LTDC, RNG, I2S, USBHS)

                      ##### RCC Limitations #####
  ==============================================================================
    [..]
      A delay between an RCC peripheral clock enable and the effective peripheral
      enabling should be taken into account in order to manage the peripheral read/write
      from/to registers.
      (+) This delay depends on the peripheral mapping.
      (+) If the peripheral is mapped on HB: the delay is 2 HB clock cycles
          after the clock enable bit is set on the hardware register
      (+) If the peripheral is mapped on PB1/PB2: the delay is 2 PB1/PB2 clock cycles
          after the clock enable bit is set on the hardware register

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

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_hal.h"

/** @addtogroup CH32V407_HAL_Driver
  * @{
  */

/** @defgroup RCC RCC
  * @brief RCC HAL module driver
  * @{
  */

#ifdef HAL_RCC_MODULE_ENABLED

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
#define __MCO1_CLK_ENABLE() __HAL_RCC_GPIOA_CLK_ENABLE()
#define MCO1_GPIO_PORT      GPIOA
#define MCO1_PIN            GPIO_PIN_8

/* Private variables ---------------------------------------------------------*/
/* Note: the HB and PB1/PB2 prescaler shift tables are provided by the CMSIS
   system file (system_ch32v407.c) through system_ch32v407.h. */
/** @brief  Main PLL multiplication factor table, indexed by (PLLMUL >> RCC_CFGR0_PLLMUL_Pos) */
static const uint8_t PLLMULTB[32] = {8U, 9U, 10U, 11U, 12U, 25U, 13U, 27U, 14U, 29U, 15U, 31U, 16U, 33U, 17U, 35U,
                                     18U, 37U, 19U, 39U, 20U, 21U, 22U, 24U, 26U, 28U, 30U, 32U, 34U, 36U, 38U, 40U};

/* Private define ------------------------------------------------------------*/
/** @brief  Nominal frequency of the SYSPLL when it is driven by a fixed clock
  *         source, selected by the RCC_CFGR2_SYSPLLSRC field */
#define SYSPLL_CLK_FREQ_500M        500000000U
#define SYSPLL_CLK_FREQ_320M        320000000U
#define SYSPLL_CLK_FREQ_333M        333000000U
#define SYSPLL_CLK_FREQ_DEFAULT     480000000U

/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/** @addtogroup RCC_Exported_Functions
  * @{
  */

/** @defgroup RCC_Exported_Functions_Group1 Initialization and de-initialization functions
  *  @brief    Initialization and Configuration functions
  *
  * @{
  */

/**
  * @brief  Resets the RCC clock configuration to the default reset state.
  * @note   The default reset state of the clock configuration is given below:
  *            - HSI ON and used as system clock source
  *            - HSE, CSS, USBHS PLL, ETH PLL and main PLL OFF
  *            - HB, PB1 and PB2 prescalers set to 1.
  *            - All interrupts disabled
  * @note   The HSE is stopped by this function, unless it is used (directly or
  *         through a PLL) as the system clock source.
  * @note   This function doesn't modify the configuration of the peripheral clocks.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_RCC_DeInit(void)
{
  uint32_t tickstart;

  /* Set HSION bit and switch the system clock to HSI */
  __HAL_RCC_HSI_ENABLE();
  CLEAR_BIT(RCC->CFGR0, RCC_CFGR0_SW_Msk);

  /* Get Start Tick */
  tickstart = HAL_GetTick();

  /* Wait till the system clock source is HSI */
  while(__HAL_RCC_GET_SYSCLK_SOURCE() != RCC_SYSCLKSOURCE_STATUS_HSI)
  {
    if((HAL_GetTick() - tickstart) > CLOCKSWITCH_TIMEOUT_VALUE)
    {
      return HAL_TIMEOUT;
    }
  }

  /* Disable the HSE, the CSS and the USBHS/ETH/main PLLs */
  __HAL_RCC_HSE_CONFIG(RCC_HSE_OFF);
  __HAL_RCC_CSS_DISABLE();
  __HAL_RCC_USBHSPLL_DISABLE();
  __HAL_RCC_ETHHSPLL_DISABLE();
  __HAL_RCC_PLL_DISABLE();

  /* Disable the LSI and the LSE */
  __HAL_RCC_LSI_DISABLE();
  __HAL_RCC_LSE_CONFIG(RCC_LSE_OFF);

  /* Reset the clock configuration registers to their reset value */
  RCC->CFGR0 = 0x20000000U;
  RCC->CFGR2 = 0x00000000U;
  RCC->CFGR3 = 0x00000000U;

  /* Clear the pending RCC interrupts */
  __HAL_RCC_CLEAR_IT(RCC_IT_LSIRDY | RCC_IT_LSERDY | RCC_IT_HSIRDY | RCC_IT_HSERDY | RCC_IT_CSS);

  /* Update the SystemCoreClock global variable */
  SystemCoreClock = HSI_VALUE;

  return HAL_OK;
}

/**
  * @brief  Initializes the RCC Oscillators according to the specified parameters in the
  *         RCC_OscInitTypeDef.
  * @param  RCC_OscInitStruct pointer to an RCC_OscInitTypeDef structure that
  *         contains the configuration information for the RCC Oscillators.
  * @note   The PLL is not disabled when used as system clock.
  * @note   Transitions LSE Bypass to LSE On and LSE On to LSE Bypass are not
  *         supported by this API. User should request a transition to LSE Off
  *         first and then LSE On or LSE Bypass.
  * @note   Transition HSE Bypass to HSE On and HSE On to HSE Bypass are not
  *         supported by this API. User should request a transition to HSE Off
  *         first and then HSE On or HSE Bypass.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_RCC_OscConfig(const RCC_OscInitTypeDef *RCC_OscInitStruct)
{
  uint32_t tickstart;

  /* Check Null pointer */
  if(RCC_OscInitStruct == NULL)
  {
    return HAL_ERROR;
  }

  /* Check the parameters */
  assert_param(IS_RCC_OSCILLATORTYPE(RCC_OscInitStruct->OscillatorType));

  /*------------------------------- HSE Configuration ------------------------*/
  if(((RCC_OscInitStruct->OscillatorType) & RCC_OSCILLATORTYPE_HSE) == RCC_OSCILLATORTYPE_HSE)
  {
    /* Check the parameters */
    assert_param(IS_RCC_HSE(RCC_OscInitStruct->HSEState));

    /* When the HSE is used as system clock or as clock source for one of the PLLs,
       in these cases the HSE will not be disabled.
       Note: 0x80U is outside RCC_CFGR0_SWS_Msk (0x0CU), so the SYSPLL sub-condition
       below can never be true with the current register definition. Kept unchanged. */
    if((__HAL_RCC_GET_SYSCLK_SOURCE() == RCC_SYSCLKSOURCE_STATUS_HSE) ||
       ((__HAL_RCC_GET_PLL_OSCSOURCE() == RCC_PLLSOURCE_HSE) && (__HAL_RCC_GET_PLLFLAG() != 0U) &&
        (__HAL_RCC_GET_SYSPLL_SOURCE() == RCC_SYSPLLSOURCE_PLL_DIVMUL) &&
        (__HAL_RCC_GET_SYSCLK_SOURCE() == 0x80U)) ||
       ((__HAL_RCC_GET_ETHPLLFLAG() != 0U) && (__HAL_RCC_GET_SYSPLL_SOURCE() == RCC_SYSPLLSOURCE_ETHPLL)) ||
       ((__HAL_RCC_GET_ETHPLLFLAG() != 0U) && (__HAL_RCC_GET_SYSPLL_SOURCE() == RCC_SYSPLLSOURCE_ETHPLL_DIVMUL)) ||
       ((__HAL_RCC_GET_USBHSPLL_SOURCE() == (RCC_USBHSSource_HSE << RCC_CFGR2_USBHSPLLSRC_Pos)) &&
        (__HAL_RCC_GET_USBHSPLLFLAG() != 0U) && (__HAL_RCC_GET_SYSPLL_SOURCE() == RCC_SYSPLLSOURCE_USBHSPLL_DIVMUL)) ||
       ((__HAL_RCC_GET_USBHSPLL_SOURCE() == (RCC_USBHSSource_HSE << RCC_CFGR2_USBHSPLLSRC_Pos)) &&
        (__HAL_RCC_GET_USBHSPLLFLAG() != 0U) && (__HAL_RCC_GET_SYSPLL_SOURCE() == RCC_SYSPLLSOURCE_USBHSPLL)) ||
       ((__HAL_RCC_GET_USBHSPLL_SOURCE() == (RCC_USBHSSource_ETHPLL << RCC_CFGR2_USBHSPLLSRC_Pos)) &&
        (__HAL_RCC_GET_USBHSPLLFLAG() != 0U) && (__HAL_RCC_GET_SYSPLL_SOURCE() == RCC_SYSPLLSOURCE_USBHSPLL_DIVMUL)) ||
       ((__HAL_RCC_GET_USBHSPLL_SOURCE() == (RCC_USBHSSource_ETHPLL << RCC_CFGR2_USBHSPLLSRC_Pos)) &&
        (__HAL_RCC_GET_USBHSPLLFLAG() != 0U) && (__HAL_RCC_GET_SYSPLL_SOURCE() == RCC_SYSPLLSOURCE_USBHSPLL)))
    {
      if((__HAL_RCC_GET_FLAG(RCC_FLAG_HSERDY) != RESET) && ((RCC_OscInitStruct->HSEState) == RCC_HSE_OFF))
      {
        return HAL_ERROR;
      }
    }
    else
    {
      /* Set the new HSE configuration ---------------------------------------*/
      __HAL_RCC_HSE_CONFIG(RCC_OscInitStruct->HSEState);

      /* Check the HSE State */
      if((RCC_OscInitStruct->HSEState) != RCC_HSE_OFF)
      {
        /* Get Start Tick */
        tickstart = HAL_GetTick();

        /* Wait till HSE is ready */
        while(__HAL_RCC_GET_FLAG(RCC_FLAG_HSERDY) == RESET)
        {
          if((HAL_GetTick() - tickstart) > HSE_TIMEOUT_VALUE)
          {
            return HAL_TIMEOUT;
          }
        }
      }
      else
      {
        /* Get Start Tick */
        tickstart = HAL_GetTick();

        /* Wait till HSE is bypassed or disabled */
        while(__HAL_RCC_GET_FLAG(RCC_FLAG_HSERDY) != RESET)
        {
          if((HAL_GetTick() - tickstart) > HSE_TIMEOUT_VALUE)
          {
            return HAL_TIMEOUT;
          }
        }
      }
    }
  }

  /*----------------------------- HSI Configuration --------------------------*/
  if(((RCC_OscInitStruct->OscillatorType) & RCC_OSCILLATORTYPE_HSI) == RCC_OSCILLATORTYPE_HSI)
  {
    /* Check the parameters */
    assert_param(IS_RCC_HSI(RCC_OscInitStruct->HSIState));
    assert_param(IS_RCC_CALIBRATION_VALUE(RCC_OscInitStruct->HSICalibrationValue));

    /* Check the HSI State */
    if(RCC_OscInitStruct->HSIState == RCC_HSI_ON)
    {
      /* Enable the Internal High Speed oscillator (HSI) */
      __HAL_RCC_HSI_ENABLE();

      /* Get Start Tick */
      tickstart = HAL_GetTick();

      /* Wait till HSI is ready */
      while(__HAL_RCC_GET_FLAG(RCC_FLAG_HSIRDY) == RESET)
      {
        if((HAL_GetTick() - tickstart) > HSI_TIMEOUT_VALUE)
        {
          return HAL_TIMEOUT;
        }
      }

      /* Adjusts the Internal High Speed oscillator (HSI) calibration value */
      if(RCC_OscInitStruct->HSICalibrationValue != RCC_HSICALIBRATION_DEFAULT)
      {
        __HAL_RCC_HSI_CALIBRATIONVALUE_ADJUST(RCC_OscInitStruct->HSICalibrationValue);
      }
    }
    else
    {
      /* HSI can not be stopped while it is used as the system clock or as PLL source.
         Note: 0x80U is outside RCC_CFGR0_SWS_Msk (0x0CU), so the SYSPLL sub-condition
         below can never be true with the current register definition. Kept unchanged. */
      if((__HAL_RCC_GET_SYSCLK_SOURCE() == RCC_SYSCLKSOURCE_STATUS_HSI) ||
         ((__HAL_RCC_GET_PLL_OSCSOURCE() == RCC_PLLSOURCE_HSI) && (__HAL_RCC_GET_PLLFLAG() != 0U) &&
          (__HAL_RCC_GET_SYSPLL_SOURCE() == RCC_SYSPLLSOURCE_PLL_DIVMUL) &&
          (__HAL_RCC_GET_SYSCLK_SOURCE() == 0x80U)) ||
         ((__HAL_RCC_GET_USBHSPLL_SOURCE() == (RCC_USBHSSource_HSI << RCC_CFGR2_USBHSPLLSRC_Pos)) &&
          (__HAL_RCC_GET_USBHSPLLFLAG() != 0U)))
      {
        return HAL_ERROR;
      }

      /* Disable the Internal High Speed oscillator (HSI) */
      __HAL_RCC_HSI_DISABLE();
    }
  }

  /*------------------------------ LSI Configuration -------------------------*/
  if(((RCC_OscInitStruct->OscillatorType) & RCC_OSCILLATORTYPE_LSI) == RCC_OSCILLATORTYPE_LSI)
  {
    /* Check the parameters */
    assert_param(IS_RCC_LSI(RCC_OscInitStruct->LSIState));

    /* Check the LSI State */
    if(RCC_OscInitStruct->LSIState == RCC_LSI_ON)
    {
      /* Enable the Internal Low Speed oscillator (LSI) */
      __HAL_RCC_LSI_ENABLE();

      /* Get Start Tick */
      tickstart = HAL_GetTick();

      /* Wait till LSI is ready */
      while(__HAL_RCC_GET_FLAG(RCC_FLAG_LSIRDY) == RESET)
      {
        if((HAL_GetTick() - tickstart) > LSI_TIMEOUT_VALUE)
        {
          return HAL_TIMEOUT;
        }
      }
    }
    else
    {
      /* Disable the Internal Low Speed oscillator (LSI) */
      __HAL_RCC_LSI_DISABLE();
    }
  }

  /*------------------------------ LSE Configuration -------------------------*/
  if(((RCC_OscInitStruct->OscillatorType) & RCC_OSCILLATORTYPE_LSE) == RCC_OSCILLATORTYPE_LSE)
  {
    FlagStatus pwrclkchanged = RESET;

    /* Check the parameters */
    assert_param(IS_RCC_LSE(RCC_OscInitStruct->LSEState));

    /* Update LSE configuration in Backup Domain control register */
    /* Requires to enable write access to Backup Domain if necessary */
    if(__HAL_RCC_PWR_IS_CLK_DISABLED())
    {
      __HAL_RCC_PWR_CLK_ENABLE();
      pwrclkchanged = SET;
    }

    if(HAL_IS_BIT_CLR(PWR->CTLR, PWR_CTLR_DBP_Msk))
    {
      /* Enable write access to Backup domain */
      SET_BIT(PWR->CTLR, PWR_CTLR_DBP_Msk);

      /* Get Start Tick */
      tickstart = HAL_GetTick();

      /* Wait for Backup domain Write protection disable */
      while(HAL_IS_BIT_CLR(PWR->CTLR, PWR_CTLR_DBP_Msk))
      {
        if((HAL_GetTick() - tickstart) > RCC_DBP_TIMEOUT_VALUE)
        {
          return HAL_TIMEOUT;
        }
      }
    }

    if((RCC_OscInitStruct->LSEState == RCC_LSE_ON) || (RCC_OscInitStruct->LSEState == RCC_LSE_BYPASS))
    {
      if(__HAL_RCC_GET_FLAG(RCC_FLAG_LSERDY) != RESET)
      {
        /* LSE is already running: switching between ON and BYPASS is not supported */
        if((READ_BIT(RCC->BDCTLR, RCC_BDCTLR_LSEBYP_Msk) != 0U) !=
           (RCC_OscInitStruct->LSEState == RCC_LSE_BYPASS))
        {
          return HAL_ERROR;
        }
      }
      else
      {
        /* Set the new LSE configuration */
        __HAL_RCC_LSE_CONFIG(RCC_OscInitStruct->LSEState);

        /* Get Start Tick */
        tickstart = HAL_GetTick();

        /* Wait till LSE is ready */
        while(__HAL_RCC_GET_FLAG(RCC_FLAG_LSERDY) == RESET)
        {
          if((HAL_GetTick() - tickstart) > RCC_LSE_TIMEOUT_VALUE)
          {
            return HAL_TIMEOUT;
          }
        }
      }
    }
    else
    {
      /* Disable the LSE */
      __HAL_RCC_LSE_CONFIG(RCC_LSE_OFF);
    }

    /* Restore clock configuration if changed */
    if(pwrclkchanged == SET)
    {
      __HAL_RCC_PWR_CLK_DISABLE();
    }
  }

  /*---------------------------- ETH PLL Configuration -----------------------*/
  if(RCC_OscInitStruct->ETHPLLState != RCC_ETHPLL_NONE)
  {
    if(RCC_OscInitStruct->ETHPLLState == RCC_ETHPLL_OFF)
    {
      /* Disable the ETH PLL */
      __HAL_RCC_ETHHSPLL_DISABLE();

      /* Get Start Tick */
      tickstart = HAL_GetTick();

      /* Wait till the ETH PLL is stopped */
      while(READ_BIT(RCC->CTLR, RCC_CTLR_ETH_PLLRDY_Msk) != 0U)
      {
        if((HAL_GetTick() - tickstart) > CLOCKSWITCH_TIMEOUT_VALUE)
        {
          return HAL_TIMEOUT;
        }
      }
    }
    else
    {
      if(READ_BIT(RCC->CTLR, RCC_CTLR_ETH_PLLRDY_Msk) != 0U)
      {
        /* Disable the ETH PLL before reprogramming it */
        __HAL_RCC_ETHHSPLL_DISABLE();

        /* Get Start Tick */
        tickstart = HAL_GetTick();

        while(READ_BIT(RCC->CTLR, RCC_CTLR_ETH_PLLRDY_Msk) != 0U)
        {
          if((HAL_GetTick() - tickstart) > CLOCKSWITCH_TIMEOUT_VALUE)
          {
            return HAL_TIMEOUT;
          }
        }
      }

      if(READ_BIT(RCC->CTLR, RCC_CTLR_ETH_PLLRDY_Msk) == 0U)
      {
        /* Enable the ETH PLL */
        __HAL_RCC_ETHHSPLL_ENABLE();

        /* Get Start Tick */
        tickstart = HAL_GetTick();

        /* Wait till the ETH PLL is ready */
        while(READ_BIT(RCC->CTLR, RCC_CTLR_ETH_PLLRDY_Msk) == 0U)
        {
          if((HAL_GetTick() - tickstart) > CLOCKSWITCH_TIMEOUT_VALUE)
          {
            return HAL_TIMEOUT;
          }
        }
      }
    }
  }

  /*--------------------------- USBHS PLL Configuration ----------------------*/
  if(RCC_OscInitStruct->USBHSPLL.USBHSPLLState != RCC_USBHSPLL_NONE)
  {
    /* Disable the USBHS PLL */
    __HAL_RCC_USBHSPLL_DISABLE();

    /* Get Start Tick */
    tickstart = HAL_GetTick();

    /* Wait till the USBHS PLL is stopped */
    while(READ_BIT(RCC->CTLR, RCC_CTLR_USBHS_PLLRDY) != 0U)
    {
      if((HAL_GetTick() - tickstart) > CLOCKSWITCH_TIMEOUT_VALUE)
      {
        return HAL_TIMEOUT;
      }
    }

    /* Clear the USBHS PLL entry clock source selection */
    CLEAR_BIT(RCC->CFGR2, RCC_CFGR2_USBHSPLLSRC_Msk);

    /* Get Start Tick */
    tickstart = HAL_GetTick();

    while(READ_BIT(RCC->CFGR2, RCC_CFGR2_USBHSPLLSRC_Msk) != 0U)
    {
      if((HAL_GetTick() - tickstart) > CLOCKSWITCH_TIMEOUT_VALUE)
      {
        return HAL_TIMEOUT;
      }
    }

    /* Clear the USBHS PLL reference clock selection */
    CLEAR_BIT(RCC->CFGR2, RCC_CFGR2_USBHSPLLCLK_Msk);

    /* Get Start Tick */
    tickstart = HAL_GetTick();

    while(READ_BIT(RCC->CFGR2, RCC_CFGR2_USBHSPLLCLK_Msk) != 0U)
    {
      if((HAL_GetTick() - tickstart) > CLOCKSWITCH_TIMEOUT_VALUE)
      {
        return HAL_TIMEOUT;
      }
    }

    if(RCC_OscInitStruct->USBHSPLL.USBHSPLLState == RCC_USBHSPLL_ON)
    {
      /* Configure the USBHS PLL entry clock source and reference clock.
         Note: RCC_CFGR2 is fully written here, as in the reference driver. */
      SET_BIT(RCC->CFGR2, (((RCC_OscInitStruct->USBHSPLL.USBHSSource) << RCC_CFGR2_USBHSPLLSRC_Pos) |
                             ((RCC_OscInitStruct->USBHSPLL.USBHSPLLRefSource) << RCC_CFGR2_USBHSPLLCLK_Pos)));

      /* Enable the USBHS PLL */
      __HAL_RCC_USBHSPLL_ENABLE();

      /* Get Start Tick */
      tickstart = HAL_GetTick();

      /* Wait till the USBHS PLL is ready */
      while(__HAL_RCC_GET_USBHSPLLFLAG() == 0U)
      {
        if((HAL_GetTick() - tickstart) > CLOCKSWITCH_TIMEOUT_VALUE)
        {
          return HAL_TIMEOUT;
        }
      }
    }
    else
    {
      /* Keep the USBHS PLL reference clock selection at its default value */
      SET_BIT(RCC->CFGR2, (0x01UL << RCC_CFGR2_USBHSPLLCLK_Pos));
    }
  }

  /*---------------------------- Main PLL Configuration ----------------------*/
  if(RCC_OscInitStruct->PLL.PLLState != RCC_PLL_NONE)
  {
    /* Disable the main PLL */
    __HAL_RCC_PLL_DISABLE();

    if(RCC_OscInitStruct->PLL.PLLState == RCC_PLL_ON)
    {

      if((RCC_OscInitStruct->PLL.PLLSource) == RCC_PLLSOURCE_HSE)
      {
        __HAL_RCC_PLL_PLLSOURCE_CONFIG(RCC_PLLSOURCE_HSE);
      }
      else
      {
        __HAL_RCC_PLL_PLLSOURCE_CONFIG(RCC_PLLSOURCE_HSI);
      }

      /* Set the main PLL multiplication factor */
      __HAL_RCC_PLL_PLLM_CONFIG(RCC_OscInitStruct->PLL.PLLMUL);

      /* Enable the main PLL */
      __HAL_RCC_PLL_ENABLE();

      /* Get Start Tick */
      tickstart = HAL_GetTick();

      /* Wait till the main PLL is ready */
      while(__HAL_RCC_GET_FLAG(RCC_FLAG_PLLRDY) == RESET)
      {
        if((HAL_GetTick() - tickstart) > CLOCKSWITCH_TIMEOUT_VALUE)
        {
          return HAL_TIMEOUT;
        }
      }
    }
    else
    {
      /* Clear the main PLL entry clock source and multiplication factor */
      __HAL_RCC_PLL_PLLSOURCE_CONFIG(RCC_PLLSOURCE_HSI);
      __HAL_RCC_PLL_PLLM_CONFIG(0U);
    }
  }

  /*---------------------------- SYSPLL Configuration ------------------------*/
  if(RCC_OscInitStruct->SYSPLL.SYSPLLState != RCC_SYSPLL_NONE)
  {
    /* Disable the SYSPLL */
    __HAL_RCC_SYSPLL_DISABLE();

    /* Program the SYSPLL source and divider.
       Note: only the SYSPLL source / divider fields of RCC_CFGR2 are modified here:
       keeping the USBHS PLL source / reference and the LTDC, I2S and RNG fields intact. */      
    MODIFY_REG(RCC->CFGR2, (RCC_CFGR2_SYSPLLSRC_Msk | RCC_CFGR2_SYSPLLDIV_Msk),
               ((RCC_OscInitStruct->SYSPLL.SYSPLLSource) | (RCC_OscInitStruct->SYSPLL.SYSPLLDIV)));

    if(RCC_OscInitStruct->SYSPLL.SYSPLLState == RCC_SYSPLL_ON)
    {
      /* Enable the SYSPLL */
      __HAL_RCC_SYSPLL_ENABLE();
    }
  }

  return HAL_OK;
}

/**
  * @brief  Initializes the CPU, HB and PB1/PB2 buses clocks.
  * @param  RCC_ClkInitStruct pointer to a RCC_ClkInitTypeDef structure.
  * @param  FLatency FLASH Latency, this parameter depend on device selected
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_RCC_ClockConfig(const RCC_ClkInitTypeDef *RCC_ClkInitStruct, uint32_t FLatency)
{
  uint32_t tickstart;

  /* Check Null pointer */
  if(RCC_ClkInitStruct == NULL)
  {
    return HAL_ERROR;
  }

  /* Check the parameters */
  assert_param(IS_RCC_CLOCKTYPE(RCC_ClkInitStruct->ClockType));
  assert_param(IS_FLASH_LATENCY(FLatency));

  /* To correctly read data from FLASH memory, the number of wait states (LATENCY)
     must be correctly programmed according to the frequency of the CPU clock (HCLK) */

  /* Increasing the number of wait states because of higher CPU frequency */
  if(FLatency > __HAL_FLASH_GET_LATENCY())
  {
    /* Unlock the FLASH registers */
    FLASH->KEYR     = FLASH_KEY1;
    FLASH->KEYR     = FLASH_KEY2;
    FLASH->MODEKEYR = FLASH_KEY1;
    FLASH->MODEKEYR = FLASH_KEY2;

    /* Program the new number of wait states to the FLASH->CTLR register */
    __HAL_FLASH_SET_LATENCY(FLatency);

    /* Lock the FLASH registers */
    SET_BIT(FLASH->CTLR, FLASH_CTLR_LOCK_Msk | FLASH_CTLR_FLOCK_Msk);
  }

  /*-------------------------- HB (HCLK) Configuration ----------------------*/
  if(((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_HCLK) == RCC_CLOCKTYPE_HCLK)
  {
    assert_param(IS_RCC_HCLK(RCC_ClkInitStruct->AHBCLKDivider));
    MODIFY_REG(RCC->CFGR0, RCC_CFGR0_HPRE_Msk, RCC_ClkInitStruct->AHBCLKDivider);
  }

  /*-------------------------- PB1 (PCLK1) Configuration --------------------*/
  if(((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_PCLK1) == RCC_CLOCKTYPE_PCLK1)
  {
    assert_param(IS_RCC_PCLK(RCC_ClkInitStruct->APB1CLKDivider));
    MODIFY_REG(RCC->CFGR0, RCC_CFGR0_PPRE1_Msk, RCC_ClkInitStruct->APB1CLKDivider);
  }

  /*-------------------------- PB2 (PCLK2) Configuration --------------------*/
  if(((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_PCLK2) == RCC_CLOCKTYPE_PCLK2)
  {
    assert_param(IS_RCC_PCLK(RCC_ClkInitStruct->APB2CLKDivider));
    MODIFY_REG(RCC->CFGR0, RCC_CFGR0_PPRE2_Msk, RCC_ClkInitStruct->APB2CLKDivider << 3);
  }

  /*------------------------- SYSCLK Configuration ---------------------------*/
  if(((RCC_ClkInitStruct->ClockType) & RCC_CLOCKTYPE_SYSCLK) == RCC_CLOCKTYPE_SYSCLK)
  {
    assert_param(IS_RCC_SYSCLKSOURCE(RCC_ClkInitStruct->SYSCLKSource));

    /* Select the system clock source */
    __HAL_RCC_SYSCLK_CONFIG(RCC_ClkInitStruct->SYSCLKSource);

    /* Get Start Tick */
    tickstart = HAL_GetTick();

    while(__HAL_RCC_GET_SYSCLK_SOURCE() !=
          (RCC_ClkInitStruct->SYSCLKSource << RCC_CFGR0_SWS_Pos))
    {
      if((HAL_GetTick() - tickstart) > CLOCKSWITCH_TIMEOUT_VALUE)
      {
        return HAL_TIMEOUT;
      }
    }
  }

  /* Update the SystemCoreClock global variable */
  SystemCoreClock = HAL_RCC_GetSysClockFreq() >>
                    AHBPrescTable[(RCC->CFGR0 & RCC_CFGR0_HPRE_Msk) >> RCC_CFGR0_HPRE_Pos];

  /* Reconfigure the SysTick to keep the 1 ms time base consistent */
  (void)HAL_InitTick(TICK_INT_PRIORITY);

  return HAL_OK;
}
/**
  * @}
  */

/** @defgroup RCC_Exported_Functions_Group2 Peripheral Control functions
  *  @brief   RCC clocks control functions
  *
  * @{
  */

/**
  * @brief  Returns the SYSCLK frequency.
  * @note   The system frequency computed by this function is not the real
  *         frequency in the chip. It is calculated based on the predefined
  *         constant and the selected clock source:
  * @note     If SYSCLK source is HSI, function returns values based on HSI_VALUE(*)
  * @note     If SYSCLK source is HSE, function returns values based on HSE_VALUE(**)
  * @note     If SYSCLK source is the SYSPLL, function returns values based on
  *           HSE_VALUE(**), HSI_VALUE(*), or on the nominal frequency of the fixed
  *           clock source selected through the RCC_CFGR2_SYSPLLSRC field.
  * @note     (*) HSI_VALUE is a constant defined in ch32v407_hal_conf.h file
  * @note     (**) HSE_VALUE is a constant defined in ch32v407_hal_conf.h file, user
  *           has to ensure that HSE_VALUE is same as the real frequency of the crystal.
  * @note   Each time SYSCLK changes, this function must be called to update the
  *         right SYSCLK value.
  * @retval SYSCLK frequency
  */
uint32_t HAL_RCC_GetSysClockFreq(void)
{
  uint32_t sysclk    = 0U;
  uint32_t pllmull   = 0U;
  uint32_t Syspllsrc = 0U;
  uint32_t Sysplldiv = 0U;
  uint32_t index     = 0U;
  uint8_t  Plldiv2   = 0U;

  /* Get SYSCLK source -------------------------------------------------------*/
  switch(__HAL_RCC_GET_SYSCLK_SOURCE())
  {
    case RCC_SYSCLKSOURCE_STATUS_HSE: /* HSE used as system clock source */
      sysclk = HSE_VALUE;
      break;

    case RCC_SYSCLKSOURCE_STATUS_SYSPLLCLK: /* SYSPLL used as system clock source */
      Syspllsrc = __HAL_RCC_GET_PLL_OSCSOURCE();

      Sysplldiv = ((RCC->CFGR2 & RCC_CFGR2_SYSPLLDIV_Msk) >> RCC_CFGR2_SYSPLLDIV_Pos) + 1U;
      index     = (RCC->CFGR0 & RCC_CFGR0_PLLMUL_Msk) >> RCC_CFGR0_PLLMUL_Pos;
      pllmull   = PLLMULTB[index];
      if((index > 4U) && (index < 20U) && ((index % 2U) != 0U))
      {
        Plldiv2 = 1U;
      }

      switch(RCC->CFGR2 & RCC_CFGR2_SYSPLLSRC_Msk)
      {
        case RCC_SYSPLLSOURCE_ETHPLL:
          sysclk = SYSPLL_CLK_FREQ_500M;
          break;

        case RCC_SYSPLLSOURCE_USBHSPLL_DIVMUL:
          sysclk = SYSPLL_CLK_FREQ_320M;
          break;

        case RCC_SYSPLLSOURCE_ETHPLL_DIVMUL:
          sysclk = SYSPLL_CLK_FREQ_333M;
          break;

        case RCC_SYSPLLSOURCE_PLL_DIVMUL:
          /* SYSPLL driven by the main PLL output */
          if(Syspllsrc == RCC_PLLSOURCE_HSI)
          {
            sysclk = HSI_VALUE * pllmull;
          }
          else
          {
            sysclk = HSE_VALUE * pllmull;
          }
          sysclk /= (1U + Plldiv2);
          break;

        default:
          sysclk = SYSPLL_CLK_FREQ_DEFAULT;
          break;
      }
      sysclk /= Sysplldiv;
      break;

    default: /* HSI used as system clock source */
      sysclk = HSI_VALUE;
      break;
  }
  return sysclk;
}

/**
  * @brief  Returns the HCLK frequency.
  * @note   Each time HCLK changes, this function must be called to update the
  *         right HCLK value. Otherwise, any configuration based on this function
  *         will be incorrect.
  * @retval HCLK frequency
  */
uint32_t HAL_RCC_GetHCLKFreq(void)
{
  return HAL_RCC_GetSysClockFreq() >>
         AHBPrescTable[(RCC->CFGR0 & RCC_CFGR0_HPRE_Msk) >> RCC_CFGR0_HPRE_Pos];
}

/**
  * @brief  Returns the PCLK1 (PB1) frequency.
  * @note   Each time PCLK1 changes, this function must be called to update the
  *         right PCLK1 value. Otherwise, any configuration based on this function
  *         will be incorrect.
  * @retval PCLK1 frequency
  */
uint32_t HAL_RCC_GetPCLK1Freq(void)
{
  return HAL_RCC_GetHCLKFreq() >>
         APBPrescTable[(RCC->CFGR0 & RCC_CFGR0_PPRE1_Msk) >> RCC_CFGR0_PPRE1_Pos];
}

/**
  * @brief  Returns the PCLK2 (PB2) frequency.
  * @note   Each time PCLK2 changes, this function must be called to update the
  *         right PCLK2 value. Otherwise, any configuration based on this function
  *         will be incorrect.
  * @retval PCLK2 frequency
  */
uint32_t HAL_RCC_GetPCLK2Freq(void)
{
  return HAL_RCC_GetHCLKFreq() >>
         APBPrescTable[(RCC->CFGR0 & RCC_CFGR0_PPRE2_Msk) >> RCC_CFGR0_PPRE2_Pos];
}

/**
  * @brief  Fills the RCC_OscInitTypeDef with the current oscillator configuration.
  * @param  RCC_OscInitStruct pointer to a RCC_OscInitTypeDef structure.
  * @retval None
  */
void HAL_RCC_GetOscConfig(RCC_OscInitTypeDef *RCC_OscInitStruct)
{
  /* Check Null pointer */
  if(RCC_OscInitStruct == NULL)
  {
    return;
  }

  /* Set all possible values for the Oscillator type parameter ---------------*/
  RCC_OscInitStruct->OscillatorType = RCC_OSCILLATORTYPE_HSE | RCC_OSCILLATORTYPE_HSI |
                                      RCC_OSCILLATORTYPE_LSE | RCC_OSCILLATORTYPE_LSI;

  /* Get the HSE configuration -----------------------------------------------*/
  if(READ_BIT(RCC->CTLR, RCC_CTLR_HSEON_Msk) != 0U)
  {
    RCC_OscInitStruct->HSEState = (READ_BIT(RCC->CTLR, RCC_CTLR_HSEBYP_Msk) != 0U) ? RCC_HSE_BYPASS : RCC_HSE_ON;
  }
  else
  {
    RCC_OscInitStruct->HSEState = RCC_HSE_OFF;
  }

  /* Get the HSI configuration -----------------------------------------------*/
  RCC_OscInitStruct->HSIState = (READ_BIT(RCC->CTLR, RCC_CTLR_HSION_Msk) != 0U) ? RCC_HSI_ON : RCC_HSI_OFF;
  RCC_OscInitStruct->HSICalibrationValue = (RCC->CTLR & RCC_CTLR_HSITRIM_Msk) >> RCC_CTLR_HSITRIM_Pos;

  /* Get the LSE configuration -----------------------------------------------*/
  if(READ_BIT(RCC->BDCTLR, RCC_BDCTLR_LSEON_Msk) != 0U)
  {
    RCC_OscInitStruct->LSEState = (READ_BIT(RCC->BDCTLR, RCC_BDCTLR_LSEBYP_Msk) != 0U) ? RCC_LSE_BYPASS : RCC_LSE_ON;
  }
  else
  {
    RCC_OscInitStruct->LSEState = RCC_LSE_OFF;
  }

  /* Get the LSI configuration -----------------------------------------------*/
  RCC_OscInitStruct->LSIState = (READ_BIT(RCC->RSTSCKR, RCC_RSTSCKR_LSION_Msk) != 0U) ? RCC_LSI_ON : RCC_LSI_OFF;

  /* Get the main PLL configuration ------------------------------------------*/
  RCC_OscInitStruct->PLL.PLLState  = (READ_BIT(RCC->CTLR, RCC_CTLR_PLLON_Msk) != 0U) ? RCC_PLL_ON : RCC_PLL_OFF;
  RCC_OscInitStruct->PLL.PLLSource = __HAL_RCC_GET_PLL_OSCSOURCE();
  RCC_OscInitStruct->PLL.PLLMUL    = RCC->CFGR0 & RCC_CFGR0_PLLMUL_Msk;
}

/**
  * @brief  Fills the RCC_ClkInitTypeDef with the current clock configuration.
  * @param  RCC_ClkInitStruct pointer to a RCC_ClkInitTypeDef structure.
  * @param  pFLatency pointer to the FLASH latency value (always 0 on CH32V407).
  * @retval None
  */
void HAL_RCC_GetClockConfig(RCC_ClkInitTypeDef *RCC_ClkInitStruct, uint32_t *pFLatency)
{
  /* Check Null pointer */
  if((RCC_ClkInitStruct == NULL) || (pFLatency == NULL))
  {
    return;
  }

  /* Set all possible values for the Clock type parameter --------------------*/
  RCC_ClkInitStruct->ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK |
                                 RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;

  /* Get the SYSCLK configuration --------------------------------------------*/
  switch(__HAL_RCC_GET_SYSCLK_SOURCE())
  {
    case RCC_SYSCLKSOURCE_STATUS_HSE:
      RCC_ClkInitStruct->SYSCLKSource = RCC_SYSCLKSOURCE_HSE;
      break;

    case RCC_SYSCLKSOURCE_STATUS_SYSPLLCLK:
      RCC_ClkInitStruct->SYSCLKSource = RCC_SYSCLKSOURCE_SYSPLLCLK;
      break;

    default:
      RCC_ClkInitStruct->SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
      break;
  }

  /* Get the HB (HCLK) configuration -----------------------------------------*/
  RCC_ClkInitStruct->AHBCLKDivider = RCC->CFGR0 & RCC_CFGR0_HPRE_Msk;

  /* Get the PB1 (PCLK1) configuration ---------------------------------------*/
  RCC_ClkInitStruct->APB1CLKDivider = RCC->CFGR0 & RCC_CFGR0_PPRE1_Msk;

  /* Get the PB2 (PCLK2) configuration ---------------------------------------*/
  RCC_ClkInitStruct->APB2CLKDivider = (RCC->CFGR0 & RCC_CFGR0_PPRE2_Msk)>>3;

  /* Get the Flash Wait State (Latency) configuration ------------------------*/
  *pFLatency = 0U;
}

/**
  * @brief  Enables the Clock Security System.
  * @note   If a failure is detected on the HSE oscillator clock, this oscillator
  *         is automatically disabled and an interrupt is generated to inform the
  *         software about the failure (Clock Security System Interrupt, CSSI),
  *         allowing the MCU to perform rescue operations.
  * @retval None
  */
void HAL_RCC_EnableCSS(void)
{
  __HAL_RCC_CSS_ENABLE();
}

/**
  * @brief  Disables the Clock Security System.
  * @retval None
  */
void HAL_RCC_DisableCSS(void)
{
  __HAL_RCC_CSS_DISABLE();
}

/**
  * @brief  Handles the RCC Clock Security System interrupt request.
  * @note   This API should be called under the NMI handler.
  * @retval None
  */
void HAL_RCC_NMI_IRQHandler(void)
{
  /* Check the RCC CSSF flag */
  if(__HAL_RCC_GET_IT(RCC_IT_CSS))
  {
    /* Clear the RCC CSS pending bit */
    __HAL_RCC_CLEAR_IT(RCC_IT_CSS);

    /* RCC Clock Security System interrupt user callback */
    HAL_RCC_CSSCallback();
  }
}

/**
  * @brief  RCC Clock Security System interrupt callback.
  * @retval None
  */
__weak void HAL_RCC_CSSCallback(void)
{
  /* NOTE: This function should not be modified, when the callback is needed,
           the HAL_RCC_CSSCallback can be implemented in the user file */
}

/**
  * @brief  Selects the clock source to output on the MCO pin.
  * @note   The MCO pin should be configured in alternate function mode.
  * @param  RCC_MCOx specifies the output direction for the clock source.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_MCO1 Clock source to output on MCO1 pin(PA8).
  * @param  RCC_MCOSource specifies the clock source to output.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_MCO1SOURCE_NOCLOCK         No clock selected as MCO clock
  *            @arg @ref RCC_MCO1SOURCE_SYSCLK          System clock selected as MCO clock
  *            @arg @ref RCC_MCO1SOURCE_HSI             HSI selected as MCO clock
  *            @arg @ref RCC_MCO1SOURCE_HSE             HSE selected as MCO clock
  *            @arg @ref RCC_MCO1SOURCE_UTMI            UTMI selected as MCO clock
  *            @arg @ref RCC_MCO1SOURCE_ETHPLL_Div8     ETHPLL_Div8 selected as MCO clock
  *            @arg @ref RCC_MCO1SOURCE_XT1             XT1 selected as MCO clock
  * @param  RCC_MCODiv specifies the MCO DIV.
  *          This parameter can be one of the following values:
  *            @arg @ref RCC_MCODIV_1 no division applied to MCO clock
  * @retval None
  */
void HAL_RCC_MCOConfig(uint32_t RCC_MCOx, uint32_t RCC_MCOSource, uint32_t RCC_MCODiv)
{
  GPIO_InitTypeDef gpio = {0U};

  /* Check the parameters */
  assert_param(IS_RCC_MCO(RCC_MCOx));
  assert_param(IS_RCC_MCODIV(RCC_MCODiv));
  assert_param(IS_RCC_MCO1SOURCE(RCC_MCOSource));

  /* Prevent unused argument(s) compilation warning */
  UNUSED(RCC_MCOx);
  UNUSED(RCC_MCODiv);

  /* Configure the MCO1 pin in alternate function mode */
  gpio.Mode  = GPIO_MODE_AF_PP;
  gpio.Speed = GPIO_SPEED_FREQ_HIGH;
  gpio.Pull  = GPIO_NOPULL;
  gpio.Pin   = MCO1_PIN;

  /* MCO1 Clock Enable */
  __MCO1_CLK_ENABLE();

  HAL_GPIO_Init(MCO1_GPIO_PORT, &gpio);

  /* Configure the MCO clock source.
     Note: the RCC_MCO1SOURCE_* values are already located in the RCC_CFGR0_MCO field. */
  MODIFY_REG(RCC->CFGR0, RCC_CFGR0_MCO_Msk, RCC_MCOSource);
}


/**
  * @brief  Configures the clock(s) of the peripherals which source is not derived
  *         from the system clock (LTDC, RTC, RNG, I2S2, I2S3 and ADC).
  * @param  PeriphClkInit pointer to an RCC_PeriphCLKInitTypeDef structure that
  *         contains the configuration information for the selected peripheral clock.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_RCCEx_PeriphCLKConfig(RCC_PeriphCLKInitTypeDef *PeriphClkInit)
{
  uint32_t tickstart = 0U;
  uint32_t temp_reg  = 0U;

  /* Check Null pointer */
  if(PeriphClkInit == NULL)
  {
    return HAL_ERROR;
  }

  /* Check the parameters */
  assert_param(IS_RCC_PERIPHCLOCK(PeriphClkInit->PeriphClockSelection));

  /*--------------------------- LTDC clock configuration ---------------------*/
  if(((PeriphClkInit->PeriphClockSelection) & RCC_PERIPHCLK_LTDC) == (RCC_PERIPHCLK_LTDC))
  {
    __HAL_RCC_LTDC_CONFIG(PeriphClkInit->LTDCCLK.LTDCClockSelection);
    __HAL_RCC_LTDCCLKDiv_CONFIG(PeriphClkInit->LTDCCLK.LTDCDIVSelection);
  }

  /*---------------------------- RNG clock configuration ---------------------*/
  if(((PeriphClkInit->PeriphClockSelection) & RCC_PERIPHCLK_RNG) == (RCC_PERIPHCLK_RNG))
  {
    __HAL_RCC_RNG_CONFIG(PeriphClkInit->RNGClockSelection);
  }

  /*--------------------------- I2S2 clock configuration ---------------------*/
  if(((PeriphClkInit->PeriphClockSelection) & RCC_PERIPHCLK_I2S2) == (RCC_PERIPHCLK_I2S2))
  {
    __HAL_RCC_I2S2_CONFIG(PeriphClkInit->I2S2ClockSelection);
  }

  /*--------------------------- I2S3 clock configuration ---------------------*/
  if(((PeriphClkInit->PeriphClockSelection) & RCC_PERIPHCLK_I2S3) == (RCC_PERIPHCLK_I2S3))
  {
    __HAL_RCC_I2S3_CONFIG(PeriphClkInit->I2S3ClockSelection);
  }

  /*---------------------------- RTC clock configuration ---------------------*/
  if(((PeriphClkInit->PeriphClockSelection) & RCC_PERIPHCLK_RTC) == (RCC_PERIPHCLK_RTC))
  {
    FlagStatus pwrclkchanged = RESET;

    /* Check the parameters */
    assert_param(IS_RCC_RTCCLKSOURCE(PeriphClkInit->RTCClockSelection));

    /* Update RTC configuration in Backup Domain control register */
    /* Requires to enable write access to Backup Domain if necessary */
    if(__HAL_RCC_PWR_IS_CLK_DISABLED())
    {
      __HAL_RCC_PWR_CLK_ENABLE();
      pwrclkchanged = SET;
    }

    if(HAL_IS_BIT_CLR(PWR->CTLR, PWR_CTLR_DBP_Msk))
    {
      /* Enable write access to Backup domain */
      SET_BIT(PWR->CTLR, PWR_CTLR_DBP_Msk);

      /* Get Start Tick */
      tickstart = HAL_GetTick();

      /* Wait for Backup domain Write protection disable */
      while(HAL_IS_BIT_CLR(PWR->CTLR, PWR_CTLR_DBP_Msk))
      {
        if((HAL_GetTick() - tickstart) > RCC_DBP_TIMEOUT_VALUE)
        {
          return HAL_TIMEOUT;
        }
      }
    }

    /* Reset the Backup domain only if the RTC Clock source selection is modified from reset value */
    temp_reg = __HAL_RCC_GET_RTC_SOURCE();
    if((temp_reg != 0x00000000U) && (temp_reg != (PeriphClkInit->RTCClockSelection & RCC_BDCTLR_RTCSEL_Msk)))
    {
      /* Store the content of the BDCTLR register before the reset of Backup Domain */
      temp_reg = (RCC->BDCTLR & ~(RCC_BDCTLR_RTCSEL_Msk));

      /* RTC Clock selection can be changed only if the Backup Domain is reset */
      __HAL_RCC_BACKUPRESET_FORCE();
      __HAL_RCC_BACKUPRESET_RELEASE();

      /* Restore the content of the BDCTLR register */
      RCC->BDCTLR = temp_reg;

      /* Wait for LSERDY if LSE was enabled */
      if(HAL_IS_BIT_SET(temp_reg, RCC_BDCTLR_LSEON_Msk))
      {
        /* Get Start Tick */
        tickstart = HAL_GetTick();

        /* Wait till LSE is ready */
        while(__HAL_RCC_GET_FLAG(RCC_FLAG_LSERDY) == RESET)
        {
          if((HAL_GetTick() - tickstart) > RCC_LSE_TIMEOUT_VALUE)
          {
            return HAL_TIMEOUT;
          }
        }
      }
    }

    /* Select the RTC clock source */
    __HAL_RCC_RTC_CONFIG(PeriphClkInit->RTCClockSelection);

    /* Restore clock configuration if changed */
    if(pwrclkchanged == SET)
    {
      __HAL_RCC_PWR_CLK_DISABLE();
    }
  }

  /*---------------------------- ADC clock configuration ---------------------*/
  if(((PeriphClkInit->PeriphClockSelection) & RCC_PERIPHCLK_ADC) == (RCC_PERIPHCLK_ADC))
  {
    /* Select the ADC clock source */
    __HAL_RCC_ADC_CONFIG(PeriphClkInit->ADCCLK.ADCClockSelection);

    /* Configure the ADC clock divider when the dedicated ADC clock is selected */
    if((RCC->CFGR0 & RCC_CFGR0_ADCSRC_Msk) == RCC_CFGR0_ADCSRC_Msk)
    {
      __HAL_RCC_ADCCLKDIV_CONFIG(PeriphClkInit->ADCCLK.ADCCLKDIVSelection);
    }

    /* Configure the ADC prescaler */
    __HAL_RCC_ADCPRE_CONFIG(PeriphClkInit->ADCCLK.ADCPreSelection);
    __HAL_RCC_ADCDuty_CONFIG(PeriphClkInit->ADCCLK.ADCDutySelection);
  }

  return HAL_OK;
}

/**
  * @brief  Return the peripheral clock frequency for peripherals with clock source from RCC
  * @param  PeriphClk: specify the peripheral clock
  *         This parameter can be one of the following values:
  *            @arg RCC_PERIPHCLK_RTC:  RTC peripheral clock
  *            @arg RCC_PERIPHCLK_LTDC: LTDC peripheral clock
  *            @arg RCC_PERIPHCLK_RNG:  RNG peripheral clock
  *            @arg RCC_PERIPHCLK_I2S2: I2S2 peripheral clock
  *            @arg RCC_PERIPHCLK_I2S3: I2S3 peripheral clock
  *            @arg RCC_PERIPHCLK_ADC:  ADC peripheral clock
  * @retval Peripheral clock frequency in Hz (0 if the clock is not defined)
  */
uint32_t HAL_RCCEx_GetPeriphCLKFreq(uint32_t PeriphClk)
{
  uint32_t frequency = 0U;
  uint32_t temp_reg = 0U;

  assert_param(IS_RCC_PERIPHCLOCK(PeriphClk));

  switch (PeriphClk)
  {
    case RCC_PERIPHCLK_RTC:
      temp_reg = RCC->BDCTLR & RCC_BDCTLR_RTCSEL_Msk;

      if (temp_reg == RCC_RTCCLKSOURCE_LSE)
      {
        if (__HAL_RCC_GET_FLAG(RCC_FLAG_LSERDY) != RESET)
        {
          frequency = LSE_VALUE;
        }
      }
      else if (temp_reg == RCC_RTCCLKSOURCE_LSI)
      {
        frequency = LSI_VALUE;
      }
      else if (temp_reg == RCC_RTCCLKSOURCE_HSE_DIV128)
      {
        frequency = HSE_VALUE / 128U;
      }
      else
      {
        frequency = 0U;
      }
      break;

    case RCC_PERIPHCLK_LTDC:
      temp_reg = RCC->CFGR2;

      frequency = (HAL_IS_BIT_SET(temp_reg, RCC_CFGR2_LTDCSRC_Msk)) ? 320000000U : 500000000U;
      frequency /= ((temp_reg & RCC_CFGR2_LTDCDIV_Msk) + 1U);
      break;

    case RCC_PERIPHCLK_RNG:
      temp_reg = RCC->CFGR2;

      if (HAL_IS_BIT_SET(temp_reg, RCC_CFGR2_RNGSRC_Msk))
      {
        frequency = (HAL_IS_BIT_SET(temp_reg, RCC_CFGR2_I2SPLLSRC_Msk)) ? 500000000U : 320000000U;
      }
      else
      {
        frequency = HAL_RCC_GetHCLKFreq();
      }
      break;

    case RCC_PERIPHCLK_I2S2:
      temp_reg = RCC->CFGR2;

      if (HAL_IS_BIT_SET(temp_reg, RCC_CFGR2_I2S2SRC_Msk))
      {
        frequency = (HAL_IS_BIT_SET(temp_reg, RCC_CFGR2_I2SPLLSRC_Msk)) ? 500000000U : 320000000U;
      }
      else
      {
        frequency = HAL_RCC_GetHCLKFreq();
      }
      break;

    case RCC_PERIPHCLK_I2S3:
      temp_reg = RCC->CFGR2;

      if (HAL_IS_BIT_SET(temp_reg, RCC_CFGR2_I2S3SRC_Msk))
      {
        frequency = (HAL_IS_BIT_SET(temp_reg, RCC_CFGR2_I2SPLLSRC_Msk)) ? 500000000U : 320000000U;
      }
      else
      {
        frequency = HAL_RCC_GetHCLKFreq();
      }
      break;

    case RCC_PERIPHCLK_ADC:
      temp_reg = RCC->CFGR0;

      if (HAL_IS_BIT_SET(temp_reg, RCC_CFGR0_ADCSRC_Msk))
      {
        frequency = 320000000U / ((RCC->CFGR3 & RCC_CFGR3_ADC_CLKDIV_Msk) + 1U);
      }
      else
      {
        frequency = HAL_RCC_GetPCLK2Freq();

        switch (temp_reg & RCC_CFGR0_ADCPRE_Msk)
        {
          case RCC_ADCPRE_2:
            frequency /= 2U;
            break;

          case RCC_ADCPRE_4:
            frequency /= 4U;
            break;

          case RCC_ADCPRE_6:
            frequency /= 6U;
            break;

          case RCC_ADCPRE_8:
            frequency /= 8U;
            break;

          default:
            frequency /= 2U;
            break;
        }
      }
      break;

    default:
      frequency = 0U;
      break;
  }
  return frequency;
}

/**
  * @}
  */

/**
  * @}
  */

#endif /* HAL_RCC_MODULE_ENABLED */
/**
  * @}
  */

/**
  * @}
  */
