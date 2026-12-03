/**
  ******************************************************************************
  * @file    lcd.c
  * @brief   CH32V407 LCD driver (BSP layer, based on HAL_SRAM / HAL_GPIO).
  *          - HAL_SRAM_MspInit : FSMC clock and LCD bus GPIO configuration
  *          - LCD_Init         : FSMC Bank1 setup through HAL_SRAM, hard reset,
  *                               controller ID read back, ILI9341 register setup
  *          - LCD_SetWindow / LCD_Clear / LCD_FillRect / LCD_DrawPoint /
  *            LCD_DrawLine / LCD_ShowString / ... : drawing and text functions
  *
  *          LCD bus: 8080 16-bit parallel, driven by FSMC Bank1 NOR/SRAM sub
  *          bank 1 (NE1), address line A17 selects command (A17 = 0) or data
  *          (A17 = 1).
  ******************************************************************************
  */

#include "lcd.h"
#include "font.h"
#include <stddef.h>

/* ----------------------------------------------------------------------------
 * FSMC address mapping
 *   LCD_BASE = 0x6003FFFE -> A17 = 0 (command register)
 *   LCD_BASE + 2          -> A17 = 1 (data register)
 * The 16-bit access splits into REG (offset 0) and RAM (offset 2), the plain
 * FSMC bank1 base address 0x60000000 is the origin of the NOR/SRAM sub bank 1.
 * ---------------------------------------------------------------------------- */
#define LCD_BASE_ADDR       ((uint32_t)(0x60000000UL | 0x0003FFFEUL))

typedef struct
{
  __IO uint16_t REG;    /*!< LCD command register (RS = 0) */
  __IO uint16_t RAM;    /*!< LCD data register    (RS = 1) */
} LCD_TypeDef;

#define LCD                 ((LCD_TypeDef *)LCD_BASE_ADDR)

#define LCD_WR_REG(reg)     (LCD->REG = (uint16_t)(reg))
#define LCD_WR_DATA(data)   (LCD->RAM = (uint16_t)(data))
#define LCD_RD_DATA()       (LCD->RAM)

/* ----------------------------------------------------------------------------
 * Panel control lines (not part of the FSMC bus)
 *   LCDRST# -> PA15  (push-pull output)
 *   BL      -> PB1   (push-pull output, active high)
 * ---------------------------------------------------------------------------- */
#define LCD_RST_PORT        GPIOA
#define LCD_RST_PIN         GPIO_PIN_15
#define LCD_BL_PORT         GPIOB
#define LCD_BL_PIN          GPIO_PIN_1

/* ----------------------------------------------------------------------------
 * FSMC Bank1 NOR/SRAM sub bank 1 pins (default mapping, FSMC_RM = 0)
 *   FSMC_NOE      -> PD4    LCD RD
 *   FSMC_NWE      -> PD5    LCD WR
 *   FSMC_NE1      -> PD7    LCD CS
 *   FSMC_A17      -> PD12   LCD RS (register/data select)
 *   FSMC_D0..D3   -> PD14 / PD15 / PD0 / PD1
 *   FSMC_D4..D8   -> PE7 / PE8 / PE9 / PE10 / PE11
 *   FSMC_D9..D12  -> PB11 / PB12 / PB13 / PB14
 *   FSMC_D13..D15 -> PD8 / PD9 / PD10
 * ---------------------------------------------------------------------------- */
#define LCD_FSMC_PIN_D      (GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_4 | GPIO_PIN_5 | \
                             GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | \
                             GPIO_PIN_12 | GPIO_PIN_14 | GPIO_PIN_15)
#define LCD_FSMC_PIN_E      (GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11)
#define LCD_FSMC_PIN_B      (GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14)

/* ----------------------------------------------------------------------------
 * FSMC timing register values (HCLK = 200MHz).
 *   Read timing is retained for the LCD identification transactions.
 *   The effective write timing follows the WCH DVP_TFTLCD board example:
 *   ADDSET = 0, DATAST = 3, BUSTURN = 0, access mode A, no address/data mux.
 *   Use the valid minimum ADDHLD value (1), since CH32V407RM 26.3.8 reserves
 *   encoding 0 used by the original example.
 *   CH32V407RM specifies DATAST + 1 HCLK cycles for the write data phase.
 *   Using the read DATAST value (30) for writes greatly extends every pixel
 *   transfer and can leave the LCD DMA busy when the next camera line arrives.
 *   These board-specific values must be rechecked for a different LCD module.
 * ---------------------------------------------------------------------------- */
