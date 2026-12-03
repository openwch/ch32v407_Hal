/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    main.c
  * @brief   DVP capture and camera/display application using CH32V407 HAL.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2017 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "usart.h"
#include <stdio.h>
#include "dvp.h"
#include "camera.h"
#include <string.h>
#include "lcd.h"
#include "dma.h"

/* Private typedef -----------------------------------------------------------*/
/**
  * @brief Application capture errors, separate from HAL_DVP_ERROR_xxx flags.
  * @note  Keep the original values for existing diagnostic output.
  */
typedef enum
{
  CAPTURE_ERROR_NONE           = 0U, /*!< No capture error. */
  CAPTURE_ERROR_DVP            = 1U, /*!< DVP HAL reported a capture error. */
  CAPTURE_ERROR_LINE_COUNT     = 4U, /*!< More lines received than the configured frame height. */
  CAPTURE_ERROR_LCD_DMA        = 5U, /*!< LCD DMA is still busy or a transfer failed. */
  CAPTURE_ERROR_FRAME_SIZE     = 6U, /*!< Completed frame has an unexpected line count. */
  CAPTURE_ERROR_BUFFER_OVERRUN = 7U  /*!< DVP selected the completed buffer again before copying finished. */
} CaptureErrorTypeDef;

/* Private variables ---------------------------------------------------------*/
volatile uint32_t frame_cnt;
volatile uint32_t href_cnt;
volatile uint32_t capture_error_count;
volatile CaptureErrorTypeDef capture_error = CAPTURE_ERROR_NONE;
volatile uint32_t capture_complete_count;
/* Private function prototypes -----------------------------------------------*/
static void App_PrintClockInfo(void);
static void Capture_Start(void);
static void Display_Init(void);
static int LCD_TransmitLine(const uint16_t *Data, uint32_t Count);
static void LCD_ResetTransfer(void);
static void Capture_Fail(CaptureErrorTypeDef Error);
static void Capture_ReportError(void);
void Error_Handler(void);

/* Exported functions --------------------------------------------------------*/

/** @brief Handle a HAL parameter assertion failure. */
void assert_failed(uint8_t *file, uint32_t line)
{
  (void)file;
  (void)line;
  Error_Handler();
}
/** @brief Stop execution after a fatal configuration failure. */
void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}
/**
  * @brief  Stop capture and record the first error for this frame.
  * @param  Error Application capture error; must not be CAPTURE_ERROR_NONE.
  * @retval None
  */
static void Capture_Fail(CaptureErrorTypeDef Error)
{
  if (capture_error == CAPTURE_ERROR_NONE)
  {
    capture_error = Error;
    capture_error_count++;
  }
  (void)HAL_DVP_Stop(&hdvp);
}
/** @brief Discard an invalid frame after a HAL capture error. */
void HAL_DVP_ErrorCallback(DVP_HandleTypeDef *handle)
{
  if (handle == &hdvp)
  {
    Capture_Fail(CAPTURE_ERROR_DVP);
  }
}
/** @brief Count vertical synchronization events. */
void HAL_DVP_VsyncEventCallback(DVP_HandleTypeDef *handle)
{
  if (handle == &hdvp)
  {
    frame_cnt++;
  }
}
static uint16_t DmaLines[2][CAMERA_WIDTH] __attribute__((aligned(4)));
static uint16_t LcdLines[2][CAMERA_WIDTH] __attribute__((aligned(4)));

