/**
  ******************************************************************************
  * @file    ov2640.h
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

#ifndef __OV2640_H

#define __OV2640_H

#include "camera_io.h"

#ifndef NULL

#define NULL                    0

#endif

#ifndef VOID

#define VOID                    void

#endif

#ifndef CONST

#define CONST                   const

#endif

#ifndef BOOL

typedef unsigned char           BOOL;

#endif

#ifndef BOOLEAN

typedef unsigned char           BOOLEAN;

#endif

#ifndef CHAR

typedef char                    CHAR;

#endif

#ifndef INT8

typedef char                    INT8;

#endif

#ifndef INT16

typedef short                   INT16;

#endif

#ifndef INT32

typedef long                    INT32;

#endif

#ifndef UINT8

typedef unsigned char           UINT8;

#endif

#ifndef UINT16

typedef unsigned short          UINT16;

#endif

#ifndef UINT32

typedef uint32_t                UINT32;

#endif

#ifndef UINT8V

typedef unsigned char volatile  UINT8V;

#endif

#ifndef UINT16V

typedef unsigned short volatile UINT16V;

#endif

#ifndef UINT32V

typedef unsigned long volatile  UINT32V;

#endif

#ifndef PVOID

typedef void                    *PVOID;

#endif

#ifndef PCHAR

typedef char                    *PCHAR;

#endif

#ifndef PCHAR

typedef const char              *PCCHAR;

#endif

#ifndef PINT8

typedef char                    *PINT8;

#endif

#ifndef PINT16

typedef short                   *PINT16;

#endif

#ifndef PINT32

typedef long                    *PINT32;

#endif

#ifndef PUINT8

typedef unsigned char           *PUINT8;

#endif

#ifndef PUINT16

typedef unsigned short          *PUINT16;

#endif

#ifndef PUINT32

typedef unsigned long           *PUINT32;

#endif

#ifndef PUINT8V

typedef volatile unsigned char  *PUINT8V;

#endif

#ifndef PUINT16V

typedef volatile unsigned short *PUINT16V;

#endif

#ifndef PUINT32V

typedef volatile unsigned long  *PUINT32V;

#endif

/* RGB565 PIXEL 320*240 */

#define OV2640_RGB565_HEIGHT   320

#define OV2640_RGB565_WIDTH	   240

//PE4-RESET  PE5-PWDN

#define OV_RESET_SET   {HAL_GPIO_WritePin(GPIOE, GPIO_PIN_4, GPIO_PIN_SET);}

#define OV_RESET_CLR   {HAL_GPIO_WritePin(GPIOE, GPIO_PIN_4, GPIO_PIN_RESET);}

#define OV_PWDN_SET    {HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, GPIO_PIN_SET);}

#define OV_PWDN_CLR    {HAL_GPIO_WritePin(GPIOE, GPIO_PIN_5, GPIO_PIN_RESET);}

/* OV2640 ID */

#define OV2640_SCCB_ID   		0X60

#define OV2640_MID				0X7FA2

#define OV2640_PID				0X2642

//PE2-SCL  PE3-SDA

#define IIC_SCL_IN {Camera_GPIO_Mode(GPIO_PIN_2, 0U);}
#define IIC_SCL_OUT {Camera_GPIO_Mode(GPIO_PIN_2, 1U);}
#define IIC_SDA_IN {Camera_GPIO_Mode(GPIO_PIN_3, 0U);}
#define IIC_SDA_OUT {Camera_GPIO_Mode(GPIO_PIN_3, 1U);}

#define IIC_SDA_SET   {HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_SET);}

#define IIC_SDA_CLR   {HAL_GPIO_WritePin(GPIOE, GPIO_PIN_3, GPIO_PIN_RESET);}

#define IIC_SCL_SET   {HAL_GPIO_WritePin(GPIOE, GPIO_PIN_2, GPIO_PIN_SET);}

#define IIC_SCL_CLR   {HAL_GPIO_WritePin(GPIOE, GPIO_PIN_2, GPIO_PIN_RESET);}

//SDA In

#define SDA_IN_R      (HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_3) == GPIO_PIN_SET)

void OV2640_DVP_GPIO_Init(void);

void OV2640_SCCB_GPIO_Init(void);

void OV2640_SCCB_Start(void);

void OV2640_SCCB_Stop(void);

void OV2640_SCCB_No_Ack(void);

UINT8 OV2640_SCCB_WR_Byte(UINT8 data);

UINT8 OV2640_SCCB_RD_Byte(void);

UINT8 OV2640_SCCB_WR_Reg(UINT8 Reg_Adr,UINT8 Reg_Val);

UINT8 OV2640_SCCB_RD_Reg(UINT8 Reg_Adr);

void OV2640_RGB565_Mode_Init(void);

/* Return zero only when all JPEG configuration writes succeeded. */
UINT8 OV2640_JPEG_Mode_Init(uint16_t width, uint16_t height, uint8_t quality);

UINT8 OV2640_Init(void);

void OV2640_JPEG_Mode(void);

void OV2640_RGB565_Mode(void);

UINT8 OV2640_OutSize_Set(UINT16 Image_width,UINT16 Image_height);

void OV2640_Speed_Set(UINT8 Pclk_Div, UINT8 Xclk_Div);

#endif