#define LCD_READ_ADDRESS_SETUP_TIME     (2U)
#define LCD_READ_ADDRESS_HOLD_TIME      (2U)
#define LCD_READ_DATA_SETUP_TIME        (30U)
#define LCD_READ_BUS_TURNAROUND_TIME    (0U)
#define LCD_READ_CLK_DIVISION           (2U)
#define LCD_READ_DATA_LATENCY           (2U)

#define LCD_WRITE_ADDRESS_SETUP_TIME    (0U)
#define LCD_WRITE_ADDRESS_HOLD_TIME     (1U)
#define LCD_WRITE_DATA_SETUP_TIME       (3U)
#define LCD_WRITE_BUS_TURNAROUND_TIME   (0U)

/* Panel geometry: the supported controllers (ILI9341 / ST7789) are both
 * 240 x 320; for a 240 x 240 ST7789 module set LCD_PANEL_HEIGHT to 240U and
 * put the visible area offset (typically 0 or 80) into LCD_PANEL_Y_OFFSET. */
#define LCD_PANEL_WIDTH                 (240U)
#define LCD_PANEL_HEIGHT                (320U)
#define LCD_PANEL_X_OFFSET              (0U)
#define LCD_PANEL_Y_OFFSET              (0U)

/* Device information, valid after LCD_Init */
LCD_DevTypeDef lcddev = {0};

/* FSMC (SRAM) handle and the two timing sets:
 * HAL_SRAM_Init(hsram, Timing, ExtTiming) with extended mode enabled uses
 * Timing for the read access (BTR) and ExtTiming for the write access (BWTR). */
static SRAM_HandleTypeDef       g_hsram;
static FMC_NORSRAM_TimingTypeDef g_readTiming;
static FMC_NORSRAM_TimingTypeDef g_writeTiming;

/* ----------------------------------------------------------------------------
 * Private function prototypes
 * ---------------------------------------------------------------------------- */
static void     LCD_GPIO_Init(void);
static void     LCD_HardwareReset(void);
static uint8_t  LCD_ByteMatch(uint16_t value, uint8_t expected);
static uint16_t LCD_ReadID(void);
static void     LCD_Init_ILI9341(void);
static void     LCD_Init_ST7789(void);

/**
  * @brief  LCD bus and control GPIO configuration
  * @note   Called back by HAL_SRAM_Init
  * @param  hsram: SRAM handle
  * @retval None
  */
void HAL_SRAM_MspInit(SRAM_HandleTypeDef *hsram)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  (void)hsram;

  /* 1. FSMC peripheral clock (HB bus) and the clocks of the LCD bus ports */
  __HAL_RCC_FSMC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* 2. FSMC data/control lines: alternate function push-pull, high speed */
  GPIO_InitStruct.Mode  = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull  = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

  GPIO_InitStruct.Pin = LCD_FSMC_PIN_D;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = LCD_FSMC_PIN_E;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = LCD_FSMC_PIN_B;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

/**
  * @brief  Panel reset and backlight GPIO configuration
  * @retval None
  */
static void LCD_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* default levels: reset released, backlight off until the panel is ready */
  HAL_GPIO_WritePin(LCD_RST_PORT, LCD_RST_PIN, GPIO_PIN_SET);
  HAL_GPIO_WritePin(LCD_BL_PORT, LCD_BL_PIN, GPIO_PIN_RESET);

  GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull  = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

  GPIO_InitStruct.Pin = LCD_RST_PIN;
  HAL_GPIO_Init(LCD_RST_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = LCD_BL_PIN;
  HAL_GPIO_Init(LCD_BL_PORT, &GPIO_InitStruct);
}

/**
  * @brief  Setup FSMC Bank1 NOR/SRAM sub bank 1 through HAL_SRAM for the LCD
  * @retval 0 = success, 1 = HAL_SRAM init failed
  */
