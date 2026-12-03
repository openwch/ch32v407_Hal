/**
  ******************************************************************************
  * @file    ch32v407_hal_opa.h
  * @brief   Header file of OPA (Operational Amplifier) HAL module for CH32V407.
  *
  *          The OPA is configured through the OPA_CTLR register located at
  *          address 0x40023804 (offset 0x04 in the EXTEND block), which is
  *          described in the CH32V407 reference manual chapter "Operational
  *          amplifier (OPA)".
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __CH32V407_HAL_OPA_H
#define __CH32V407_HAL_OPA_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_hal_def.h"

/** @addtogroup CH32V407_HAL_Driver
  * @{
  */



#ifdef HAL_OPA_MODULE_ENABLED

/** @defgroup OPA OPA
  * @brief OPA HAL module driver
  * @{
  */

/* Exported types ------------------------------------------------------------*/

/** @defgroup OPA_Exported_Types OPA Exported Types
  * @{
  */

/**
  * @brief  HAL OPA State structure definition
  */
typedef enum
{
  HAL_OPA_STATE_RESET = 0x00U,   /*!< OPA not yet initialized or disabled */
  HAL_OPA_STATE_READY = 0x01U,   /*!< OPA initialized and ready for use   */
  HAL_OPA_STATE_BUSY  = 0x02U    /*!< OPA internal process is ongoing     */
} HAL_OPA_StateTypeDef;

/**
  * @brief  OPA Init Structure definition
  */
typedef struct
{
  uint32_t Mode;               /*!< OPA functional mode.
                                    This parameter can be a value of @ref OPA_Functional_Mode */

  uint32_t OutputChannel;      /*!< OPA output channel selection (MODE1).
                                    This parameter can be a value of @ref OPA_Output_Channel */

  uint32_t NonInvertingInput;  /*!< OPA positive input channel selection (PSEL1).
                                    This parameter can be a value of @ref OPA_Non_Inverting_Input */

  uint32_t InvertingInput;     /*!< OPA negative input channel selection (NSEL1), used in
                                    standalone mode only.
                                    This parameter can be a value of @ref OPA_Inverting_Input */

  uint32_t PgaGain;            /*!< OPA internal gain selection (NSEL1), used in PGA mode only.
                                    This parameter can be a value of @ref OPA_PGA_Gain */

  uint32_t PgaConnection;      /*!< OPA differential input PGA setting (PGADIF1), used in PGA mode only.
                                    This parameter can be a value of @ref OPA_PGA_Connection */

  uint32_t SpeedMode;          /*!< OPA speed mode (HS1).
                                    This parameter can be a value of @ref OPA_Speed_Mode */
} OPA_InitTypeDef;

/**
  * @brief  OPA Handle Structure definition
  */
typedef struct
{
  OPA_TypeDef               *Instance;   /*!< OPA registers base address      */

  OPA_InitTypeDef            Init;       /*!< OPA initialization parameters   */

  HAL_LockTypeDef            Lock;       /*!< OPA locking object              */

  __IO HAL_OPA_StateTypeDef  State;      /*!< OPA communication state         */
} OPA_HandleTypeDef;

/**
  * @}
  */

/* Exported constants --------------------------------------------------------*/

/** @defgroup OPA_Exported_Constants OPA Exported Constants
  * @{
  */

/** @defgroup OPA_Functional_Mode OPA Functional Mode
  * @{
  */
#define OPA_FUNCTIONALMODE_STANDALONE   0x00000000U              /*!< Standalone operational amplifier,
                                                                      the negative input is selected by
                                                                      InvertingInput and FB_EN1 is kept low */
#define OPA_FUNCTIONALMODE_PGA          0x00000001U              /*!< Programmable gain amplifier,
                                                                      FB_EN1 is set, NSEL1 selects the gain */
/**
  * @}
  */

/** @defgroup OPA_Output_Channel OPA Output Channel
  * @{
  */
