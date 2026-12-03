/**
  ******************************************************************************
  * @file    norflash.c
  * @brief   CH32V407 NOR FLASH driver (BSP layer, based on HAL_NOR)
  *          - HAL_NOR_MspInit  : FSMC clock and NOR bus GPIO configuration
  *          - HAL_NOR_MspWait  : bounded poll of the RY/BY# signal (PD6)
  *          - NORFLASH_Init    : HAL_NOR_Init (Bank1/NE1, 16-bit, multiplexed
  *                               address/data bus, read and write sharing one
  *                               timing set) plus device ID read back
  *          - NORFLASH_EraseBlock / NORFLASH_WriteHalfWords /
  *            NORFLASH_ReadHalfWords : device access with status polling
  *
  *          All offsets used by this driver are byte offsets from the FSMC
  *          bank1 base address (0x60000000).
  ******************************************************************************
  */

#include "norflash.h"
#include <stddef.h>

/* ----------------------------------------------------------------------------
 * FSMC Bank1 NOR/SRAM sub bank 1 pins (default mapping, same as the official
 * EXAM/FSMC/NORFLASH example)
 *   FSMC_NOE   -> PD4                NOR OE#
 *   FSMC_NWE   -> PD5                NOR WE#
 *   FSMC_NE1   -> PD7                NOR CE#
 *   FSMC_NADV  -> PB7                address latch enable (multiplexed bus)
 *   address/data bus -> PD14 / PD15 / PD0 / PD1 / PE7..PE11 /
 *                       PB11..PB14 / PD8 / PD9 / PD10
 *   A16..A18   -> PD11 / PD12 / PD13
 *   A19..A22   -> PE3 / PE4 / PE5 / PE6
 * ---------------------------------------------------------------------------- */
#define NORFLASH_PORT_D         GPIOD
#define NORFLASH_PINS_D         (GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_4 | GPIO_PIN_5 |  \
                                 GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | \
                                 GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13 |            \
                                 GPIO_PIN_14 | GPIO_PIN_15)

#define NORFLASH_PORT_E         GPIOE
#define NORFLASH_PINS_E         (GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 |  \
                                 GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | \
                                 GPIO_PIN_11)

#define NORFLASH_PORT_B         GPIOB
#define NORFLASH_PINS_B         (GPIO_PIN_7 | GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14)

/* RY/BY# (FSMC_NWAIT): GPIO input, the FSMC wait signal itself stays disabled */
#define NORFLASH_RB_PORT        GPIOD
#define NORFLASH_RB_PIN         GPIO_PIN_6

/* upper bound of the RY/BY# poll inside HAL_NOR_MspWait (defensive: the DQ6/DQ7
 * status polling of HAL_NOR_GetStatus performs the real completion check) */
#define NORFLASH_MSP_WAIT_POLL  (0x10000UL)

/* Data lines in D0..D15 order, used by the bring-up pin level check */
typedef struct
{
  GPIO_TypeDef *port;
  uint16_t      pin;
} NORFLASH_BusPinTypeDef;

static const NORFLASH_BusPinTypeDef g_dataPins[16] =
{
  { GPIOD, GPIO_PIN_14 },   /* D0  */
  { GPIOD, GPIO_PIN_15 },   /* D1  */
  { GPIOD, GPIO_PIN_0  },   /* D2  */
  { GPIOD, GPIO_PIN_1  },   /* D3  */
  { GPIOE, GPIO_PIN_7  },   /* D4  */
  { GPIOE, GPIO_PIN_8  },   /* D5  */
  { GPIOE, GPIO_PIN_9  },   /* D6  */
  { GPIOE, GPIO_PIN_10 },   /* D7  */
  { GPIOE, GPIO_PIN_11 },   /* D8  */
  { GPIOB, GPIO_PIN_11 },   /* D9  */
  { GPIOB, GPIO_PIN_12 },   /* D10 */
  { GPIOB, GPIO_PIN_13 },   /* D11 */
  { GPIOB, GPIO_PIN_14 },   /* D12 */
  { GPIOD, GPIO_PIN_8  },   /* D13 */
  { GPIOD, GPIO_PIN_9  },   /* D14 */
  { GPIOD, GPIO_PIN_10 },   /* D15 */
};

static NOR_HandleTypeDef         g_hnor;
static FMC_NORSRAM_TimingTypeDef g_rwTiming;
static NOR_IDTypeDef             g_id;
static NORFLASH_InfoTypeDef      g_info;

