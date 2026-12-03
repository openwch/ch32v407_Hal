/**
  ******************************************************************************
  * @file    ch32v407_hal_gpio_ex.h
  * @author  MCU Application Team
  * @brief   Header file of GPIO HAL Extension module.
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
#ifndef __CH32V407_HAL_GPIO_EX_H
#define __CH32V407_HAL_GPIO_EX_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_hal_def.h"

/** @addtogroup CH32V407_HAL_Driver
  * @{
  */

/** @defgroup GPIOEx GPIOEx
  * @{
  */ 

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/** @defgroup GPIOEx_Exported_Constants GPIO Exported Constants
  * @{
  */

#define AFIO_EVENTOUT_PIN_0  0x00000000U /*!< EVENTOUT on pin 0 */
#define AFIO_EVENTOUT_PIN_1  0x00000001U /*!< EVENTOUT on pin 1 */
#define AFIO_EVENTOUT_PIN_2  0x00000002U /*!< EVENTOUT on pin 2 */
#define AFIO_EVENTOUT_PIN_3  0x00000003U /*!< EVENTOUT on pin 3 */
#define AFIO_EVENTOUT_PIN_4  0x00000004U /*!< EVENTOUT on pin 4 */
#define AFIO_EVENTOUT_PIN_5  0x00000005U /*!< EVENTOUT on pin 5 */
#define AFIO_EVENTOUT_PIN_6  0x00000006U /*!< EVENTOUT on pin 6 */
#define AFIO_EVENTOUT_PIN_7  0x00000007U /*!< EVENTOUT on pin 7 */
#define AFIO_EVENTOUT_PIN_8  0x00000008U /*!< EVENTOUT on pin 8 */
#define AFIO_EVENTOUT_PIN_9  0x00000009U /*!< EVENTOUT on pin 9 */
#define AFIO_EVENTOUT_PIN_10 0x0000000AU /*!< EVENTOUT on pin 10 */
#define AFIO_EVENTOUT_PIN_11 0x0000000BU /*!< EVENTOUT on pin 11 */
#define AFIO_EVENTOUT_PIN_12 0x0000000CU /*!< EVENTOUT on pin 12 */
#define AFIO_EVENTOUT_PIN_13 0x0000000DU /*!< EVENTOUT on pin 13 */
#define AFIO_EVENTOUT_PIN_14 0x0000000EU /*!< EVENTOUT on pin 14 */
#define AFIO_EVENTOUT_PIN_15 0x0000000FU /*!< EVENTOUT on pin 15 */

#define IS_AFIO_EVENTOUT_PIN(__PIN__) (((__PIN__) == AFIO_EVENTOUT_PIN_0) || \
                                       ((__PIN__) == AFIO_EVENTOUT_PIN_1) || \
                                       ((__PIN__) == AFIO_EVENTOUT_PIN_2) || \
                                       ((__PIN__) == AFIO_EVENTOUT_PIN_3) || \
                                       ((__PIN__) == AFIO_EVENTOUT_PIN_4) || \
                                       ((__PIN__) == AFIO_EVENTOUT_PIN_5) || \
                                       ((__PIN__) == AFIO_EVENTOUT_PIN_6) || \
                                       ((__PIN__) == AFIO_EVENTOUT_PIN_7) || \
                                       ((__PIN__) == AFIO_EVENTOUT_PIN_8) || \
                                       ((__PIN__) == AFIO_EVENTOUT_PIN_9) || \
                                       ((__PIN__) == AFIO_EVENTOUT_PIN_10) || \
                                       ((__PIN__) == AFIO_EVENTOUT_PIN_11) || \
                                       ((__PIN__) == AFIO_EVENTOUT_PIN_12) || \
                                       ((__PIN__) == AFIO_EVENTOUT_PIN_13) || \
                                       ((__PIN__) == AFIO_EVENTOUT_PIN_14) || \
                                       ((__PIN__) == AFIO_EVENTOUT_PIN_15))
/**
  * @}
  */

/** @defgroup GPIOEx_EVENTOUT_PORT EVENTOUT Port
  * @{
  */

#define AFIO_EVENTOUT_PORT_A 0x00000000U /*!< EVENTOUT on port A */
#define AFIO_EVENTOUT_PORT_B 0x00000010U /*!< EVENTOUT on port B */
#define AFIO_EVENTOUT_PORT_C 0x00000020U /*!< EVENTOUT on port C */
#define AFIO_EVENTOUT_PORT_D 0x00000030U /*!< EVENTOUT on port D */
#define AFIO_EVENTOUT_PORT_E 0x00000040U /*!< EVENTOUT on port E */

#define IS_AFIO_EVENTOUT_PORT(__PORT__) (((__PORT__) == AFIO_EVENTOUT_PORT_A) || \
                                         ((__PORT__) == AFIO_EVENTOUT_PORT_B) || \
                                         ((__PORT__) == AFIO_EVENTOUT_PORT_C) || \
                                         ((__PORT__) == AFIO_EVENTOUT_PORT_D) || \
                                         ((__PORT__) == AFIO_EVENTOUT_PORT_E))
/**
  * @}
  */

#define AFIO_MAPR_USART3_REMAP_NOREMAP 0x00000000U
#define AFIO_MAPR_USART3_REMAP_REMAP1  0x00000010U
#define AFIO_MAPR_USART3_REMAP_REMAP2  0x00000020U
#define AFIO_MAPR_USART3_REMAP_REMAP3  0x00000030U

#define AFIO_MAPR_TIM1_REMAP_NOREMAP   0x00000000U
#define AFIO_MAPR_TIM1_REMAP_REMAP1    0x00000040U
#define AFIO_MAPR_TIM1_REMAP_REMAP2    0x000000C0U

#define AFIO_MAPR_TIM2_REMAP_NOREMAP   0x00000000U
#define AFIO_MAPR_TIM2_REMAP_REMAP1    0x00000100U
#define AFIO_MAPR_TIM2_REMAP_REMAP2    0x00000200U
#define AFIO_MAPR_TIM2_REMAP_REMAP3    0x00000300U

#define AFIO_MAPR_TIM3_REMAP_NOREMAP   0x00000000U
#define AFIO_MAPR_TIM3_REMAP_REMAP1    0x00000800U
#define AFIO_MAPR_TIM3_REMAP_REMAP2    0x00000C00U

#define AFIO_MAPR_CAN1_REMAP_NOREMAP   0x00000000U
#define AFIO_MAPR_CAN1_REMAP_REMAP1    0x00004000U
#define AFIO_MAPR_CAN1_REMAP_REMAP2    0x00006000U

