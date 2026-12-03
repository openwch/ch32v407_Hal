/**
  ******************************************************************************
  * @file    ch32v407_hal.h
  * @author  MCU Application Team
  * @brief   This file contains all the functions prototypes for the HAL 
  *          module driver.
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
#ifndef __CH32V407_HAL_H
#define __CH32V407_HAL_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_hal_conf.h"

/** @addtogroup CH32V407_HAL_Driver
  * @{
  */

/** @addtogroup HAL
  * @{
  */ 

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/

/** @defgroup HAL_Exported_Constants HAL Exported Constants
  * @{
  */

/** @defgroup HAL_TICK_FREQ Tick Frequency
  * @{
  */
typedef enum
{
  HAL_TICK_FREQ_10HZ         = 100U,
  HAL_TICK_FREQ_100HZ        = 10U,
  HAL_TICK_FREQ_1KHZ         = 1U,
  HAL_TICK_FREQ_DEFAULT      = HAL_TICK_FREQ_1KHZ
} HAL_TickFreqTypeDef;
/**
  * @}
  */

/**
  * @}
  */
   
/* Exported macro ------------------------------------------------------------*/
/** @defgroup HAL_Exported_Macros HAL Exported Macros
  * @{
  */

/** @brief  Freeze/Unfreeze Peripherals in Debug mode 
  */
#define __HAL_DBGMCU_SLEEP()                do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val |= DBGMCU_CR_DBG_SLEEP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_STOP()                 do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val |= DBGMCU_CR_DBG_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_STANDBY()              do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val |= DBGMCU_CR_DBG_STANDBY;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_FREEZE_IWDG()          do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val |= DBGMCU_CR_DBG_IWDG_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_FREEZE_WWDG()          do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val |= DBGMCU_CR_DBG_WWDG_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_FREEZE_I2C1_TIMEOUT()  do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val |= DBGMCU_CR_DBG_I2C1_SMBUS_TIMEOUT;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_FREEZE_TIM1()          do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val |= DBGMCU_CR_DBG_TIM1_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_FREEZE_TIM2()          do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val |= DBGMCU_CR_DBG_TIM2_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_FREEZE_TIM3()          do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val |= DBGMCU_CR_DBG_TIM3_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_FREEZE_TIM4()          do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val |= DBGMCU_CR_DBG_TIM4_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_FREEZE_TIM5()          do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val |= DBGMCU_CR_DBG_TIM5_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_FREEZE_TIM6()          do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val |= DBGMCU_CR_DBG_TIM6_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_FREEZE_TIM7()          do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val |= DBGMCU_CR_DBG_TIM7_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_FREEZE_TIM8()          do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val |= DBGMCU_CR_DBG_TIM8_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_FREEZE_CAN1()          do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val |= DBGMCU_CR_DBG_CAN1_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)



#define __HAL_DBGMCU_UNSLEEP()              do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val &= ~DBGMCU_CR_DBG_SLEEP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_UNSTOP()               do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val &= ~DBGMCU_CR_DBG_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_UNSTANDBY()            do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val &= ~DBGMCU_CR_DBG_STANDBY;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_UNFREEZE_IWDG()        do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val &= ~DBGMCU_CR_DBG_IWDG_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_UNFREEZE_WWDG()        do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val &= ~DBGMCU_CR_DBG_WWDG_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_UNFREEZE_I2C1_TIMEOUT()do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val &= ~DBGMCU_CR_DBG_I2C1_SMBUS_TIMEOUT;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_UNFREEZE_TIM1()        do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val &= ~DBGMCU_CR_DBG_TIM1_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_UNFREEZE_TIM2()        do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val &= ~DBGMCU_CR_DBG_TIM2_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_UNFREEZE_TIM3()        do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val &= ~DBGMCU_CR_DBG_TIM3_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_UNFREEZE_TIM4()        do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val &= ~DBGMCU_CR_DBG_TIM4_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_UNFREEZE_TIM5()        do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val &= ~DBGMCU_CR_DBG_TIM5_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_UNFREEZE_TIM6()        do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val &= ~DBGMCU_CR_DBG_TIM6_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_UNFREEZE_TIM7()        do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val &= ~DBGMCU_CR_DBG_TIM7_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_UNFREEZE_TIM8()        do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val &= ~DBGMCU_CR_DBG_TIM8_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

