/**
  ******************************************************************************
  * @file    ov2640.c
  * @brief   OV2640 component support using CH32V407 HAL.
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
  * Adapted from the WCH peripheral examples for the CH32V407 HAL.
  * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
  * This software (modified or not) and binary are used for microcontrollers
  * manufactured by Nanjing Qinheng Microelectronics.
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "camera_io.h"
#include <stdio.h>

#include "ov2640.h"

/* Start Camera list of initialization configuration registers */

/* Latch SCCB failures across initialization; the component is configured
   from the main context before DVP reception starts. */
static uint8_t OV2640_SCCBStatus;

const UINT8 OV2640_InitRegTbl[][2]=

{

    {0xff, 0x00},

    {0x2c, 0xff},

    {0x2e, 0xdf},

    {0xff, 0x01},

    {0x3c, 0x32},

    {0x11, 0x00},

    {0x09, 0x02},

    {0x04, 0xD8},

    {0x13, 0xe5},

    {0x14, 0x48},

    {0x2c, 0x0c},

    {0x33, 0x78},

    {0x3a, 0x33},

    {0x3b, 0xfB},

    {0x3e, 0x00},

    {0x43, 0x11},

    {0x16, 0x10},

    {0x39, 0x92},

    {0x35, 0xda},

    {0x22, 0x1a},

    {0x37, 0xc3},

    {0x23, 0x00},

    {0x34, 0xc0},

    {0x36, 0x1a},

    {0x06, 0x88},

    {0x07, 0xc0},

    {0x0d, 0x87},

    {0x0e, 0x41},

    {0x4c, 0x00},

    {0x48, 0x00},

    {0x5B, 0x00},

    {0x42, 0x03},

    {0x4a, 0x81},

    {0x21, 0x99},

    {0x24, 0x40},

    {0x25, 0x38},

    {0x26, 0x82},

    {0x5c, 0x00},

    {0x63, 0x00},

    {0x46, 0x00},

    {0x0c, 0x3c},

    {0x61, 0x70},

    {0x62, 0x80},

    {0x7c, 0x05},

    {0x20, 0x80},

    {0x28, 0x30},

    {0x6c, 0x00},

    {0x6d, 0x80},

    {0x6e, 0x00},

    {0x70, 0x02},

    {0x71, 0x94},

    {0x73, 0xc1},

    {0x3d, 0x34},

    {0x5a, 0x57},

    {0x12, 0x00},

    {0x17, 0x11},

    {0x18, 0x75},

    {0x19, 0x01},

    {0x1a, 0x97},

    {0x32, 0x36},

    {0x03, 0x0f},

    {0x37, 0x40},

    {0x4f, 0xca},

    {0x50, 0xa8},

    {0x5a, 0x23},

    {0x6d, 0x00},

    {0x6d, 0x38},

    {0xff, 0x00},

    {0xe5, 0x7f},

    {0xf9, 0xc0},

    {0x41, 0x24},

    {0xe0, 0x14},

    {0x76, 0xff},

    {0x33, 0xa0},

    {0x42, 0x20},

    {0x43, 0x18},

    {0x4c, 0x00},

    {0x87, 0xd5},

    {0x88, 0x3f},

    {0xd7, 0x03},

    {0xd9, 0x10},

    {0xd3, 0x82},

    {0xc8, 0x08},

    {0xc9, 0x80},

    {0x7c, 0x00},

    {0x7d, 0x00},

    {0x7c, 0x03},

    {0x7d, 0x48},

    {0x7d, 0x48},

    {0x7c, 0x08},

    {0x7d, 0x20},

    {0x7d, 0x10},

    {0x7d, 0x0e},

    {0x90, 0x00},

    {0x91, 0x0e},

    {0x91, 0x1a},

    {0x91, 0x31},

    {0x91, 0x5a},

    {0x91, 0x69},

    {0x91, 0x75},

    {0x91, 0x7e},

    {0x91, 0x88},

    {0x91, 0x8f},

    {0x91, 0x96},

    {0x91, 0xa3},

    {0x91, 0xaf},

    {0x91, 0xc4},

    {0x91, 0xd7},

    {0x91, 0xe8},

    {0x91, 0x20},

    {0x92, 0x00},

    {0x93, 0x06},

    {0x93, 0xe3},

    {0x93, 0x05},

    {0x93, 0x05},

    {0x93, 0x00},

    {0x93, 0x04},

    {0x93, 0x00},

    {0x93, 0x00},

    {0x93, 0x00},

    {0x93, 0x00},

    {0x93, 0x00},

    {0x93, 0x00},

    {0x93, 0x00},

    {0x96, 0x00},

    {0x97, 0x08},

    {0x97, 0x19},

    {0x97, 0x02},

    {0x97, 0x0c},

    {0x97, 0x24},

    {0x97, 0x30},

    {0x97, 0x28},

    {0x97, 0x26},

    {0x97, 0x02},

    {0x97, 0x98},

    {0x97, 0x80},

    {0x97, 0x00},

    {0x97, 0x00},

    {0xc3, 0xef},

    {0xa4, 0x00},

    {0xa8, 0x00},

    {0xc5, 0x11},

    {0xc6, 0x51},

    {0xbf, 0x80},

    {0xc7, 0x10},

    {0xb6, 0x66},

    {0xb8, 0xA5},

    {0xb7, 0x64},

    {0xb9, 0x7C},

    {0xb3, 0xaf},

    {0xb4, 0x97},

    {0xb5, 0xFF},

    {0xb0, 0xC5},

    {0xb1, 0x94},

    {0xb2, 0x0f},

    {0xc4, 0x5c},

    {0xc0, 0xc8},

    {0xc1, 0x96},

    {0x8c, 0x00},

    {0x86, 0x3d},

    {0x50, 0x00},

    {0x51, 0x90},

    {0x52, 0x2c},

    {0x53, 0x00},

    {0x54, 0x00},

    {0x55, 0x88},

    {0x5a, 0x90},

    {0x5b, 0x2C},

    {0x5c, 0x05},

    {0xd3, 0x02},

    {0xc3, 0xed},

    {0x7f, 0x00},

    {0xda, 0x09},

    {0xe5, 0x1f},

    {0xe1, 0x67},

    {0xe0, 0x00},

    {0xdd, 0x7f},

    {0x05, 0x00},

};