/* Private function prototypes ------------------------------------------------*/
static uint8_t NORFLASH_Configure(uint32_t bank, uint32_t muxValue);
static uint8_t NORFLASH_WaitReady(uint32_t offset, uint32_t timeoutMs);
static void    NORFLASH_RawProbe(void);
static void    NORFLASH_BusCheck(void);

/**
  * @brief  NOR bus GPIO configuration
  * @note   Called back by HAL_NOR_Init
  * @param  hnor: NOR handle
  * @retval None
  */
void HAL_NOR_MspInit(NOR_HandleTypeDef *hnor)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  (void)hnor;

  /* 1. FSMC peripheral clock (HB bus), the AFIO block and the clocks of the
   *    NOR ports */
  __HAL_RCC_FSMC_CLK_ENABLE();
  __HAL_RCC_AFIO_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* 2. Keep the FSMC on its default pin mapping and make sure that NADV is
   *    output on PB7: a multiplexed bus needs the address latch enable,
   *    otherwise the device never receives A0..A15 */
  AFIO->PCFR2 &= ~(AFIO_PCFR2_FSMC_NADV_Msk | AFIO_PCFR2_FSMC_RM_Msk);

  /* 3. FSMC address/data/control lines: alternate function push-pull */
  GPIO_InitStruct.Mode  = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull  = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

  GPIO_InitStruct.Pin = NORFLASH_PINS_D;
  HAL_GPIO_Init(NORFLASH_PORT_D, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = NORFLASH_PINS_E;
  HAL_GPIO_Init(NORFLASH_PORT_E, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = NORFLASH_PINS_B;
  HAL_GPIO_Init(NORFLASH_PORT_B, &GPIO_InitStruct);

  /* 4. RY/BY# as floating input (polled as a GPIO) */
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Pin  = NORFLASH_RB_PIN;
  HAL_GPIO_Init(NORFLASH_RB_PORT, &GPIO_InitStruct);
}

/**
  * @brief  Wait for the NOR ready/busy signal
  * @note   Called by HAL_NOR_GetStatus. RY/BY# low means "busy"; the poll is
  *         bounded so that a missing RY/BY# connection can not stall the
  *         transfer, the DQ6/DQ7 polling inside HAL_NOR_GetStatus is the
  *         authoritative completion check.
  * @param  hnor: NOR handle
  * @param  Timeout: HAL timeout value (ms) or HAL_MAX_DELAY
  * @retval None
  */
void HAL_NOR_MspWait(NOR_HandleTypeDef *hnor, uint32_t Timeout)
{
  uint32_t poll = (Timeout > NORFLASH_MSP_WAIT_POLL) ? NORFLASH_MSP_WAIT_POLL : Timeout;

  (void)hnor;

  while ((HAL_GPIO_ReadPin(NORFLASH_RB_PORT, NORFLASH_RB_PIN) == GPIO_PIN_RESET) && (poll != 0U))
  {
    poll--;
  }
}

/**
  * @brief  Wait until the running program/erase operation has finished
  * @param  offset: byte offset of the operated cell (used for DQ6/DQ7 polling)
  * @param  timeoutMs: operation timeout in milliseconds
  * @retval 0 = ready, non-zero = timeout or error
  */
static uint8_t NORFLASH_WaitReady(uint32_t offset, uint32_t timeoutMs)
{
  HAL_NOR_StatusTypeDef status;

  status = HAL_NOR_GetStatus(&g_hnor, NORFLASH_BASE_ADDR + offset, timeoutMs);

  return (status == HAL_NOR_STATUS_SUCCESS) ? 0U : ((status == HAL_NOR_STATUS_TIMEOUT) ? 1U : 2U);
}

/**
  * @brief  Apply one bus configuration and run HAL_NOR_Init
  * @param  bank: FSMC_NORSRAM_BANK1 .. FSMC_NORSRAM_BANK4
  * @param  muxValue: FSMC_DATA_ADDRESS_MUX_ENABLE / FSMC_DATA_ADDRESS_MUX_DISABLE
  * @retval HAL_NOR_Init status
  */
static uint8_t NORFLASH_Configure(uint32_t bank, uint32_t muxValue)
{
  /* Control configuration: selected bank, NOR memory, 16-bit bus,
   * asynchronous accesses in extended mode so that read and write share one
   * timing set */
  g_hnor.Instance = FSMC_Bank1;
  g_hnor.Extended = FSMC_Bank1E;

  g_hnor.Init.NSBank             = bank;
  g_hnor.Init.DataAddressMux     = muxValue;
  g_hnor.Init.MemoryType         = FSMC_MEMORY_TYPE_NOR;
  g_hnor.Init.MemoryDataWidth    = FSMC_NORSRAM_MEM_BUS_WIDTH_16;
  g_hnor.Init.BurstAccessMode    = FSMC_BURST_ACCESS_MODE_DISABLE;
  g_hnor.Init.WaitSignalPolarity = FSMC_WAIT_SIGNAL_POLARITY_LOW;
  g_hnor.Init.WrapMode           = FSMC_WRAP_MODE_DISABLE;
  g_hnor.Init.WaitSignalActive   = FSMC_WAIT_TIMING_BEFORE_WS;
  g_hnor.Init.WriteOperation     = FSMC_WRITE_OPERATION_ENABLE;
  g_hnor.Init.WaitSignal         = FSMC_WAIT_SIGNAL_DISABLE;
  g_hnor.Init.ExtendedMode       = FSMC_EXTENDED_MODE_ENABLE;
  g_hnor.Init.AsynchronousWait   = FSMC_ASYNCHRONOUS_WAIT_DISABLE;
  g_hnor.Init.WriteBurst         = FSMC_WRITE_BURST_DISABLE;
  g_hnor.Init.ContinuousClock    = FSMC_CONTINUOUS_CLOCK_SYNC_ONLY;

  /* Read/write timing (shared, as in the official example) */
  g_rwTiming.AddressSetupTime      = NORFLASH_ADDR_SETUP_TIME;
  g_rwTiming.AddressHoldTime       = NORFLASH_ADDR_HOLD_TIME;
  g_rwTiming.DataSetupTime         = NORFLASH_DATA_SETUP_TIME;
  g_rwTiming.BusTurnAroundDuration = NORFLASH_BUS_TURNAROUND;
  g_rwTiming.CLKDivision           = NORFLASH_CLK_DIVISION;
  g_rwTiming.DataLatency           = NORFLASH_DATA_LATENCY;
  g_rwTiming.AccessMode            = FSMC_ACCESS_MODE_C;

  /* The HAL only invokes the MspInit callback while the handle is in the reset
   * state, calling it here keeps the bus pins configured on every call */
  HAL_NOR_MspInit(&g_hnor);

  return (uint8_t)HAL_NOR_Init(&g_hnor, &g_rwTiming, &g_rwTiming);
}

/**
  * @brief  Raw bus probe used for bring-up diagnostics
  * @note   Plain half word accesses with the JEDEC CFI query command and the
  *         AMD/Fujitsu autoselect sequence (address and data constants are the
  *         ones used by ch32v407_hal_nor.c). 'Q','R','Y' = 0x51/0x52/0x59 at
  *         CFI words 0x10..0x12 prove that the bus works and that a CFI capable
  *         device is answering.
  * @retval None
  */
static void NORFLASH_RawProbe(void)
{
  volatile uint16_t *base = (volatile uint16_t *)NORFLASH_BASE_ADDR;

  /* The first access after the NOR/SRAM bank has been enabled can still return
   * an invalid word, the address latch of the multiplexed bus is not settled
   * yet. The CFI query is therefore issued twice and the first answer is only
   * kept as a diagnostic value. */
  base[0x0055] = (uint16_t)0x0098U;
  g_info.cfiFirst = (uint32_t)base[0x10];
  base[0] = (uint16_t)0x00F0U;
  base[0] = (uint16_t)0x00FFU;

  /* CFI query: command 0x0098 at word address 0x0055 */
  base[0x0055] = (uint16_t)0x0098U;
  g_info.cfiQ          = base[0x10];
  g_info.cfiR          = base[0x11];
  g_info.cfiY          = base[0x12];
  g_info.cfiCommandSet = base[0x13];
  base[0] = (uint16_t)0x00F0U;      /* read/reset, AMD/Fujitsu */
  base[0] = (uint16_t)0x00FFU;      /* read array, Intel/Sharp */

  /* Autoselect: 0x00AA / 0x0055 / 0x0090 at word addresses 0x0555 / 0x02AA */
  base[0x0555] = (uint16_t)0x00AAU;
  base[0x02AA] = (uint16_t)0x0055U;
  base[0x0555] = (uint16_t)0x0090U;
  g_info.rawManufacturer = base[0];
  g_info.rawDevice       = base[1];
  base[0] = (uint16_t)0x00F0U;
  base[0] = (uint16_t)0x00FFU;
}

/**
  * @brief  Read the 16 data lines as plain GPIOs with the given pull setting
  * @param  pull: GPIO_PULLUP or GPIO_PULLDOWN
  * @retval bit i holds the level of data line Di
  */
static uint16_t NORFLASH_ReadDataPins(uint32_t pull)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  uint16_t value = 0U;
  uint8_t  i;

  /* input mode detaches the pin from the FSMC output driver */
  GPIO_InitStruct.Mode  = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull  = pull;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

  for (i = 0U; i < 16U; i++)
  {
    GPIO_InitStruct.Pin = g_dataPins[i].pin;
    HAL_GPIO_Init(g_dataPins[i].port, &GPIO_InitStruct);
  }

  for (i = 0U; i < 16U; i++)
  {
    if (HAL_GPIO_ReadPin(g_dataPins[i].port, g_dataPins[i].pin) == GPIO_PIN_SET)
    {
      value |= (uint16_t)(1U << i);
    }
  }

  return value;
}

