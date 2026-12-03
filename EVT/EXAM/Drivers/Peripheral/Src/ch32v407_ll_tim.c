/**
  ******************************************************************************
  * @file    ch32v407_ll_tim.c
  * @author  MCU Application Team
  * @brief   TIM LL module driver.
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
#if defined(USE_FULL_LL_DRIVER) || defined(CH32V407)

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_ll_tim.h"

#ifdef  USE_FULL_ASSERT
#include "ch32_assert.h"
#else
#define assert_param(expr) ((void)0U)
#endif /* USE_FULL_ASSERT */

/** @addtogroup CH32V407_LL_Driver
  * @{
  */

#if defined (TIM1) || defined (TIM2) || defined (TIM3) || defined (TIM4) || defined (TIM5) || defined (TIM6) || defined (TIM7) || defined (TIM8) || defined (TIM9) || defined (TIM10) || defined (TIM11) || defined (TIM12) || defined (TIM13) || defined (TIM14)

/* CH32V407 LL TIM implementation */

/**
  * @brief  Initialize the time base unit according to the specified parameters.
  * @param  TIMx Timer instance
  * @param  TIM_InitStruct pointer to a @ref LL_TIM_InitTypeDef structure
  * @retval An ErrorStatus enumeration value (SUCCESS, the CH32 success value)
  */
ErrorStatus LL_TIM_Init(TIM_TypeDef *TIMx, LL_TIM_InitTypeDef *TIM_InitStruct)
{
  /* Set the prescaler, the auto reload and the repetition counter values */
  WRITE_REG(TIMx->PSC, TIM_InitStruct->Prescaler);
  WRITE_REG(TIMx->ATRLR, TIM_InitStruct->Autoreload);
  WRITE_REG(TIMx->RPTCR, TIM_InitStruct->RepetitionCounter);

  /* Set the counting direction and the center aligned mode */
  MODIFY_REG(TIMx->CTLR1, (TIM_CTLR1_DIR | TIM_CTLR1_CMS_Msk), TIM_InitStruct->CounterMode);

  /* Set the clock division */
  MODIFY_REG(TIMx->CTLR1, TIM_CTLR1_CKD, TIM_InitStruct->ClockDivision);

  /* Generate an update event to load the prescaler and the auto reload values */
  SET_BIT(TIMx->SWEVGR, TIM_SWEVGR_UG);

  /* Clear the update flag raised by the event generation */
  WRITE_REG(TIMx->INTFR, ~TIM_INTFR_UIF);

  return SUCCESS;
}

/**
  * @brief  De-initialize the timer registers.
  * @param  TIMx Timer instance
  * @retval An ErrorStatus enumeration value (SUCCESS, the CH32 success value)
  */
ErrorStatus LL_TIM_DeInit(TIM_TypeDef *TIMx)
{
  /* Counter and time base registers */
  WRITE_REG(TIMx->CTLR1, 0x00000000U);
  WRITE_REG(TIMx->CTLR2, 0x00000000U);
  WRITE_REG(TIMx->SMCFGR, 0x00000000U);
  WRITE_REG(TIMx->DMAINTENR, 0x00000000U);
  WRITE_REG(TIMx->INTFR, 0x00000000U);
  WRITE_REG(TIMx->SWEVGR, 0x00000000U);

  /* Capture/compare registers */
  WRITE_REG(TIMx->CHCTLR1, 0x00000000U);
  WRITE_REG(TIMx->CHCTLR2, 0x00000000U);
  WRITE_REG(TIMx->CCER, 0x00000000U);
  WRITE_REG(TIMx->CNT, 0x00000000U);
  WRITE_REG(TIMx->PSC, 0x00000000U);
  WRITE_REG(TIMx->ATRLR, 0x00000000U);
  WRITE_REG(TIMx->RPTCR, 0x00000000U);

  /* Break and dead time register */
  WRITE_REG(TIMx->BDTR, 0x00000000U);

  WRITE_REG(TIMx->DMAADR, 0x00000000U);
  WRITE_REG(TIMx->AUX, 0x00000000U);
  WRITE_REG(TIMx->DMACFGR, 0x00000000U);

  return SUCCESS;
}

/**
  * @brief  Set each field of a @ref LL_TIM_InitTypeDef structure to its default value.
  * @param  TIM_InitStruct pointer to a @ref LL_TIM_InitTypeDef structure
  * @retval None
  */
void LL_TIM_StructInit(LL_TIM_InitTypeDef *TIM_InitStruct)
{
  TIM_InitStruct->Prescaler         = 0x00000000U;
  TIM_InitStruct->CounterMode       = LL_TIM_COUNTERMODE_UP;
  TIM_InitStruct->Autoreload        = 0x0000FFFFU;
  TIM_InitStruct->ClockDivision     = LL_TIM_CLOCKDIVISION_DIV1;
  TIM_InitStruct->RepetitionCounter = 0x00000000U;
}

