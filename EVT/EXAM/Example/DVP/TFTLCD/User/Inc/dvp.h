/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    dvp.h
  * @brief   DVP capture configuration interface.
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

#ifndef DVP_H
#define DVP_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

  /* Exported types and functions ----------------------------------------------*/
  extern DVP_HandleTypeDef hdvp;
  void MX_DVP_Init(void);

#ifdef __cplusplus
}
#endif

#endif /* DVP_H */
