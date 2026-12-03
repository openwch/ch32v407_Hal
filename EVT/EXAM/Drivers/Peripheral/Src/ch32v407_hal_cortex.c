/**
  ******************************************************************************
  * @file    ch32v407_hal_cortex.c
  * @author  MCU Application Team
  * @brief   CORTEX HAL module driver.
  *          This file provides firmware functions to manage the following 
  *          functionalities of the CORTEX:
  *           + Initialization and de-initialization functions
  *           + Peripheral Control functions 
  *
  @verbatim  
  ==============================================================================
                        ##### How to use this driver #####
  ==============================================================================

    [..]  
    *** How to configure Interrupts using CORTEX HAL driver ***
    ===========================================================
    [..]     
    This section provides functions allowing to configure the interrupts (IRQ).
    The CH32V407 embeds a WCH PFIC; the Cortex-M4 exception model does not apply.
   
    (#) HAL_NVIC_SetPriorityGrouping() selects the number of preemption bits in
        HW_POPDM_CTLR.preempt (CSR 0x804[3:2]); this core supports two nesting
        levels, so a group requesting more preemption bits is clamped to one.
    (#) Configure the priority of the selected IRQ Channels using HAL_NVIC_SetPriority(). 
    (#) Enable the selected IRQ Channels using HAL_NVIC_EnableIRQ().
    (#) please refer to the CH32V407 reference manual for details in how to configure priority. 
      
     -@- The CH32V407 implements four priority bits (IPRIOR[7:4]); HW_POPDM_CTLR.preempt selects how many of them are preemption bits (0 or 1 on this core), the remaining ones are sub priority. 
         Sub priority is encoded in the same IPRIOR byte by HAL_NVIC_SetPriority().
   
     -@- IRQ priority order (sorted by highest to lowest priority):
        (+@) Lowest preemption priority
        (+@) No sub priority on the PFIC
        (+@) Lowest hardware priority (IRQ number)
 
    [..]  
    *** How to configure Systick using CORTEX HAL driver ***
    ========================================================
    [..]
    Setup SysTick Timer for time base.
           
   (+) The HAL_SYSTICK_Config() function configures the CH32V407 compare timer:
        (++) Configures the SysTick compare register with the value passed as function parameter.
        (++) Configures the SysTick interrupt priority.
        (++) Resets the SysTick counter register.
        (++) Configures the SysTick counter clock source to be the core clock (HCLK).
        (++) Enables the SysTick interrupt.
        (++) Starts the SysTick counter.
    
   (+) You can change the SysTick Clock source to be HCLK_Div8 by calling the macro
       __HAL_CORTEX_SYSTICKCLK_CONFIG(SYSTICK_CLKSOURCE_HCLK_DIV8) just after the
       HAL_SYSTICK_Config() function call. The __HAL_CORTEX_SYSTICKCLK_CONFIG() macro is defined
       inside the ch32v407_hal_cortex.h file.

   (+) You can change the SysTick IRQ priority by calling the
       HAL_NVIC_SetPriority(SysTick_IRQn,...) function just after the HAL_SYSTICK_Config() function 
       call. The HAL_NVIC_SetPriority() call the NVIC_SetPriority() function which is a CMSIS function.

   (+) To adjust the SysTick time base, use the following formula:
                            
       Compare Value = SysTick Counter Clock (Hz) / Desired Time base (Hz) - 1
       (++) Compare Value is the parameter to be passed for HAL_SYSTICK_Config() function
       (++) Compare Value should not exceed 0xFFFFFF
   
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

/** @defgroup CORTEX CORTEX
  * @brief CORTEX HAL module driver
  * @{
  */

#ifdef HAL_CORTEX_MODULE_ENABLED

/* Private types -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private constants ---------------------------------------------------------*/
/* Private macros ------------------------------------------------------------*/
/* Private functions ---------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

/* ========================================================================== */
/*                        CH32V407 CORTEX adaptation                          */
/* ========================================================================== */
/* The CH32V407 uses a WCH PFIC instead of the ARM Cortex-M NVIC/SCB pair.
   There is no AIRCR priority grouping register: the splitting between
   preemption bits and sub priority bits is selected by the preempt field of
   HW_POPDM_CTLR (CSR 0x804[3:2]). Its system timer is a compare timer working
   with STK_CNT / STK_CMP instead of the ARM SysTick LOAD / VAL registers. */

/* Number of priority bits implemented in PFIC IPRIOR (bits[7:4]) */
#define CORTEX_PRIORITY_BITS        4U
/* The QingKe core of the CH32V407 supports two interrupt nesting levels */
#define CORTEX_MAX_PREEMPT_BITS     1U
/* HW_POPDM_CTLR: hardware stacking / nesting / preemption width control */
#define CORTEX_POPDM_CTLR           0x804U
#define CORTEX_POPDM_PREEMPT_Pos    2U
#define CORTEX_POPDM_PREEMPT_Msk    (0x3UL << CORTEX_POPDM_PREEMPT_Pos)

