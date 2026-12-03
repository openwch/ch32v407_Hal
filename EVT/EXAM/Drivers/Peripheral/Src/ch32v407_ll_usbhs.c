/**
  ******************************************************************************
  * @file    ch32v407_ll_usbhs.c
  * @author  WCH Application Team
  * @brief   USBHS LL module driver.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 Nanjing Qinheng Microelectronics Co., Ltd.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  * @note
  *   Minimal USBHS clock/PLL/UTMI bring-up used by the USBHS device and host
  *   class drivers:
  *     - enable the USBHS HB clock;
  *     - select the USBHSPLL source (HSE/25 MHz when HSE is ready,
  *       otherwise HSI/20 MHz);
  *     - start the USBHSPLL and wait for USBHS_PLLRDY;
  *     - enable the matching UTMI clock.
  *   Only LL_USBHS_Init() and LL_USBHS_DeInit() are public.
  ******************************************************************************
  */

#if defined(USE_FULL_LL_DRIVER) || defined(CH32V407)

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_ll_usbhs.h"
#include "ch32v407_ll_rcc.h"
#include "ch32v407_ll_bus.h"

#include <stddef.h>

/* Private defines -----------------------------------------------------------*/
/** @brief Number of polling iterations while waiting for USBHS_PLLRDY. */
#define LL_USBHS_PLL_LOCK_TIMEOUT     0x000FFFFFU

/** @brief CFGR2[27:26] USBHSPLLSRC: 00 = HSE, 01 = HSI. */
#define LL_USBHS_PLLSOURCE_HSE        0x00000000U
#define LL_USBHS_PLLSOURCE_HSI        (0x1U << RCC_CFGR2_USBHSPLLSRC_Pos)

/* Private compile-time checks -----------------------------------------------*/
/* The USB class cores index these registers by name, so the layout must match
   the register map exactly (device: 0xF8 bytes, host: 0x40 bytes). */
_Static_assert(sizeof(USBHSD_TypeDef) == 0xF8U, "USBHSD_TypeDef size mismatch");
_Static_assert(sizeof(USBHSH_TypeDef) == 0x40U, "USBHSH_TypeDef size mismatch");

_Static_assert(offsetof(USBHSD_TypeDef, UEP_TX_EN) == 0x10U, "USBHSD UEP_TX_EN offset mismatch");
_Static_assert(offsetof(USBHSD_TypeDef, UEP0_DMA) == 0x20U, "USBHSD UEP0_DMA offset mismatch");
_Static_assert(offsetof(USBHSD_TypeDef, UEP1_RX_DMA) == 0x24U, "USBHSD UEP1_RX_DMA offset mismatch");
_Static_assert(offsetof(USBHSD_TypeDef, UEP2_RX_DMA) == 0x28U, "USBHSD UEP2_RX_DMA offset mismatch");
_Static_assert(offsetof(USBHSD_TypeDef, UEP2_TX_DMA) == 0x44U, "USBHSD UEP2_TX_DMA offset mismatch");
_Static_assert(offsetof(USBHSD_TypeDef, UEP0_MAX_LEN) == 0x5CU, "USBHSD UEP0_MAX_LEN offset mismatch");
_Static_assert(offsetof(USBHSD_TypeDef, UEP0_RX_LEN) == 0x7CU, "USBHSD UEP0_RX_LEN offset mismatch");
_Static_assert(offsetof(USBHSD_TypeDef, UEP0_TX_LEN) == 0x9CU, "USBHSD UEP0_TX_LEN offset mismatch");
_Static_assert(offsetof(USBHSD_TypeDef, UEP1_TX_LEN) == 0xA0U, "USBHSD UEP1_TX_LEN offset mismatch");
_Static_assert(offsetof(USBHSD_TypeDef, UEP7_TX_CTRL) == 0xBAU, "USBHSD UEP7_TX_CTRL offset mismatch");
_Static_assert(offsetof(USBHSD_TypeDef, UEP1_RX_FIFO) == 0xC0U, "USBHSD UEP1_RX_FIFO offset mismatch");

_Static_assert(offsetof(USBHSH_TypeDef, CFG) == 0x00U, "USBHSH CFG offset mismatch");
_Static_assert(offsetof(USBHSH_TypeDef, CONTROL) == 0x04U, "USBHSH CONTROL offset mismatch");
_Static_assert(offsetof(USBHSH_TypeDef, RX_DMA) == 0x24U, "USBHSH RX_DMA offset mismatch");
_Static_assert(offsetof(USBHSH_TypeDef, TX_DMA) == 0x28U, "USBHSH TX_DMA offset mismatch");
_Static_assert(offsetof(USBHSH_TypeDef, PORT_CTRL) == 0x2CU, "USBHSH PORT_CTRL offset mismatch");
_Static_assert(offsetof(USBHSH_TypeDef, ROOT_BC_CTRL) == 0x3CU, "USBHSH ROOT_BC_CTRL offset mismatch");