/* YUV422 */

const UINT8 OV2640_YUV422RegTbl[][2]=

{

    {0xFF, 0x00},

    {0xDA, 0x10},

    {0xD7, 0x03},

    {0xDF, 0x00},

    {0x33, 0x80},

    {0x3C, 0x40},

    {0xe1, 0x77},

    {0x00, 0x00},

};

/* JPEG */

const UINT8 OV2640_JPEGRegTbl[][2]=

{

    {0xff, 0x01},

    {0xe0, 0x14},

    {0xe1, 0x77},

    {0xe5, 0x1f},

    {0xd7, 0x03},

    {0xda, 0x10},

    {0xe0, 0x00},

};

/* RGB565 */

const UINT8 OV2640_RGB565RegTbl[][2]=

{

    {0xFF, 0x00},

    {0xDA, 0x09},

    {0xD7, 0x03},

    {0xDF, 0x02},

    {0x33, 0xa0},

    {0x3C, 0x00},

    {0xe1, 0x67},

    {0xff, 0x01},

    {0xe0, 0x00},

    {0xe1, 0x00},

    {0xe5, 0x00},

    {0xd7, 0x00},

    {0xda, 0x00},

    {0xe0, 0x00},

};

/*********************************************************************

  * @fn      OV2640_SCCB_GPIO_Init

  *

  * @brief   Init SCCB GPIO.

  *

  * @retval  none

  */

void OV2640_SCCB_GPIO_Init(void)

{

	IIC_SCL_OUT;

	IIC_SDA_OUT;

	IIC_SCL_SET;

	IIC_SDA_SET;

}

/*********************************************************************

  * @fn      OV2640_SCCB_Start

  *

  * @brief   Start Signal

  *

  * @retval  none

  */

void OV2640_SCCB_Start(void)

{

	IIC_SDA_SET;

	IIC_SCL_SET;

	Camera_DelayUs(50);

	IIC_SDA_CLR;

	Camera_DelayUs(50);

	IIC_SCL_CLR;

}

/*********************************************************************

  * @fn      OV2640_SCCB_Stop

  *

  * @brief   Stop Signal

  *

  * @retval  none

  */

void OV2640_SCCB_Stop(void)

{

	IIC_SDA_CLR;

	Camera_DelayUs(50);

	IIC_SCL_SET;

	Camera_DelayUs(50);

	IIC_SDA_SET;

	Camera_DelayUs(50);

}

/*********************************************************************

  * @fn      OV2640_SCCB_No_Ack

  *

  * @brief   NAK Signal

  *

  * @retval  none

  */

void OV2640_SCCB_No_Ack(void)