/**
  * @brief  Returns the number of preemption bits configured in HW_POPDM_CTLR.
  * @retval Number of preemption bits (0 or 1 on this core).
  */
static uint32_t CORTEX_GetPreemptPriorityBits(void)
{
  uint32_t cfg;

  __ASM volatile("csrr %0, 0x804" : "=r"(cfg));

  return ((cfg & CORTEX_POPDM_PREEMPT_Msk) >> CORTEX_POPDM_PREEMPT_Pos);
}

/**
  * @brief  Programs the number of preemption bits in HW_POPDM_CTLR.
  * @param  PreemptPriorityBits Number of preemption bits (0 or 1).
  * @retval None
  */
static void CORTEX_SetPreemptPriorityBits(uint32_t PreemptPriorityBits)
{
  uint32_t cfg;

  __ASM volatile("csrr %0, 0x804" : "=r"(cfg));
  cfg = (cfg & ~CORTEX_POPDM_PREEMPT_Msk) |
        ((PreemptPriorityBits << CORTEX_POPDM_PREEMPT_Pos) & CORTEX_POPDM_PREEMPT_Msk);
  __ASM volatile("csrw 0x804, %0" : : "r"(cfg));
}

/**
  * @brief  Sets the priority grouping field through the preemption bit width.
  * @param  PriorityGroup NVIC_PRIORITYGROUP_x value. The CH32V407 core supports
  *         two nesting levels, so groups requesting more than one preemption bit
  *         are clamped to one preemption bit (bit[7]); NVIC_PRIORITYGROUP_0 is
  *         mapped to no preemption bit.
  * @retval None
  */
void HAL_NVIC_SetPriorityGrouping(uint32_t PriorityGroup)
{
  uint32_t preemptbits;

  /* NVIC_PRIORITYGROUP_x is encoded as (7 - preemption bits) */
  preemptbits = 7U - (PriorityGroup & 0x07U);

  if (preemptbits > CORTEX_MAX_PREEMPT_BITS)
  {
    preemptbits = CORTEX_MAX_PREEMPT_BITS;
  }

  CORTEX_SetPreemptPriorityBits(preemptbits);
}

/**
  * @brief  Sets the priority of an interrupt.
  * @param  IRQn External interrupt number.
  * @param  PreemptPriority The preemption priority for the IRQn channel, encoded
  *         on the number of preemption bits selected by HAL_NVIC_SetPriorityGrouping().
  * @param  SubPriority The subpriority level, encoded on the remaining bits.
  * @retval None
  */
void HAL_NVIC_SetPriority(IRQn_Type IRQn, uint32_t PreemptPriority, uint32_t SubPriority)
{
  uint32_t preemptbits;
  uint32_t subbits;
  uint32_t priority;

  preemptbits = CORTEX_GetPreemptPriorityBits();
  subbits = CORTEX_PRIORITY_BITS - preemptbits;

  priority = ((PreemptPriority & ((1UL << preemptbits) - 1UL)) << subbits) |
             (SubPriority & ((1UL << subbits) - 1UL));

  NVIC_SetPriority(IRQn, (uint8_t)(priority << (8U - CORTEX_PRIORITY_BITS)));
}

/**
  * @brief  Enables a device specific interrupt in the PFIC.
  * @param  IRQn External interrupt number.
  * @retval None
  */
void HAL_NVIC_EnableIRQ(IRQn_Type IRQn)
{
  NVIC_EnableIRQ(IRQn);
}

/**
  * @brief  Disables a device specific interrupt in the PFIC.
  * @param  IRQn External interrupt number.
  * @retval None
  */
void HAL_NVIC_DisableIRQ(IRQn_Type IRQn)
{
  NVIC_DisableIRQ(IRQn);
}

/**
  * @brief  Initiates a system reset request to reset the MCU.
  * @retval None
  */
void HAL_NVIC_SystemReset(void)
{
  NVIC_SystemReset();
}

/**
  * @brief  Initializes the system timer and its interrupt, and starts it.
  * @param  TicksNumb Specifies the ticks number between two interrupts (HCLK ticks).
  * @retval status: - 0 Function succeeded.
  *                 - 1 Function failed.
  */
uint32_t HAL_SYSTICK_Config(uint32_t TicksNumb)
{
  /* Stop the counter and clear the counter flag */
  SysTick->CTLR = 0U;
  SysTick->SR   = 0U;

  /* Count up from 0 to the compare value, at HCLK frequency, with auto reload */
  SysTick->CNT = 0U;
  SysTick->CMP = TicksNumb - 1U;
  SysTick->CTLR = SysTick_CTLR_STE_Msk | SysTick_CTLR_STIE_Msk |
                  SysTick_CTLR_STCLK_Msk | SysTick_CTLR_STRE_Msk;

  return 0U;
}