/* Private functions ---------------------------------------------------------*/
/**
  * @brief  Configure the output channel 1.
  * @param  TIMx Timer instance
  * @param  TIM_OC_InitStruct pointer to a @ref LL_TIM_OC_InitTypeDef structure
  * @retval An ErrorStatus enumeration value (SUCCESS)
  */
static ErrorStatus OC1Config(TIM_TypeDef *TIMx, LL_TIM_OC_InitTypeDef *TIM_OC_InitStruct)
{
  uint32_t tmpccer;
  uint32_t tmpccmr1;
  uint32_t tmpctlr2;

  /* Disable the channel: reset CC1E */
  CLEAR_BIT(TIMx->CCER, TIM_CCER_CC1E_Msk);

  /* Get the current register values */
  tmpccer  = READ_REG(TIMx->CCER);
  tmpctlr2 = READ_REG(TIMx->CTLR2);
  tmpccmr1 = READ_REG(TIMx->CHCTLR1);

  /* Reset the capture/compare selection and set the output compare mode */
  CLEAR_BIT(tmpccmr1, TIM_CHCTLR1_CC1S);
  MODIFY_REG(tmpccmr1, TIM_CHCTLR1_OC1M, TIM_OC_InitStruct->OCMode);

  /* Set the output compare polarity and state */
  MODIFY_REG(tmpccer, TIM_CCER_CC1P_Msk, TIM_OC_InitStruct->OCPolarity);
  MODIFY_REG(tmpccer, TIM_CCER_CC1E_Msk, TIM_OC_InitStruct->OCState);

  /* The complementary output and the idle states only exist on TIM1 and TIM8 */
  if ((TIMx == TIM1) || (TIMx == TIM8))
  {
    MODIFY_REG(tmpccer, TIM_CCER_CC1NP_Msk, (TIM_OC_InitStruct->OCNPolarity << 2U));
    MODIFY_REG(tmpccer, TIM_CCER_CC1NE_Msk, (TIM_OC_InitStruct->OCNState << 2U));
    MODIFY_REG(tmpctlr2, TIM_CTLR2_OIS1_Msk, TIM_OC_InitStruct->OCIdleState);
    MODIFY_REG(tmpctlr2, TIM_CTLR2_OIS1N_Msk, (TIM_OC_InitStruct->OCNIdleState << 1U));
  }

  /* Write back the modified registers */
  WRITE_REG(TIMx->CTLR2, tmpctlr2);
  WRITE_REG(TIMx->CHCTLR1, tmpccmr1);

  /* Set the capture/compare value */
  LL_TIM_OC_SetCompareCH1(TIMx, TIM_OC_InitStruct->CompareValue);

  WRITE_REG(TIMx->CCER, tmpccer);

  return SUCCESS;
}

/**
  * @brief  Configure the output channel 2.
  * @param  TIMx Timer instance
  * @param  TIM_OC_InitStruct pointer to a @ref LL_TIM_OC_InitTypeDef structure
  * @retval An ErrorStatus enumeration value (SUCCESS)
  */
static ErrorStatus OC2Config(TIM_TypeDef *TIMx, LL_TIM_OC_InitTypeDef *TIM_OC_InitStruct)
{
  uint32_t tmpccer;
  uint32_t tmpccmr1;
  uint32_t tmpctlr2;

  /* Disable the channel: reset CC2E */
  CLEAR_BIT(TIMx->CCER, TIM_CCER_CC2E_Msk);

  /* Get the current register values */
  tmpccer  = READ_REG(TIMx->CCER);
  tmpctlr2 = READ_REG(TIMx->CTLR2);
  tmpccmr1 = READ_REG(TIMx->CHCTLR1);

  /* Reset the capture/compare selection and set the output compare mode */
  CLEAR_BIT(tmpccmr1, TIM_CHCTLR1_CC2S);
  MODIFY_REG(tmpccmr1, TIM_CHCTLR1_OC2M, (TIM_OC_InitStruct->OCMode << 8U));

  /* Set the output compare polarity and state */
  MODIFY_REG(tmpccer, TIM_CCER_CC2P_Msk, (TIM_OC_InitStruct->OCPolarity << 4U));
  MODIFY_REG(tmpccer, TIM_CCER_CC2E_Msk, (TIM_OC_InitStruct->OCState << 4U));

  /* The complementary output and the idle states only exist on TIM1 and TIM8 */
  if ((TIMx == TIM1) || (TIMx == TIM8))
  {
    MODIFY_REG(tmpccer, TIM_CCER_CC2NP_Msk, (TIM_OC_InitStruct->OCNPolarity << 6U));
    MODIFY_REG(tmpccer, TIM_CCER_CC2NE_Msk, (TIM_OC_InitStruct->OCNState << 6U));
    MODIFY_REG(tmpctlr2, TIM_CTLR2_OIS2_Msk, (TIM_OC_InitStruct->OCIdleState << 2U));
    MODIFY_REG(tmpctlr2, TIM_CTLR2_OIS2N_Msk, (TIM_OC_InitStruct->OCNIdleState << 3U));
  }

  /* Write back the modified registers */
  WRITE_REG(TIMx->CTLR2, tmpctlr2);
  WRITE_REG(TIMx->CHCTLR1, tmpccmr1);

  /* Set the capture/compare value */
  LL_TIM_OC_SetCompareCH2(TIMx, TIM_OC_InitStruct->CompareValue);

  WRITE_REG(TIMx->CCER, tmpccer);

  return SUCCESS;
}