{

	Camera_DelayUs(50);

	IIC_SDA_SET;

	IIC_SCL_SET;

	Camera_DelayUs(50);

	IIC_SCL_CLR;

	Camera_DelayUs(50);

	IIC_SDA_CLR;

	Camera_DelayUs(50);

}

/*********************************************************************

  * @fn      OV2640_SCCB_WR_Byte

  *

  * @brief   Write One Byte

  *

  * @param   data

  *

  * @retval  0 - Success

  *          other - Err

  */

UINT8 OV2640_SCCB_WR_Byte(UINT8 data)

{

	UINT8 i,t;

	for(i=0; i<8; i++){

		if(data & 0x80){

			IIC_SDA_SET;

		}

		else{

		    IIC_SDA_CLR;

		}

		data <<= 1;

		Camera_DelayUs(50);

		IIC_SCL_SET;

		Camera_DelayUs(50);

		IIC_SCL_CLR;

	}

	IIC_SDA_IN;

	Camera_DelayUs(50);

	IIC_SCL_SET;

	Camera_DelayUs(50);

	if(SDA_IN_R)t=1;

	else t=0;

	IIC_SCL_CLR;

	IIC_SDA_OUT;

	return t;

}

/*********************************************************************

  * @fn      OV2640_SCCB_RD_Byte

  *

  * @brief   Read One Byte

  *

  * @retval  Read one byte data

  */

UINT8 OV2640_SCCB_RD_Byte(void)

{

	UINT8 t=0,i;

	IIC_SDA_IN;

	for(i=8; i>0; i--){

		Camera_DelayUs(50);

		IIC_SCL_SET;

		t=t<<1;

		if(SDA_IN_R)t++;

		Camera_DelayUs(50);

		IIC_SCL_CLR;

	}

	IIC_SDA_OUT;

	return t;

}

/*********************************************************************

  * @fn      OV2640_SCCB_WR_Reg

  *

  * @brief   Write camera Register

  *

  * @param   Reg_Adr - Register address

  *          Reg_Val - Register value

  *

  * @retval  0 - Success

  *          other - Err

  */

UINT8 OV2640_SCCB_WR_Reg(UINT8 Reg_Adr,UINT8 Reg_Val)

{

	UINT8 res=0;

	OV2640_SCCB_Start();

	if(OV2640_SCCB_WR_Byte(OV2640_SCCB_ID))res=1;

	Camera_DelayUs(100);

  	if(OV2640_SCCB_WR_Byte(Reg_Adr))res=1;

  	Camera_DelayUs(100);

  	if(OV2640_SCCB_WR_Byte(Reg_Val))res=1;

  	OV2640_SCCB_Stop();

  OV2640_SCCBStatus |= res;
  return res;

}

/*********************************************************************

  * @fn      OV2640_SCCB_RD_Reg

  *

  * @brief   Read camera Register

  *

  * @retval  Camera Register value

  */

UINT8 OV2640_SCCB_RD_Reg(UINT8 Reg_Adr)
{
  UINT8 value;

  OV2640_SCCB_Start();
  if (OV2640_SCCB_WR_Byte(OV2640_SCCB_ID) != 0U)
  {
    OV2640_SCCB_Stop();
    OV2640_SCCBStatus = 1U;
    return 0xFFU;
  }
  Camera_DelayUs(100U);
  if (OV2640_SCCB_WR_Byte(Reg_Adr) != 0U)
  {
    OV2640_SCCB_Stop();
    OV2640_SCCBStatus = 1U;
    return 0xFFU;
  }
  Camera_DelayUs(100U);
  OV2640_SCCB_Stop();
  Camera_DelayUs(100U);

  OV2640_SCCB_Start();
  if (OV2640_SCCB_WR_Byte(OV2640_SCCB_ID | 0x01U) != 0U)
  {
    OV2640_SCCB_Stop();
    OV2640_SCCBStatus = 1U;
    return 0xFFU;
  }
  Camera_DelayUs(100U);
  value = OV2640_SCCB_RD_Byte();
  OV2640_SCCB_No_Ack();
  OV2640_SCCB_Stop();
  return value;
}

/*********************************************************************

  * @fn      OV2640_DVP_GPIO_Init

  *

  * @brief   Init DVP GPIO.

  *

  * @retval  none

  */

void OV2640_DVP_GPIO_Init(void) 