static uint8_t LCD_FSMC_Init(void)
{
  /* 1. Control configuration: asynchronous SRAM like access, 16-bit data bus,
   *    write enabled, extended mode on (separate read and write timings) */
  g_hsram.Instance  = FSMC_Bank1;
  g_hsram.Extended  = FSMC_Bank1E;

  g_hsram.Init.NSBank             = FSMC_NORSRAM_BANK1;
  g_hsram.Init.DataAddressMux     = FSMC_DATA_ADDRESS_MUX_DISABLE;
  g_hsram.Init.MemoryType         = FSMC_MEMORY_TYPE_SRAM;
  g_hsram.Init.MemoryDataWidth    = FSMC_NORSRAM_MEM_BUS_WIDTH_16;
  g_hsram.Init.BurstAccessMode    = FSMC_BURST_ACCESS_MODE_DISABLE;
  g_hsram.Init.WaitSignalPolarity = FSMC_WAIT_SIGNAL_POLARITY_LOW;
  g_hsram.Init.WrapMode           = FSMC_WRAP_MODE_DISABLE;
  g_hsram.Init.WaitSignalActive   = FSMC_WAIT_TIMING_BEFORE_WS;
  g_hsram.Init.WriteOperation     = FSMC_WRITE_OPERATION_ENABLE;
  g_hsram.Init.WaitSignal         = FSMC_WAIT_SIGNAL_DISABLE;
  g_hsram.Init.ExtendedMode       = FSMC_EXTENDED_MODE_ENABLE;
  g_hsram.Init.AsynchronousWait   = FSMC_ASYNCHRONOUS_WAIT_DISABLE;
  g_hsram.Init.WriteBurst         = FSMC_WRITE_BURST_DISABLE;
  g_hsram.Init.ContinuousClock    = FSMC_CONTINUOUS_CLOCK_SYNC_ONLY;

  /* 2. Read timing (BTR), generated by the LCD read access */
  g_readTiming.AddressSetupTime      = LCD_READ_ADDRESS_SETUP_TIME;
  g_readTiming.AddressHoldTime       = LCD_READ_ADDRESS_HOLD_TIME;
  g_readTiming.DataSetupTime         = LCD_READ_DATA_SETUP_TIME;
  g_readTiming.BusTurnAroundDuration = LCD_READ_BUS_TURNAROUND_TIME;
  g_readTiming.CLKDivision           = LCD_READ_CLK_DIVISION;
  g_readTiming.DataLatency           = LCD_READ_DATA_LATENCY;
  g_readTiming.AccessMode            = FSMC_ACCESS_MODE_A;

  /* 3. Write timing (BWTR), generated by the LCD command/data write access */
  g_writeTiming.AddressSetupTime      = LCD_WRITE_ADDRESS_SETUP_TIME;
  g_writeTiming.AddressHoldTime       = LCD_WRITE_ADDRESS_HOLD_TIME;
  g_writeTiming.DataSetupTime         = LCD_WRITE_DATA_SETUP_TIME;
  g_writeTiming.BusTurnAroundDuration = LCD_WRITE_BUS_TURNAROUND_TIME;
  g_writeTiming.CLKDivision           = LCD_READ_CLK_DIVISION;
  g_writeTiming.DataLatency           = LCD_READ_DATA_LATENCY;
  g_writeTiming.AccessMode            = FSMC_ACCESS_MODE_A;

  return (HAL_SRAM_Init(&g_hsram, &g_readTiming, &g_writeTiming) == HAL_OK) ? 0U : 1U;
}

/**
  * @brief  Panel hardware reset (LCDRST# low 20ms, then high 120ms)
  * @retval None
  */
static void LCD_HardwareReset(void)
{
  HAL_GPIO_WritePin(LCD_RST_PORT, LCD_RST_PIN, GPIO_PIN_RESET);
  HAL_Delay(20U);
  HAL_GPIO_WritePin(LCD_RST_PORT, LCD_RST_PIN, GPIO_PIN_SET);
  HAL_Delay(120U);
}

/**
  * @brief  Check whether one of the two bytes of a 16-bit bus read equals the
  *         expected value (an 8-bit panel register can be returned in either
  *         byte lane depending on the controller)
  * @param  value: 16-bit value read back from the panel
  * @param  expected: expected 8-bit value
  * @retval 1 = match, 0 = no match
  */
static uint8_t LCD_ByteMatch(uint16_t value, uint8_t expected)
{
  return ((((uint16_t)(value & 0x00FFU)) == (uint16_t)expected) ||
          (((uint16_t)(value >> 8)) == (uint16_t)expected)) ? 1U : 0U;
}

/**
  * @brief  Read the controller ID
  * @note   Probe chain in the same order as the official EXAM/FSMC/LCD example:
  *         1) 0xD3 (Read ID4)        -> ILI9341 answers 0x00, 0x93, 0x41
  *         2) 0x04 (Read display ID) -> ST7789 answers 0x85, 0x52 and is
  *                                      normalised to 0x7789
  *         The response of the second probe is searched for the ID pair, so the
  *         probe also works on panels that return the ID at a shifted position.
  *         Only these two controllers are implemented by this BSP driver.
  * @retval normalised controller ID, 0 = no controller answered
  */