#define OPA_OUTPUT_PB1                  0x00000000U              /*!< OPA output on PB1  (MODE1 = 0) */
#define OPA_OUTPUT_PA7                  EXTEND_CR_MODE1_Msk      /*!< OPA output on PA7  (MODE1 = 1) */
/**
  * @}
  */

/** @defgroup OPA_Non_Inverting_Input OPA Non Inverting Input
  * @{
  */
#define OPA_NONINVERTINGINPUT_PB12      0x00000000U              /*!< OPA positive input on PB12 (PSEL1 = 0) */
#define OPA_NONINVERTINGINPUT_PA6       EXTEND_CR_PSEL1_Msk      /*!< OPA positive input on PA6  (PSEL1 = 1) */
/**
  * @}
  */

/** @defgroup OPA_Inverting_Input OPA Inverting Input
  * @note   Values are already shifted into the NSEL1 bitfield position.
  * @{
  */
#define OPA_INVERTINGINPUT_PB13         0x00000000U                              /*!< OPA negative input on PB13 (NSEL1 = 000) */
#define OPA_INVERTINGINPUT_PA5          (0x1UL << EXTEND_CR_NSEL1_Pos)           /*!< OPA negative input on PA5  (NSEL1 = 001) */
/**
  * @}
  */

/** @defgroup OPA_PGA_Gain OPA PGA Gain
  * @note   Values are already shifted into the NSEL1 bitfield position.
  * @{
  */
#define OPA_PGA_GAIN_4                  (0x2UL << EXTEND_CR_NSEL1_Pos)           /*!< PGA gain = 4  (NSEL1 = 010) */
#define OPA_PGA_GAIN_8                  (0x3UL << EXTEND_CR_NSEL1_Pos)           /*!< PGA gain = 8  (NSEL1 = 011) */
#define OPA_PGA_GAIN_16                 (0x4UL << EXTEND_CR_NSEL1_Pos)           /*!< PGA gain = 16 (NSEL1 = 100) */
#define OPA_PGA_GAIN_32                 (0x5UL << EXTEND_CR_NSEL1_Pos)           /*!< PGA gain = 32 (NSEL1 = 101) */
/**
  * @}
  */

/** @defgroup OPA_PGA_Connection OPA PGA Differential Connection
  * @{
  */
#define OPA_PGA_DIFF_DISABLE            0x00000000U              /*!< PGA mode without negative input channel (PGADIF1 = 0)  */
#define OPA_PGA_DIFF_ENABLE             EXTEND_CR_PGADIF1_Msk    /*!< Differential input PGA, negative side on PA5
                                                                      (OPA_CHN1) (PGADIF1 = 1)                                */
/**
  * @}
  */

/** @defgroup OPA_Speed_Mode OPA Speed Mode
  * @{
  */
#define OPA_SPEEDMODE_NORMAL            0x00000000U              /*!< OPA normal speed mode   (HS1 = 0) */
#define OPA_SPEEDMODE_HIGHSPEED         EXTEND_CR_HS1_Msk        /*!< OPA high speed mode     (HS1 = 1) */
/**
  * @}
  */

/**
  * @}
  */

/* Exported macros -----------------------------------------------------------*/

/** @defgroup OPA_Exported_Macros OPA Exported Macros
  * @{
  */

/** @brief Reset OPA handle state
  * @param  __HANDLE__ OPA Handle
  * @retval None
  */
#define __HAL_OPA_RESET_HANDLE_STATE(__HANDLE__)  ((__HANDLE__)->State = HAL_OPA_STATE_RESET)

/** @brief Enable the OPA (EN1 = 1)
  * @param  __HANDLE__ OPA Handle
  * @retval None
  */
#define __HAL_OPA_ENABLE(__HANDLE__)              SET_BIT((__HANDLE__)->Instance->CTLR, EXTEND_CR_EN1_Msk)

/** @brief Disable the OPA (EN1 = 0)
  * @param  __HANDLE__ OPA Handle
  * @retval None
  */
#define __HAL_OPA_DISABLE(__HANDLE__)             CLEAR_BIT((__HANDLE__)->Instance->CTLR, EXTEND_CR_EN1_Msk)

