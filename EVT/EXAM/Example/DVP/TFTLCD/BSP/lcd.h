/**
  ******************************************************************************
  * @file    lcd.h
  * @brief   CH32V407 LCD driver (BSP layer, based on HAL_SRAM / HAL_GPIO).
  *          FSMC Bank1 NOR/SRAM sub bank 1 (NE1) drives the LCD 8080 16-bit bus,
  *          address line A17 is used as the RS (register/data select) signal.
  *          Interface follows the official EXAM/FSMC/LCD example, the
  *          implementation calls the HAL layer only.
  ******************************************************************************
  */

#ifndef __BSP_LCD_H
#define __BSP_LCD_H

#ifdef __cplusplus
extern "C" {
#endif

/* ch32v407_hal.h pulls in ch32v407_hal_conf.h and the enabled module headers.
 * HAL_SRAM_MODULE_ENABLED must be defined in ch32v407_hal_conf.h, the SRAM
 * header is guarded by "#if defined(FMC_Bank1) || defined(FSMC_Bank1)". */
#include "ch32v407_hal.h"

/* ----------------------------------------------------------------------------
 * RGB565 colors (same palette as the official LCD example)
 * ---------------------------------------------------------------------------- */
#define WHITE         0xFFFFU
#define BLACK         0x0000U
#define BLUE          0x001FU
#define BRED          0xF81FU
#define GRED          0xFFE0U
#define GBLUE         0x07FFU
#define RED           0xF800U
#define MAGENTA       0xF81FU
#define GREEN         0x07E0U
#define CYAN          0x7FFFU
#define YELLOW        0xFFE0U
#define BROWN         0xBC40U
#define BRRED         0xFC07U
#define GRAY          0x8430U
#define DARKBLUE      0x01CFU
#define LIGHTBLUE     0x7D7CU
#define GRAYBLUE      0x5458U
#define LIGHTGREEN    0x841FU
#define LGRAY         0xC618U
#define LGRAYBLUE     0xA651U
#define LBBLUE        0x2B12U

/* ----------------------------------------------------------------------------
 * Display orientation, used by LCD_SetDirection()
 * ---------------------------------------------------------------------------- */
#define LCD_DIR_PORTRAIT        (0U)    /* 240 x 320   */
#define LCD_DIR_LANDSCAPE       (1U)    /* 320 x 240   */
#define LCD_DIR_PORTRAIT_REV    (2U)    /* 240 x 320   */
#define LCD_DIR_LANDSCAPE_REV   (3U)    /* 320 x 240   */

/* ----------------------------------------------------------------------------
 * Text mode, used by LCD_ShowChar()/LCD_ShowString()
 * ---------------------------------------------------------------------------- */
#define LCD_TEXT_OVERLAY        (0U)    /* background is filled with the bg color */
#define LCD_TEXT_TRANSPARENT    (1U)    /* background is left untouched           */

/* ----------------------------------------------------------------------------
 * LCD controller IDs (read back from the panel, normalised to the value used
 * by the official EXAM/FSMC/LCD example)
 * ---------------------------------------------------------------------------- */
#define LCD_ID_UNKNOWN          (0x0000U)
#define LCD_ID_ILI9341          (0x9341U)
#define LCD_ID_ST7789           (0x7789U)   /* 0x8552 read back from 0x04 */

/* MADCTL bit 3 is a panel color-order setting, independent of orientation.
 * The ST7789 module used by this example requires RGB; retain BGR for ILI9341.
 * Override the corresponding setting when using a differently wired panel. */
#define LCD_COLOR_ORDER_RGB     (0x00U)
#define LCD_COLOR_ORDER_BGR     (0x08U)
#ifndef LCD_ST7789_COLOR_ORDER
#define LCD_ST7789_COLOR_ORDER  LCD_COLOR_ORDER_RGB
#endif
#ifndef LCD_ILI9341_COLOR_ORDER
#define LCD_ILI9341_COLOR_ORDER LCD_COLOR_ORDER_BGR
#endif
#if ((LCD_ST7789_COLOR_ORDER != LCD_COLOR_ORDER_RGB) && \
     (LCD_ST7789_COLOR_ORDER != LCD_COLOR_ORDER_BGR)) || \
    ((LCD_ILI9341_COLOR_ORDER != LCD_COLOR_ORDER_RGB) && \
     (LCD_ILI9341_COLOR_ORDER != LCD_COLOR_ORDER_BGR))
#error Invalid LCD panel color order
#endif

/**
  * @brief LCD device information
  */
typedef struct
{
  uint16_t id;      /*!< controller ID read back from the panel */
  uint16_t width;   /*!< active width  in pixels, follows the orientation */
  uint16_t height;  /*!< active height in pixels, follows the orientation */
} LCD_DevTypeDef;

