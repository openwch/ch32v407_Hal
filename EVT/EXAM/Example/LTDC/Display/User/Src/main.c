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
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* LCD panel timings, 480x272 RGB565 panel */
#define HBP               (43)
#define VBP               (12)
#define HSW               (4)
#define VSW               (4)
#define HFP               (8)
#define VFP               (8)

#define LCD_Width         (480)
#define LCD_Height        (272)

/* Layer 1 window */
#define layer1_w          (200)
#define layer1_h          (100)
#define layer1_pixel_size 2
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart1;
LTDC_HandleTypeDef hltdc;

/* USER CODE BEGIN PV */
/* Layer 1 RGB565 frame buffer, 32-byte aligned as required by the LTDC */
__attribute__((aligned(32))) uint8_t layer1[(layer1_w * layer1_h * layer1_pixel_size)];
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */
static void MX_LTDC_Init(void);

static inline uint32_t argb8888(uint8_t a, uint8_t r, uint8_t g, uint8_t b);
static void Drawrect_rgb565(uint32_t color, uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                            uint32_t img_w, uint32_t img_h, uint8_t *img);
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

  /* Keep the SWJ pins available for 3 s after reset, before any IO is
     configured, so the device can be downloaded again. */
  HAL_Delay(3000);

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART1_UART_Init();
  MX_LTDC_Init();
  /* USER CODE BEGIN 2 */
  {
    uint32_t h = 0;
    uint32_t i;

    printf("SystemCoreClk:%d\r\n", (int)SystemCoreClock);
    printf("LTDC_Display\r\n");

    /* Fill the layer 1 frame buffer with a white background */
    Drawrect_rgb565(argb8888(0xFF, 0xFF, 0xFF, 0xFF), 0, 0, layer1_w, layer1_h, layer1_w, layer1_h,
                    layer1);

    const uint32_t mh = (layer1_h / 3);
    const uint32_t eh = layer1_h - mh * 2;

    for (i = 0; i < 255U; i++)
    {
      Drawrect_rgb565(i << 16, i, h, 1, mh, layer1_w, layer1_h, layer1);
    }
    h += mh;

    for (i = 0; i < 255U; i++)
    {
      Drawrect_rgb565(i << 8, i, h, 1, mh, layer1_w, layer1_h, layer1);
    }
    h += mh;

    for (i = 0; i < 255U; i++)
    {
      Drawrect_rgb565(i, i, h, 1, eh, layer1_w, layer1_h, layer1);
    }

    const uint32_t mw = layer1_w - 255U;

    for (i = 0; i < 255U; i++)
    {
      if (i > layer1_h)
      {
        break;
      }
      Drawrect_rgb565(i | (i << 8) | (i << 16), 255, i, mw, 1, layer1_w, layer1_h, layer1);
    }
  }
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_4);
    HAL_Delay(50);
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
/**
  * @brief Combine the four color components into a 32-bit ARGB value
  */
static inline uint32_t argb8888(uint8_t a, uint8_t r, uint8_t g, uint8_t b)
{
  return ((uint32_t)a << 24) | ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
}

/**
  * @brief Convert a 32-bit RGB color to a 16-bit RGB565 color
  */
static inline uint16_t rgb_to_rgb565(uint32_t color)
{
  uint8_t r = (color >> 16) & 0xFF;
  uint8_t g = (color >> 8) & 0xFF;
  uint8_t b = color & 0xFF;
  return (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | ((b & 0xF8) >> 3));
}

/**
  * @brief Draw a rectangle with an RGB565 color into an RGB565 image buffer
  */
static void Drawrect_rgb565(uint32_t color, uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                            uint32_t img_w, uint32_t img_h, uint8_t *img)
{
  uint32_t end_x = (x + w > img_w) ? img_w : x + w;
  uint32_t end_y = (y + h > img_h) ? img_h : y + h;
  uint16_t rgb565_color = rgb_to_rgb565(color);
  uint8_t rgb565_l = (rgb565_color >> 8) & 0xFF;
  uint8_t rgb565_h = rgb565_color & 0xFF;
  uint32_t j, i;

  for (j = y; j < end_y; ++j)
  {
    for (i = x; i < end_x; ++i)
    {
      uint32_t index = (j * img_w + i) * 2U;

      img[index] = rgb565_h;
      img[index + 1] = rgb565_l;
    }
  }
}

/**
  * @brief LTDC Initialization Function
  * @param None
  * @retval None
  */
static void MX_LTDC_Init(void)
{
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};
  LTDC_LayerCfgTypeDef layerCfg = {0};

  /* The pixel clock required by the panel is 10 MHz; the Ethernet PLL runs at
     500 MHz, so the LTDC divider is set to 50 */
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_LTDC;
  PeriphClkInit.LTDCCLK.LTDCClockSelection = RCC_LTDCCLKSOURCE_ETHPLL;
  PeriphClkInit.LTDCCLK.LTDCDIVSelection = RCC_LTDCCLKDiv_50;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }

  /* The panel pins and the LTDC clock are configured in HAL_LTDC_MspInit() */
  hltdc.Instance = LTDC;
  hltdc.Init.HSPolarity = LTDC_HSPOLARITY_AH;
  hltdc.Init.VSPolarity = LTDC_VSPOLARITY_AL;
  hltdc.Init.DEPolarity = LTDC_DEPOLARITY_AH;
  hltdc.Init.PCPolarity = LTDC_PCPOLARITY_IIPC;

  hltdc.Init.HorizontalSync = HSW - 1;
  hltdc.Init.VerticalSync = VSW - 1;
  hltdc.Init.AccumulatedHBP = HBP + HSW - 1;
  hltdc.Init.AccumulatedVBP = VBP + VSW - 1;
  hltdc.Init.AccumulatedActiveW = LCD_Width + HSW + HBP - 1;
  hltdc.Init.AccumulatedActiveH = LCD_Height + VSW + VBP - 1;
  hltdc.Init.TotalWidth = LCD_Width + HSW + HBP + HFP - 1;
  hltdc.Init.TotalHeigh = LCD_Height + VSW + VBP + VFP - 1;

  /* Background color: red */
  hltdc.Init.Backcolor.Red = 0xFF;
  hltdc.Init.Backcolor.Green = 0x00;
  hltdc.Init.Backcolor.Blue = 0x00;

  if (HAL_LTDC_Init(&hltdc) != HAL_OK)
  {
    Error_Handler();
  }

  /* Layer 1 window at the origin of the active area. The window coordinates are
     relative to the active area, as the EVT configures them (LTDC_LayerInit()
     in ch32v4x7_ltdc.c). */
  layerCfg.WindowX0 = 0;
  layerCfg.WindowX1 = layer1_w;
  layerCfg.WindowY0 = 0;
  layerCfg.WindowY1 = layer1_h;
  layerCfg.PixelFormat = LTDC_PIXEL_FORMAT_RGB565;
  layerCfg.FBStartAdress = (uint32_t)layer1;
  layerCfg.ImageWidth = layer1_w;
  layerCfg.ImageHeight = layer1_h;

  if (HAL_LTDC_ConfigLayer(&hltdc, &layerCfg, LTDC_LAYER_1) != HAL_OK)
  {
    Error_Handler();
  }
}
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