#define AFIO_MAPR_SWJ_CFG_RESET        0x00000000U
#define AFIO_MAPR_SWJ_CFG_DISABLE      0x04000000U
#define AFIO_MAPR_SWJ_CFG_Msk          0x07000000U   

#define AFIO_MAPR_USART4_REMAP_NOREMAP 0x00000000U
#define AFIO_MAPR_USART4_REMAP_REMAP1  0x00010000U
#define AFIO_MAPR_USART4_REMAP_REMAP2  0x00020000U

#define AFIO_MAPR_USART5_REMAP_NOREMAP 0x00000000U
#define AFIO_MAPR_USART5_REMAP_REMAP1  0x00040000U
#define AFIO_MAPR_USART5_REMAP_REMAP2  0x00080000U

#define AFIO_MAPR_USART8_REMAP_NOREMAP 0x00000000U
#define AFIO_MAPR_USART8_REMAP_REMAP1  0x01000000U
#define AFIO_MAPR_USART8_REMAP_REMAP2  0x02000000U

#define AFIO_MAPR_USART9_REMAP_NOREMAP 0x00000000U
#define AFIO_MAPR_USART9_REMAP_REMAP1  0x10000000U
#define AFIO_MAPR_USART9_REMAP_REMAP2  0x20000000U

#define AFIO_MAPR_USART10_REMAP_NOREMAP 0x00000000U
#define AFIO_MAPR_USART10_REMAP_REMAP1  0x40000000U
#define AFIO_MAPR_USART10_REMAP_REMAP2  0x80000000U

#define AFIO_MAPR_USART6_REMAP_NOREMAP 0x00000000U
#define AFIO_MAPR_USART6_REMAP_REMAP1  0x00100000U
#define AFIO_MAPR_USART6_REMAP_REMAP2  0x00200000U
#define AFIO_MAPR_USART6_REMAP_REMAP3  0x00300000U

#define AFIO_MAPR_USART7_REMAP_NOREMAP 0x00000000U
#define AFIO_MAPR_USART7_REMAP_REMAP1  0x00400000U
#define AFIO_MAPR_USART7_REMAP_REMAP2  0x00800000U
#define AFIO_MAPR_USART7_REMAP_REMAP3  0x00C00000U

#define AFIO_MAPR_USART1_REMAP_NOREMAP 0x00000000U
#define AFIO_MAPR_USART1_REMAP_REMAP1  0x00000004U
#define AFIO_MAPR_USART1_REMAP_REMAP2  0x04000000U
#define AFIO_MAPR_USART1_REMAP_REMAP3  0x04000004U


/**
  * @}
  */

/** @defgroup GPIOEx_AFIO_AF_REMAPPING Alternate Function Remapping
  * @brief This section propose definition to remap the alternate function to some other port/pins.
  * @{
  */

/**
  * @brief Enable the remapping of SPI1 alternate function NSS, SCK, MISO and MOSI.
  * @note  ENABLE: Remap     (NSS/PA15, SCK/PB3, MISO/PB4, MOSI/PB5)
  * @retval None
  */
#define __HAL_AFIO_REMAP_SPI1_ENABLE()  AFIO_REMAP_ENABLE(AFIO_PCFR1_SPI1_RM_Msk)

/**
  * @brief Disable the remapping of SPI1 alternate function NSS, SCK, MISO and MOSI.
  * @note  DISABLE: No remap (NSS/PA4,  SCK/PA5, MISO/PA6, MOSI/PA7)
  * @retval None
  */
#define __HAL_AFIO_REMAP_SPI1_DISABLE()  AFIO_REMAP_DISABLE(AFIO_PCFR1_SPI1_RM_Msk)

/**
  * @brief Enable the remapping of I2C1 alternate function SCL and SDA.
  * @note  ENABLE: Remap     (SCL/PB8, SDA/PB9)
  * @retval None
  */
#define __HAL_AFIO_REMAP_I2C1_ENABLE()  AFIO_REMAP_ENABLE(AFIO_PCFR1_I2C_RM_Msk)

/**
  * @brief Disable the remapping of I2C1 alternate function SCL and SDA.
  * @note  DISABLE: No remap (SCL/PB6, SDA/PB7)
  * @retval None
  */
#define __HAL_AFIO_REMAP_I2C1_DISABLE() AFIO_REMAP_DISABLE(AFIO_PCFR1_I2C_RM_Msk)