/* Current device information */
extern LCD_DevTypeDef lcddev;

/**
  * @brief  Initialize the LCD: FSMC (HAL_SRAM) + panel GPIO, hard reset,
  *         controller ID read back and panel register initialization
  * @retval 0 = success, 1 = FSMC/HAL_SRAM init failed, 2 = unknown controller
  */
uint8_t LCD_Init(void);

/**
  * @brief  Set the display orientation.
  * @note   The address window origin moves with the orientation, therefore all
  *         coordinates passed to the drawing functions are relative to the
  *         current orientation (0,0 = top left corner of the display).
  * @param  direction: LCD_DIR_PORTRAIT / LCD_DIR_LANDSCAPE /
  *         LCD_DIR_PORTRAIT_REV / LCD_DIR_LANDSCAPE_REV
  * @retval None
  */
void LCD_SetDirection(uint8_t direction);

/**
  * @brief  Turn the panel display on/off (command 0x29 / 0x28)
  * @retval None
  */
void LCD_DisplayOn(void);
void LCD_DisplayOff(void);

/**
  * @brief  Backlight control (PB1, active high by default)
  * @param  state: 1 = on, 0 = off
  * @retval None
  */
void LCD_Backlight(uint8_t state);

/**
  * @brief  Get the controller ID / resolution read back during LCD_Init
  * @retval ID / width / height
  */
uint16_t LCD_GetID(void);
uint16_t LCD_GetWidth(void);
uint16_t LCD_GetHeight(void);

/**
  * @brief  Set the GRAM address window and prepare for pixel write (0x2A/0x2B/0x2C)
  * @param  x1,y1: window top left corner
  * @param  x2,y2: window bottom right corner
  * @retval None
  */
void LCD_SetWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2);

/**
  * @brief  Fill the whole screen with one color
  * @param  color: RGB565 color
  * @retval None
  */
void LCD_Clear(uint16_t color);

/**
  * @brief  Fill a rectangle with one color
  * @param  x,y: top left corner
  * @param  width,height: rectangle size in pixels
  * @retval None
  */
void LCD_FillRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color);

/**
  * @brief  Draw / read one pixel
  * @param  x,y: pixel coordinates
  * @retval read point returns the RGB565 value of the pixel
  */
void LCD_DrawPoint(uint16_t x, uint16_t y, uint16_t color);
uint16_t LCD_ReadPoint(uint16_t x, uint16_t y);

/**
  * @brief  Draw a line / a rectangle outline
  * @param  x1,y1: start point (top left corner)
  * @param  x2,y2: end point (bottom right corner)
  * @retval None
  */
void LCD_DrawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color);
void LCD_DrawRectangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color);

/**
  * @brief  Show one ASCII character (0x20 .. 0x7E, others are shown as a space)
  * @param  x,y: top left corner of the character cell
  * @param  ch: character to show
  * @param  fc: foreground color
  * @param  bc: background color, only used when mode is LCD_TEXT_OVERLAY
  * @param  size: pixel magnification, character cell is 6*size x 8*size pixels
  * @param  mode: LCD_TEXT_OVERLAY / LCD_TEXT_TRANSPARENT
  * @retval None
  */
void LCD_ShowChar(uint16_t x, uint16_t y, char ch, uint16_t fc, uint16_t bc,
                  uint8_t size, uint8_t mode);

/**
  * @brief  Show a string, lines are wrapped at the right screen border
  * @param  x,y: top left corner of the first character cell
  * @param  str: NUL terminated string, characters outside 0x20..0x7E end the string
  * @param  fc/bc/size/mode: see LCD_ShowChar
  * @retval None
  */
void LCD_ShowString(uint16_t x, uint16_t y, const char *str, uint16_t fc, uint16_t bc,
                    uint8_t size, uint8_t mode);

/**
  * @brief  Show an unsigned decimal / hexadecimal number
  * @param  x,y: top left corner of the first character cell
  * @param  num: value to show
  * @param  len: fixed digit count (leading zeros), 0 = as many digits as needed
  * @param  fc/bc/size/mode: see LCD_ShowChar
  * @retval None
  */
void LCD_ShowNum(uint16_t x, uint16_t y, uint32_t num, uint8_t len, uint16_t fc,
                 uint16_t bc, uint8_t size, uint8_t mode);
void LCD_ShowHexNum(uint16_t x, uint16_t y, uint32_t num, uint8_t len, uint16_t fc,
                    uint16_t bc, uint8_t size, uint8_t mode);

/**
  * @brief  Get the SRAM (FSMC NOR/SRAM bank1) handle used by the LCD
  * @retval pointer to SRAM_HandleTypeDef
  */
SRAM_HandleTypeDef *LCD_GetHandle(void);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_LCD_H */
