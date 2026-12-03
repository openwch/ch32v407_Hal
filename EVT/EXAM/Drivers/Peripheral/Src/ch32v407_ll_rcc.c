/**
  ******************************************************************************
  * @file    ch32v407_ll_rcc.c
  * @author  MCU Application Team
  * @brief   RCC LL module driver.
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
#if defined(USE_FULL_LL_DRIVER) || defined(CH32V407)

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_ll_rcc.h"
#ifdef  USE_FULL_ASSERT
#include "ch32_assert.h"
#else
#define assert_param(expr) ((void)0U)
#endif /* USE_FULL_ASSERT */
/** @addtogroup CH32V407_LL_Driver
  * @{
  */

#if defined(RCC)

/* ========================================================================== */
/*                     CH32V407 LL RCC implementation                         */
/* ========================================================================== */

/* Private constants ---------------------------------------------------------*/
/* The AHB and APB prescaler shift tables (AHBPrescTable and APBPrescTable) are
   defined in system_ch32v407.c and declared in system_ch32v407.h, which is
   included through ch32v407xx.h. */
/** @brief  PLL multiplication factor table, indexed by the CFGR0 PLLMUL field.
            The fractional factors 12.5, 13.5, 14.5, 15.5, 16.5, 17.5, 18.5 and
            19.5 are encoded as 25, 27, 29, 31, 33, 35, 37 and 39 with a
            division by 2 applied afterwards. */
static const uint8_t PLLMULTable[32] = {8U, 9U, 10U, 11U, 12U, 25U, 13U, 27U, 14U, 29U, 15U, 31U, 16U, 33U, 17U, 35U,
                                        18U, 37U, 19U, 39U, 20U, 21U, 22U, 24U, 26U, 28U, 30U, 32U, 34U, 36U, 38U, 40U};

/* Private function prototypes -----------------------------------------------*/
uint32_t RCC_GetSystemClockFreq(void);
uint32_t RCC_GetHCLKClockFreq(uint32_t SYSCLK_Frequency);
uint32_t RCC_GetPCLK1ClockFreq(uint32_t HCLK_Frequency);
uint32_t RCC_GetPCLK2ClockFreq(uint32_t HCLK_Frequency);
uint32_t RCC_PLL_GetFreqDomain_SYS(void);

/* Exported functions --------------------------------------------------------*/
/** @addtogroup RCC_LL_Exported_Functions
  * @{
  */

/** @addtogroup RCC_LL_EF_Init
  * @{
  */

/**
  * @brief  Reset the RCC clock configuration to the default reset state.
  * @note   The default reset state of the clock configuration is given below:
  *         - HSI ON and used as system clock source
  *         - HSE, main PLL, USBHS PLL and ETH PLL OFF
  *         - AHB, APB1 (PB1) and APB2 (PB2) prescalers set to 1
  *         - CSS and MCO OFF
  *         - All interrupts disabled
  * @note   This function does not modify the configuration of the
  *         - peripheral clocks
  *         - LSI, LSE and RTC clocks
  * @retval An ErrorStatus enumeration value:
  *          - SUCCESS: RCC registers are de-initialized
  *          - ERROR: not applicable
  */