/**
  * @brief  Bring-up check of the data bus wiring
  * @note   If nothing drives the bus the read level follows the configured
  *         pull (0xFFFF with pull-up, 0x0000 with pull-down). A level that
  *         does not follow the pull means that the line is held by external
  *         circuitry, the same value for both pulls means that the bus is
  *         floating.
  * @retval None
  */
static void NORFLASH_BusCheck(void)
{
  g_info.busPullUp   = (uint32_t)NORFLASH_ReadDataPins(GPIO_PULLUP);
  g_info.busPullDown = (uint32_t)NORFLASH_ReadDataPins(GPIO_PULLDOWN);
}

/**
  * @brief  Initialize the NOR FLASH device
  * @note   The configured address/data multiplexing is tried first, then the
  *         alternative setting, so that both multiplexed and non multiplexed
  *         boards can be brought up. Diagnostic values are stored in the device
  *         information structure.
  * @retval 0 = success, 1 = no usable bus configuration, 3 = ID read failed,
  *         4 = return to read mode failed
  */
uint8_t NORFLASH_Init(void)
{
  uint32_t muxList[2];
  uint8_t  i;

  g_info.capacityBytes = NORFLASH_SIZE_BYTES;
  g_info.blockSize     = NORFLASH_BLOCK_SIZE;
  g_info.commandSet    = 0U;
  g_info.initStatus    = (uint32_t)HAL_ERROR;

  /* 1. Try the configured mapping first, then the alternative one */
  muxList[0] = NORFLASH_DATA_ADDRESS_MUX;
  muxList[1] = (NORFLASH_DATA_ADDRESS_MUX == FSMC_DATA_ADDRESS_MUX_ENABLE) ?
               FSMC_DATA_ADDRESS_MUX_DISABLE : FSMC_DATA_ADDRESS_MUX_ENABLE;

  for (i = 0U; i < 2U; i++)
  {
    g_info.muxUsed       = muxList[i];
    g_info.initStatus    = (uint32_t)NORFLASH_Configure(FSMC_NORSRAM_BANK1, muxList[i]);
    g_info.halCommandSet = g_hnor.CommandSet;

    /* HAL_NOR_Init reads the CFI command set word right after it has enabled the
     * bank, that access is the first one on the bus, so its answer is verified
     * by the warm probe below instead of relying on the return value */
    NORFLASH_RawProbe();

    if ((g_info.cfiR == NORFLASH_CFI_R) && (g_info.cfiY == NORFLASH_CFI_Y) &&
        ((g_info.cfiCommandSet == NORFLASH_CMD_SET_AMD_FUJITSU) ||
         (g_info.cfiCommandSet == NORFLASH_CMD_SET_INTEL_SHARP)))
    {
      /* hand the detected command set over to the HAL driver */
      g_info.commandSet = g_info.cfiCommandSet;
      g_hnor.CommandSet = g_info.cfiCommandSet;

      break;
    }
  }

  if (g_info.commandSet == 0U)
  {
    /* bring-up diagnostics: check the data bus wiring before giving up */
    NORFLASH_BusCheck();

    return 1U;
  }

  /* 3. Read the manufacturer and device codes */
  if (HAL_NOR_Read_ID(&g_hnor, &g_id) != HAL_OK)
  {
    return 3U;
  }

  g_info.manufacturer = g_id.Manufacturer_Code;
  g_info.device1      = g_id.Device_Code1;
  g_info.device2      = g_id.Device_Code2;
  g_info.device3      = g_id.Device_Code3;

  /* 4. Back to read mode for normal accesses */
  if (HAL_NOR_ReturnToReadMode(&g_hnor) != HAL_OK)
  {
    return 4U;
  }

  return 0U;
}

/**
  * @brief  Get the device information
  * @retval pointer to the device information
  */
const NORFLASH_InfoTypeDef *NORFLASH_GetInfo(void)
{
  return &g_info;
}

/**
  * @brief  Get the name of the detected command set
  * @retval command set name
  */
const char *NORFLASH_GetCommandSetName(void)
{
  if (g_info.commandSet == NORFLASH_CMD_SET_AMD_FUJITSU)
  {
    return "AMD/Fujitsu";
  }

  if (g_info.commandSet == NORFLASH_CMD_SET_INTEL_SHARP)
  {
    return "Intel/Sharp";
  }

  return "unknown";
}

/**
  * @brief  Erase the block that contains the given address
  * @param  offset: byte offset from the bank base address
  * @retval 0 = success, 1 = address range error, 2 = erase command failed,
  *         3 = erase timeout/error, 4 = return to read mode failed
  */
uint8_t NORFLASH_EraseBlock(uint32_t offset)
{
  if ((offset + NORFLASH_BLOCK_SIZE) > NORFLASH_SIZE_BYTES)
  {
    return 1U;
  }

  /* HAL_NOR_Erase_Block issues the erase command at (BlockAddress + Address) */
  if (HAL_NOR_Erase_Block(&g_hnor, offset, NORFLASH_BASE_ADDR) != HAL_OK)
  {
    return 2U;
  }

  if (NORFLASH_WaitReady(offset, NORFLASH_BLOCK_ERASE_TIMEOUT) != 0U)
  {
    return 3U;
  }

  if (HAL_NOR_ReturnToReadMode(&g_hnor) != HAL_OK)
  {
    return 4U;
  }

  return 0U;
}

/**
  * @brief  Write half words (the target block must be erased beforehand)
  * @param  offset: byte offset from the bank base address
  * @param  pBuf  : source buffer
  * @param  count : number of half words
  * @retval 0 = success, 1 = parameter error, 2 = program command failed,
  *         3 = program timeout/error, 4 = return to read mode failed
  */
uint8_t NORFLASH_WriteHalfWords(uint32_t offset, const uint16_t *pBuf, uint32_t count)
{
  uint32_t i;
  uint32_t addr;

  if ((pBuf == NULL) || (count == 0U) ||
      ((offset + (count * 2U)) > NORFLASH_SIZE_BYTES))
  {
    return 1U;
  }

  for (i = 0U; i < count; i++)
  {
    addr = NORFLASH_BASE_ADDR + offset + (2U * i);

    /* HAL_NOR_Program works on an absolute device address */
    if (HAL_NOR_Program(&g_hnor, (uint32_t *)addr, (uint16_t *)&pBuf[i]) != HAL_OK)
    {
      return 2U;
    }

    if (NORFLASH_WaitReady(offset + (2U * i), NORFLASH_PROGRAM_TIMEOUT) != 0U)
    {
      return 3U;
    }
  }

  if (HAL_NOR_ReturnToReadMode(&g_hnor) != HAL_OK)
  {
    return 4U;
  }

  return 0U;
}

/**
  * @brief  Read half words
  * @param  offset: byte offset from the bank base address
  * @param  pBuf  : destination buffer
  * @param  count : number of half words
  * @retval 0 = success, 1 = parameter error, 2 = read failed
  */
uint8_t NORFLASH_ReadHalfWords(uint32_t offset, uint16_t *pBuf, uint32_t count)
{
  if ((pBuf == NULL) || (count == 0U) ||
      ((offset + (count * 2U)) > NORFLASH_SIZE_BYTES))
  {
    return 1U;
  }

  /* HAL_NOR_ReadBuffer works on an absolute device address */
  if (HAL_NOR_ReadBuffer(&g_hnor, NORFLASH_BASE_ADDR + offset, pBuf, count) != HAL_OK)
  {
    return 2U;
  }

  return 0U;
}

/**
  * @brief  Put the device back into read mode
  * @retval 0 = success, non-zero = failure
  */
uint8_t NORFLASH_Reset(void)
{
  return (HAL_NOR_ReturnToReadMode(&g_hnor) == HAL_OK) ? 0U : 1U;
}

/**
  * @brief  Get the ready/busy state of the device (RY/BY# pin, PD6)
  * @retval 1 = ready, 0 = busy
  */
uint8_t NORFLASH_IsReady(void)
{
  return (HAL_GPIO_ReadPin(NORFLASH_RB_PORT, NORFLASH_RB_PIN) == GPIO_PIN_SET) ? 1U : 0U;
}

/**
  * @brief  Get the NOR handle
  * @retval pointer to NOR_HandleTypeDef
  */
NOR_HandleTypeDef *NORFLASH_GetHandle(void)
{
  return &g_hnor;
}
