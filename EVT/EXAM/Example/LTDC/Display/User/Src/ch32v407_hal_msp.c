/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file         ch32v407_hal_msp.c
  * @brief        This file provides code for the MSP Initialization
  *               and de-Initialization codes.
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
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN TD */

/* USER CODE END TD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN Define */

/* USER CODE END Define */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN Macro */

/* USER CODE END Macro */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* External functions --------------------------------------------------------*/
/* USER CODE BEGIN ExternalFunctions */

/* USER CODE END ExternalFunctions */

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */
/**
  * Initializes the Global MSP.
  */
void HAL_MspInit(void)
{

  /* USER CODE BEGIN MspInit 0 */

  /* USER CODE END MspInit 0 */

  __HAL_RCC_SYSCFG_CLK_ENABLE();
  __HAL_RCC_PWR_CLK_ENABLE();

  /* System interrupt init*/

  /* USER CODE BEGIN MspInit 1 */

  /* USER CODE END MspInit 1 */
}

/**
  * @brief UART MSP Initialization
  * This function configures the hardware resources used in this example
  * @param huart: UART handle pointer
  * @retval None
  */
void HAL_UART_MspInit(UART_HandleTypeDef* huart)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(huart->Instance==USART1)
  {
    /* USER CODE BEGIN USART1_MspInit 0 */

    /* USER CODE END USART1_MspInit 0 */
    /* Peripheral clock enable */
    __HAL_RCC_USART1_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**USART1 GPIO Configuration
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    __HAL_AFIO_REMAP_USART1_PARTIAL_0();

    /* USER CODE BEGIN USART1_MspInit 1 */

    /* USER CODE END USART1_MspInit 1 */

  }

}

/**
  * @brief UART MSP De-Initialization
  * This function freeze the hardware resources used in this example
  * @param huart: UART handle pointer
  * @retval None
  */
void HAL_UART_MspDeInit(UART_HandleTypeDef* huart)
{
  if(huart->Instance==USART1)
  {
    /* USER CODE BEGIN USART1_MspDeInit 0 */

    /* USER CODE END USART1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART1_CLK_DISABLE();

    /**USART1 GPIO Configuration
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_9|GPIO_PIN_10);

    /* USER CODE BEGIN USART1_MspDeInit 1 */

    /* USER CODE END USART1_MspDeInit 1 */
  }

}

/* USER CODE BEGIN 1 */
/**
  * @brief LTDC MSP Initialization
  * This function configures the hardware resources used by the LTDC: the
  * panel clock/sync/data pins, the panel enable pin and the peripheral clock.
  * It is called by HAL_LTDC_Init().
  * @param hltdc: LTDC handle pointer
  * @retval None
  */
void HAL_LTDC_MspInit(LTDC_HandleTypeDef *hltdc)
{
  UNUSED(hltdc);

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* LTDC clock, sync, DE and RGB888 data pins */
  static const struct
  {
    GPIO_TypeDef *port;
    uint16_t      pin;
  } ltdcPins[] =
  {
    {GPIOE, GPIO_PIN_1},   /* LTDC_CLK   */
    {GPIOB, GPIO_PIN_4},   /* LTDC_HSYNC */
    {GPIOB, GPIO_PIN_5},   /* LTDC_VSYNC */
    {GPIOE, GPIO_PIN_0},   /* LTDC_DE    */
    {GPIOC, GPIO_PIN_0},   /* LTDC_R0    */
    {GPIOC, GPIO_PIN_1},   /* LTDC_R1    */
    {GPIOC, GPIO_PIN_2},   /* LTDC_R2    */
    {GPIOC, GPIO_PIN_3},   /* LTDC_R3    */
    {GPIOA, GPIO_PIN_1},   /* LTDC_R4    */
    {GPIOA, GPIO_PIN_2},   /* LTDC_R5    */
    {GPIOA, GPIO_PIN_3},   /* LTDC_R6    */
    {GPIOA, GPIO_PIN_7},   /* LTDC_R7    */
    {GPIOC, GPIO_PIN_4},   /* LTDC_G0    */
    {GPIOC, GPIO_PIN_5},   /* LTDC_G1    */
    {GPIOB, GPIO_PIN_0},   /* LTDC_G2    */
    {GPIOB, GPIO_PIN_1},   /* LTDC_G3    */
    {GPIOB, GPIO_PIN_2},   /* LTDC_G4    */
    {GPIOD, GPIO_PIN_8},   /* LTDC_G5    */
    {GPIOB, GPIO_PIN_12},  /* LTDC_G6    */
    {GPIOB, GPIO_PIN_13},  /* LTDC_G7    */
    {GPIOB, GPIO_PIN_14},  /* LTDC_B0    */
    {GPIOB, GPIO_PIN_15},  /* LTDC_B1    */
    {GPIOB, GPIO_PIN_11},  /* LTDC_B2    */
    {GPIOB, GPIO_PIN_10},  /* LTDC_B3    */
    {GPIOA, GPIO_PIN_8},   /* LTDC_B4    */
    {GPIOA, GPIO_PIN_13},  /* LTDC_B5    */
    {GPIOA, GPIO_PIN_14},  /* LTDC_B6    */
    {GPIOA, GPIO_PIN_15},  /* LTDC_B7    */
  };
  uint32_t i;

  /* Peripheral clock enable */
  __HAL_RCC_LTDC_CLK_ENABLE();

  __HAL_RCC_AFIO_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();

  /* PA13/PA14/PA15 are used as LTDC data lines, so the debug port pins
     are released, as the EVT does */
  __HAL_AFIO_REMAP_SWJ_DISABLE();

  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  for (i = 0; i < (sizeof(ltdcPins) / sizeof(ltdcPins[0])); i++)
  {
    GPIO_InitStruct.Pin = ltdcPins[i].pin;
    HAL_GPIO_Init(ltdcPins[i].port, &GPIO_InitStruct);
  }

  /* Panel / backlight enable, PE9 */
  GPIO_InitStruct.Pin = GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);
  HAL_GPIO_WritePin(GPIOE, GPIO_PIN_9, GPIO_PIN_SET);
}
/* USER CODE END 1 */
