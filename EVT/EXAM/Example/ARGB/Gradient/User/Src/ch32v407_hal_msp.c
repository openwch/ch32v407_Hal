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
extern DMA_HandleTypeDef hdma_argb;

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

/**
  * @brief ARGB MSP Initialization
  * This function configures the hardware resources used in this example
  * @param hargb: ARGB handle pointer
  * @retval None
  */
void HAL_ARGB_MspInit(ARGB_HandleTypeDef* hargb)
{
  if(hargb->Instance==ARGB)
  {
    /* USER CODE BEGIN ARGB_MspInit 0 */

    /* USER CODE END ARGB_MspInit 0 */
    /* Peripheral clock enable */
    __HAL_RCC_ARGB_CLK_ENABLE();

    /* ARGB DMA Init */
    __HAL_RCC_DMA1_CLK_ENABLE();
    hdma_argb.Instance = DMA1_Channel10;
    hdma_argb.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_argb.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_argb.Init.MemInc = DMA_MINC_ENABLE;
    hdma_argb.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_argb.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_argb.Init.Mode = DMA_NORMAL;
    hdma_argb.Init.Priority = DMA_PRIORITY_HIGH;
    if (HAL_DMA_Init(&hdma_argb) != HAL_OK)
    {
      Error_Handler();
    }
    __HAL_LINKDMA(hargb, hdmatx, hdma_argb);

    /* ARGB DMA interrupt Init */
    HAL_NVIC_SetPriority(DMA1_Channel10_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel10_IRQn);
    /* USER CODE BEGIN ARGB_MspInit 1 */

    /* USER CODE END ARGB_MspInit 1 */
  }
}

/**
  * @brief ARGB MSP De-Initialization
  * This function freeze the hardware resources used in this example
  * @param hargb: ARGB handle pointer
  * @retval None
  */
void HAL_ARGB_MspDeInit(ARGB_HandleTypeDef* hargb)
{
  if(hargb->Instance==ARGB)
  {
    /* USER CODE BEGIN ARGB_MspDeInit 0 */

    /* USER CODE END ARGB_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_ARGB_CLK_DISABLE();

    /* ARGB DMA DeInit */
    HAL_DMA_DeInit(hargb->hdmatx);
    HAL_NVIC_DisableIRQ(DMA1_Channel10_IRQn);
    /* USER CODE BEGIN ARGB_MspDeInit 1 */

    /* USER CODE END ARGB_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
