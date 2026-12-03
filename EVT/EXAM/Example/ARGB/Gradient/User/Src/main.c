/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <math.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
#pragma pack(push, 1)

typedef union
{
  struct
  {
    uint8_t G;
    uint8_t R;
    uint8_t B;
  } ColorDecompose;

  uint8_t Data[3];
} WS2812_RGBData_u;

#pragma pack(pop)

typedef struct
{
  float H;
  float S;
  float V;
} WS2812_HSVData_t;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define ARGB_WS2812_NUM 64
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
#define ARGB_MS2HBTICK(ms) ((uint32_t)((float)SystemCoreClock / 1000.0f * (float)ms))
#define ARGB_US2HBTICK(us) ((uint32_t)((float)SystemCoreClock / 1000000.0f * (float)us))
#define ARGB_NS2HBTICK(ns) ((uint32_t)((float)SystemCoreClock / 1000000000.0f * (float)ns))
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart1;
ARGB_HandleTypeDef hargb;
DMA_HandleTypeDef hdma_argb;

/* USER CODE BEGIN PV */
/* Global Variable */
float WS2812_BaseHue = 0.0f, WS2812_BaseStep = 1.0f, WS2812_BaseValue = 0.069f;
WS2812_RGBData_u WS2812_Data[ARGB_WS2812_NUM];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_ARGB_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
#ifdef __GNUC__
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif

PUTCHAR_PROTOTYPE
{
  HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
  return ch;
}

/*********************************************************************
 * @fn      hsv2rgb
 *
 * @brief   The function hsv2rgb converts HSV color data to RGB color data.
 *
 * @param   hsv - HSV color data structure
 *
 * @return  RGB color data structure
 */
WS2812_RGBData_u hsv2rgb(WS2812_HSVData_t hsv)
{
  WS2812_RGBData_u rgb;
  float C;
  float X;
  float M;

  /* Check if value is 0, set RGB to black */
  if (hsv.V <= 0.0f)
  {
    rgb.ColorDecompose.R = rgb.ColorDecompose.G = rgb.ColorDecompose.B = 0;
    return rgb;
  }
  /* Clamp value to maximum of 1.0 */
  else if (hsv.V > 1.0f)
  {
    hsv.V = 1.0f;
  }

  /* Normalize hue value to 0-360 range */
  while (hsv.H >= 360.0f)
  {
    hsv.H -= 360.0f;
  }
  while (hsv.H < 0.0f)
  {
    hsv.H += 360.0f;
  }

  /* Check if saturation is 0, create grayscale color */
  if (hsv.S <= 0.0f)
  {
    rgb.ColorDecompose.R = rgb.ColorDecompose.G = rgb.ColorDecompose.B = (uint8_t)(hsv.V * 255.0f);
    return rgb;
  }
  /* Clamp saturation to maximum of 1.0 */
  else if (hsv.S > 1.0f)
  {
    hsv.S = 1.0f;
  }

  /* Calculate HSV to RGB conversion parameters */
  C = hsv.V * hsv.S;
  X = C * (1.0f - fabsf(fmodf(hsv.H / 60.0f, 2.0f) - 1.0f));
  M = hsv.V - C;

  /* Convert HSV to RGB based on hue sector */
  if (hsv.H < 60.0f)  /* Red to Yellow */
  {
    rgb.ColorDecompose.R = (uint8_t)((C + M) * 255.0f);
    rgb.ColorDecompose.G = (uint8_t)((X + M) * 255.0f);
    rgb.ColorDecompose.B = (uint8_t)(M * 255.0f);
  }
  else if (hsv.H < 120.0f)  /* Yellow to Green */
  {
    rgb.ColorDecompose.R = (uint8_t)((X + M) * 255.0f);
    rgb.ColorDecompose.G = (uint8_t)((C + M) * 255.0f);
    rgb.ColorDecompose.B = (uint8_t)(M * 255.0f);
  }
  else if (hsv.H < 180.0f)  /* Green to Cyan */
  {
    rgb.ColorDecompose.R = (uint8_t)(M * 255.0f);
    rgb.ColorDecompose.G = (uint8_t)((C + M) * 255.0f);
    rgb.ColorDecompose.B = (uint8_t)((X + M) * 255.0f);
  }
  else if (hsv.H < 240.0f)  /* Cyan to Blue */
  {
    rgb.ColorDecompose.R = (uint8_t)(M * 255.0f);
    rgb.ColorDecompose.G = (uint8_t)((X + M) * 255.0f);
    rgb.ColorDecompose.B = (uint8_t)((C + M) * 255.0f);
  }
  else if (hsv.H < 300.0f)  /* Blue to Magenta */
  {
    rgb.ColorDecompose.R = (uint8_t)((X + M) * 255.0f);
    rgb.ColorDecompose.G = (uint8_t)(M * 255.0f);
    rgb.ColorDecompose.B = (uint8_t)((C + M) * 255.0f);
  }
  else  /* Magenta to Red */
  {
    rgb.ColorDecompose.R = (uint8_t)((C + M) * 255.0f);
    rgb.ColorDecompose.G = (uint8_t)(M * 255.0f);
    rgb.ColorDecompose.B = (uint8_t)((X + M) * 255.0f);
  }

  return rgb;
}