/**
  * @brief Enable the remapping of USART1 alternate function.
  * @note  ENABLE: Remap     (CK/PA8��TX/PA9��RX/PA10��CTS/PA11��RTS/PA12)
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART1_PARTIAL_0()  do{ AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART1_REMAP_NOREMAP, AFIO_PCFR2_USART1_RM1_Msk); \
                                                 AFIO_REMAP_PARTIAL(AFIO_MAPR_USART1_REMAP_NOREMAP, AFIO_PCFR1_USART1_RM_Msk);\
                                                  }while(0u)

/**
  * @brief Enable the remapping of USART1 alternate function.
  * @note  ENABLE: Remap     (CK/PA8 ��TX/PB6 ��RX/PB7 ��CTS/PA11��RTS/PA12)
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART1_PARTIAL_1()  do{ AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART1_REMAP_REMAP1, AFIO_PCFR2_USART1_RM1_Msk); \
                                                 AFIO_REMAP_PARTIAL(AFIO_MAPR_USART1_REMAP_REMAP1, AFIO_PCFR1_USART1_RM_Msk);\
                                                  }while(0u)

/**
  * @brief Enable the remapping of USART1 alternate function.
  * @note  ENABLE: Remap     (CK/PA10��TX/PB15��RX/PA8��CTS/PA5��RTS/PA9)
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART1_PARTIAL_2()  do{ AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART1_REMAP_REMAP2, AFIO_PCFR2_USART1_RM1_Msk); \
                                                 AFIO_REMAP_PARTIAL(AFIO_MAPR_USART1_REMAP_REMAP2, AFIO_PCFR1_USART1_RM_Msk);\
                                                  }while(0u)                                                  

/**
  * @brief Enable the remapping of USART1 alternate function.
  * @note  ENABLE: Remap     (CK/PA5��TX/PA6��RX/PA7��CTS/PC4��RTS/PC5)
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART1_PARTIAL_3()  do{ AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART1_REMAP_REMAP3, AFIO_PCFR2_USART1_RM1_Msk); \
                                                 AFIO_REMAP_PARTIAL(AFIO_MAPR_USART1_REMAP_REMAP3, AFIO_PCFR1_USART1_RM_Msk);\
                                                  }while(0u) 




/**
  * @brief Enable the remapping of USART2 alternate function CTS, RTS, CK, TX and RX.
  * @note  ENABLE: Remap     (CTS/PD3, RTS/PD4, TX/PD5, RX/PD6, CK/PD7)
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART2_ENABLE()  AFIO_REMAP_ENABLE(AFIO_PCFR1_USART2_RM_Msk)

/**
  * @brief Disable the remapping of USART2 alternate function CTS, RTS, CK, TX and RX.
  * @note  DISABLE: No remap (CTS/PA0, RTS/PA1, TX/PA2, RX/PA3, CK/PA4)
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART2_DISABLE() AFIO_REMAP_DISABLE(AFIO_PCFR1_USART2_RM_Msk)

/**
  * @brief Enable the remapping of USART3 alternate function CTS, RTS, CK, TX and RX.
  * @note  ENABLE: Full remap     (TX/PD8,  RX/PD9,  CK/PD10, CTS/PD11, RTS/PD12)
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART3_PARTIAL_3()   AFIO_REMAP_PARTIAL(AFIO_MAPR_USART3_REMAP_REMAP3, AFIO_PCFR1_USART3_RM_Msk)

/**
  * @brief Enable the remapping of USART3 alternate function CTS, RTS, CK, TX and RX.
  * @note  PARTIAL: Partial remap (TX/PC10, RX/PC11, CK/PC12, CTS/PB13, RTS/PB14)
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART3_PARTIAL_1()  AFIO_REMAP_PARTIAL(AFIO_MAPR_USART3_REMAP_REMAP1, AFIO_PCFR1_USART3_RM_Msk)

/**
  * @brief Enable the remapping of USART3 alternate function CTS, RTS, CK, TX and RX.
  * @note  PARTIAL: Partial remap (TX/PA13, RX/PA14, CK/PD10, CTS/PD11, RTS/PD12)
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART3_PARTIAL_2()  AFIO_REMAP_PARTIAL(AFIO_MAPR_USART3_REMAP_REMAP2, AFIO_PCFR1_USART3_RM_Msk)

/**
  * @brief Disable the remapping of USART3 alternate function CTS, RTS, CK, TX and RX.
  * @note  DISABLE: No remap      (TX/PB10, RX/PB11, CK/PB12, CTS/PB13, RTS/PB14)
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART3_PARTIAL_0()  AFIO_REMAP_PARTIAL(AFIO_MAPR_USART3_REMAP_NOREMAP, AFIO_MAPR_USART3_REMAP_REMAP3)

/**
  * @brief Enable the remapping of TIM1 alternate function channels 1 to 4, 1N to 3N, external trigger (ETR) and Break input (BKIN)
  * @note  ENABLE: Full remap     (ETR/PE7,  CH1/PE9, CH2/PE11, CH3/PE13, CH4/PE14, BKIN/PE15, CH1N/PE8,  CH2N/PE10, CH3N/PE12)
  * @retval None
  */
#define __HAL_AFIO_REMAP_TIM1_PARTIAL_2()  AFIO_REMAP_PARTIAL(AFIO_MAPR_TIM1_REMAP_REMAP2, AFIO_PCFR1_TIM1_RM_Msk)

/**
  * @brief Enable the remapping of TIM1 alternate function channels 1 to 4, 1N to 3N, external trigger (ETR) and Break input (BKIN)
  * @note  PARTIAL: Partial remap (ETR/PA12, CH1/PA8, CH2/PA9,  CH3/PA10, CH4/PA11, BKIN/PA6,  CH1N/PA7,  CH2N/PB0,  CH3N/PB1)
  * @retval None
  */
#define __HAL_AFIO_REMAP_TIM1_PARTIAL_1()  AFIO_REMAP_PARTIAL(AFIO_MAPR_TIM1_REMAP_REMAP1, AFIO_PCFR1_TIM1_RM_Msk)

/**
  * @brief Disable the remapping of TIM1 alternate function channels 1 to 4, 1N to 3N, external trigger (ETR) and Break input (BKIN)
  * @note  DISABLE: No remap      (ETR/PA12, CH1/PA8, CH2/PA9,  CH3/PA10, CH4/PA11, BKIN/PB12, CH1N/PB13, CH2N/PB14, CH3N/PB15)
  * @retval None
  */
#define __HAL_AFIO_REMAP_TIM1_PARTIAL_0()  AFIO_REMAP_PARTIAL(AFIO_MAPR_TIM1_REMAP_NOREMAP, AFIO_PCFR1_TIM1_RM_Msk)

/**
  * @brief Enable the remapping of TIM2 alternate function channels 1 to 4 and external trigger (ETR)
  * @note  ENABLE: Full remap       (CH1/ETR/PA15, CH2/PB3, CH3/PB10, CH4/PB11)
  * @retval None
  */
#define __HAL_AFIO_REMAP_TIM2_PARTIAL_3()  AFIO_REMAP_PARTIAL(AFIO_MAPR_TIM2_REMAP_REMAP3, AFIO_PCFR1_TIM2_RM_Msk)

/**
  * @brief Enable the remapping of TIM2 alternate function channels 1 to 4 and external trigger (ETR)
  * @note  PARTIAL_2: Partial remap (CH1/ETR/PA0,  CH2/PA1, CH3/PB10, CH4/PB11)
  * @retval None
  */
#define __HAL_AFIO_REMAP_TIM2_PARTIAL_2()  AFIO_REMAP_PARTIAL(AFIO_MAPR_TIM2_REMAP_REMAP2, AFIO_PCFR1_TIM2_RM_Msk)

/**
  * @brief Enable the remapping of TIM2 alternate function channels 1 to 4 and external trigger (ETR)
  * @note  PARTIAL_1: Partial remap (CH1/ETR/PA15, CH2/PB3, CH3/PA2,  CH4/PA3)
  * @retval None
  */
#define __HAL_AFIO_REMAP_TIM2_PARTIAL_1()  AFIO_REMAP_PARTIAL(AFIO_MAPR_TIM2_REMAP_REMAP1, AFIO_PCFR1_TIM2_RM_Msk)

/**
  * @brief Disable the remapping of TIM2 alternate function channels 1 to 4 and external trigger (ETR)
  * @note  DISABLE: No remap        (CH1/ETR/PA0,  CH2/PA1, CH3/PA2,  CH4/PA3)
  * @retval None
  */
#define __HAL_AFIO_REMAP_TIM2_PARTIAL_0()  AFIO_REMAP_PARTIAL(AFIO_MAPR_TIM2_REMAP_NOREMAP, AFIO_PCFR1_TIM2_RM_Msk)

/**
  * @brief Enable the remapping of TIM3 alternate function channels 1 to 4
  * @note  ENABLE: Full remap     (CH1/PC6, CH2/PC7, CH3/PC8, CH4/PC9)
  * @note  TIM3_ETR on PD2 is not re-mapped.
  * @retval None
  */