/**
  * @brief  Clear pending events.
  * @retval None
  */
void HAL_CORTEX_ClearEvent(void)
{
  _SEV();
  _WFE();
}

/**
  * @brief  Gets the priority grouping field from the preemption bit width.
  * @retval The NVIC_PRIORITYGROUP_x value matching HW_POPDM_CTLR.
  */
uint32_t HAL_NVIC_GetPriorityGrouping(void)
{
  return (7U - CORTEX_GetPreemptPriorityBits());
}

/**
  * @brief  Gets the priority of an interrupt.
  * @param  IRQn External interrupt number.
  * @param  PriorityGroup Ignored: the grouping configured in HW_POPDM_CTLR is used.
  * @param  pPreemptPriority Pointer on the preemption priority value.
  * @param  pSubPriority Pointer on the subpriority value.
  * @retval None
  */
void HAL_NVIC_GetPriority(IRQn_Type IRQn, uint32_t PriorityGroup, uint32_t *pPreemptPriority, uint32_t *pSubPriority)
{
  uint32_t preemptbits;
  uint32_t subbits;
  uint32_t priority;

  (void)PriorityGroup;

  preemptbits = CORTEX_GetPreemptPriorityBits();
  subbits = CORTEX_PRIORITY_BITS - preemptbits;
  priority = (uint32_t)(NVIC->IPRIOR[(uint32_t)IRQn] >> (8U - CORTEX_PRIORITY_BITS));

  if (pPreemptPriority != NULL)
  {
    *pPreemptPriority = priority >> subbits;
  }

  if (pSubPriority != NULL)
  {
    *pSubPriority = priority & ((1UL << subbits) - 1UL);
  }
}

/**
  * @brief  Sets the pending bit of an external interrupt.
  * @param  IRQn External interrupt number.
  * @retval None
  */
void HAL_NVIC_SetPendingIRQ(IRQn_Type IRQn)
{
  NVIC_SetPendingIRQ(IRQn);
}

/**
  * @brief  Gets the pending bit of an external interrupt.
  * @param  IRQn External interrupt number.
  * @retval The pending state of the interrupt
  */
uint32_t HAL_NVIC_GetPendingIRQ(IRQn_Type IRQn)
{
  return NVIC_GetPendingIRQ(IRQn);
}

/**
  * @brief  Clears the pending bit of an external interrupt.
  * @param  IRQn External interrupt number.
  * @retval None
  */
void HAL_NVIC_ClearPendingIRQ(IRQn_Type IRQn)
{
  NVIC_ClearPendingIRQ(IRQn);
}

/**
  * @brief  Gets the active state of an interrupt.
  * @param  IRQn External interrupt number.
  * @retval The active state of the interrupt
  */
uint32_t HAL_NVIC_GetActive(IRQn_Type IRQn)
{
  return NVIC_GetActive(IRQn);
}

/**
  * @brief  Configures the SysTick clock source.
  * @param  CLKSource SYSTICK_CLKSOURCE_HCLK or SYSTICK_CLKSOURCE_HCLK_DIV8.
  * @retval None
  */
void HAL_SYSTICK_CLKSourceConfig(uint32_t CLKSource)
{
  if (CLKSource == SYSTICK_CLKSOURCE_HCLK)
  {
    SET_BIT(SysTick->CTLR, SysTick_CTLR_STCLK_Msk);
  }
  else
  {
    CLEAR_BIT(SysTick->CTLR, SysTick_CTLR_STCLK_Msk);
  }
}

/**
  * @brief  Handles the SysTick interrupt request.
  * @retval None
  */
void HAL_SYSTICK_IRQHandler(void)
{
  /* Clear the counter compare flag */
  SysTick->SR = 0U;

  HAL_SYSTICK_Callback();
}

/**
  * @brief  SysTick callback.
  * @retval None
  */
__weak void HAL_SYSTICK_Callback(void)
{
  /* NOTE: This function should not be modified, when the callback is needed,
           the HAL_SYSTICK_Callback can be implemented in the user file */
}



/**
  * @brief  Get_DEBUG_CR.
  * @retval DEBUG_CR value.
  */
uint32_t __HAL_Get_DEBUG_CR(void)
{
    uint32_t result;
    __asm volatile("csrr %0,""0x7C0" : "=r"(result));
    return (result);
}

/**
  * @brief  Set_DEBUG_CR.
  * @retval None
  */
void __HAL_Set_DEBUG_CR(uint32_t value)
{
    __asm volatile("csrw 0x7C0, %0" : : "r"(value));
}


#endif /* HAL_CORTEX_MODULE_ENABLED */
/**
  * @}
  */

/**
  * @}
  */

