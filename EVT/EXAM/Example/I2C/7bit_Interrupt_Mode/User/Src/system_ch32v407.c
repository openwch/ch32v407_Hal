/**
  ******************************************************************************
  * @file    system_ch32v407.c
  * @author  MCU Application Team
  * @brief   CMSIS Cortex-M4 Device Peripheral Access Layer System Source File.
  *
  *   This file provides two functions and one global variable to be called from 
  *   user application:
  *      - SystemInit(): This function is called at startup just after reset and 
  *                      before branch to main program. This call is made inside
  *                      the "startup_ch32v4x7.s" file.
  *
  *      - SystemCoreClock variable: Contains the core clock (HCLK), it can be used
  *                                  by the user application to setup the SysTick 
  *                                  timer or configure other parameters.
  *                                     
  *      - SystemCoreClockUpdate(): Updates the variable SystemCoreClock and must
  *                                 be called whenever the core clock is changed
  *                                 during program execution.
  *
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
  */

/** @addtogroup CMSIS
  * @{
  */

/** @addtogroup ch32v407_system
  * @{
  */  
  
/** @addtogroup CH32V407_System_Private_Includes
  * @{
  */


#include "ch32v407xx.h"

#if !defined  (HSE_VALUE) 
  #define HSE_VALUE    ((uint32_t)25000000) /*!< Default value of the External oscillator in Hz */
#endif /* HSE_VALUE */

#if !defined  (HSI_VALUE)
  #define HSI_VALUE    ((uint32_t)20000000) /*!< Value of the Internal oscillator in Hz*/
#endif /* HSI_VALUE */

/**
  * @}
  */

/** @addtogroup CH32V407_System_Private_TypesDefinitions
  * @{
  */

/**
  * @}
  */

/** @addtogroup CH32V407_System_Private_Defines
  * @{
  */


/**
  * @}
  */

/** @addtogroup CH32V407_System_Private_Macros
  * @{
  */

/**
  * @}
  */

/** @addtogroup CH32V407_System_Private_Variables
  * @{
  */
  /* This variable is updated in three ways:
      1) by calling CMSIS function SystemCoreClockUpdate()
      2) by calling HAL API function HAL_RCC_GetHCLKFreq()
      3) each time HAL_RCC_ClockConfig() is called to configure the system clock frequency 
         Note: If you use this function to configure the system clock; then there
               is no need to call the 2 first functions listed above, since SystemCoreClock
               variable is updated automatically.
  */
uint32_t SystemCoreClock = 20000000;
const uint8_t AHBPrescTable[16] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 6, 7, 8, 9};
const uint8_t APBPrescTable[8]  = {0, 0, 0, 0, 1, 2, 3, 4};
/**
  * @}
  */

/** @addtogroup CH32V407_System_Private_FunctionPrototypes
  * @{
  */

/**
  * @}
  */

/** @addtogroup CH32V407_System_Private_Functions
  * @{
  */

/**
  * @brief  Setup the microcontroller system
  *         Initialize the FPU setting, vector table location and External memory 
  *         configuration.
  * @param  None
  * @retval None
  */
void SystemInit(void)
{
}

/**
   * @brief  Update SystemCoreClock variable according to Clock Register Values.
  *         The SystemCoreClock variable contains the core clock (HCLK), it can
  *         be used by the user application to setup the SysTick timer or configure
  *         other parameters.
  *           
  * @note   Each time the core clock (HCLK) changes, this function must be called
  *         to update SystemCoreClock variable value. Otherwise, any configuration
  *         based on this variable will be incorrect.         
  *     
  * @note   - The system frequency computed by this function is not the real 
  *           frequency in the chip. It is calculated based on the predefined 
  *           constant and the selected clock source:
  *             
  *           - If SYSCLK source is HSI, SystemCoreClock will contain the HSI_VALUE(*)
  *                                              
  *           - If SYSCLK source is HSE, SystemCoreClock will contain the HSE_VALUE(**)
  *                          
  *           - If SYSCLK source is PLL, SystemCoreClock will contain the HSE_VALUE(**) 
  *             or HSI_VALUE(*) multiplied/divided by the PLL factors.
  *         
  *         (*) HSI_VALUE is a constant defined in ch32v407_hal_conf.h file (default value
  *             16 MHz) but the real value may vary depending on the variations
  *             in voltage and temperature.   
  *    
  *         (**) HSE_VALUE is a constant defined in ch32v407_hal_conf.h file (its value
  *              depends on the application requirements), user has to ensure that HSE_VALUE
  *              is same as the real frequency of the crystal used. Otherwise, this function
  *              may have wrong result.
  *                
  *         - The result of this function could be not correct when using fractional
  *           value for HSE crystal.
  *     
  * @param  None
  * @retval None
  */
void SystemCoreClockUpdate(void)
{
  uint32_t tmp;
  uint32_t pllsource;
  uint32_t pllmull;
  uint32_t index;

  /* PLL multiplication factor table, indexed by (RCC_CFGR0_PLLMULL >> 17) */
  static const uint8_t aPLLMULTB[32] = {8U, 9U, 10U, 11U, 12U, 25U, 13U, 27U, 14U, 29U, 15U, 31U, 16U, 33U, 17U, 35U,
                                        18U, 37U, 19U, 39U, 20U, 21U, 22U, 24U, 26U, 28U, 30U, 32U, 34U, 36U, 38U, 40U};

  /* Get SYSCLK source -------------------------------------------------------*/
  tmp = RCC->CFGR0 & RCC_CFGR0_SWS_Msk;

  switch (tmp)
  {
    case 0x04U:  /* HSE used as system clock source */
      SystemCoreClock = HSE_VALUE;
      break;

    case 0x08U:  /* PLL used as system clock source */
      pllsource = RCC->CFGR0 & RCC_CFGR0_PLLSRC_Msk;
      index = (RCC->CFGR0 & RCC_CFGR0_PLLMUL_Msk) >> RCC_CFGR0_PLLMUL_Pos;
      pllmull = aPLLMULTB[index];

      if (pllsource == 0U)
      {
        /* HSI used as PLL clock source */
        SystemCoreClock = HSI_VALUE * pllmull;
      }
      else
      {
        /* HSE used as PLL clock source */
        SystemCoreClock = HSE_VALUE * pllmull;
      }

      /* Some multiplication factors are fractional (x.5) */
      if ((index > 4U) && (index < 20U) && ((index & 0x1U) != 0U))
      {
        SystemCoreClock >>= 1U;
      }
      break;

    default:  /* HSI used as system clock source */
      SystemCoreClock = HSI_VALUE;
      break;
  }

  /* Compute HCLK frequency --------------------------------------------------*/
  /* Get HCLK prescaler */
  tmp = AHBPrescTable[(RCC->CFGR0 & RCC_CFGR0_HPRE_Msk) >> RCC_CFGR0_HPRE_Pos];
  /* HCLK frequency */
  SystemCoreClock >>= tmp;
}


/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */
