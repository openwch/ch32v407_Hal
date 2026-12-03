/**
  ******************************************************************************
  * @file    sram.c
  * @brief   CH32V407 external SRAM driver (BSP layer, based on HAL_SRAM)
  *          - HAL_SRAM_MspInit : FSMC clock and SRAM bus GPIO configuration
  *          - SRAM_Init        : HAL_SRAM_Init (Bank1/NE1, 16-bit, multiplexed
  *                               address/data bus, asynchronous mode A)
  *          - SRAM_WriteHalfWords / SRAM_ReadHalfWords : HAL_SRAM block access
  *
  *          All offsets used by this driver are byte offsets from the FSMC
  *          bank1 base address (0x60000000).
  ******************************************************************************
  */

#include "sram.h"
#include <stddef.h>

/* ----------------------------------------------------------------------------
 * FSMC Bank1 NOR/SRAM sub bank 1 pins (default mapping, same as the official
 * EXAM/FSMC/SRAM example)
 *   FSMC_NE1   -> PD7                SRAM CE#
 *   FSMC_NOE   -> PD4                SRAM OE#
 *   FSMC_NWE   -> PD5                SRAM WE#
 *   FSMC_NADV  -> PB7                address latch enable (multiplexed bus)
 *   FSMC_NBL0  -> PE0                SRAM LB#
 *   FSMC_NBL1  -> PE1                SRAM UB#
 *   address/data bus -> PD14 / PD15 / PD0 / PD1 / PE7..PE11 /
 *                       PB11..PB14 / PD8 / PD9 / PD10
 *   A16..A17   -> PD11 / PD12
 * ---------------------------------------------------------------------------- */
#define SRAM_PORT_D         GPIOD
#define SRAM_PINS_D         (GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_4 | GPIO_PIN_5 |  \
                             GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | \
                             GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_14 | GPIO_PIN_15)

#define SRAM_PORT_E         GPIOE
#define SRAM_PINS_E         (GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_7 | GPIO_PIN_8 |  \
                             GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11)

#define SRAM_PORT_B         GPIOB
#define SRAM_PINS_B         (GPIO_PIN_7 | GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14)

static SRAM_HandleTypeDef         g_hsram;
static FMC_NORSRAM_TimingTypeDef  g_readTiming;
static FMC_NORSRAM_TimingTypeDef  g_writeTiming;

/**
  * @brief  SRAM bus GPIO configuration
  * @note   Called back by HAL_SRAM_Init
  * @param  hsram: SRAM handle
  * @retval None
  */
void HAL_SRAM_MspInit(SRAM_HandleTypeDef *hsram)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  (void)hsram;

  /* 1. FSMC peripheral clock (HB bus), the AFIO block and the clocks of the
   *    SRAM ports */
  __HAL_RCC_FSMC_CLK_ENABLE();
  __HAL_RCC_AFIO_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();

  /* 2. The FSMC stays on its default pin mapping: NADV is output on PB7, which
   *    is required by the multiplexed bus to latch A0..A15 into the device,
   *    the official example does not perform any FSMC pin remapping either */

  /* 3. FSMC address/data/control lines: alternate function push-pull */
  GPIO_InitStruct.Mode  = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull  = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;

  GPIO_InitStruct.Pin = SRAM_PINS_D;
  HAL_GPIO_Init(SRAM_PORT_D, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = SRAM_PINS_E;
  HAL_GPIO_Init(SRAM_PORT_E, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = SRAM_PINS_B;
  HAL_GPIO_Init(SRAM_PORT_B, &GPIO_InitStruct);
}

/**
  * @brief  De-initialize the SRAM bus GPIO configuration
  * @note   Called back by HAL_SRAM_DeInit
  * @param  hsram: SRAM handle
  * @retval None
  */
void HAL_SRAM_MspDeInit(SRAM_HandleTypeDef *hsram)
{
  (void)hsram;

  HAL_GPIO_DeInit(SRAM_PORT_D, SRAM_PINS_D);
  HAL_GPIO_DeInit(SRAM_PORT_E, SRAM_PINS_E);
  HAL_GPIO_DeInit(SRAM_PORT_B, SRAM_PINS_B);

  __HAL_RCC_FSMC_CLK_DISABLE();
}

/**
  * @brief  Initialize the external SRAM
  * @note   FSMC bank1/NE1, SRAM memory type, 16-bit data bus, address/data
  *         multiplexing enabled, asynchronous mode A, one timing set for read
  *         and write (extended mode disabled)
  * @retval 0 = success, 1 = HAL_SRAM_Init failed
  */
uint8_t SRAM_Init(void)
{
  /* Control configuration */
  g_hsram.Instance = FSMC_Bank1;
  g_hsram.Extended = FSMC_Bank1E;

  g_hsram.Init.NSBank             = FSMC_NORSRAM_BANK1;
  g_hsram.Init.DataAddressMux     = FSMC_DATA_ADDRESS_MUX_ENABLE;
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

  /* The FSMC write FIFO delays the completion of the external write; a read
   * issued right after a write can then return the previous content. Keep it
   * disabled so that every write is visible to the following read. */
#if defined(FSMC_WRITE_FIFO_DISABLE)
  g_hsram.Init.WriteFifo          = FSMC_WRITE_FIFO_DISABLE;
#endif

  /* Read timing and write timing are separated (FSMC extended mode), the
   * values are the ones of the official EXAM/FSMC/SRAM example */
  g_readTiming.AddressSetupTime      = SRAM_READ_ADDR_SETUP_TIME;
  g_readTiming.AddressHoldTime       = SRAM_READ_ADDR_HOLD_TIME;
  g_readTiming.DataSetupTime         = SRAM_READ_DATA_SETUP_TIME;
  g_readTiming.BusTurnAroundDuration = SRAM_READ_BUS_TURNAROUND;
  g_readTiming.CLKDivision           = SRAM_CLK_DIVISION;
  g_readTiming.DataLatency           = SRAM_DATA_LATENCY;
  g_readTiming.AccessMode            = FSMC_ACCESS_MODE_A;

  g_writeTiming.AddressSetupTime      = SRAM_WRITE_ADDR_SETUP_TIME;
  g_writeTiming.AddressHoldTime       = SRAM_WRITE_ADDR_HOLD_TIME;
  g_writeTiming.DataSetupTime         = SRAM_WRITE_DATA_SETUP_TIME;
  g_writeTiming.BusTurnAroundDuration = SRAM_WRITE_BUS_TURNAROUND;
  g_writeTiming.CLKDivision           = SRAM_CLK_DIVISION;
  g_writeTiming.DataLatency           = SRAM_DATA_LATENCY;
  g_writeTiming.AccessMode            = FSMC_ACCESS_MODE_A;

  return (HAL_SRAM_Init(&g_hsram, &g_readTiming, &g_writeTiming) == HAL_OK) ? 0U : 1U;
}

/**
  * @brief  Write half words to the SRAM
  * @param  offset: byte offset from the bank base address
  * @param  pBuf  : source buffer
  * @param  count : number of half words
  * @retval 0 = success, 1 = parameter error, 2 = HAL transfer failed
  */
uint8_t SRAM_WriteHalfWords(uint32_t offset, const uint16_t *pBuf, uint32_t count)
{
  if ((pBuf == NULL) || (count == 0U) || ((offset & 3U) != 0U) ||
      (offset > SRAM_SIZE_BYTES) || (count > ((SRAM_SIZE_BYTES - offset) / 2U)))
  {
    return 1U;
  }

  /* HAL_SRAM_Write_16b works on an absolute device address */
  if (HAL_SRAM_Write_16b(&g_hsram, (uint32_t *)(SRAM_BASE_ADDR + offset),
                         (uint16_t *)pBuf, count) != HAL_OK)
  {
    return 2U;
  }

  return 0U;
}

/**
  * @brief  Read half words from the SRAM
  * @param  offset: byte offset from the bank base address
  * @param  pBuf  : destination buffer
  * @param  count : number of half words
  * @retval 0 = success, 1 = parameter error, 2 = HAL transfer failed
  */
uint8_t SRAM_ReadHalfWords(uint32_t offset, uint16_t *pBuf, uint32_t count)
{
  if ((pBuf == NULL) || (count == 0U) || ((offset & 3U) != 0U) ||
      (offset > SRAM_SIZE_BYTES) || (count > ((SRAM_SIZE_BYTES - offset) / 2U)))
  {
    return 1U;
  }

  /* HAL_SRAM_Read_16b works on an absolute device address */
  if (HAL_SRAM_Read_16b(&g_hsram, (uint32_t *)(SRAM_BASE_ADDR + offset),
                        pBuf, count) != HAL_OK)
  {
    return 2U;
  }

  return 0U;
}

/**
  * @brief  Get the HAL SRAM state
  * @retval HAL_SRAM_STATE_xxx
  */
HAL_SRAM_StateTypeDef SRAM_GetState(void)
{
  return HAL_SRAM_GetState(&g_hsram);
}

/**
  * @brief  Get the SRAM handle
  * @retval pointer to SRAM_HandleTypeDef
  */
SRAM_HandleTypeDef *SRAM_GetHandle(void)
{
  return &g_hsram;
}