#define __HAL_DBGMCU_UNFREEZE_CAN1()        do {  uint32_t val = __HAL_Get_DEBUG_CR();\
                                                  val &= ~DBGMCU_CR_DBG_CAN1_STOP;\
                                                  __HAL_Set_DEBUG_CR(val);\
                                               } while(0U)

/**
  * @}
  */

/** @defgroup HAL_Private_Macros HAL Private Macros
  * @{
  */
#define IS_TICKFREQ(FREQ) (((FREQ) == HAL_TICK_FREQ_10HZ)  || \
                           ((FREQ) == HAL_TICK_FREQ_100HZ) || \
                           ((FREQ) == HAL_TICK_FREQ_1KHZ))
/**
  * @}
  */

/* Exported variables --------------------------------------------------------*/

/** @addtogroup HAL_Exported_Variables
  * @{
  */
extern __IO uint32_t uwTick;
extern uint32_t uwTickPrio;
extern HAL_TickFreqTypeDef uwTickFreq;
/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/** @addtogroup HAL_Exported_Functions
  * @{
  */
/** @addtogroup HAL_Exported_Functions_Group1
  * @{
  */
/* Initialization and Configuration functions  ******************************/
HAL_StatusTypeDef HAL_Init(void);
HAL_StatusTypeDef HAL_DeInit(void);
void HAL_MspInit(void);
void HAL_MspDeInit(void);
HAL_StatusTypeDef HAL_InitTick (uint32_t TickPriority);
/**
  * @}
  */

/** @addtogroup HAL_Exported_Functions_Group2
  * @{
  */
/* Peripheral Control functions  ************************************************/
void HAL_IncTick(void);
void HAL_Delay(uint32_t Delay);
void HAL_Delay_Us(uint32_t Delay);
uint32_t HAL_GetTick(void);
uint32_t HAL_GetTickPrio(void);
HAL_StatusTypeDef HAL_SetTickFreq(HAL_TickFreqTypeDef Freq);
HAL_TickFreqTypeDef HAL_GetTickFreq(void);
void HAL_SuspendTick(void);
void HAL_ResumeTick(void);
uint32_t HAL_GetHalVersion(void);
uint32_t HAL_GetREVID(void);
uint32_t HAL_GetDEVID(void);
void HAL_DBGMCU_EnableDBGSleepMode(void);
void HAL_DBGMCU_DisableDBGSleepMode(void);
void HAL_DBGMCU_EnableDBGStopMode(void);
void HAL_DBGMCU_DisableDBGStopMode(void);
void HAL_DBGMCU_EnableDBGStandbyMode(void);
void HAL_DBGMCU_DisableDBGStandbyMode(void);
uint32_t HAL_GetUIDw0(void);
uint32_t HAL_GetUIDw1(void);
uint32_t HAL_GetUIDw2(void);
/**
  * @}
  */

/**
  * @}
  */
/* Private types -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/** @defgroup HAL_Private_Variables HAL Private Variables
  * @{
  */
/**
  * @}
  */
/* Private constants ---------------------------------------------------------*/
/** @defgroup HAL_Private_Constants HAL Private Constants
  * @{
  */
/**
  * @}
  */
/* Private macros ------------------------------------------------------------*/
/* Private functions ---------------------------------------------------------*/
/**
  * @}
  */

/**
  * @}
  */ 
  
#ifdef __cplusplus
}
#endif

#endif /* __CH32V407_HAL_H */