#define __HAL_AFIO_REMAP_TIM3_PARTIAL_2()  AFIO_REMAP_PARTIAL(AFIO_MAPR_TIM3_REMAP_REMAP2, AFIO_PCFR1_TIM3_RM_Msk)

/**
  * @brief Enable the remapping of TIM3 alternate function channels 1 to 4
  * @note  PARTIAL: Partial remap (CH1/PB4, CH2/PB5, CH3/PB0, CH4/PB1)
  * @note  TIM3_ETR on PD2 is not re-mapped.
  * @retval None
  */
#define __HAL_AFIO_REMAP_TIM3_PARTIAL_1()  AFIO_REMAP_PARTIAL(AFIO_MAPR_TIM3_REMAP_REMAP1, AFIO_PCFR1_TIM3_RM_Msk)

/**
  * @brief Disable the remapping of TIM3 alternate function channels 1 to 4
  * @note  DISABLE: No remap      (CH1/PA6, CH2/PA7, CH3/PB0, CH4/PB1)
  * @note  TIM3_ETR on PD2 is not re-mapped.
  * @retval None
  */
#define __HAL_AFIO_REMAP_TIM3_PARTIAL_0()  AFIO_REMAP_PARTIAL(AFIO_MAPR_TIM3_REMAP_NOREMAP, AFIO_PCFR1_TIM3_RM_Msk)

/**
  * @brief Enable the remapping of TIM4 alternate function channels 1 to 4.
  * @note  ENABLE: Full remap (TIM4_CH1/PD12, TIM4_CH2/PD13, TIM4_CH3/PD14, TIM4_CH4/PD15)
  * @note  TIM4_ETR on PE0 is not re-mapped.
  * @retval None
  */
#define __HAL_AFIO_REMAP_TIM4_ENABLE()  AFIO_REMAP_ENABLE(AFIO_PCFR1_TIM4_RM_Msk)

/**
  * @brief Disable the remapping of TIM4 alternate function channels 1 to 4.
  * @note  DISABLE: No remap  (TIM4_CH1/PB6,  TIM4_CH2/PB7,  TIM4_CH3/PB8,  TIM4_CH4/PB9)
  * @note  TIM4_ETR on PE0 is not re-mapped.
  * @retval None
  */
#define __HAL_AFIO_REMAP_TIM4_DISABLE() AFIO_REMAP_DISABLE(AFIO_PCFR1_TIM4_RM_Msk)

/**
  * @brief Enable or disable the remapping of CAN alternate function CAN_RX and CAN_TX in devices with a single CAN interface.
  * @note  CASE 1: CAN_RX mapped to PA11, CAN_TX mapped to PA12
  * @retval None
  */
#define __HAL_AFIO_REMAP_CAN1_PARTIAL_0()  AFIO_REMAP_PARTIAL(AFIO_MAPR_CAN1_REMAP_NOREMAP, AFIO_PCFR1_CAN1_RM_Msk)

/**
  * @brief Enable or disable the remapping of CAN alternate function CAN_RX and CAN_TX in devices with a single CAN interface.
  * @note  CASE 2: CAN_RX mapped to PB8,  CAN_TX mapped to PB9 (not available on 36-pin package)
  * @retval None
  */
#define __HAL_AFIO_REMAP_CAN1_PARTIAL_1()  AFIO_REMAP_PARTIAL(AFIO_MAPR_CAN1_REMAP_REMAP1, AFIO_PCFR1_CAN1_RM_Msk)

/**
  * @brief Enable or disable the remapping of CAN alternate function CAN_RX and CAN_TX in devices with a single CAN interface.
  * @note  CASE 3: CAN_RX mapped to PD0,  CAN_TX mapped to PD1
  * @retval None
  */
#define __HAL_AFIO_REMAP_CAN1_PARTIAL_2()  AFIO_REMAP_PARTIAL(AFIO_MAPR_CAN1_REMAP_REMAP2, AFIO_PCFR1_CAN1_RM_Msk)

/**
  * @brief Enable the remapping of PD0 and PD1. When the HSE oscillator is not used
  *        (application running on internal 8 MHz RC) PD0 and PD1 can be mapped on OSC_IN and
  *        OSC_OUT. This is available only on 36, 48 and 64 pins packages (PD0 and PD1 are available
  *        on 100-pin and 144-pin packages, no need for remapping).
  * @note  ENABLE: PD0 remapped on OSC_IN, PD1 remapped on OSC_OUT.
  * @retval None
  */
#define __HAL_AFIO_REMAP_PD01_ENABLE()  AFIO_REMAP_ENABLE(AFIO_PCFR1_PD0PD1_RM_Msk)

/**
  * @brief Disable the remapping of PD0 and PD1. When the HSE oscillator is not used
  *        (application running on internal 8 MHz RC) PD0 and PD1 can be mapped on OSC_IN and
  *        OSC_OUT. This is available only on 36, 48 and 64 pins packages (PD0 and PD1 are available
  *        on 100-pin and 144-pin packages, no need for remapping).
  * @note  DISABLE: No remapping of PD0 and PD1
  * @retval None
  */
#define __HAL_AFIO_REMAP_PD01_DISABLE() AFIO_REMAP_DISABLE(AFIO_PCFR1_PD0PD1_RM_Msk)


/**
  * @brief Enable the remapping of TIM5CH4.
  * @note  ENABLE: LSI internal clock is connected to TIM5_CH4 input for calibration purpose.
  * @note  This function is available only in high density value line devices.
  * @retval None
  */
#define __HAL_AFIO_REMAP_TIM5CH4_ENABLE()  AFIO_REMAP_ENABLE(AFIO_PCFR1_TIM5CH4_RM_Msk)

/**
  * @brief Disable the remapping of TIM5CH4.
  * @note  DISABLE: TIM5_CH4 is connected to PA3
  * @note  This function is available only in high density value line devices.
  * @retval None
  */
#define __HAL_AFIO_REMAP_TIM5CH4_DISABLE() AFIO_REMAP_DISABLE(AFIO_PCFR1_TIM5CH4_RM_Msk)

/**
  * @brief Enable the remapping of ADC1_ETRGINJ.
  * @note  ENABLE: Remap     ADC1 external trigger injection conversion is connected to TIM8_C4;
  * @note  This bit is available only in connectivity line devices and is reserved otherwise.
  * @retval None
  */
#define __HAL_AFIO_REMAP_ADC1_ETRGINJ_ENABLE()  AFIO_REMAP_ENABLE(AFIO_PCFR1_ADC1_ETRGINJ_RM_Msk)