/**
  * @brief  Configure the output channel 3.
  * @param  TIMx Timer instance
  * @param  TIM_OC_InitStruct pointer to a @ref LL_TIM_OC_InitTypeDef structure
  * @retval An ErrorStatus enumeration value (SUCCESS)
  */
static ErrorStatus OC3Config(TIM_TypeDef *TIMx, LL_TIM_OC_InitTypeDef *TIM_OC_InitStruct)
{
  uint32_t tmpccer;
  uint32_t tmpccmr2;
  uint32_t tmpctlr2;

  /* Disable the channel: reset CC3E */
  CLEAR_BIT(TIMx->CCER, TIM_CCER_CC3E_Msk);

  /* Get the current register values */
  tmpccer  = READ_REG(TIMx->CCER);
  tmpctlr2 = READ_REG(TIMx->CTLR2);
  tmpccmr2 = READ_REG(TIMx->CHCTLR2);

  /* Reset the capture/compare selection and set the output compare mode */
  CLEAR_BIT(tmpccmr2, TIM_CHCTLR2_CC3S);
  MODIFY_REG(tmpccmr2, TIM_CHCTLR2_OC3M, TIM_OC_InitStruct->OCMode);

  /* Set the output compare polarity and state */
  MODIFY_REG(tmpccer, TIM_CCER_CC3P_Msk, (TIM_OC_InitStruct->OCPolarity << 8U));
  MODIFY_REG(tmpccer, TIM_CCER_CC3E_Msk, (TIM_OC_InitStruct->OCState << 8U));

  /* The complementary output and the idle states only exist on TIM1 and TIM8 */
  if ((TIMx == TIM1) || (TIMx == TIM8))
  {
    MODIFY_REG(tmpccer, TIM_CCER_CC3NP_Msk, (TIM_OC_InitStruct->OCNPolarity << 10U));
    MODIFY_REG(tmpccer, TIM_CCER_CC3NE_Msk, (TIM_OC_InitStruct->OCNState << 10U));
    MODIFY_REG(tmpctlr2, TIM_CTLR2_OIS3_Msk, (TIM_OC_InitStruct->OCIdleState << 4U));
    MODIFY_REG(tmpctlr2, TIM_CTLR2_OIS3N_Msk, (TIM_OC_InitStruct->OCNIdleState << 5U));
  }

  /* Write back the modified registers */
  WRITE_REG(TIMx->CTLR2, tmpctlr2);
  WRITE_REG(TIMx->CHCTLR2, tmpccmr2);

  /* Set the capture/compare value */
  LL_TIM_OC_SetCompareCH3(TIMx, TIM_OC_InitStruct->CompareValue);

  WRITE_REG(TIMx->CCER, tmpccer);

  return SUCCESS;
}

/**
  * @brief  Configure the output channel 4.
  * @param  TIMx Timer instance
  * @param  TIM_OC_InitStruct pointer to a @ref LL_TIM_OC_InitTypeDef structure
  * @retval An ErrorStatus enumeration value (SUCCESS)
  */
