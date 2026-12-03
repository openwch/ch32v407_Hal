/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_config.h
  * @brief   Camera and JPEG application configuration.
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
#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#define OV2640_Module 0U
#define OV5640_Module 1U

#ifndef CAMERA_SELECT
#define CAMERA_SELECT OV2640_Module
#endif

/* Output image size in pixels, shared by both camera selections. */
#ifndef CAMERA_JPEG_WIDTH
#define CAMERA_JPEG_WIDTH 1024U
#endif
#ifndef CAMERA_JPEG_HEIGHT
#define CAMERA_JPEG_HEIGHT 768U
#endif

/* Sensor quantization scale: 0..63; larger values reduce JPEG size/quality. */
#ifndef CAMERA_JPEG_QUALITY
#define CAMERA_JPEG_QUALITY 12U
#endif

/* DMA block length in bytes; independent of the image width. */
#define JPEG_BLOCK_BYTES 1024U
#ifndef JPEG_CAPACITY_BYTES
#define JPEG_CAPACITY_BYTES (120U * 1024U)
#endif

/* Reject unsupported hardware settings before programming the sensor. */
#if CAMERA_SELECT == OV2640_Module
#if (CAMERA_JPEG_WIDTH == 0U) || (CAMERA_JPEG_WIDTH > 1600U) || \
    (CAMERA_JPEG_HEIGHT == 0U) || (CAMERA_JPEG_HEIGHT > 1200U) || \
    ((CAMERA_JPEG_WIDTH % 4U) != 0U) || ((CAMERA_JPEG_HEIGHT % 4U) != 0U)
#error OV2640_dimensions_must_be_nonzero_multiples_of_4_within_1600_by_1200
#endif
#elif CAMERA_SELECT == OV5640_Module
#if (CAMERA_JPEG_WIDTH > 2592U) || (CAMERA_JPEG_HEIGHT > 1944U) || \
    (CAMERA_JPEG_WIDTH * 32U < 2616U) || (CAMERA_JPEG_HEIGHT * 32U < 1952U) || \
    ((CAMERA_JPEG_WIDTH % 8U) != 0U) || ((CAMERA_JPEG_HEIGHT % 8U) != 0U)
#error OV5640_JPEG_dimensions_must_fit_the_sensor_32x_scaler_and_be_multiples_of_8
#endif
#else
#error Unsupported_CAMERA_SELECT
#endif
#if CAMERA_JPEG_QUALITY > 63U
#error CAMERA_JPEG_QUALITY_must_be_in_the_range_0_to_63
#endif
#if (JPEG_CAPACITY_BYTES < JPEG_BLOCK_BYTES) || ((JPEG_CAPACITY_BYTES % JPEG_BLOCK_BYTES) != 0U)
#error JPEG_CAPACITY_BYTES_must_contain_an_integral_number_of_DMA_blocks
#endif

#endif /* APP_CONFIG_H */
