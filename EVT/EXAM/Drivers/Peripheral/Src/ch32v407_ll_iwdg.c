/**
  ******************************************************************************
  * @file    ch32v407_ll_iwdg.c
  * @brief   IWDG LL module driver for CH32V407.
  ******************************************************************************
  */
#if defined(USE_FULL_LL_DRIVER) || defined(CH32V407)

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_ll_iwdg.h"
#ifdef  USE_FULL_ASSERT
#include "ch32_assert.h"
#else
#define assert_param(expr) ((void)0U)
#endif /* USE_FULL_ASSERT */

/** @addtogroup CH32V407_LL_Driver
  * @{
  */

#if defined (IWDG)

/* CH32V407 LL IWDG implementation */

/**
  * @brief  Initialize the IWDG according to the specified parameters.
  * @param  IWDGx IWDG Instance
  * @param  IWDG_InitStruct pointer to a @ref LL_IWDG_InitTypeDef structure
  * @retval An ErrorStatus enumeration value (SUCCESS, the CH32 success value)
  */
ErrorStatus LL_IWDG_Init(IWDG_TypeDef *IWDGx, LL_IWDG_InitTypeDef *IWDG_InitStruct)
{
  /* Enable the write access to the PSCR and RLDR registers */
  LL_IWDG_EnableWriteAccess(IWDGx);

  /* Set the prescaler divider */
  LL_IWDG_SetPrescaler(IWDGx, IWDG_InitStruct->Prescaler);

  /* Set the reload value */
  LL_IWDG_SetReload(IWDGx, IWDG_InitStruct->Reload);

  /* Wait until the prescaler divider and the reload value are updated:
     add a time out here for a robust application if required */
  while (LL_IWDG_IsActiveFlag_PVU(IWDGx) == 1U)
  {
  }

  while (LL_IWDG_IsActiveFlag_RVU(IWDGx) == 1U)
  {
  }

  return SUCCESS;
}

/**
  * @brief  De-initialize the IWDG configuration (prescaler divider and reload
  *         value back to their reset values).
  * @param  IWDGx IWDG Instance
  * @retval An ErrorStatus enumeration value (SUCCESS, the CH32 success value)
  */
ErrorStatus LL_IWDG_DeInit(IWDG_TypeDef *IWDGx)
{
  /* Enable the write access to the PSCR and RLDR registers */
  LL_IWDG_EnableWriteAccess(IWDGx);

  /* Reset values: prescaler divider /4 and reload value 0x0FFF */
  LL_IWDG_SetPrescaler(IWDGx, LL_IWDG_PRESCALER_4);
  LL_IWDG_SetReload(IWDGx, 0x00000FFFU);

  while (LL_IWDG_IsActiveFlag_PVU(IWDGx) == 1U)
  {
  }

  while (LL_IWDG_IsActiveFlag_RVU(IWDGx) == 1U)
  {
  }

  return SUCCESS;
}

/**
  * @brief  Set each field of a @ref LL_IWDG_InitTypeDef structure to its default value.
  * @param  IWDG_InitStruct pointer to a @ref LL_IWDG_InitTypeDef structure
  * @retval None
  */
void LL_IWDG_StructInit(LL_IWDG_InitTypeDef *IWDG_InitStruct)
{
  IWDG_InitStruct->Prescaler = LL_IWDG_PRESCALER_4;
  IWDG_InitStruct->Reload    = 0x00000FFFU;
}


#endif /* defined (IWDG) */

/**
  * @}
  */

#endif /* USE_FULL_LL_DRIVER || CH32V407 */