static ErrorStatus OC4Config(TIM_TypeDef *TIMx, LL_TIM_OC_InitTypeDef *TIM_OC_InitStruct)
{
  uint32_t tmpccer;
  uint32_t tmpccmr2;
  uint32_t tmpctlr2;

  /* Disable the channel: reset CC4E */
  CLEAR_BIT(TIMx->CCER, TIM_CCER_CC4E_Msk);

  /* Get the current register values */
  tmpccer  = READ_REG(TIMx->CCER);
  tmpctlr2 = READ_REG(TIMx->CTLR2);
  tmpccmr2 = READ_REG(TIMx->CHCTLR2);

  /* Reset the capture/compare selection and set the output compare mode */
  CLEAR_BIT(tmpccmr2, TIM_CHCTLR2_CC4S);
  MODIFY_REG(tmpccmr2, TIM_CHCTLR2_OC4M, (TIM_OC_InitStruct->OCMode << 8U));

  /* Set the output compare polarity and state */
  MODIFY_REG(tmpccer, TIM_CCER_CC4P_Msk, (TIM_OC_InitStruct->OCPolarity << 12U));
  MODIFY_REG(tmpccer, TIM_CCER_CC4E_Msk, (TIM_OC_InitStruct->OCState << 12U));

  /* The output idle state only exists on TIM1 and TIM8 (no complementary output on CH4) */
  if ((TIMx == TIM1) || (TIMx == TIM8))
  {
    MODIFY_REG(tmpctlr2, TIM_CTLR2_OIS4_Msk, (TIM_OC_InitStruct->OCIdleState << 6U));
  }

  /* Write back the modified registers */
  WRITE_REG(TIMx->CTLR2, tmpctlr2);
  WRITE_REG(TIMx->CHCTLR2, tmpccmr2);

  /* Set the capture/compare value */
  LL_TIM_OC_SetCompareCH4(TIMx, TIM_OC_InitStruct->CompareValue);

  WRITE_REG(TIMx->CCER, tmpccer);

  return SUCCESS;
}

/**
  * @brief  Set each field of a @ref LL_TIM_OC_InitTypeDef structure to its default value.
  * @param  TIM_OC_InitStruct pointer to a @ref LL_TIM_OC_InitTypeDef structure
  * @retval None
  */
void LL_TIM_OC_StructInit(LL_TIM_OC_InitTypeDef *TIM_OC_InitStruct)
{
  TIM_OC_InitStruct->OCMode       = LL_TIM_OCMODE_FROZEN;
  TIM_OC_InitStruct->OCState      = LL_TIM_OCSTATE_DISABLE;
  TIM_OC_InitStruct->OCNState     = LL_TIM_OCSTATE_DISABLE;
  TIM_OC_InitStruct->CompareValue = 0x00000000U;
  TIM_OC_InitStruct->OCPolarity   = LL_TIM_OCPOLARITY_HIGH;
  TIM_OC_InitStruct->OCNPolarity  = LL_TIM_OCPOLARITY_HIGH;
  TIM_OC_InitStruct->OCIdleState  = LL_TIM_OCIDLESTATE_LOW;
  TIM_OC_InitStruct->OCNIdleState = LL_TIM_OCIDLESTATE_LOW;
}

/**
  * @brief  Configure one output channel of the timer.
  * @param  TIMx Timer instance
  * @param  Channel LL_TIM_CHANNEL_CH1 / CH2 / CH3 / CH4
  * @param  TIM_OC_InitStruct pointer to a @ref LL_TIM_OC_InitTypeDef structure
  * @retval An ErrorStatus enumeration value (SUCCESS, or ERROR for a wrong channel)
  */
ErrorStatus LL_TIM_OC_Init(TIM_TypeDef *TIMx, uint32_t Channel, LL_TIM_OC_InitTypeDef *TIM_OC_InitStruct)
{
  ErrorStatus result = ERROR;

  switch (Channel)
  {
    case LL_TIM_CHANNEL_CH1:
      result = OC1Config(TIMx, TIM_OC_InitStruct);
      break;

    case LL_TIM_CHANNEL_CH2:
      result = OC2Config(TIMx, TIM_OC_InitStruct);
      break;

    case LL_TIM_CHANNEL_CH3:
      result = OC3Config(TIMx, TIM_OC_InitStruct);
      break;

    case LL_TIM_CHANNEL_CH4:
      result = OC4Config(TIMx, TIM_OC_InitStruct);
      break;

    default:
      break;
  }

  return result;
}

/* Private functions ---------------------------------------------------------*/
/**
  * @brief  Configure the input channel 1.
  * @param  TIMx Timer instance
  * @param  TIM_IC_InitStruct pointer to a @ref LL_TIM_IC_InitTypeDef structure
  * @retval An ErrorStatus enumeration value (SUCCESS)
  */
static ErrorStatus IC1Config(TIM_TypeDef *TIMx, LL_TIM_IC_InitTypeDef *TIM_IC_InitStruct)
{
  /* Disable the channel: reset CC1E */
  CLEAR_BIT(TIMx->CCER, TIM_CCER_CC1E_Msk);

  /* Select the input and set the filter and the prescaler */
  MODIFY_REG(TIMx->CHCTLR1, (TIM_CHCTLR1_CC1S | TIM_CHCTLR1_IC1F | TIM_CHCTLR1_IC1PSC),
             ((TIM_IC_InitStruct->ICActiveInput | TIM_IC_InitStruct->ICFilter | TIM_IC_InitStruct->ICPrescaler) >> 16U));

  /* Select the polarity and enable the channel */
  MODIFY_REG(TIMx->CCER, (TIM_CCER_CC1P_Msk | TIM_CCER_CC1NP_Msk),
             (TIM_IC_InitStruct->ICPolarity | TIM_CCER_CC1E_Msk));

  return SUCCESS;
}