/**
  * @brief Disable the remapping of ADC1_ETRGINJ..
  * @note  DISABLE: ADC1 external trigger injection conversion connected to EXTI15
  * @note  This bit is available only in connectivity line devices and is reserved otherwise.
  * @retval None
  */
#define __HAL_AFIO_REMAP_ADC1_ETRGINJ_DISABLE() AFIO_REMAP_DISABLE(AFIO_PCFR1_ADC1_ETRGINJ_RM_Msk)

/**
  * @brief Enable the remapping of ADC1_ETRGREG.
  * @note  ENABLE: Remap     ADC1 external trigger rule conversion is connected to TIM8_TRGO;
  * @note  This bit is available only in connectivity line devices and is reserved otherwise.
  * @retval None
  */
#define __HAL_AFIO_REMAP_ADC1_ETRGREG_ENABLE()  AFIO_REMAP_ENABLE(AFIO_PCFR1_ADC1_ETRGREG_RM_Msk)

/**
  * @brief Disable the remapping of ADC1_ETRGREG.
  * @note  DISABLE: ADC1 external trigger rule conversion is connected to EXTI11
  * @note  This bit is available only in connectivity line devices and is reserved otherwise.
  * @retval None
  */
#define __HAL_AFIO_REMAP_ADC1_ETRGREG_DISABLE() AFIO_REMAP_DISABLE(AFIO_PCFR1_ADC1_ETRGREG_RM_Msk)

/**
  * @brief Enable the remapping of ADC2_ETRGINJ.
  * @note  ENABLE: Remap     ADC2 external trigger injection conversion is connected to TIM8_C4;
  * @note  This bit is available only in connectivity line devices and is reserved otherwise.
  * @retval None
  */
#define __HAL_AFIO_REMAP_ADC2_ETRGINJ_ENABLE()  AFIO_REMAP_ENABLE(AFIO_PCFR1_ADC2_ETRGINJ_RM_Msk)

/**
  * @brief Disable the remapping of ADC2_ETRGINJ..
  * @note  DISABLE: ADC2 external trigger injection conversion connected to EXTI15
  * @note  This bit is available only in connectivity line devices and is reserved otherwise.
  * @retval None
  */
#define __HAL_AFIO_REMAP_ADC2_ETRGINJ_DISABLE() AFIO_REMAP_DISABLE(AFIO_PCFR1_ADC2_ETRGINJ_RM_Msk)

/**
  * @brief Enable the remapping of ADC2_ETRGREG.
  * @note  ENABLE: Remap     ADC2 external trigger rule conversion is connected to TIM8_TRGO;
  * @note  This bit is available only in connectivity line devices and is reserved otherwise.
  * @retval None
  */
#define __HAL_AFIO_REMAP_ADC2_ETRGREG_ENABLE()  AFIO_REMAP_ENABLE(AFIO_PCFR1_ADC2_ETRGREG_RM_Msk)

/**
  * @brief Disable the remapping of ADC2_ETRGREG.
  * @note  DISABLE: ADC2 external trigger rule conversion is connected to EXTI11
  * @note  This bit is available only in connectivity line devices and is reserved otherwise.
  * @retval None
  */
#define __HAL_AFIO_REMAP_ADC2_ETRGREG_DISABLE() AFIO_REMAP_DISABLE(AFIO_PCFR1_ADC2_ETRGREG_RM_Msk)

/**
  * @brief Enable the remapping of Ethernet LED.
  * @note  ENABLE: Remap  LED0/PD14 LED1/PD15��   
  * @note  This bit is available only in connectivity line devices and is reserved otherwise.
  * @retval None
  */
#define __HAL_AFIO_REMAP_ETHLED_ENABLE()  AFIO_REMAP_ENABLE(AFIO_PCFR1_ETHPHY_LED_RM_Msk)

/**
  * @brief Disable the remapping of Ethernet LED.
  * @note  DISABLE: No remap LED0/PE8 LED1/PE9.
  * @note  This bit is available only in connectivity line devices and is reserved otherwise.
  * @retval None
  */
#define __HAL_AFIO_REMAP_ETHLED_DISABLE() AFIO_REMAP_DISABLE(AFIO_PCFR1_ETHPHY_LED_RM_Msk)

/**
  * @brief Enable the Serial wire JTAG configuration
  * @note  ENABLE: Full SWJ (JTAG-DP + SW-DP): Reset State
  * @retval None
  */
#define __HAL_AFIO_REMAP_SWJ_ENABLE()  AFIO_DBGAFR_CONFIG(AFIO_MAPR_SWJ_CFG_RESET)

/**
  * @brief Disable the Serial wire JTAG configuration
  * @note  DISABLE: JTAG-DP Disabled and SW-DP Disabled
  * @retval None
  */
#define __HAL_AFIO_REMAP_SWJ_DISABLE()  AFIO_DBGAFR_CONFIG(AFIO_MAPR_SWJ_CFG_DISABLE)

/**
  * @brief Enable the remapping of SPI3 alternate functions SPI3_NSS/I2S3_WS, SPI3_SCK/I2S3_CK, SPI3_MISO, SPI3_MOSI/I2S3_SD.
  * @note  ENABLE: Remap     (SPI3_NSS-I2S3_WS/PA4,  SPI3_SCK-I2S3_CK/PC10, SPI3_MISO/PC11, SPI3_MOSI-I2S3_SD/PC12)
  * @note  This bit is available only in connectivity line devices and is reserved otherwise.
  * @retval None
  */
#define __HAL_AFIO_REMAP_SPI3_ENABLE()  AFIO_REMAP_ENABLE(AFIO_PCFR1_SPI3_RM_Msk)

/**
  * @brief Disable the remapping of SPI3 alternate functions SPI3_NSS/I2S3_WS, SPI3_SCK/I2S3_CK, SPI3_MISO, SPI3_MOSI/I2S3_SD.
  * @note  DISABLE: No remap (SPI3_NSS-I2S3_WS/PA15, SPI3_SCK-I2S3_CK/PB3,  SPI3_MISO/PB4,  SPI3_MOSI-I2S3_SD/PB5).
  * @note  This bit is available only in connectivity line devices and is reserved otherwise.
  * @retval None
  */
#define __HAL_AFIO_REMAP_SPI3_DISABLE() AFIO_REMAP_DISABLE(AFIO_PCFR1_SPI3_RM_Msk)

/**
  * @brief Control of TIM2_ITR1 internal mapping.
  * @note  TO_ETH: Connect TIM2_ITR1 internally to the Ethernet PTP output for calibration purposes.
  * @note  This bit is available only in connectivity line devices and is reserved otherwise.
  * @retval None
  */
