/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    main.c
  * @brief   JPEG capture and UART transmission using CH32V407 HAL.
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

/* Private variables ---------------------------------------------------------*/
static volatile uint32_t CompletedBlocks;
static volatile uint32_t CaptureError;
static volatile uint32_t FrameReady;
static volatile uint32_t FrameBytes;

/* Both DMA addresses remain inside allocated storage at the capacity boundary.
   The two guard blocks are never included in the accepted JPEG payload. */
static uint8_t JpegFrame[JPEG_CAPACITY_BYTES + 2U * JPEG_BLOCK_BYTES]
  __attribute__((aligned(4)));

/* Private function prototypes -----------------------------------------------*/
static void App_PrintClockInfo(void);
static void Capture_Start(void);
static void Capture_Fail(void);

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
/** @brief Stop an invalid capture and request recovery in the main loop. */
static void Capture_Fail(void)
{
  CaptureError = 1U;
  (void)HAL_DVP_Stop(&hdvp);
}
/** @brief Discard an invalid frame after a HAL capture error. */
void HAL_DVP_ErrorCallback(DVP_HandleTypeDef *handle)
{
  if (handle == &hdvp)
  {
    Capture_Fail(); /* HAL overflow: discard the frame. */
  }
}
/**
  * @brief  Advance the inactive DMA address to the next free frame block.
  * @note   No image copy, serial output or wait is performed in the interrupt.
  */
void HAL_DVP_LineEventCallback(DVP_HandleTypeDef *handle)
{
  uint32_t completed;
  uint32_t next;

  if ((handle != &hdvp) || (CaptureError != 0U))
  {
    return;
  }
  if (CompletedBlocks >= JPEG_CAPACITY_BYTES / JPEG_BLOCK_BYTES)
  {
    Capture_Fail();
    return;
  }
  /* A completed snapshot is already stopped before the last callbacks.
     Count its final block without consulting the reset buffer selector. */
  if (HAL_DVP_GetState(handle) == HAL_DVP_STATE_READY)
  {
    CompletedBlocks++;
    return;
  }
  completed = (CompletedBlocks & 1U) ? DVP_DMA_BUFFER1 : DVP_DMA_BUFFER0;
  next = (CompletedBlocks + 2U) * JPEG_BLOCK_BYTES;
  if (HAL_DVP_ChangeMemory(handle, (uint32_t)&JpegFrame[next], completed) != HAL_OK)
  {
    Capture_Fail();
    return;
  }
  if (__HAL_DVP_GET_CURRENT_BUFFER(handle) == completed)
  {
    Capture_Fail(); /* The next switch occurred before this callback finished. */
    return;
  }
  CompletedBlocks++;
}

/**
  * @brief  Publish the completed capture, including space for its partial block.
  * @note   FRM_DONE, not VSYNC-end, indicates that the last data reached RAM.
  *         FrameBytes is a scan limit. The JPEG EOI determines the sent length.
  *         The HAL discards JPEG completion events preceding frame start.
  */
void HAL_DVP_FrameEventCallback(DVP_HandleTypeDef *handle)
{
  if ((handle != &hdvp) || (CaptureError != 0U))
  {
    return;
  }
  if (HAL_DVP_Stop(handle) != HAL_OK)
  {
    Capture_Fail();
    return;
  }
  FrameBytes = (CompletedBlocks + 1U) * JPEG_BLOCK_BYTES;
  if (FrameBytes > JPEG_CAPACITY_BYTES)
  {
    FrameBytes = JPEG_CAPACITY_BYTES;
  }
  FrameReady = 1U;
}

/**
  * @brief  Find a complete baseline JPEG inside the captured byte range.
  * @note   Skip length-delimited header segments, so marker-like bytes in APP,
  *         COM or tables cannot be mistaken for EOI. In the entropy stream,
  *         account for FF00 byte stuffing and restart markers. This checks
  *         framing and dimensions; it does not decode the compressed pixels.
  * @param  Data Pointer to the received bytes.
  * @param  Count Maximum number of bytes that may be inspected.
  * @param  Offset Receives the position of SOI.
  * @param  Length Receives the exact SOI-through-EOI byte count.
  * @retval 1 for a complete supported JPEG; otherwise 0.
  */