/**
  * @brief  Configure the input channel 2.
  * @param  TIMx Timer instance
  * @param  TIM_IC_InitStruct pointer to a @ref LL_TIM_IC_InitTypeDef structure
  * @retval An ErrorStatus enumeration value (SUCCESS)
  */
static ErrorStatus IC2Config(TIM_TypeDef *TIMx, LL_TIM_IC_InitTypeDef *TIM_IC_InitStruct)
{
  /* Disable the channel: reset CC2E */
  CLEAR_BIT(TIMx->CCER, TIM_CCER_CC2E_Msk);

  /* Select the input and set the filter and the prescaler */
  MODIFY_REG(TIMx->CHCTLR1, (TIM_CHCTLR1_CC2S | TIM_CHCTLR1_IC2F | TIM_CHCTLR1_IC2PSC),
             ((TIM_IC_InitStruct->ICActiveInput | TIM_IC_InitStruct->ICFilter | TIM_IC_InitStruct->ICPrescaler) >> 8U));

  /* Select the polarity and enable the channel */
  MODIFY_REG(TIMx->CCER, (TIM_CCER_CC2P_Msk | TIM_CCER_CC2NP_Msk),
             ((TIM_IC_InitStruct->ICPolarity << 4U) | TIM_CCER_CC2E_Msk));

  return SUCCESS;
}

/**
  * @brief  Configure the input channel 3.
  * @param  TIMx Timer instance
  * @param  TIM_IC_InitStruct pointer to a @ref LL_TIM_IC_InitTypeDef structure
  * @retval An ErrorStatus enumeration value (SUCCESS)
  */
static ErrorStatus IC3Config(TIM_TypeDef *TIMx, LL_TIM_IC_InitTypeDef *TIM_IC_InitStruct)
{
  /* Disable the channel: reset CC3E */
  CLEAR_BIT(TIMx->CCER, TIM_CCER_CC3E_Msk);

  /* Select the input and set the filter and the prescaler */
  MODIFY_REG(TIMx->CHCTLR2, (TIM_CHCTLR2_CC3S | TIM_CHCTLR2_IC3F | TIM_CHCTLR2_IC3PSC),
             ((TIM_IC_InitStruct->ICActiveInput | TIM_IC_InitStruct->ICFilter | TIM_IC_InitStruct->ICPrescaler) >> 16U));

  /* Select the polarity and enable the channel */
  MODIFY_REG(TIMx->CCER, (TIM_CCER_CC3P_Msk | TIM_CCER_CC3NP_Msk),
             ((TIM_IC_InitStruct->ICPolarity << 8U) | TIM_CCER_CC3E_Msk));

  return SUCCESS;
}

/**
  * @brief  Configure the input channel 4.
  * @param  TIMx Timer instance
  * @param  TIM_IC_InitStruct pointer to a @ref LL_TIM_IC_InitTypeDef structure
  * @retval An ErrorStatus enumeration value (SUCCESS)
  */
static ErrorStatus IC4Config(TIM_TypeDef *TIMx, LL_TIM_IC_InitTypeDef *TIM_IC_InitStruct)
{
  /* Disable the channel: reset CC4E */
  CLEAR_BIT(TIMx->CCER, TIM_CCER_CC4E_Msk);

  /* Select the input and set the filter and the prescaler */
  MODIFY_REG(TIMx->CHCTLR2, (TIM_CHCTLR2_CC4S | TIM_CHCTLR2_IC4F | TIM_CHCTLR2_IC4PSC),
             ((TIM_IC_InitStruct->ICActiveInput | TIM_IC_InitStruct->ICFilter | TIM_IC_InitStruct->ICPrescaler) >> 8U));

  /* Select the polarity and enable the channel (no complementary input on channel 4) */
  MODIFY_REG(TIMx->CCER, TIM_CCER_CC4P_Msk, ((TIM_IC_InitStruct->ICPolarity << 12U) | TIM_CCER_CC4E_Msk));

  return SUCCESS;
}

/**
  * @brief  Set each field of a @ref LL_TIM_IC_InitTypeDef structure to its default value.
  * @param  TIM_IC_InitStruct pointer to a @ref LL_TIM_IC_InitTypeDef structure
  * @retval None
  */
void LL_TIM_IC_StructInit(LL_TIM_IC_InitTypeDef *TIM_IC_InitStruct)
{
  TIM_IC_InitStruct->ICPolarity    = LL_TIM_IC_POLARITY_RISING;
  TIM_IC_InitStruct->ICActiveInput = LL_TIM_ACTIVEINPUT_DIRECTTI;
  TIM_IC_InitStruct->ICPrescaler   = LL_TIM_ICPSC_DIV1;
  TIM_IC_InitStruct->ICFilter      = LL_TIM_IC_FILTER_FDIV1;
}

