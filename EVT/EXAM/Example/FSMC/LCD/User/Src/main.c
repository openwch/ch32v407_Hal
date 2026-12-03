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
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "lcd.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* LCD demo parameters */
#define LCD_DEMO_ROUND_MAX      (1000U)     /* maximum number of demo rounds */
#define LCD_DEMO_ROUND_DELAY    (1000U)     /* delay between two rounds, in ms */

/* System clock: HSE(25MHz) -> main PLL x8 -> system PLL = 200MHz.
 * The complete clock tree (main PLL + system PLL + FLASH access divider) is
 * configured through the HAL RCC driver, no direct RCC/FLASH register access
 * is needed:
 *   HAL_RCC_OscConfig  : HSE on, main PLL on (RCC_PLLMUL_8), system PLL on
 *                        (source = main PLL, SYSPLLDIV = no division)
 *   HAL_RCC_ClockConfig: SYSCLK = SYSPLLCLK, HCLK = SYSCLK, PCLK1 = PCLK2 = HCLK,
 *                        FLatency = 1 -> FLASH access clock = HCLK/2 = 100MHz */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
/* background colors cycled by the demo */
static const uint16_t g_demoColors[] = {WHITE, BLACK, RED, GREEN, BLUE, YELLOW, CYAN, GRAY};

static uint32_t g_demoRound = 0U;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
static void LCD_Demo_ShowInfo(void);
static void LCD_Demo_ColorBar(void);
static void LCD_Demo_DrawRound(uint32_t round);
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

/**
  * @brief  Show the LCD device information on the panel
  * @retval None
  */
static void LCD_Demo_ShowInfo(void)
{
  LCD_ShowString(10, 10, "CH32V407 LCD TEST", RED, WHITE, 2, LCD_TEXT_OVERLAY);
  LCD_ShowString(10, 40, "FSMC Bank1 NE1 + HAL_SRAM", BLUE, WHITE, 1, LCD_TEXT_OVERLAY);

  LCD_ShowString(10, 54, "ID:", BLACK, WHITE, 1, LCD_TEXT_OVERLAY);
  LCD_ShowHexNum(36, 54, lcddev.id, 4, GREEN, WHITE, 1, LCD_TEXT_OVERLAY);

  LCD_ShowString(76, 54, "RES:", BLACK, WHITE, 1, LCD_TEXT_OVERLAY);
  LCD_ShowNum(106, 54, lcddev.width, 0, GREEN, WHITE, 1, LCD_TEXT_OVERLAY);
  LCD_ShowString(136, 54, "x", BLACK, WHITE, 1, LCD_TEXT_OVERLAY);
  LCD_ShowNum(146, 54, lcddev.height, 0, GREEN, WHITE, 1, LCD_TEXT_OVERLAY);

  LCD_ShowString(10, 70, "0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ", BLACK, WHITE, 1, LCD_TEXT_OVERLAY);
  LCD_ShowString(10, 82, "abcdefghijklmnopqrstuvwxyz", BLACK, WHITE, 1, LCD_TEXT_OVERLAY);
}

/**
  * @brief  Draw the color bars used as a first check of the panel wiring
  * @retval None
  */
static void LCD_Demo_ColorBar(void)
{
  uint16_t barWidth;
  uint16_t barTop;
  uint16_t i;

  barWidth = (uint16_t)(lcddev.width / 8U);
  barTop   = (uint16_t)(lcddev.height - 80U);

  for (i = 0U; i < 8U; i++)
  {
    LCD_FillRect((uint16_t)(i * barWidth), barTop, barWidth, 60U, g_demoColors[i]);
  }
}

/**
  * @brief  Draw one demo round: clear the screen, show the texts and draw the
  *         frame / line / moving bar
  * @param  round: current round number
  * @retval None
  */
static void LCD_Demo_DrawRound(uint32_t round)
{
  uint16_t bg;
  uint16_t fg;
  uint16_t moveX;

  bg = g_demoColors[round % (sizeof(g_demoColors) / sizeof(g_demoColors[0]))];
  fg = (bg == WHITE) ? BLACK : WHITE;

  LCD_Clear(bg);
  LCD_DrawRectangle(0U, 0U, (uint16_t)(lcddev.width - 1U), (uint16_t)(lcddev.height - 1U), fg);
  LCD_DrawLine(0U, (uint16_t)(lcddev.height - 100U),
               (uint16_t)(lcddev.width - 1U), (uint16_t)(lcddev.height - 140U), fg);

  LCD_ShowString(10, 10, "CH32V407 LCD TEST", fg, bg, 2, LCD_TEXT_OVERLAY);
  LCD_ShowString(10, 34, "FSMC Bank1 NE1 + HAL_SRAM", fg, bg, 1, LCD_TEXT_OVERLAY);

  LCD_ShowString(10, 46, "ID:", fg, bg, 1, LCD_TEXT_OVERLAY);
  LCD_ShowHexNum(36, 46, lcddev.id, 4, fg, bg, 1, LCD_TEXT_OVERLAY);

  LCD_ShowString(76, 46, "Round:", fg, bg, 1, LCD_TEXT_OVERLAY);
  LCD_ShowNum(118, 46, round, 0, fg, bg, 1, LCD_TEXT_OVERLAY);

  LCD_ShowString(10, (uint16_t)(lcddev.height - 20U), "HAL LCD DEMO", fg, bg, 1, LCD_TEXT_OVERLAY);

  moveX = (uint16_t)((round * 17U) % lcddev.width);
  LCD_FillRect(moveX, 70U, 40U, 12U, fg);
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
  uint8_t lcdStatus;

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
  printf("\r\nSystemClk:%d\r\n", (int)HAL_RCC_GetHCLKFreq());
  printf("LCD FSMC TEST (HAL)\r\n");

  /* LCD initialization: FSMC/HAL_SRAM setup, panel reset, controller ID read
   * back and panel register initialization */
  lcdStatus = LCD_Init();
  if (lcdStatus == 0U)
  {
    printf("LCD init ok\r\n");
  }
  else if (lcdStatus == 2U)
  {
    printf("LCD init: unknown ID 0x%04x, ILI9341 sequence applied\r\n", (unsigned int)LCD_GetID());
  }
  else
  {
    printf("LCD init fail (FSMC)\r\n");
  }

  printf("LCD ID:0x%04x, resolution:%dx%d\r\n", (unsigned int)LCD_GetID(),
         (int)LCD_GetWidth(), (int)LCD_GetHeight());

  LCD_Backlight(1U);

  /* first frame: device information and color bars */
  LCD_Clear(WHITE);
  LCD_Demo_ShowInfo();
  LCD_Demo_ColorBar();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    LCD_Demo_DrawRound(g_demoRound);
    printf("LCD demo round:%d (id:0x%04x, %dx%d)\r\n", (int)g_demoRound,
           (unsigned int)LCD_GetID(), (int)LCD_GetWidth(), (int)LCD_GetHeight());

    g_demoRound++;

    /* stop when the round limit is reached */
    if (g_demoRound >= LCD_DEMO_ROUND_MAX)
    {
      break;
    }

    HAL_Delay(LCD_DEMO_ROUND_DELAY);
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