static uint16_t LCD_ReadID(void)
{
  uint16_t raw[4];
  uint8_t  i;

  /* 1) ILI9341 : 0xD3 -> dummy byte, 0x00, 0x93, 0x41 */
  LCD_WR_REG(0xD3);
  for (i = 0U; i < 4U; i++)
  {
    raw[i] = LCD_RD_DATA();
  }

  for (i = 0U; i < 3U; i++)
  {
    if ((LCD_ByteMatch(raw[i], 0x93U) != 0U) && (LCD_ByteMatch(raw[i + 1U], 0x41U) != 0U))
    {
      return LCD_ID_ILI9341;
    }
  }

  /* 2) ST7789 : 0x04 -> 0x85, 0x52 */
  LCD_WR_REG(0x04);
  for (i = 0U; i < 4U; i++)
  {
    raw[i] = LCD_RD_DATA();
  }

  for (i = 0U; i < 3U; i++)
  {
    if ((LCD_ByteMatch(raw[i], 0x85U) != 0U) && (LCD_ByteMatch(raw[i + 1U], 0x52U) != 0U))
    {
      return LCD_ID_ST7789;
    }
  }

  /* no known controller: report the last two bytes read back */
  return (uint16_t)(((uint16_t)(raw[2] & 0x00FFU) << 8) | (uint16_t)(raw[3] & 0x00FFU));
}

/**
  * @brief  ILI9341 power on / gamma / GRAM setup sequence
  * @retval None
  */
static void LCD_Init_ILI9341(void)
{
  LCD_WR_REG(0xCF);
  LCD_WR_DATA(0x00); LCD_WR_DATA(0xC1); LCD_WR_DATA(0x30);

  LCD_WR_REG(0xED);
  LCD_WR_DATA(0x64); LCD_WR_DATA(0x03); LCD_WR_DATA(0x12); LCD_WR_DATA(0x81);

  LCD_WR_REG(0xE8);
  LCD_WR_DATA(0x85); LCD_WR_DATA(0x10); LCD_WR_DATA(0x7A);

  LCD_WR_REG(0xCB);
  LCD_WR_DATA(0x39); LCD_WR_DATA(0x2C); LCD_WR_DATA(0x00); LCD_WR_DATA(0x34);
  LCD_WR_DATA(0x02);

  LCD_WR_REG(0xF7);
  LCD_WR_DATA(0x20);

  LCD_WR_REG(0xEA);
  LCD_WR_DATA(0x00); LCD_WR_DATA(0x00);

  /* power control */
  LCD_WR_REG(0xC0); LCD_WR_DATA(0x1B);
  LCD_WR_REG(0xC1); LCD_WR_DATA(0x12);
  LCD_WR_REG(0xC5); LCD_WR_DATA(0x08); LCD_WR_DATA(0x26);
  LCD_WR_REG(0xC7); LCD_WR_DATA(0xB7);

  /* memory access control (BGR) and pixel format (16 bit/pixel) */
  LCD_WR_REG(0x36); LCD_WR_DATA(LCD_ILI9341_COLOR_ORDER);
  LCD_WR_REG(0x3A); LCD_WR_DATA(0x55);

  /* frame rate and display function control */
  LCD_WR_REG(0xB1); LCD_WR_DATA(0x00); LCD_WR_DATA(0x1A);
  LCD_WR_REG(0xB6); LCD_WR_DATA(0x0A); LCD_WR_DATA(0xA2);
  LCD_WR_REG(0xF2); LCD_WR_DATA(0x00);
  LCD_WR_REG(0x26); LCD_WR_DATA(0x01);

  /* positive gamma */
  LCD_WR_REG(0xE0);
  LCD_WR_DATA(0x0F); LCD_WR_DATA(0x31); LCD_WR_DATA(0x2B); LCD_WR_DATA(0x0C);
  LCD_WR_DATA(0x0E); LCD_WR_DATA(0x08); LCD_WR_DATA(0x4E); LCD_WR_DATA(0xF1);
  LCD_WR_DATA(0x37); LCD_WR_DATA(0x07); LCD_WR_DATA(0x10); LCD_WR_DATA(0x03);
  LCD_WR_DATA(0x0E); LCD_WR_DATA(0x09); LCD_WR_DATA(0x00);

  /* negative gamma */
  LCD_WR_REG(0xE1);
  LCD_WR_DATA(0x00); LCD_WR_DATA(0x0E); LCD_WR_DATA(0x14); LCD_WR_DATA(0x03);
  LCD_WR_DATA(0x11); LCD_WR_DATA(0x07); LCD_WR_DATA(0x31); LCD_WR_DATA(0xC1);
  LCD_WR_DATA(0x48); LCD_WR_DATA(0x08); LCD_WR_DATA(0x0F); LCD_WR_DATA(0x0C);
  LCD_WR_DATA(0x31); LCD_WR_DATA(0x36); LCD_WR_DATA(0x0F);

  /* sleep out, then display on */
  LCD_WR_REG(0x11);
  HAL_Delay(120U);
  LCD_WR_REG(0x29);
}