/**
  * @brief  Configure one input channel of the timer.
  * @param  TIMx Timer instance
  * @param  Channel LL_TIM_CHANNEL_CH1 / CH2 / CH3 / CH4
  * @param  TIM_IC_InitStruct pointer to a @ref LL_TIM_IC_InitTypeDef structure
  * @retval An ErrorStatus enumeration value (SUCCESS, or ERROR for a wrong channel)
  */
ErrorStatus LL_TIM_IC_Init(TIM_TypeDef *TIMx, uint32_t Channel, LL_TIM_IC_InitTypeDef *TIM_IC_InitStruct)
{
  ErrorStatus result = ERROR;

  switch (Channel)
  {
    case LL_TIM_CHANNEL_CH1:
      result = IC1Config(TIMx, TIM_IC_InitStruct);
      break;

    case LL_TIM_CHANNEL_CH2:
      result = IC2Config(TIMx, TIM_IC_InitStruct);
      break;

    case LL_TIM_CHANNEL_CH3:
      result = IC3Config(TIMx, TIM_IC_InitStruct);
      break;

    case LL_TIM_CHANNEL_CH4:
      result = IC4Config(TIMx, TIM_IC_InitStruct);
      break;

    default:
      break;
  }

  return result;
}

/**
  * @brief  Set each field of a @ref LL_TIM_ENCODER_InitTypeDef structure to its default value.
  * @param  TIM_EncoderInitStruct pointer to a @ref LL_TIM_ENCODER_InitTypeDef structure
  * @retval None
  */
void LL_TIM_ENCODER_StructInit(LL_TIM_ENCODER_InitTypeDef *TIM_EncoderInitStruct)
{
  TIM_EncoderInitStruct->EncoderMode    = LL_TIM_ENCODERMODE_X2_TI1;
  TIM_EncoderInitStruct->IC1Polarity    = LL_TIM_IC_POLARITY_RISING;
  TIM_EncoderInitStruct->IC1ActiveInput = LL_TIM_ACTIVEINPUT_DIRECTTI;
  TIM_EncoderInitStruct->IC1Prescaler   = LL_TIM_ICPSC_DIV1;
  TIM_EncoderInitStruct->IC1Filter      = LL_TIM_IC_FILTER_FDIV1;
  TIM_EncoderInitStruct->IC2Polarity    = LL_TIM_IC_POLARITY_RISING;
  TIM_EncoderInitStruct->IC2ActiveInput = LL_TIM_ACTIVEINPUT_DIRECTTI;
  TIM_EncoderInitStruct->IC2Prescaler   = LL_TIM_ICPSC_DIV1;
  TIM_EncoderInitStruct->IC2Filter      = LL_TIM_IC_FILTER_FDIV1;
}

/**
  * @brief  Configure the encoder interface of the timer (TIM1 to TIM5).
  * @param  TIMx Timer instance
  * @param  TIM_EncoderInitStruct pointer to a @ref LL_TIM_ENCODER_InitTypeDef structure
  * @retval An ErrorStatus enumeration value (SUCCESS)
  */
ErrorStatus LL_TIM_ENCODER_Init(TIM_TypeDef *TIMx, LL_TIM_ENCODER_InitTypeDef *TIM_EncoderInitStruct)
{
  uint32_t tmpccmr1;
  uint32_t tmpccer;

  /* Disable the channels 1 and 2: reset CC1E and CC2E */
  CLEAR_BIT(TIMx->CCER, (TIM_CCER_CC1E_Msk | TIM_CCER_CC2E_Msk));

  /* Get the current register values */
  tmpccmr1 = READ_REG(TIMx->CHCTLR1);
  tmpccer  = READ_REG(TIMx->CCER);

  /* Configure the TI1 input */
  CLEAR_BIT(tmpccmr1, (TIM_CHCTLR1_CC1S | TIM_CHCTLR1_IC1F | TIM_CHCTLR1_IC1PSC));
  SET_BIT(tmpccmr1, ((TIM_EncoderInitStruct->IC1ActiveInput >> 16U) |
                     (TIM_EncoderInitStruct->IC1Filter >> 16U) |
                     (TIM_EncoderInitStruct->IC1Prescaler >> 16U)));

  /* Configure the TI2 input */
  CLEAR_BIT(tmpccmr1, (TIM_CHCTLR1_CC2S | TIM_CHCTLR1_IC2F | TIM_CHCTLR1_IC2PSC));
  SET_BIT(tmpccmr1, ((TIM_EncoderInitStruct->IC2ActiveInput >> 8U) |
                     (TIM_EncoderInitStruct->IC2Filter >> 8U) |
                     (TIM_EncoderInitStruct->IC2Prescaler >> 8U)));

  /* Set the TI1 and the TI2 polarity and enable both inputs */
  CLEAR_BIT(tmpccer, (TIM_CCER_CC1P_Msk | TIM_CCER_CC1NP_Msk | TIM_CCER_CC2P_Msk | TIM_CCER_CC2NP_Msk));
  SET_BIT(tmpccer, (TIM_EncoderInitStruct->IC1Polarity |
                    (TIM_EncoderInitStruct->IC2Polarity << 4U) |
                    TIM_CCER_CC1E_Msk | TIM_CCER_CC2E_Msk));

  /* Set the encoder mode of the slave mode controller */
  LL_TIM_SetEncoderMode(TIMx, TIM_EncoderInitStruct->EncoderMode);

  WRITE_REG(TIMx->CHCTLR1, tmpccmr1);
  WRITE_REG(TIMx->CCER, tmpccer);

  return SUCCESS;
}