/*********************************************************************
 * @fn      ARGB_GPIO_Init
 *
 * @brief   Init ARGB GPIO (PA15 alternate function output).
 *
 * @return  none
 */
void ARGB_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStructure = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();

  GPIO_InitStructure.Pin   = GPIO_PIN_15;
  GPIO_InitStructure.Mode  = GPIO_MODE_AF_PP;
  GPIO_InitStructure.Pull  = GPIO_NOPULL;
  GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStructure);
}

/*********************************************************************
 * @fn      MX_ARGB_Init
 *
 * @brief   ARGB Initialization Function (WS2812B timing).
 *
 * @return  none
 */
static void MX_ARGB_Init(void)
{
  /* USER CODE BEGIN ARGB_Init 0 */

  /* USER CODE END ARGB_Init 0 */

  hargb.Instance = ARGB;
  hargb.Init.DataLength  = sizeof(WS2812_Data) - 1U;  /* Refresh cycle length in bytes minus one */
  hargb.Init.T0HPeriod   = ARGB_US2HBTICK(0.3f);      /* 0 code high level width (0.3us)  */
  hargb.Init.T1HPeriod   = ARGB_US2HBTICK(0.9f);      /* 1 code high level width (0.9us)  */
  hargb.Init.DataPeriod  = ARGB_US2HBTICK(1.45f);     /* Data bit period (1.45us)         */
  hargb.Init.ResetPeriod = ARGB_US2HBTICK(80.0f);     /* Reset period (80us)              */
  hargb.Init.Mode        = ARGB_MODE_RESET_FIRST;     /* Send RESET, then data            */
  hargb.Init.Endian      = ARGB_ENDIAN_MSB;           /* Most significant bit first       */

  if (HAL_ARGB_Init(&hargb) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ARGB_Init 2 */

  /* USER CODE END ARGB_Init 2 */
}

/*********************************************************************
 * @fn      HAL_ARGB_TxCpltCallback
 *
 * @brief   One refresh cycle finished, shift the colors of the strip.
 *
 * @return  none
 */
void HAL_ARGB_TxCpltCallback(ARGB_HandleTypeDef *hargb)
{
  WS2812_HSVData_t hsv;
  size_t i;

  /* Increment the base hue for color shifting effect */
  WS2812_BaseHue += 1.0f;
  if (WS2812_BaseHue > 360.0f)
  {
    WS2812_BaseHue = 0.0f;
  }

  /* Update each LED's color in the strip */
  for (i = 0; i < ARGB_WS2812_NUM; i++)
  {
    /* Calculate hue based on position with radial pattern */
    hsv.H = WS2812_BaseHue + 360.0f / (float)(ARGB_WS2812_NUM) * (float)i;
    hsv.S = WS2812_BaseStep;
    hsv.V = WS2812_BaseValue;
    WS2812_Data[i] = hsv2rgb(hsv);
  }

  /* Start the next refresh cycle */
  (void)HAL_ARGB_Transmit_DMA(hargb, (uint8_t *)WS2812_Data, sizeof(WS2812_Data));
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  printf("SystemClk:%d\r\n", (int)SystemCoreClock);
  printf("WS2812 Test\r\n");

  ARGB_GPIO_Init();
  MX_ARGB_Init();

  /* Enable DMA and ARGB controller, then start the first refresh cycle */
  if (HAL_ARGB_Transmit_DMA(&hargb, (uint8_t *)WS2812_Data, sizeof(WS2812_Data)) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/** @brief HSE25 x16 -> SYSCLK400, HCLK/APB200, Flash100 MHz, as in WCH examples. */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef osc = {0};
  RCC_ClkInitTypeDef clk = {0};
  osc.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  osc.HSEState = RCC_HSE_ON;
  osc.PLL.PLLState = RCC_PLL_ON;
  osc.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  osc.SYSPLL.SYSPLLState = RCC_SYSPLL_ON;
  osc.SYSPLL.SYSPLLSource = RCC_SYSPLLSOURCE_PLL_DIVMUL;
  osc.SYSPLL.SYSPLLDIV = RCC_SYSPLLDIV_NONE;
  osc.PLL.PLLMUL = RCC_PLLMUL_16;
  if (HAL_RCC_OscConfig(&osc) != HAL_OK)
  {
    Error_Handler();
  }
  clk.ClockType =
      RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  clk.SYSCLKSource = RCC_SYSCLKSOURCE_SYSPLLCLK;
  clk.AHBCLKDivider = RCC_SYSCLK_DIV2;
  clk.APB1CLKDivider = RCC_HCLK_DIV1;
  clk.APB2CLKDivider = RCC_HCLK_DIV1;
  /* CH32V407 SCKMOD encoding 1: Flash clock = HCLK / 2 = 100 MHz. */
  if (HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);

  /*Configure GPIO pin : PA4 */
  GPIO_InitStruct.Pin = GPIO_PIN_4;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