#define __HAL_AFIO_TIM2ITR1_TO_ETH() AFIO_REMAP_DISABLE(AFIO_PCFR1_TIM2ITR1_RM_Msk)

/**
  * @brief Enable the remapping of ADC2_ETRGREG (ADC 2 External trigger regular conversion).
  * @note  ENABLE: PTP_PPS is output on PB5 pin.
  * @note  This bit is available only in connectivity line devices and is reserved otherwise.
  * @retval None
  */
#define __HAL_AFIO_ETH_PTP_PPS_ENABLE()  AFIO_REMAP_ENABLE(AFIO_PCFR1_PTP_PPS_RM_Msk)

/**
  * @brief Disable the remapping of ADC2_ETRGREG (ADC 2 External trigger regular conversion).
  * @note  DISABLE: PTP_PPS not output on PB5 pin.
  * @note  This bit is available only in connectivity line devices and is reserved otherwise.
  * @retval None
  */
#define __HAL_AFIO_ETH_PTP_PPS_DISABLE() AFIO_REMAP_DISABLE(AFIO_PCFR1_PTP_PPS_RM_Msk)

/**
  * @brief Controls the use of the optional FSMC_NADV signal.
  * @note  DISCONNECTED: The NADV signal is not connected. The I/O pin can be used by another peripheral.
  * @retval None
  */
#define __HAL_AFIO_FSMCNADV_DISCONNECTED() AFIO_REMAP2_ENABLE(AFIO_PCFR2_FSMC_NADV_Msk)

/**
  * @brief Controls the use of the optional FSMC_NADV signal.
  * @note  CONNECTED: The NADV signal is connected to the output (default).
  * @retval None
  */
#define __HAL_AFIO_FSMCNADV_CONNECTED()    AFIO_REMAP2_DISABLE(AFIO_PCFR2_FSMC_NADV_Msk)

/**
  * @brief Enable the remapping of TIM8.
  * @note  ENABLE: Remap     (ETR/PA0��CH1/PB6��CH2/PB7��CH3/PB8��CH4/PC13��BKIN/PB9��CH1N/PA13��CH2N/PA14��CH3N/PA15)
  * @retval None
  */
#define __HAL_AFIO_REMAP_TIM8_ENABLE()  AFIO_REMAP2_ENABLE(AFIO_PCFR2_TIM8_RM_Msk)

/**
  * @brief Disable the remapping of TIM8.
  * @note  DISABLE: No remap (ETR/PA0��CH1/PC6��CH2/PC7��CH3/PC8��CH4/PC9��BKIN/PA6��CH1N/PA7��CH2N/PB0��CH3N/PB1)
  * @retval None
  */
#define __HAL_AFIO_REMAP_TIM8_DISABLE()  AFIO_REMAP2_DISABLE(AFIO_PCFR2_TIM8_RM_Msk)

/**
  * @brief Enable the remapping of FSMC.
  * @note  ENABLE: Remap     (NBL[0]/PE0��NBL[1]/PE1��CLK/PD3,NOE/PD4��NWE/PD5��NWAIT/PD6��NE1/NCE2/PD7��
                              NADV/PB7��A16/PD11��A17/PD12��A18/PD13��A19/PE3 �� A20/PE4 �� A21/PE5 �� A22/PE6 ��
                              A23/PE2��D0/PD14��D1/PD15��D2/PD0��D3/PD1��D4/PC4��D5/PE8��D6/PE9��D7/PE10��D8/PE11��
                              D9/PB11��D10/PB12��D11/PB13��D12/PB14��D13/PD8��D14/PD9��D15/PD10)
  * @retval None
  */
#define __HAL_AFIO_REMAP_FSMC_ENABLE()  AFIO_REMAP2_ENABLE(AFIO_PCFR2_FSMC_RM_Msk)

/**
  * @brief Disable the remapping of FSMC.
  * @note  DISABLE:  (NBL[0]/PE0��NBL[1]/PE1�� CLK/PD3��NOE/PD4��NWE/PD5��NWAIT/PD6��
                      NE1/NCE2/PD7 �� NADV/PB7 �� A16/PD11 ��A17/PD12��A18/PD13��A19/PE3��A20/PE4��
                      A21/PE5 �� A22/PE6 �� A23/PE2 �� D0/PD14 ��D1/PD15��D2/PD0��D3/PD1��D4/PE7��D5/PE8��
                      D6/PE9 �� D7/PE10 �� D8/PE11 �� D9/PB11 ��D10/PB12��D11/PB13��D12/PB14��D13/PD8��
                      D14/PD9��D15/PD10)
  * @retval None
  */
#define __HAL_AFIO_REMAP_FSMC_DISABLE()  AFIO_REMAP2_DISABLE(AFIO_PCFR2_FSMC_RM_Msk)

/**
  * @brief Enable the remapping of LTDC.
  * @note  ENABLE: Remap     (CLK/PA10��HSYNC/PB8��VSYNC/PB9��
                              DE/PA9��R[0]/PC0��R[1]/PC1��R[2]/PC2��R[3]/PC3��R[4]/PA1��R[5]/PA2��R[6]/PA3��
                              R[7]/PA7��G[0]PC4/��G[1]/PC5��G[2]/PB0��G[3]/PB1��G[4]/PB3��G[5]/PA4��G[6]/PB12��
                              G[7]/PB13 �� B[0]/PB14 �� B[1]/PB15 ��B[2]/PB11��B[3]/PB10��B[4]/PA8��B[5]/PA13��
                              B[6]/PA14��B[7]/PA15)
  * @retval None
  */
#define __HAL_AFIO_REMAP_LTDC_ENABLE()  AFIO_REMAP2_ENABLE(AFIO_PCFR2_LTDC_RM_Msk)

/**
  * @brief Disable the remapping of LTDC.
  * @note  DISABLE:  (CLK/PE1��HSYNC/PB4��VSYNC/PB5��DE/PE0��R[0]/PC0��R[1]/PC1��R[2]/PC2��
                    R[3]/PC3��R[4]/PA1��R[5]/PA2��R[6]/PA3��R[7]/PA7��G[0]/PC4��G[1]/PC5��G[2]/PB0��
                    G[3]/PB1��G[4]/PB2��G[5]/PD8��G[6]/PB12��G[7]/PB13 �� B[0]/PB14 �� B[1]/PB15 ��
                    B[2]/PB11��B[3]/PB10��B[4]/PA8��B[5]/PA13��B[6]/PA14��B[7]/PA15)
  * @retval None
  */
#define __HAL_AFIO_REMAP_LTDC_DISABLE()  AFIO_REMAP2_DISABLE(AFIO_PCFR2_LTDC_RM_Msk)