{

    GPIO_InitTypeDef GPIO_InitStructure = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE(); __HAL_RCC_GPIOB_CLK_ENABLE(); __HAL_RCC_GPIOC_CLK_ENABLE(); __HAL_RCC_GPIOD_CLK_ENABLE(); __HAL_RCC_GPIOE_CLK_ENABLE(); 

	/* DPWDN-PE5  RESET-PE4 */

	GPIO_InitStructure.Pin  = GPIO_PIN_4 | GPIO_PIN_5; 

    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStructure.Pull = GPIO_NOPULL;

    GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_HIGH;

    HAL_GPIO_Init(GPIOE, &GPIO_InitStructure);

	/* SCL-PE2  SDA-PE3 */

    GPIO_InitStructure.Pin  = GPIO_PIN_2 | GPIO_PIN_3;

    GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    GPIO_InitStructure.Pull = GPIO_PULLUP;

    HAL_GPIO_Init(GPIOE, &GPIO_InitStructure);

	/* PCLK-PA6 VSYNC-PA5 HSYNC-PA4 D0-PA9 D1-PA10 */

	GPIO_InitStructure.Pin  =GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_9 | GPIO_PIN_10;

    GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    GPIO_InitStructure.Pull = GPIO_PULLUP;

    HAL_GPIO_Init(GPIOA, &GPIO_InitStructure);

	/* D2-PC8 D3-PC9 D4-PC11 D8-PC10 D9-PC12 */

	GPIO_InitStructure.Pin  = GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_11 | GPIO_PIN_10 | GPIO_PIN_12;

    GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    GPIO_InitStructure.Pull = GPIO_PULLUP;

    HAL_GPIO_Init(GPIOC, &GPIO_InitStructure);

	/* D5-PB6 D6-PB8 D7-PB9 */

    GPIO_InitStructure.Pin  = GPIO_PIN_6 | GPIO_PIN_8 | GPIO_PIN_9;

    GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    GPIO_InitStructure.Pull = GPIO_PULLUP;

    HAL_GPIO_Init(GPIOB, &GPIO_InitStructure);

	/* D11-PD2 D10-PD6 */

	GPIO_InitStructure.Pin  = GPIO_PIN_2 | GPIO_PIN_6;

    GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    GPIO_InitStructure.Pull = GPIO_PULLUP;

    HAL_GPIO_Init(GPIOD, &GPIO_InitStructure);

}

/*********************************************************************

  * @fn      OV2640_Init

  *

  * @brief   Init OV2640

  *

  * @retval  0 - Success

  *          1 - Err

  */

UINT8 OV2640_Init(void)

{

	UINT16 i=0;

	UINT16 reg;

  OV2640_SCCBStatus = 0U;
	OV2640_DVP_GPIO_Init();

	OV_PWDN_CLR;                /* POWER ON */

 	HAL_Delay(10);

 	OV_RESET_CLR;				/* Reset OV2640 */

	HAL_Delay(10);

	OV_RESET_SET;				/* Reset End */

	OV2640_SCCB_GPIO_Init();

	OV2640_SCCB_WR_Reg(0xFF, 0x01);	/* Register Bank Select Sensor address */

 	OV2640_SCCB_WR_Reg(0x12, 0x80);	/* Reset All Register */

 	HAL_Delay(50);

	/* Read MID */

	reg=OV2640_SCCB_RD_Reg(0x1C);

	reg<<=8;

	reg|=OV2640_SCCB_RD_Reg(0x1D);

	if(reg!=OV2640_MID)

	{

		return 1;

	}

	/* Read PID */

	reg=OV2640_SCCB_RD_Reg(0x0A);

	reg<<=8;

	reg|=OV2640_SCCB_RD_Reg(0x0B);

	if(reg!=OV2640_PID)

	{

		return 2;

	}

	for(i=0;i<sizeof(OV2640_InitRegTbl)/2;i++)

	{

	   	OV2640_SCCB_WR_Reg(OV2640_InitRegTbl[i][0],OV2640_InitRegTbl[i][1]);

 	}

  return (OV2640_SCCBStatus == 0U) ? 0U : 3U;

}

/*********************************************************************

  * @fn      OV2640_RGB565_Mode_Init

  *

  * @brief   Init RGB565 mode

  *

  * @retval  none

  */

void OV2640_RGB565_Mode_Init(void)

{

	OV2640_RGB565_Mode();

	OV2640_OutSize_Set(OV2640_RGB565_WIDTH,OV2640_RGB565_HEIGHT);

	OV2640_Speed_Set(1,1);

}