/** @brief Hand a stable copy of each completed RGB565 line to LCD DMA. */
void HAL_DVP_LineEventCallback(DVP_HandleTypeDef *handle)
{
  uint32_t index;
  uint32_t completed;
  if ((handle != &hdvp) || (capture_error != CAPTURE_ERROR_NONE))
  {
    return;
  }
  if (href_cnt >= CAMERA_HEIGHT)
  {
    Capture_Fail(CAPTURE_ERROR_LINE_COUNT);
    return;
  }
  index = href_cnt & 1U;
  /* LCD DMA uses the preceding staging line, never the DVP destination. */
  completed = index ? DVP_DMA_BUFFER1 : DVP_DMA_BUFFER0;
  if (__HAL_DVP_GET_CURRENT_BUFFER(handle) == completed)
  {
    Capture_Fail(CAPTURE_ERROR_BUFFER_OVERRUN);
    return;
  }
  memcpy(LcdLines[index], DmaLines[index], sizeof(DmaLines[index]));
  if (__HAL_DVP_GET_CURRENT_BUFFER(handle) == completed)
  {
    Capture_Fail(CAPTURE_ERROR_BUFFER_OVERRUN);
    return;
  }
  if (LCD_TransmitLine(LcdLines[index], CAMERA_WIDTH) != 0)
  {
    Capture_Fail(CAPTURE_ERROR_LCD_DMA);
    return;
  }
  href_cnt++;
}
/** @brief Validate the received frame height and prepare the next frame. */
void HAL_DVP_FrameEventCallback(DVP_HandleTypeDef *handle)
{
  if ((handle != &hdvp) || (capture_error != CAPTURE_ERROR_NONE))
  {
    return;
  }
  if (href_cnt != CAMERA_HEIGHT)
  {
    Capture_Fail(CAPTURE_ERROR_FRAME_SIZE);
    return;
  }
  capture_complete_count++;
  href_cnt = 0U;
}
/**
  * @brief  Report capture failures from the main loop, at most once per second.
  * @note   DVP is stopped here. Never print from the line interrupt callback.
  * @retval None
  */
static void Capture_ReportError(void)
{
  static uint32_t last_report_tick;
  static uint32_t reported;
  uint32_t now = HAL_GetTick();

  if ((reported == 0U) || ((now - last_report_tick) >= 1000U))
  {
    reported = 1U;
    last_report_tick = now;
    printf("DVP capture error=%lu; errors=%lu\r\n",
           (unsigned long)capture_error, (unsigned long)capture_error_count);
  }
}
/** @brief Reset the frame context and start HAL double-buffer DMA. */
static void Capture_Start(void)
{
  href_cnt = 0U;
  capture_error = CAPTURE_ERROR_NONE;
  if (HAL_DVP_Start_DMA(&hdvp, DVP_MODE_CONTINUOUS, (uint32_t)DmaLines[0], (uint32_t)DmaLines[1]) !=
      HAL_OK)
  {
    Error_Handler();
  }
}
/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
  /* USER CODE END 1 */

  /* Initialize the HAL library and configure the millisecond time base. */
  if (HAL_Init() != HAL_OK)
  {
    Error_Handler();
  }

  /* Configure the system clock for the peripherals used by this example. */
  SystemClock_Config();

  /* Initialize USART2 for the diagnostic console. */
  MX_USART2_UART_Init();

  /* Display the clock frequencies and device identification. */
  App_PrintClockInfo();

  /* Initialize the LCD BSP and select the camera display orientation. */
  Display_Init();

  /* Initialize the selected camera through the BSP component driver. */
  Camera_Init();

  /* Initialize DMA2 channel 5 for halfword transfers to the LCD data port. */
  MX_DMA_Init();

  /* Reset the LCD window after stopping any previous line transfer. */
  LCD_ResetTransfer();

  /* Configure the DVP format, synchronization signals and capture dimensions. */
  MX_DVP_Init();

  /* Prepare both DMA buffers and enable DVP reception. */
  Capture_Start();

  /* Infinite loop */
  while (1)
  {
    if (capture_error != CAPTURE_ERROR_NONE)
    {
      /* Report the capture error while reception is stopped. */
      Capture_ReportError();

      /* Reset the LCD window after stopping any previous line transfer. */
      LCD_ResetTransfer();

      /* Prepare both DMA buffers and enable DVP reception. */
      Capture_Start();
    }
  }
}

/* USER CODE BEGIN 4 */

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