/**
  * @brief  Set each field of a @ref LL_TIM_HALLSENSOR_InitTypeDef structure to its default value.
  * @param  TIM_HallSensorInitStruct pointer to a @ref LL_TIM_HALLSENSOR_InitTypeDef structure
  * @retval None
  */
void LL_TIM_HALLSENSOR_StructInit(LL_TIM_HALLSENSOR_InitTypeDef *TIM_HallSensorInitStruct)
{
  TIM_HallSensorInitStruct->IC1Polarity      = LL_TIM_IC_POLARITY_RISING;
  TIM_HallSensorInitStruct->IC1Prescaler     = LL_TIM_ICPSC_DIV1;
  TIM_HallSensorInitStruct->IC1Filter        = LL_TIM_IC_FILTER_FDIV1;
  TIM_HallSensorInitStruct->CommutationDelay = 0x00000000U;
}

/**
  * @brief  Configure the Hall sensor interface of the timer (TIM1 to TIM5).
  * @note   CH1, CH2 and CH3 are XORed to the TI1 input, the slave mode controller
  *         is configured in reset mode with TI1F_ED as trigger, channel 1 is
  *         mapped on TRC (the capture value gives the time between two changes)
  *         and channel 2 is configured in PWM mode 2 (the compare value gives the
  *         commutation delay).
  * @param  TIMx Timer instance
  * @param  TIM_HallSensorInitStruct pointer to a @ref LL_TIM_HALLSENSOR_InitTypeDef structure
  * @retval An ErrorStatus enumeration value (SUCCESS)
  */
ErrorStatus LL_TIM_HALLSENSOR_Init(TIM_TypeDef *TIMx, LL_TIM_HALLSENSOR_InitTypeDef *TIM_HallSensorInitStruct)
{
  uint32_t tmpctlr2;
  uint32_t tmpccmr1;
  uint32_t tmpccer;

  /* Disable the channels 1 and 2: reset CC1E and CC2E */
  CLEAR_BIT(TIMx->CCER, (TIM_CCER_CC1E_Msk | TIM_CCER_CC2E_Msk));

  /* Get the current register values */
  tmpctlr2 = READ_REG(TIMx->CTLR2);
  tmpccmr1 = READ_REG(TIMx->CHCTLR1);
  tmpccer  = READ_REG(TIMx->CCER);

  /* Connect the CH1, CH2 and CH3 pins to the TI1 input */
  SET_BIT(tmpctlr2, TIM_CTLR2_TI1S_Msk);

  /* OC2REF is used as trigger output (TRGO) */
  MODIFY_REG(tmpctlr2, TIM_CTLR2_MMS_Msk, LL_TIM_TRGO_OC2REF);

  /* Configure the slave mode controller: reset mode on TI1F_ED */
  LL_TIM_SetTriggerInput(TIMx, LL_TIM_TS_TI1F_ED);
  LL_TIM_SetSlaveMode(TIMx, LL_TIM_SLAVEMODE_RESET);

  /* Configure the input channel 1 (IC1 mapped on TRC, filter and prescaler) */
  CLEAR_BIT(tmpccmr1, (TIM_CHCTLR1_CC1S | TIM_CHCTLR1_IC1F | TIM_CHCTLR1_IC1PSC));
  SET_BIT(tmpccmr1, ((LL_TIM_ACTIVEINPUT_TRC >> 16U) |
                     (TIM_HallSensorInitStruct->IC1Filter >> 16U) |
                     (TIM_HallSensorInitStruct->IC1Prescaler >> 16U)));

  /* Configure the output channel 2 in PWM mode 2 for the commutation delay */
  CLEAR_BIT(tmpccmr1, (TIM_CHCTLR1_OC2M | TIM_CHCTLR1_OC2FE | TIM_CHCTLR1_OC2PE | TIM_CHCTLR1_OC2CE));
  SET_BIT(tmpccmr1, (LL_TIM_OCMODE_PWM2 << 8U));

  /* Set the channel 1 polarity and enable the channel 1 and the channel 2 */
  CLEAR_BIT(tmpccer, (TIM_CCER_CC1P_Msk | TIM_CCER_CC1NP_Msk | TIM_CCER_CC2P_Msk | TIM_CCER_CC2NP_Msk));
  SET_BIT(tmpccer, (TIM_HallSensorInitStruct->IC1Polarity | TIM_CCER_CC1E_Msk | TIM_CCER_CC2E_Msk));

  /* Write back the modified registers */
  WRITE_REG(TIMx->CTLR2, tmpctlr2);
  WRITE_REG(TIMx->CHCTLR1, tmpccmr1);
  WRITE_REG(TIMx->CCER, tmpccer);

  /* Set the commutation delay in the compare register 2 */
  LL_TIM_OC_SetCompareCH2(TIMx, TIM_HallSensorInitStruct->CommutationDelay);

  return SUCCESS;
}