/* Private functions ---------------------------------------------------------*/
/**
  * @brief  Return the HB clock bit of the selected USBHS controller.
  * @param  controller LL_USBHS_CONTROLLER_1 or LL_USBHS_CONTROLLER_2
  * @retval LL_HB_PERIPH_USBHS1 or LL_HB_PERIPH_USBHS2
  */
static uint32_t LL_USBHS_GetClock(uint32_t controller)
{
  return (controller == LL_USBHS_CONTROLLER_2) ? LL_HB_PERIPH_USBHS2 : LL_HB_PERIPH_USBHS1;
}

/**
  * @brief  Enable the UTMI clock of the selected USBHS controller.
  * @param  controller LL_USBHS_CONTROLLER_1 or LL_USBHS_CONTROLLER_2
  * @retval None
  */
static void LL_USBHS_EnableUTMI(uint32_t controller)
{
  if (controller == LL_USBHS_CONTROLLER_2)
  {
    LL_RCC_UTMI2_Enable();
  }
  else
  {
    LL_RCC_UTMI1_Enable();
  }
}

/**
  * @brief  Disable the UTMI clock of the selected USBHS controller.
  * @param  controller LL_USBHS_CONTROLLER_1 or LL_USBHS_CONTROLLER_2
  * @retval None
  */
static void LL_USBHS_DisableUTMI(uint32_t controller)
{
  if (controller == LL_USBHS_CONTROLLER_2)
  {
    LL_RCC_UTMI2_Disable();
  }
  else
  {
    LL_RCC_UTMI1_Disable();
  }
}

/* Exported functions --------------------------------------------------------*/
/**
  * @brief  Initialize the selected USBHS controller.
  * @param  controller LL_USBHS_CONTROLLER_1 or LL_USBHS_CONTROLLER_2
  * @retval SUCCESS if the USBHSPLL is locked, ERROR on invalid controller or
  *         PLL lock timeout
  */
ErrorStatus LL_USBHS_Init(uint32_t controller)
{
  uint32_t timeout;

  if ((controller != LL_USBHS_CONTROLLER_1) && (controller != LL_USBHS_CONTROLLER_2))
  {
    return ERROR;
  }

  /* USBHS bus clock */
  LL_HB_EnableClock(LL_USBHS_GetClock(controller));

  if (LL_RCC_USBHSPLL_IsReady() == 0U)
  {
    /* Restart the PLL from a known state before changing its source. */
    LL_RCC_USBHSPLL_Disable();

    if (LL_RCC_HSE_IsReady() != 0U)
    {
      LL_RCC_USBHSPLL_SetSource(LL_USBHS_PLLSOURCE_HSE);
      LL_RCC_USBHSPLL_SetRefClock(LL_RCC_USBHSPLL_REFCLK_25M);
    }
    else
    {
      LL_RCC_USBHSPLL_SetSource(LL_USBHS_PLLSOURCE_HSI);
      LL_RCC_USBHSPLL_SetRefClock(LL_RCC_USBHSPLL_REFCLK_20M);
    }

    LL_RCC_USBHSPLL_Enable();

    timeout = LL_USBHS_PLL_LOCK_TIMEOUT;
    while (LL_RCC_USBHSPLL_IsReady() == 0U)
    {
      if (--timeout == 0U)
      {
        return ERROR;
      }
    }
  }

  LL_USBHS_EnableUTMI(controller);

  return SUCCESS;
}

/**
  * @brief  De-initialize the selected USBHS controller.
  * @param  controller LL_USBHS_CONTROLLER_1 or LL_USBHS_CONTROLLER_2
  * @retval None
  */
void LL_USBHS_DeInit(uint32_t controller)
{
  if ((controller != LL_USBHS_CONTROLLER_1) && (controller != LL_USBHS_CONTROLLER_2))
  {
    return;
  }

  LL_USBHS_DisableUTMI(controller);
  LL_HB_DisableClock(LL_USBHS_GetClock(controller));
  /* USBHSPLL is shared by both controllers (e.g. host on USBHS1 and device on
     USBHS2); it is intentionally left running. */
}

#endif /* USE_FULL_LL_DRIVER || CH32V407 */