ErrorStatus LL_RCC_DeInit(void)
{
  /* Set the HSION bit and wait for the HSI to be ready */
  LL_RCC_HSI_Enable();
  while (LL_RCC_HSI_IsReady() != 1U)
  {
  }

  /* Switch the system clock back to the HSI */
  LL_RCC_SetSysClkSource(LL_RCC_SYS_CLKSOURCE_HSI);
  while (LL_RCC_GetSysClkSource() != LL_RCC_SYS_CLKSOURCE_STATUS_HSI)
  {
  }

  /* Reset the clock configuration register */
  LL_RCC_WriteReg(CFGR0, 0x00000000U);

  /* Disable HSE, HSEBYP, CSSON, PLLON, USBHS PLL and ETH PLL */
  CLEAR_BIT(RCC->CTLR, RCC_CTLR_HSEON_Msk | RCC_CTLR_HSEBYP_Msk | RCC_CTLR_CSSON_Msk |
            RCC_CTLR_PLLON_Msk | RCC_CTLR_USBHS_PLLON_Msk | RCC_CTLR_ETH_PLLON_Msk);

  /* Set the HSITRIM bits back to their reset value */
  LL_RCC_HSI_SetCalibTrimming(LL_RCC_HSI_CALIBRATION_DEFAULT);

  /* Wait for the PLLs to be stopped */
  while (LL_RCC_PLL_IsReady() != 0U)
  {
  }

  while (LL_RCC_USBHSPLL_IsReady() != 0U)
  {
  }

  while (LL_RCC_ETHPLL_IsReady() != 0U)
  {
  }

  /* Reset the CFGR2 and CFGR3 registers */
  LL_RCC_WriteReg(CFGR2, 0x00000000U);
  LL_RCC_WriteReg(CFGR3, 0x00000000U);

  /* Disable LSI and LSE */
  LL_RCC_LSI_Disable();
  LL_RCC_LSE_Disable();

  /* Clear the pending RCC interrupt flags */
  LL_RCC_WriteReg(INTR, 0x008F0000U);

  /* READY is the success value of the ErrorStatus enumeration declared in
     core_riscv.h */
  return SUCCESS;
}

/**
  * @}
  */

/** @addtogroup RCC_LL_EF_Get_Freq
  * @brief  Return the frequencies of different on chip clocks; System, AHB,
  *         APB1 and APB2 buses clocks
  * @{
  */

/**
  * @brief  Return the frequencies of different on chip clocks; SYSCLK, HCLK,
  *         PCLK1 and PCLK2.
  * @param  RCC_Clocks pointer to a @ref LL_RCC_ClocksTypeDef structure which
  *         will hold the clocks frequencies
  * @retval None
  */
void LL_RCC_GetSystemClocksFreq(LL_RCC_ClocksTypeDef *RCC_Clocks)
{
  /* Get SYSCLK frequency */
  RCC_Clocks->SYSCLK_Frequency = RCC_GetSystemClockFreq();

  /* HCLK clock frequency */
  RCC_Clocks->HCLK_Frequency   = RCC_GetHCLKClockFreq(RCC_Clocks->SYSCLK_Frequency);

  /* PCLK1 clock frequency */
  RCC_Clocks->PCLK1_Frequency  = RCC_GetPCLK1ClockFreq(RCC_Clocks->HCLK_Frequency);

  /* PCLK2 clock frequency */
  RCC_Clocks->PCLK2_Frequency  = RCC_GetPCLK2ClockFreq(RCC_Clocks->HCLK_Frequency);
}

/**
  * @}
  */

/**
  * @}
  */

/** @addtogroup RCC_LL_Private_Functions
  * @{
  */

/**
  * @brief  Return the SYSTEM clock frequency.
  * @retval SYSTEM clock frequency (in Hz)
  */
uint32_t RCC_GetSystemClockFreq(void)
{
  uint32_t frequency = 0U;

  /* Get the SYSCLK source ---------------------------------------------------*/
  switch (LL_RCC_GetSysClkSource())
  {
    case LL_RCC_SYS_CLKSOURCE_STATUS_HSE:     /* HSE used as system clock source */
      frequency = HSE_VALUE;
      break;

    case LL_RCC_SYS_CLKSOURCE_STATUS_SYSPLL:  /* System PLL used as system clock source */
      frequency = RCC_PLL_GetFreqDomain_SYS();
      break;

    case LL_RCC_SYS_CLKSOURCE_STATUS_HSI:     /* HSI used as system clock source */
    default:
      frequency = HSI_VALUE;
      break;
  }

  return frequency;
}

/**
  * @brief  Return the HCLK clock frequency.
  * @param  SYSCLK_Frequency SYSCLK clock frequency
  * @retval HCLK clock frequency (in Hz)
  */