static void App_PrintClockInfo(void)
{
  printf("SystemClk:%lu\r\n", (unsigned long)HAL_RCC_GetSysClockFreq());
  printf("SystemCoreClk:%lu\r\n", (unsigned long)SystemCoreClock);
  printf("ChipID:%08lx\r\n", (unsigned long)((HAL_GetDEVID() << 16U) | HAL_GetREVID()));
}

/**
  * @brief  Initialize the existing LCD BSP and select the camera orientation.
  * @retval None
  */
static void Display_Init(void)
{
  uint8_t status = LCD_Init();

  if (status != 0U)
  {
    printf("LCD initialization failed: status=%u, ID=0x%04x\r\n",
           (unsigned)status, (unsigned)LCD_GetID());
    Error_Handler();
  }

  char text[64];
  LCD_SetDirection(LCD_DIR_LANDSCAPE);
  (void)snprintf(text, sizeof(text), "height: %u width: %u id: %#x",
                 (unsigned)lcddev.height, (unsigned)lcddev.width, (unsigned)lcddev.id);
  LCD_ShowString(0U, 108U, text, BLACK, WHITE, 2U, LCD_TEXT_OVERLAY);

  if ((LCD_GetWidth() != CAMERA_WIDTH) || (LCD_GetHeight() != CAMERA_HEIGHT))
  {
    printf("LCD size mismatch: %u x %u, expected %u x %u\r\n",
           (unsigned)LCD_GetWidth(), (unsigned)LCD_GetHeight(),
           (unsigned)CAMERA_WIDTH, (unsigned)CAMERA_HEIGHT);
    Error_Handler();
  }

  /* Enable the active-high PB1 backlight after the panel is ready.
     The LCD BSP leaves the backlight off during initialization. */
  LCD_Backlight(1U);
  printf("LCD ready: ID=0x%04x BWTR=0x%08lx\r\n", (unsigned)LCD_GetID(),
         (unsigned long)LCD_GetHandle()->Extended->BWTR[LCD_GetHandle()->Init.NSBank]);
}

/**
  * @brief  Submit a stable RGB565 line after the previous HAL DMA transfer ends.
  * @note   Called from DVP IRQ. Never wait for an unfinished DMA transfer here.
  * @retval Zero on success; -1 if the previous transfer is busy or failed.
  */
static int LCD_TransmitLine(const uint16_t *Data, uint32_t Count)
{
  if (HAL_DMA_GetState(&hdma_lcd) == HAL_DMA_STATE_BUSY)
  {
    /* Reject transfer errors even if completion is also pending.
       The main loop aborts DMA before resetting the LCD window. */
    if (__HAL_DMA_GET_FLAG(&hdma_lcd, __HAL_DMA_GET_TE_FLAG_INDEX(&hdma_lcd)) != RESET)
    {
      return -1;
    }
    if (__HAL_DMA_GET_FLAG(&hdma_lcd, __HAL_DMA_GET_TC_FLAG_INDEX(&hdma_lcd)) == RESET)
    {
      return -1;
    }
    if (HAL_DMA_PollForTransfer(&hdma_lcd, HAL_DMA_FULL_TRANSFER, 0U) != HAL_OK)
    {
      return -1;
    }
  }
  /* A17 selects data. Both DMA source and destination accesses are halfwords. */
  return (HAL_DMA_Start(&hdma_lcd, (uint32_t)Data, 0x60040000U, Count) == HAL_OK) ? 0 : -1;
}

/**
  * @brief  Stop LCD DMA before resetting the BSP window for a fresh frame.
  * @retval None
  */
static void LCD_ResetTransfer(void)
{
  if ((HAL_DMA_GetState(&hdma_lcd) == HAL_DMA_STATE_BUSY) &&
      (HAL_DMA_Abort(&hdma_lcd) != HAL_OK))
  {
    Error_Handler();
  }
  LCD_SetWindow(0U, 0U, CAMERA_WIDTH - 1U, CAMERA_HEIGHT - 1U);
}

/* USER CODE END 4 */