static uint32_t JPEG_GetFrame(const uint8_t *Data, uint32_t Count,
                              uint32_t *Offset, uint32_t *Length)
{
  uint32_t pos = 0U;
  uint32_t start;
  uint32_t segment;
  uint32_t marker;
  uint32_t have_sof = 0U;
  uint32_t in_scan = 0U;

  while ((pos + 1U < Count) && !((Data[pos] == 0xFFU) && (Data[pos + 1U] == 0xD8U)))
  {
    pos++;
  }
  if (pos + 1U >= Count)
  {
    return 0U;
  }
  start = pos;
  pos += 2U;
  while (pos < Count)
  {
    if (Data[pos++] != 0xFFU)
    {
      if (in_scan != 0U)
      {
        continue;
      }
      return 0U;
    }
    while ((pos < Count) && (Data[pos] == 0xFFU))
    {
      pos++;
    }
    if (pos >= Count)
    {
      return 0U;
    }
    marker = Data[pos++];
    if (in_scan != 0U)
    {
      if ((marker == 0x00U) || ((marker >= 0xD0U) && (marker <= 0xD7U)))
      {
        continue;
      }
      if (marker == 0xD9U)
      {
        *Offset = start;
        *Length = pos - start;
        return 1U;
      }
      /* These sensors output a single baseline scan. Reject a new SOI or
         an unexpected marker instead of joining different camera frames. */
      return 0U;
    }
    if ((marker == 0x00U) || (marker == 0xD8U) || (marker == 0xD9U) ||
        (marker == 0x01U) || ((marker >= 0xD0U) && (marker <= 0xD7U)) ||
        (Count - pos < 2U))
    {
      return 0U;
    }
    segment = ((uint32_t)Data[pos] << 8U) | Data[pos + 1U];
    if ((segment < 2U) || (segment > Count - pos))
    {
      return 0U;
    }
    if (marker == 0xC0U)
    {
      if ((segment < 8U) || (Data[pos + 2U] != 8U) ||
          ((((uint32_t)Data[pos + 3U] << 8U) | Data[pos + 4U]) != CAMERA_JPEG_HEIGHT) ||
          ((((uint32_t)Data[pos + 5U] << 8U) | Data[pos + 6U]) != CAMERA_JPEG_WIDTH) ||
          (segment != 8U + 3U * Data[pos + 7U]))
      {
        return 0U;
      }
      have_sof = 1U;
    }
    if (marker == 0xDAU)
    {
      if ((have_sof == 0U) || (segment < 6U) ||
          (segment != 6U + 2U * Data[pos + 2U]))
      {
        return 0U;
      }
      in_scan = 1U;
    }
    pos += segment;
  }
  return 0U;
}

/** @brief Reset the frame context and start HAL double-buffer DMA. */
static void Capture_Start(void)
{
  /* DMA is stopped here. Clear old markers so unwritten tail bytes cannot
     make a truncated frame appear complete on the next acquisition. */
  memset(JpegFrame, 0, sizeof(JpegFrame));
  CompletedBlocks = 0U;
  FrameReady = 0U;
  FrameBytes = 0U;
  CaptureError = 0U;
  /* Receive continuously; the frame callback stops each complete image. */
  if (HAL_DVP_Start_DMA(&hdvp, DVP_MODE_CONTINUOUS, (uint32_t)&JpegFrame[0],
                        (uint32_t)&JpegFrame[JPEG_BLOCK_BYTES]) != HAL_OK)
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

  /* Initialize USART2 for camera status and JPEG transmission. */
  MX_USART2_UART_Init();

  /* Display the clock frequencies and device identification. */
  App_PrintClockInfo();

  /* Initialize the selected camera through the BSP component driver. */
  Camera_Init();

  /* Configure the DVP format, synchronization signals and capture dimensions. */
  MX_DVP_Init();

  /* Prepare both DMA buffers and enable DVP reception. */
  Capture_Start();

  /* Infinite loop */
  while (1)
  {
    if (FrameReady != 0U)
    {
      uint32_t offset;
      uint32_t length;

      /* Send only a complete JPEG, including its final FF D9 marker. */
      if (JPEG_GetFrame(JpegFrame, FrameBytes, &offset, &length) != 0U)
      {
        UART_SendFrame(&JpegFrame[offset], length);
      }
      else
      {
        Capture_Fail(); /* Missing/invalid JPEG framing or wrong dimensions. */
      }

      /* Reset both receive addresses before acquiring the next image. */
      Capture_Start();
    }
    else if (CaptureError != 0U)
    {
      /* Discard an invalid frame and restart reception. */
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

/* USER CODE END 4 */