/** @brief Check whether the OPA is enabled
  * @param  __HANDLE__ OPA Handle
  * @retval SET or RESET
  */
#define __HAL_OPA_IS_ENABLED(__HANDLE__)          (READ_BIT((__HANDLE__)->Instance->CTLR, EXTEND_CR_EN1_Msk) == EXTEND_CR_EN1_Msk)

/** @brief Get the OPA configuration register value
  * @param  __HANDLE__ OPA Handle
  * @retval OPA_CTLR register value
  */
#define __HAL_OPA_GET_CONFIG(__HANDLE__)          READ_REG((__HANDLE__)->Instance->CTLR)

/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/

/** @defgroup OPA_Exported_Functions OPA Exported Functions
  * @{
  */

/** @defgroup OPA_Exported_Functions_Group1 Initialization and de-initialization functions
  * @{
  */
HAL_StatusTypeDef HAL_OPA_Init(OPA_HandleTypeDef *hopa);
HAL_StatusTypeDef HAL_OPA_DeInit(OPA_HandleTypeDef *hopa);
void HAL_OPA_MspInit(OPA_HandleTypeDef *hopa);
void HAL_OPA_MspDeInit(OPA_HandleTypeDef *hopa);
/**
  * @}
  */

/** @defgroup OPA_Exported_Functions_Group2 Peripheral control functions
  * @{
  */
HAL_StatusTypeDef HAL_OPA_Start(OPA_HandleTypeDef *hopa);
HAL_StatusTypeDef HAL_OPA_Stop(OPA_HandleTypeDef *hopa);
/**
  * @}
  */

/** @defgroup OPA_Exported_Functions_Group3 Peripheral state functions
  * @{
  */
HAL_OPA_StateTypeDef HAL_OPA_GetState(const OPA_HandleTypeDef *hopa);
/**
  * @}
  */

/**
  * @}
  */

/* Private macros ------------------------------------------------------------*/

/** @defgroup OPA_Private_Macros OPA Private Macros
  * @{
  */
#define IS_OPA_ALL_INSTANCE(__INSTANCE__)   ((__INSTANCE__) == OPA)

#define IS_OPA_FUNCTIONALMODE(__MODE__)     (((__MODE__) == OPA_FUNCTIONALMODE_STANDALONE) || \
                                             ((__MODE__) == OPA_FUNCTIONALMODE_PGA))

#define IS_OPA_OUTPUT(__OUTPUT__)           (((__OUTPUT__) == OPA_OUTPUT_PB1) || \
                                             ((__OUTPUT__) == OPA_OUTPUT_PA7))

#define IS_OPA_NONINVERTINGINPUT(__INPUT__) (((__INPUT__) == OPA_NONINVERTINGINPUT_PB12) || \
                                             ((__INPUT__) == OPA_NONINVERTINGINPUT_PA6))

#define IS_OPA_INVERTINGINPUT(__INPUT__)    (((__INPUT__) == OPA_INVERTINGINPUT_PB13) || \
                                             ((__INPUT__) == OPA_INVERTINGINPUT_PA5))

#define IS_OPA_PGA_GAIN(__GAIN__)           (((__GAIN__) == OPA_PGA_GAIN_4)  || \
                                             ((__GAIN__) == OPA_PGA_GAIN_8)  || \
                                             ((__GAIN__) == OPA_PGA_GAIN_16) || \
                                             ((__GAIN__) == OPA_PGA_GAIN_32))

#define IS_OPA_PGA_CONNECTION(__CONNECTION__) (((__CONNECTION__) == OPA_PGA_DIFF_DISABLE) || \
                                               ((__CONNECTION__) == OPA_PGA_DIFF_ENABLE))

#define IS_OPA_SPEEDMODE(__MODE__)          (((__MODE__) == OPA_SPEEDMODE_NORMAL) || \
                                             ((__MODE__) == OPA_SPEEDMODE_HIGHSPEED))
/**
  * @}
  */

/**
  * @}
  */

#endif /* HAL_OPA_MODULE_ENABLED */

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __CH32V407_HAL_OPA_H */