/**
  * @brief  Configure OV2640 JPEG output and the original clock dividers.
  * @param  width Output width in pixels, nonzero multiple of 4, up to 1600.
  * @param  height Output height in pixels, nonzero multiple of 4, up to 1200.
  * @param  quality Quantization scale, 0..63; larger values reduce quality.
  * @retval 0 if all configuration writes succeeded; otherwise nonzero.
  */
UINT8 OV2640_JPEG_Mode_Init(uint16_t width, uint16_t height, uint8_t quality)
{
  if ((width == 0U) || (width > 1600U) || (height == 0U) ||
      (height > 1200U) || ((width % 4U) != 0U) || ((height % 4U) != 0U) ||
      (quality > 63U))
  {
    return 1U;
  }
  OV2640_SCCBStatus = 0U;
  OV2640_JPEG_Mode();
  OV2640_SCCB_WR_Reg(0xFFU, 0x00U);
  OV2640_SCCB_WR_Reg(0x44U, quality);
  if (OV2640_OutSize_Set(width, height) != 0U)
  {
    return 1U;
  }
  OV2640_Speed_Set(1U, 1U);
  return OV2640_SCCBStatus;
}

/*********************************************************************

  * @fn      OV2640_JPEG_Mode

  *

  * @brief   JPEG Mode

  *

  * @retval  none

  */

void OV2640_JPEG_Mode(void)

{

	UINT16 i=0;

	/* YUV422 */

	for(i=0;i<(sizeof(OV2640_YUV422RegTbl)/2);i++)

	{

		OV2640_SCCB_WR_Reg(OV2640_YUV422RegTbl[i][0],OV2640_YUV422RegTbl[i][1]);

	}

	/* JPEG */

	for(i=0;i<(sizeof(OV2640_JPEGRegTbl)/2);i++)

	{

		OV2640_SCCB_WR_Reg(OV2640_JPEGRegTbl[i][0],OV2640_JPEGRegTbl[i][1]);

	}

}

/*********************************************************************

  * @fn      OV2640_RGB565_Mode

  *

  * @brief   RGB565 Mode

  *

  * @retval  none

  */

void OV2640_RGB565_Mode(void)

{

	UINT16 i=0;

	/* RGB565 */

	for(i=0;i<(sizeof(OV2640_RGB565RegTbl)/2);i++)

	{

		OV2640_SCCB_WR_Reg(OV2640_RGB565RegTbl[i][0],OV2640_RGB565RegTbl[i][1]);

	}

}

/*********************************************************************

  * @fn      OV2640_OutSize_Set

  *

  * @brief   Set Image Resolution

  *

  * @param   width - The width of the actual output image

  *          height - The height of the actual output image

  *

  * @retval  none

  */

UINT8 OV2640_OutSize_Set(UINT16 Image_width,UINT16 Image_height)

{

	UINT16 Out_Size_Width;

	UINT16 Out_Size_Height;

	UINT8 t;

	if ((Image_width == 0U) || (Image_width > 1600U) ||
      (Image_height == 0U) || (Image_height > 1200U) ||
      ((Image_width % 4U) != 0U) || ((Image_height % 4U) != 0U)) return 0x01;

	Out_Size_Width = Image_width/4;

	Out_Size_Height = Image_height/4;

	OV2640_SCCB_WR_Reg(0XFF, 0X00);

	OV2640_SCCB_WR_Reg(0XE0, 0X04);

	OV2640_SCCB_WR_Reg(0X5A, Out_Size_Width & 0XFF);

	OV2640_SCCB_WR_Reg(0X5B, Out_Size_Height & 0XFF);

	t = (Out_Size_Width >> 8) & 0X03;

	t |= (Out_Size_Height >> 6) & 0X04;

	OV2640_SCCB_WR_Reg(0X5C, t);

	OV2640_SCCB_WR_Reg(0XE0, 0X00);

	return 0;

}

/*********************************************************************

  * @fn      OV2640_Speed_Set

  *

  * @brief   Set DVP PCLK

  *

  * @param   Pclk_Div - DVP output speed ctrl

  *          Xclk_Div - Crystal oscillator input frequency division

  *

  * @retval  0 - Success

  *          other - Err

  */

void OV2640_Speed_Set(UINT8 Pclk_Div, UINT8 Xclk_Div)

{

	OV2640_SCCB_WR_Reg(0XFF,0X00);

	OV2640_SCCB_WR_Reg(0XD3,Pclk_Div);

	OV2640_SCCB_WR_Reg(0XFF,0X01);

	OV2640_SCCB_WR_Reg(0X11,Xclk_Div);

}