/**
  * @brief  ST7789 power on / porch / gamma setup sequence
  * @note   Standard ST7789V sequence. The display inversion state is left at
  *         its reset value (inversion off); add LCD_WR_REG(0x21) before the
  *         sleep out command if the panel needs inverted colors.
  * @retval None
  */
static void LCD_Init_ST7789(void)
{
  /* memory access control and pixel format */
  LCD_WR_REG(0x36); LCD_WR_DATA(LCD_ST7789_COLOR_ORDER);
  LCD_WR_REG(0x3A); LCD_WR_DATA(0x55);

  /* porching control */
  LCD_WR_REG(0xB2);
  LCD_WR_DATA(0x0C); LCD_WR_DATA(0x0C); LCD_WR_DATA(0x00); LCD_WR_DATA(0x33);
  LCD_WR_DATA(0x33);

  /* gate control, VCOM and power settings */
  LCD_WR_REG(0xB7); LCD_WR_DATA(0x35);
  LCD_WR_REG(0xBB); LCD_WR_DATA(0x19);
  LCD_WR_REG(0xC0); LCD_WR_DATA(0x2C);
  LCD_WR_REG(0xC2); LCD_WR_DATA(0x01);
  LCD_WR_REG(0xC3); LCD_WR_DATA(0x12);
  LCD_WR_REG(0xC4); LCD_WR_DATA(0x20);
  LCD_WR_REG(0xC6); LCD_WR_DATA(0x0F);
  LCD_WR_REG(0xD0); LCD_WR_DATA(0xA4); LCD_WR_DATA(0xA1);

  /* positive gamma */
  LCD_WR_REG(0xE0);
  LCD_WR_DATA(0xD0); LCD_WR_DATA(0x04); LCD_WR_DATA(0x0D); LCD_WR_DATA(0x11);
  LCD_WR_DATA(0x13); LCD_WR_DATA(0x2B); LCD_WR_DATA(0x3F); LCD_WR_DATA(0x54);
  LCD_WR_DATA(0x4C); LCD_WR_DATA(0x18); LCD_WR_DATA(0x0D); LCD_WR_DATA(0x0B);
  LCD_WR_DATA(0x1F); LCD_WR_DATA(0x23);

  /* negative gamma */
  LCD_WR_REG(0xE1);
  LCD_WR_DATA(0xD0); LCD_WR_DATA(0x04); LCD_WR_DATA(0x0C); LCD_WR_DATA(0x11);
  LCD_WR_DATA(0x13); LCD_WR_DATA(0x2C); LCD_WR_DATA(0x3F); LCD_WR_DATA(0x44);
  LCD_WR_DATA(0x51); LCD_WR_DATA(0x2F); LCD_WR_DATA(0x1F); LCD_WR_DATA(0x1F);
  LCD_WR_DATA(0x20); LCD_WR_DATA(0x23);

  /* sleep out, then display on */
  LCD_WR_REG(0x11);
  HAL_Delay(120U);
  LCD_WR_REG(0x29);
}

/**
  * @brief  Initialize the LCD
  * @retval 0 = success, 1 = FSMC/HAL_SRAM init failed, 2 = unknown controller
  *         (the ILI9341 sequence is applied anyway)
  */
uint8_t LCD_Init(void)
{
  LCD_GPIO_Init();

  if (LCD_FSMC_Init() != 0U)
  {
    return 1U;
  }

  HAL_Delay(10U);
  LCD_HardwareReset();

  lcddev.id = LCD_ReadID();

  if (lcddev.id == LCD_ID_ST7789)
  {
    LCD_Init_ST7789();
  }
  else
  {
    LCD_Init_ILI9341();
  }

  LCD_SetDirection(LCD_DIR_PORTRAIT);
  LCD_Clear(WHITE);

  return ((lcddev.id == LCD_ID_ILI9341) || (lcddev.id == LCD_ID_ST7789)) ? 0U : 2U;
}

/**
  * @brief  Set the display orientation (memory access control)
  * @param  direction: 0 = portrait, 1 = landscape, 2 = portrait 180 degrees,
  *         3 = landscape 180 degrees
  * @retval None
  */
void LCD_SetDirection(uint8_t direction)
{
  uint8_t madctl;

  switch (direction)
  {
    case LCD_DIR_LANDSCAPE:
      madctl = 0x60U;                          /* MX | MV */
      lcddev.width  = LCD_PANEL_HEIGHT;
      lcddev.height = LCD_PANEL_WIDTH;
      break;

    case LCD_DIR_PORTRAIT_REV:
      madctl = 0xC0U;                          /* MY | MX */
      lcddev.width  = LCD_PANEL_WIDTH;
      lcddev.height = LCD_PANEL_HEIGHT;
      break;

    case LCD_DIR_LANDSCAPE_REV:
      madctl = 0xA0U;                          /* MY | MV */
      lcddev.width  = LCD_PANEL_HEIGHT;
      lcddev.height = LCD_PANEL_WIDTH;
      break;

    case LCD_DIR_PORTRAIT:
    default:
      madctl = 0x00U;                          /* Normal row/column order */
      lcddev.width  = LCD_PANEL_WIDTH;
      lcddev.height = LCD_PANEL_HEIGHT;
      break;
  }

  /* Preserve the panel color order when changing scan direction. */
  madctl |= (lcddev.id == LCD_ID_ST7789) ? LCD_ST7789_COLOR_ORDER : LCD_ILI9341_COLOR_ORDER;
  LCD_WR_REG(0x36);
  LCD_WR_DATA(madctl);
}

/**
  * @brief  Turn the panel display on
  * @retval None
  */
void LCD_DisplayOn(void)
{
  LCD_WR_REG(0x29);
}

/**
  * @brief  Turn the panel display off
  * @retval None
  */
void LCD_DisplayOff(void)
{
  LCD_WR_REG(0x28);
}

/**
  * @brief  Backlight control
  * @param  state: 1 = on, 0 = off
  * @retval None
  */
void LCD_Backlight(uint8_t state)
{
  HAL_GPIO_WritePin(LCD_BL_PORT, LCD_BL_PIN, (state != 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

/**
  * @brief  Get the controller ID
  * @retval controller ID
  */
uint16_t LCD_GetID(void)
{
  return lcddev.id;
}

/**
  * @brief  Get the active width in pixels
  * @retval width
  */
uint16_t LCD_GetWidth(void)
{
  return lcddev.width;
}

/**
  * @brief  Get the active height in pixels
  * @retval height
  */
uint16_t LCD_GetHeight(void)
{
  return lcddev.height;
}

/**
  * @brief  Set the GRAM address window and prepare the pixel write
  * @param  x1,y1: window top left corner
  * @param  x2,y2: window bottom right corner
  * @retval None
  */
void LCD_SetWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
  uint16_t col1 = (uint16_t)(x1 + LCD_PANEL_X_OFFSET);
  uint16_t col2 = (uint16_t)(x2 + LCD_PANEL_X_OFFSET);
  uint16_t row1 = (uint16_t)(y1 + LCD_PANEL_Y_OFFSET);
  uint16_t row2 = (uint16_t)(y2 + LCD_PANEL_Y_OFFSET);

  LCD_WR_REG(0x2A);                           /* column address set */
  LCD_WR_DATA(col1 >> 8); LCD_WR_DATA(col1 & 0xFFU);
  LCD_WR_DATA(col2 >> 8); LCD_WR_DATA(col2 & 0xFFU);

  LCD_WR_REG(0x2B);                           /* page address set   */
  LCD_WR_DATA(row1 >> 8); LCD_WR_DATA(row1 & 0xFFU);
  LCD_WR_DATA(row2 >> 8); LCD_WR_DATA(row2 & 0xFFU);

  LCD_WR_REG(0x2C);                           /* memory write       */
}

/**
  * @brief  Fill the whole screen with one color
  * @param  color: RGB565 color
  * @retval None
  */
void LCD_Clear(uint16_t color)
{
  uint32_t total;
  uint32_t i;

  if ((lcddev.width == 0U) || (lcddev.height == 0U))
  {
    return;
  }

  total = (uint32_t)lcddev.width * (uint32_t)lcddev.height;

  LCD_SetWindow(0U, 0U, (uint16_t)(lcddev.width - 1U), (uint16_t)(lcddev.height - 1U));

  for (i = 0U; i < total; i++)
  {
    LCD_WR_DATA(color);
  }
}

/**
  * @brief  Fill a rectangle with one color
  * @param  x,y: top left corner
  * @param  width,height: rectangle size in pixels
  * @retval None
  */
void LCD_FillRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color)
{
  uint32_t total;
  uint32_t i;

  if ((width == 0U) || (height == 0U))
  {
    return;
  }

  if ((x >= lcddev.width) || (y >= lcddev.height))
  {
    return;
  }

  if (((uint32_t)x + width) > lcddev.width)
  {
    width = (uint16_t)(lcddev.width - x);
  }

  if (((uint32_t)y + height) > lcddev.height)
  {
    height = (uint16_t)(lcddev.height - y);
  }

  if ((width == 0U) || (height == 0U))
  {
    return;
  }

  total = (uint32_t)width * (uint32_t)height;

  LCD_SetWindow(x, y, (uint16_t)(x + width - 1U), (uint16_t)(y + height - 1U));

  for (i = 0U; i < total; i++)
  {
    LCD_WR_DATA(color);
  }
}

/**
  * @brief  Draw one pixel
  * @param  x,y: pixel coordinates
  * @retval None
  */
void LCD_DrawPoint(uint16_t x, uint16_t y, uint16_t color)
{
  if ((x >= lcddev.width) || (y >= lcddev.height))
  {
    return;
  }

  LCD_SetWindow(x, y, x, y);
  LCD_WR_DATA(color);
}

/**
  * @brief  Read one pixel
  * @note   The ILI9341 returns the 18-bit pixel data in three bytes over the
  *         16-bit bus, converted here to RGB565.
  * @param  x,y: pixel coordinates
  * @retval RGB565 value of the pixel
  */
uint16_t LCD_ReadPoint(uint16_t x, uint16_t y)
{
  uint16_t red;
  uint16_t green;
  uint16_t blue;

  if ((x >= lcddev.width) || (y >= lcddev.height))
  {
    return 0U;
  }

  LCD_SetWindow(x, y, x, y);
  LCD_WR_REG(0x2E);                           /* memory read */

  (void)LCD_RD_DATA();                        /* dummy byte  */
  red   = LCD_RD_DATA();
  green = LCD_RD_DATA();
  blue  = LCD_RD_DATA();

  return (uint16_t)(((red & 0xF8U) << 8) | ((green & 0xFCU) << 3) | (blue >> 3));
}

/**
  * @brief  Draw a line (Bresenham)
  * @param  x1,y1: start point
  * @param  x2,y2: end point
  * @retval None
  */
void LCD_DrawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
  int32_t dx;
  int32_t dy;
  int32_t sx;
  int32_t sy;
  int32_t err;
  int32_t e2;

  dx = (int32_t)x2 - (int32_t)x1;
  dy = (int32_t)y2 - (int32_t)y1;
  sx = (dx >= 0) ? 1 : -1;
  sy = (dy >= 0) ? 1 : -1;
  if (dx < 0) { dx = -dx; }
  if (dy < 0) { dy = -dy; }

  err = dx - dy;

  while (1)
  {
    LCD_DrawPoint(x1, y1, color);

    if ((x1 == x2) && (y1 == y2))
    {
      break;
    }

    e2 = err * 2;
    if (e2 > -dy)
    {
      err -= dy;
      x1 = (uint16_t)((int32_t)x1 + sx);
    }
    if (e2 < dx)
    {
      err += dx;
      y1 = (uint16_t)((int32_t)y1 + sy);
    }
  }
}

/**
  * @brief  Draw a rectangle outline
  * @param  x1,y1: top left corner
  * @param  x2,y2: bottom right corner
  * @retval None
  */
void LCD_DrawRectangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
  LCD_DrawLine(x1, y1, x2, y1, color);
  LCD_DrawLine(x1, y2, x2, y2, color);
  LCD_DrawLine(x1, y1, x1, y2, color);
  LCD_DrawLine(x2, y1, x2, y2, color);
}

/**
  * @brief  Show one ASCII character
  * @param  x,y: top left corner of the character cell (6*size x 8*size pixels)
  * @param  ch: character to show
  * @param  fc: foreground color
  * @param  bc: background color, only used when mode is LCD_TEXT_OVERLAY
  * @param  size: pixel magnification
  * @param  mode: LCD_TEXT_OVERLAY or LCD_TEXT_TRANSPARENT
  * @retval None
  */
void LCD_ShowChar(uint16_t x, uint16_t y, char ch, uint16_t fc, uint16_t bc,
                  uint8_t size, uint8_t mode)
{
  uint8_t  index;
  uint8_t  row;
  uint8_t  rowByte;
  uint8_t  col;
  uint8_t  line;
  uint8_t  k;
  uint16_t pixel;

  if (size == 0U)
  {
    return;
  }

  if ((ch < 0x20) || (ch > 0x7E))
  {
    ch = ' ';
  }

  index = (uint8_t)(ch - 0x20);

  for (row = 0U; row < 8U; row++)
  {
    rowByte = asc2_0806[index][row];

    if (mode == LCD_TEXT_OVERLAY)
    {
      /* one GRAM window per character row, the background is filled too */
      LCD_SetWindow(x,
                    (uint16_t)(y + (row * size)),
                    (uint16_t)(x + (ASC2_0806_CHAR_WIDTH * size) - 1U),
                    (uint16_t)(y + (row * size) + size - 1U));

      for (line = 0U; line < size; line++)
      {
        for (col = 0U; col < 5U; col++)
        {
          pixel = ((rowByte & (0x10U >> col)) != 0U) ? fc : bc;
          for (k = 0U; k < size; k++)
          {
            LCD_WR_DATA(pixel);
          }
        }

        for (k = 0U; k < size; k++)
        {
          LCD_WR_DATA(bc);
        }
      }
    }
    else
    {
      /* transparent mode, only the foreground pixels are touched */
      for (col = 0U; col < 5U; col++)
      {
        if ((rowByte & (0x10U >> col)) != 0U)
        {
          LCD_FillRect((uint16_t)(x + (col * size)),
                       (uint16_t)(y + (row * size)),
                       size, size, fc);
        }
      }
    }
  }
}

/**
  * @brief  Show a string, wrapped at the right screen border
  * @param  x,y: top left corner of the first character cell
  * @param  str: NUL terminated string (printable ASCII)
  * @param  fc,bc,size,mode: see LCD_ShowChar
  * @retval None
  */
void LCD_ShowString(uint16_t x, uint16_t y, const char *str, uint16_t fc, uint16_t bc,
                    uint8_t size, uint8_t mode)
{
  uint16_t charWidth;

  if ((str == NULL) || (size == 0U))
  {
    return;
  }

  charWidth = (uint16_t)(ASC2_0806_CHAR_WIDTH * size);

  while ((*str >= 0x20) && (*str <= 0x7E))
  {
    LCD_ShowChar(x, y, *str, fc, bc, size, mode);

    x = (uint16_t)(x + charWidth);

    if ((uint32_t)x + charWidth > lcddev.width)
    {
      x = 0U;
      y = (uint16_t)(y + (ASC2_0806_CHAR_HEIGHT * size));
    }

    if ((uint32_t)y + (ASC2_0806_CHAR_HEIGHT * size) > lcddev.height)
    {
      break;
    }

    str++;
  }
}

/**
  * @brief  Show an unsigned decimal number
  * @param  x,y: top left corner of the first character cell
  * @param  num: value to show
  * @param  len: fixed digit count, 0 = as many digits as needed
  * @param  fc,bc,size,mode: see LCD_ShowChar
  * @retval None
  */
void LCD_ShowNum(uint16_t x, uint16_t y, uint32_t num, uint8_t len, uint16_t fc,
                 uint16_t bc, uint8_t size, uint8_t mode)
{
  char     buffer[12];
  uint8_t  i;
  uint32_t divisor;

  if ((len == 0U) || (len > 10U))
  {
    /* natural digit count */
    divisor = 1U;
    len = 1U;
    while (((num / divisor) >= 10U) && (len < 10U))
    {
      divisor *= 10U;
      len++;
    }
  }

  buffer[len] = '\0';

  i = len;
  while (i > 0U)
  {
    i--;
    buffer[i] = (char)('0' + (num % 10U));
    num /= 10U;
  }

  LCD_ShowString(x, y, buffer, fc, bc, size, mode);
}

/**
  * @brief  Show an unsigned hexadecimal number (upper case)
  * @param  x,y: top left corner of the first character cell
  * @param  num: value to show
  * @param  len: fixed digit count, 0 = as many digits as needed
  * @param  fc,bc,size,mode: see LCD_ShowChar
  * @retval None
  */
void LCD_ShowHexNum(uint16_t x, uint16_t y, uint32_t num, uint8_t len, uint16_t fc,
                    uint16_t bc, uint8_t size, uint8_t mode)
{
  static const char hexTable[] = "0123456789ABCDEF";
  char    buffer[10];
  uint8_t i;

  if ((len == 0U) || (len > 8U))
  {
    len = 8U;
    while ((len > 1U) && ((num >> ((len - 1U) * 4U)) == 0U))
    {
      len--;
    }
  }

  buffer[len] = '\0';

  for (i = 0U; i < len; i++)
  {
    buffer[len - 1U - i] = hexTable[num & 0x0FU];
    num >>= 4;
  }

  LCD_ShowString(x, y, buffer, fc, bc, size, mode);
}

/**
  * @brief  Get the SRAM (FSMC) handle used by the LCD
  * @retval pointer to SRAM_HandleTypeDef
  */
SRAM_HandleTypeDef *LCD_GetHandle(void)
{
  return &g_hsram;
}