/**
  * @brief Enable the remapping of SDIO.
  * @note  ENABLE: Remap     (CK/PC12��CMD/PD2��SD0/PB14��SD1/PB15��SD2/PC10��SD3/PC11��SD4/PB8��
                              SD5/PB9��SD6/PA9��SD7/PA10)
  * @retval None
  */
#define __HAL_AFIO_REMAP_SDIO_ENABLE()  AFIO_REMAP2_ENABLE(AFIO_PCFR2_SDIO_RM_Msk)

/**
  * @brief Disable the remapping of SDIO.
  * @note  DISABLE:  (CK/PC12��CMD/PD2��SD0/PC8��SD1/PC9��SD2/PC10��SD3/PC11��SD4/PB8��
                      SD5/PB9��SD6/PC6��SD7/PC7)
  * @retval None
  */
#define __HAL_AFIO_REMAP_SDIO_DISABLE()  AFIO_REMAP2_DISABLE(AFIO_PCFR2_SDIO_RM_Msk)

/**
  * @brief Enable the remapping of DVP.
  * @note  ENABLE: Remap     (PCLK/PE0��HSYNC/PE1��VSYNC/PD3��D0/PD4��D1/PD5��D2/PD6��D3/PD7��D4/PB7��
                                D5/PD11��D6/PD12��D7/PD13��D8/PE3��D9/PE4��D10/PE5��D11/PE6)
  * @retval None
  */
#define __HAL_AFIO_REMAP_DVP_ENABLE()  AFIO_REMAP2_ENABLE(AFIO_PCFR2_DVP_RM_Msk)

/**
  * @brief Disable the remapping of DVP.
  * @note  DISABLE:  (PCLK/PA6 �� HSYNC/PA4 ��VSYNC/PA5��D0/PA9��D1/PA10��D2/PC8��D3/PC9��
                    D4/PC11��D5/PB6��D6/PB8��D7/PB9��D8/PC10��D9/PC12��D10/PD6��D11/PD2)
  * @retval None
  */
#define __HAL_AFIO_REMAP_DVP_DISABLE()  AFIO_REMAP2_DISABLE(AFIO_PCFR2_DVP_RM_Msk)

/**
  * @brief Enable the remapping of I3C.
  * @note  ENABLE: Remap     (SCL/PB4��SDA/PB5)
  * @retval None
  */
#define __HAL_AFIO_REMAP_I3C_ENABLE()  AFIO_REMAP2_ENABLE(AFIO_PCFR2_I3C_RM_Msk)

/**
  * @brief Disable the remapping of I3C.
  * @note  DISABLE:  (SCL/PB10��SDA/PB11)
  * @retval None
  */
#define __HAL_AFIO_REMAP_I3C_DISABLE()  AFIO_REMAP2_DISABLE(AFIO_PCFR2_I3C_RM_Msk)

/**
  * @brief Enable the remapping of USART4 alternate function .
  * @note  TX/PE0��RX/PE1��CK/PE12��CTS/PB8��RTS/PB9
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART4_PARTIAL_2()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART4_REMAP_REMAP2, AFIO_PCFR2_USART4_RM_Msk)

/**
  * @brief remapping of USART4 alternate function .
  * @note  TX/PB0��RX/PB1��CK/PB2��CTS/PC4��RTS/PC5
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART4_PARTIAL_1()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART4_REMAP_REMAP1, AFIO_PCFR2_USART4_RM_Msk)

/**
  * @brief Disable the remapping of USART4 alternate function .
  * @note  TX/PC10��RX/PC11��CK/PC12��CTS/PA13��RTS/PD2
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART4_PARTIAL_0()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART4_REMAP_NOREMAP, AFIO_PCFR2_USART4_RM_Msk)

/**
  * @brief Enable the remapping of USART5 alternate function .
  * @note  TX/PE8��RX/PE9��CK/PB2��CTS/PB0��RTS/PB1
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART5_PARTIAL_2()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART5_REMAP_REMAP2, AFIO_PCFR2_USART5_RM_Msk)

/**
  * @brief remapping of USART5 alternate function .
  * @note  TX/PB4��RX/PB5��CK/PB3��CTS/PB8��RTS/PB9
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART5_PARTIAL_1()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART5_REMAP_REMAP1, AFIO_PCFR2_USART5_RM_Msk)

/**
  * @brief Disable the remapping of USART5 alternate function .
  * @note  TX/PC12��RX/PD2��CK/PB5��CTS/PB3��RTS/PB4
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART5_PARTIAL_0()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART5_REMAP_NOREMAP, AFIO_PCFR2_USART5_RM_Msk)

/**
  * @brief Enable the remapping of USART8 alternate function .
  * @note  TX/PB15��RX/PB14��CK/PB11��CTS/PB13��RTS/PB12
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART8_PARTIAL_2()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART8_REMAP_REMAP2, AFIO_PCFR2_USART8_RM_Msk)

/**
  * @brief remapping of USART8 alternate function .
  * @note  TX/PA14��RX/PA15��CK/PB15��CTS/PE10��RTS/PE11
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART8_PARTIAL_1()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART8_REMAP_REMAP1, AFIO_PCFR2_USART8_RM_Msk)

/**
  * @brief Disable the remapping of USART8 alternate function .
  * @note  TX/PC4��RX/PC5��CK/PA7��CTS/PB0��RTS/PB1
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART8_PARTIAL_0()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART8_REMAP_NOREMAP, AFIO_PCFR2_USART8_RM_Msk)

/**
  * @brief Enable the remapping of USART9 alternate function .
  * @note  CK/PE2��TX/PE3��RX/PE4��CTS/PE5��RTS/PE6
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART9_PARTIAL_2()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART9_REMAP_REMAP2, AFIO_PCFR2_USART9_RM_Msk)

/**
  * @brief remapping of USART9 alternate function .
  * @note  CK/PD8��TX/PA4��RX/PA5��CTS/PE8��RTS/PE9
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART9_PARTIAL_1()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART9_REMAP_REMAP1, AFIO_PCFR2_USART9_RM_Msk)

/**
  * @brief Disable the remapping of USART9 alternate function .
  * @note  CK/PD8��TX/PB1��RX/PB2��CTS/PE8��RTS/PE9
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART9_PARTIAL_0()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART9_REMAP_NOREMAP, AFIO_PCFR2_USART9_RM_Msk)

/**
  * @brief Enable the remapping of USART10 alternate function .
  * @note  CK/PD10��TX/PD11��RX/PD12��CTS/PD13��RTS/PD14
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART10_PARTIAL_2()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART10_REMAP_REMAP2, AFIO_PCFR2_USART10_RM_Msk)

/**
  * @brief remapping of USART10 alternate function .
  * @note  CK/PE12��TX/PB8��RX/PB9��CTS/PC14��RTS/PC15
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART10_PARTIAL_1()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART10_REMAP_REMAP1, AFIO_PCFR2_USART10_RM_Msk)

/**
  * @brief Disable the remapping of USART10 alternate function .
  * @note  CK/PE12��TX/PE0��RX/PE1��CTS/PC14��RTS/PC15
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART10_PARTIAL_0()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART10_REMAP_NOREMAP, AFIO_PCFR2_USART10_RM_Msk)

/**
  * @brief Enable the remapping of USART6 alternate function .
  * @note  ENABLE: Full remap       (TX/PC0��RX/PC1��CK/PA5��CTS/PC2��RTS/PC3)
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART6_PARTIAL_3()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART6_REMAP_REMAP3, AFIO_PCFR2_USART6_RM_Msk)

/**
  * @brief remapping of USART6 alternate function .
  * @note  PARTIAL_2: Partial remap (TX/PE10��RX/PE11��CK/PA13��CTS/PA14��RTS/PA15)
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART6_PARTIAL_2()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART6_REMAP_REMAP2, AFIO_PCFR2_USART6_RM_Msk)

/**
  * @brief remapping of USART6 alternate function .
  * @note  PARTIAL_1: Partial remap (TX/PB8��RX/PB9��CK/PB5��CTS/PE0��RTS/PE1)
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART6_PARTIAL_1()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART6_REMAP_REMAP1, AFIO_PCFR2_USART6_RM_Msk)

/**
  * @brief Disable the remapping of USART6 alternate function .
  * @note  DISABLE: No remap (TX/PC0��RX/PC1��CK/PB0��CTS/PC2��RTS/PC3)
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART6_PARTIAL_0()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART6_REMAP_NOREMAP, AFIO_PCFR2_USART6_RM_Msk)

/**
  * @brief Enable the remapping of USART7 alternate function .
  * @note  ENABLE: Full remap       (TX/PA9��RX/PA10��CK/PA8��CTS/PC8��RTS/PC9)
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART7_PARTIAL_3()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART7_REMAP_REMAP3, AFIO_PCFR2_USART7_RM_Msk)

/**
  * @brief remapping of USART7 alternate function .
  * @note  PARTIAL_2: Partial remap (TX/PA9��RX/PA10��CK/PA8��CTS/PB6��RTS/PB7)
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART7_PARTIAL_2()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART7_REMAP_REMAP2, AFIO_PCFR2_USART7_RM_Msk)

/**
  * @brief remapping of USART7 alternate function .
  * @note  PARTIAL_1: Partial remap (TX/PA6��RX/PA7��CK/PB0��CTS/PC4��RTS/PC5)
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART7_PARTIAL_1()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART7_REMAP_REMAP1, AFIO_PCFR2_USART7_RM_Msk)

/**
  * @brief Disable the remapping of USART7 alternate function .
  * @note  DISABLE: No remap (TX/PC2��RX/PC3��CK/PC1��CTS/PC4��RTS/PC5)
  * @retval None
  */