/**
  * @brief  Set each field of a @ref LL_TIM_BDTR_InitTypeDef structure to its default value.
  * @param  TIM_BDTRInitStruct pointer to a @ref LL_TIM_BDTR_InitTypeDef structure
  * @retval None
  */
void LL_TIM_BDTR_StructInit(LL_TIM_BDTR_InitTypeDef *TIM_BDTRInitStruct)
{
  TIM_BDTRInitStruct->OSSRState       = LL_TIM_OSSR_DISABLE;
  TIM_BDTRInitStruct->OSSIState       = LL_TIM_OSSI_DISABLE;
  TIM_BDTRInitStruct->LockLevel       = LL_TIM_LOCKLEVEL_OFF;
  TIM_BDTRInitStruct->DeadTime        = 0x00000000U;
  TIM_BDTRInitStruct->BreakState      = LL_TIM_BREAK_DISABLE;
  TIM_BDTRInitStruct->BreakPolarity   = LL_TIM_BREAK_POLARITY_LOW;
  TIM_BDTRInitStruct->AutomaticOutput = LL_TIM_AUTOMATICOUTPUT_DISABLE;
}

/**
  * @brief  Configure the break input and the dead time feature (TIM1 and TIM8 only).
  * @note   The AOE, BKP, BKE, OSSR, OSSI and DTG bits can be write protected by the
  *         LOCK configuration, so all of them are written in a single access.
  * @note   As in the ST LL driver, the main output enable (MOE) is cleared by this
  *         function; use LL_TIM_EnableAllOutputs to restore it.
  * @param  TIMx Timer instance
  * @param  TIM_BDTRInitStruct pointer to a @ref LL_TIM_BDTR_InitTypeDef structure
  * @retval An ErrorStatus enumeration value (SUCCESS, or ERROR if TIMx has no break input)
  */
ErrorStatus LL_TIM_BDTR_Init(TIM_TypeDef *TIMx, LL_TIM_BDTR_InitTypeDef *TIM_BDTRInitStruct)
{
  uint32_t tmpbdtr = 0x00000000U;

  /* Only TIM1 and TIM8 provide a break input and a dead time generator */
  if ((TIMx != TIM1) && (TIMx != TIM8))
  {
    return ERROR;
  }

  /* Build the BDTR value */
  MODIFY_REG(tmpbdtr, TIM_BDTR_DTG_Msk, TIM_BDTRInitStruct->DeadTime);
  MODIFY_REG(tmpbdtr, TIM_BDTR_LOCK_Msk, TIM_BDTRInitStruct->LockLevel);
  MODIFY_REG(tmpbdtr, TIM_BDTR_OSSI_Msk, TIM_BDTRInitStruct->OSSIState);
  MODIFY_REG(tmpbdtr, TIM_BDTR_OSSR_Msk, TIM_BDTRInitStruct->OSSRState);
  MODIFY_REG(tmpbdtr, TIM_BDTR_BKE_Msk, TIM_BDTRInitStruct->BreakState);
  MODIFY_REG(tmpbdtr, TIM_BDTR_BKP_Msk, TIM_BDTRInitStruct->BreakPolarity);
  MODIFY_REG(tmpbdtr, TIM_BDTR_AOE_Msk, TIM_BDTRInitStruct->AutomaticOutput);

  /* Write the register in a single access */
  WRITE_REG(TIMx->BDTR, tmpbdtr);

  return SUCCESS;
}

#endif /* TIM1 || TIM2 || TIM3 || TIM4 || TIM5 || TIM6 || TIM7 || TIM8 || TIM9 || TIM10 || TIM11 || TIM12 || TIM13 || TIM14 */

/**
  * @}
  */

#endif /* USE_FULL_LL_DRIVER || CH32V407 */