uint32_t RCC_GetHCLKClockFreq(uint32_t SYSCLK_Frequency)
{
  /* HCLK clock frequency */
  return __LL_RCC_CALC_HCLK_FREQ(SYSCLK_Frequency, LL_RCC_GetAHBPrescaler());
}

/**
  * @brief  Return the PCLK1 clock frequency.
  * @param  HCLK_Frequency HCLK clock frequency
  * @retval PCLK1 clock frequency (in Hz)
  */
uint32_t RCC_GetPCLK1ClockFreq(uint32_t HCLK_Frequency)
{
  /* PCLK1 clock frequency */
  return __LL_RCC_CALC_PCLK1_FREQ(HCLK_Frequency, LL_RCC_GetAPB1Prescaler());
}

/**
  * @brief  Return the PCLK2 clock frequency.
  * @param  HCLK_Frequency HCLK clock frequency
  * @retval PCLK2 clock frequency (in Hz)
  */
uint32_t RCC_GetPCLK2ClockFreq(uint32_t HCLK_Frequency)
{
  /* PCLK2 clock frequency */
  return __LL_RCC_CALC_PCLK2_FREQ(HCLK_Frequency, LL_RCC_GetAPB2Prescaler());
}

/**
  * @brief  Return the frequency of the clock used for the system domain.
  * @note   The constant values follow the CH32V407 standard peripheral library:
  *         the ETH PLL, the USBHS PLL and their variants have a fixed
  *         frequency, only the main PLL based path is computed from the
  *         HSE/HSI value and from the PLL factors.
  * @retval System domain clock frequency (in Hz)
  */
uint32_t RCC_PLL_GetFreqDomain_SYS(void)
{
  uint32_t pllinputfreq = 0U;
  uint32_t sysclk = 0U;
  uint32_t index = 0U;
  uint32_t mulfactor = 0U;
  uint32_t plldiv2 = 0U;
  uint32_t sysplldiv = 0U;

  /* Main PLL input = HSE_VALUE or HSI_VALUE */
  pllinputfreq = (LL_RCC_PLL_GetMainSource() == LL_RCC_PLLSOURCE_HSE) ? HSE_VALUE : HSI_VALUE;

  index = (RCC->CFGR0 & RCC_CFGR0_PLLMUL_Msk) >> RCC_CFGR0_PLLMUL_Pos;
  mulfactor = PLLMULTable[index];
  if ((index > 4U) && (index < 20U) && ((index % 2U) != 0U))
  {
    /* Fractional factor: the PLL output is divided by 2 afterwards */
    plldiv2 = 1U;
  }

  /* System PLL output divider */
  sysplldiv = ((RCC->CFGR2 & RCC_CFGR2_SYSPLLDIV_Msk) >> RCC_CFGR2_SYSPLLDIV_Pos) + 1U;

  switch (LL_RCC_SYSPLL_GetSource())
  {
    case LL_RCC_SYSPLLSOURCE_ETHPLL:          /* ETH PLL domain */
      sysclk = 500000000U;
      break;

    case LL_RCC_SYSPLLSOURCE_USBHSPLL_DIVMUL: /* USBHS PLL domain */
      sysclk = 320000000U;
      break;

    case LL_RCC_SYSPLLSOURCE_ETHPLL_DIVMUL:   /* ETH PLL through the divider */
      sysclk = 333000000U;
      break;

    case LL_RCC_SYSPLLSOURCE_PLL_DIVMUL:      /* Main PLL based system PLL */
      sysclk = pllinputfreq * mulfactor;
      sysclk /= (1U + plldiv2);
      break;

    case LL_RCC_SYSPLLSOURCE_USBHSPLL:        /* USBHS PLL domain (default source) */
    default:
      sysclk = 480000000U;
      break;
  }

  return (sysclk / sysplldiv);
}

/**
  * @}
  */

#endif /* defined(RCC) */

/**
  * @}
  */

#endif /* USE_FULL_LL_DRIVER || CH32V407 */