#define __HAL_AFIO_REMAP_USART7_PARTIAL_0()  AFIO_REMAP2_PARTIAL(AFIO_MAPR_USART7_REMAP_NOREMAP, AFIO_PCFR2_USART7_RM_Msk)



/**
  * @}
  */

/**
  * @}
  */

/** @defgroup GPIOEx_Private_Macros GPIOEx Private Macros
  * @{
  */
#define AFIO_REMAP_ENABLE(REMAP_PIN)       do{ uint32_t tmpreg = AFIO->PCFR1; \
                                               tmpreg |= AFIO_PCFR1_SW_CFG_Msk;  \
                                               tmpreg |= REMAP_PIN;          \
                                               AFIO->PCFR1 = tmpreg;          \
                                               }while(0u)

#define AFIO_REMAP_DISABLE(REMAP_PIN)      do{ uint32_t tmpreg = AFIO->PCFR1;  \
                                               tmpreg |= AFIO_PCFR1_SW_CFG_Msk;   \
                                               tmpreg &= ~REMAP_PIN;          \
                                               AFIO->PCFR1 = tmpreg;           \
                                               }while(0u)

#define AFIO_REMAP_PARTIAL(REMAP_PIN, REMAP_PIN_MASK) do{ uint32_t tmpreg = AFIO->PCFR1; \
                                                          tmpreg &= ~REMAP_PIN_MASK;    \
                                                          tmpreg |= AFIO_PCFR1_SW_CFG_Msk;  \
                                                          tmpreg |= REMAP_PIN;          \
                                                          AFIO->PCFR1 = tmpreg;           \
                                                          }while(0u)

#define AFIO_DBGAFR_CONFIG(DBGAFR_SWJCFG)  do{ uint32_t tmpreg = AFIO->PCFR1;     \
                                               tmpreg &= ~AFIO_MAPR_SWJ_CFG_Msk; \
                                               tmpreg |= DBGAFR_SWJCFG;          \
                                               AFIO->PCFR1 = tmpreg;              \
                                               }while(0u)

#define AFIO_REMAP2_ENABLE(REMAP_PIN)       do{ uint32_t tmpreg = AFIO->PCFR2; \
                                               tmpreg |= REMAP_PIN;          \
                                               AFIO->PCFR2 = tmpreg;          \
                                               }while(0u)

#define AFIO_REMAP2_DISABLE(REMAP_PIN)      do{ uint32_t tmpreg = AFIO->PCFR2;  \
                                               tmpreg &= ~REMAP_PIN;          \
                                               AFIO->PCFR2 = tmpreg;           \
                                               }while(0u)

#define AFIO_REMAP2_PARTIAL(REMAP_PIN, REMAP_PIN_MASK) do{ uint32_t tmpreg = AFIO->PCFR2; \
                                                          tmpreg &= ~REMAP_PIN_MASK;    \
                                                          tmpreg |= REMAP_PIN;          \
                                                          AFIO->PCFR2 = tmpreg;           \
                                                          }while(0u)

                                             

/**
  * @}
  */

/* Exported macro ------------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

/** @addtogroup GPIOEx_Exported_Functions
  * @{
  */

/** @addtogroup GPIOEx_Exported_Functions_Group1
  * @{
  */
void HAL_GPIOEx_ConfigEventout(uint32_t GPIO_PortSource, uint32_t GPIO_PinSource);
void HAL_GPIOEx_EnableEventout(void);
void HAL_GPIOEx_DisableEventout(void);

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

#endif /* __CH32V407_HAL_GPIO_EX_H */

