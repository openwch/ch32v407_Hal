/**
  ******************************************************************************
  * @file    sdio.c
  * @brief   CH32V407 SD card driver (BSP layer, based on HAL_SD)
  *          - HAL_SD_MspInit: SDIO clock, pin remapping, GPIO configuration
  *          - SD_Init       : identify the card and enable the 4-bit bus
  *          - SD_ReadDisk / SD_WriteDisk: 512-byte sector read/write (polling)
  ******************************************************************************
  */

#include "sdio.h"
#include <stdio.h>
#include <string.h>

/* SD card handle */
static SD_HandleTypeDef hsd;

/* Card information (valid after initialization) */
static HAL_SD_CardInfoTypeDef g_cardInfo;

/* Staging buffer for buffers that are not 4-byte aligned
 * (the SDIO FIFO requires 4-byte aligned access) */
__attribute__((aligned(4))) static uint8_t g_alignBuf[SDIO_BLOCK_SIZE];

/**
  * @brief  Compute CLKCR.CLKDIV from the target transfer clock:
  *         SDIO_CK = HCLK / (CLKDIV + 2)
  * @retval CLKDIV (0 ~ 255)
  */
static uint32_t SDIO_TransferClockDiv(void)
{
  uint32_t hclk = HAL_RCC_GetHCLKFreq();
  uint32_t div  = (hclk + SDIO_TRANSFER_CLK_HZ - 1U) / SDIO_TRANSFER_CLK_HZ;  /* round up = CLKDIV + 2 */

  if (div < 2U)
  {
    div = 2U;
  }
  div -= 2U;

  if (div > 255U)
  {
    div = 255U;
  }

  return div;
}

/**
  * @brief  Low-level SDIO initialization (callback called inside HAL_SD_Init)
  * @param  hsd: SD handle
  * @retval None
  */
void HAL_SD_MspInit(SD_HandleTypeDef *hsd)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  (void)hsd;

  /* 1. SDIO peripheral clock (HB bus) */
  __HAL_RCC_SDIO_CLK_ENABLE();

  /* 2. GPIO clocks: PB / PC / PD and AFIO (PB2) */
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_AFIO_CLK_ENABLE();

  /* 3. Pin remapping: set AFIO_PCFR2.SDIO_RM = 1 only for the remapped group */
#if (SDIO_PIN_REMAP == SDIO_PIN_REMAP_ON)
  AFIO->PCFR2 |= AFIO_PCFR2_SDIO_RM_Msk;
#endif

  /* 4. SDIO_CK / CMD / D0~D3: alternate push-pull output, high speed */
  GPIO_InitStruct.Mode  = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull  = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

  GPIO_InitStruct.Pin = SDIO_CK_PIN;
  HAL_GPIO_Init(SDIO_CK_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = SDIO_CMD_PIN;
  HAL_GPIO_Init(SDIO_CMD_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = SDIO_D0_PIN;
  HAL_GPIO_Init(SDIO_D0_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = SDIO_D1_PIN;
  HAL_GPIO_Init(SDIO_D1_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = SDIO_D2_PIN;
  HAL_GPIO_Init(SDIO_D2_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = SDIO_D3_PIN;
  HAL_GPIO_Init(SDIO_D3_PORT, &GPIO_InitStruct);
}

/**
  * @brief  SD card initialization (card identification + 4-bit bus + transfer clock)
  * @retval 0 = success, non-zero = failure
  */
uint8_t SD_Init(void)
{
  hsd.Instance = SDIO;

  hsd.Init.ClockEdge           = SDIO_CLOCK_EDGE_RISING;
  hsd.Init.ClockBypass         = SDIO_CLOCK_BYPASS_DISABLE;
  hsd.Init.ClockPowerSave      = SDIO_CLOCK_POWER_SAVE_DISABLE;
  hsd.Init.HardwareFlowControl = SDIO_HARDWARE_FLOW_CONTROL_DISABLE;
  hsd.Init.BusWide             = SDIO_BUS_WIDTH;
  hsd.Init.ClockDiv            = SDIO_TransferClockDiv();

  /* HAL_SD_Init: identify card (low speed) -> switch bus width -> switch to transfer clock */
  if (HAL_SD_Init(&hsd) != HAL_OK)
  {
    printf("SD init err: State=%d ErrCode=0x%lx HCLK=%d Div=%d\r\n",
           (int)hsd.State, (unsigned long)hsd.ErrorCode,
           (int)HAL_RCC_GetHCLKFreq(), (int)hsd.Init.ClockDiv);
    printf("  POWER=%lx CLKCR=%lx STA=%lx RESPCMD=%lx RESP1=%lx\r\n",
           (unsigned long)SDIO->POWER, (unsigned long)SDIO->CLKCR,
           (unsigned long)SDIO->STA, (unsigned long)SDIO->RESPCMD,
           (unsigned long)SDIO->RESP1);
    return 1U;
  }

  if (HAL_SD_GetCardInfo(&hsd, &g_cardInfo) != HAL_OK)
  {
    return 2U;
  }

  return 0U;
}

/**
  * @brief  Get the SD handle
  * @retval SD_HandleTypeDef pointer
  */
SD_HandleTypeDef *SDIO_GetHandle(void)
{
  return &hsd;
}

/**
  * @brief  Get the current card state
  * @retval SD card state
  */
HAL_SD_CardStateTypeDef SDIO_GetCardState(void)
{
  return HAL_SD_GetCardState(&hsd);
}

/**
  * @brief  Get card capacity
  * @retval Capacity in MB
  */
uint32_t SDIO_GetCapacityMB(void)
{
  uint64_t capacity = (uint64_t)g_cardInfo.BlockNbr * (uint64_t)g_cardInfo.BlockSize;

  return (uint32_t)(capacity >> 20);
}

/**
  * @brief  Print card information
  * @retval None
  */
void SDIO_ShowCardInfo(void)
{
  const char *typeStr;

  if (g_cardInfo.CardType == CARD_SDHC_SDXC)
  {
    typeStr = "SDHC/SDXC";
  }
  else if (g_cardInfo.CardType == CARD_SDSC)
  {
    typeStr = "SDSC";
  }
  else
  {
    typeStr = "SECURED";
  }

  printf("Card Type    : %s\r\n", typeStr);
  printf("Card Version : %s\r\n", (g_cardInfo.CardVersion == CARD_V2_X) ? "V2.0" : "V1.0");
  printf("Card Class   : %d\r\n", (int)g_cardInfo.Class);
  printf("RCA          : %d\r\n", (int)g_cardInfo.RelCardAdd);
  printf("Block Size   : %d Byte\r\n", (int)g_cardInfo.BlockSize);
  printf("Block Count  : %d\r\n", (int)g_cardInfo.BlockNbr);
  printf("Log Block    : %d Byte x %d\r\n", (int)g_cardInfo.LogBlockSize, (int)g_cardInfo.LogBlockNbr);
  printf("Capacity     : %d MB\r\n", (int)SDIO_GetCapacityMB());
}

/**
  * @brief  Read sectors (512 bytes per sector)
  * @param  pbuf  : data buffer
  * @param  sector: start sector number
  * @param  cnt   : number of sectors
  * @retval 0 = success, non-zero = failure
  */
uint8_t SD_ReadDisk(uint8_t *pbuf, uint32_t sector, uint8_t cnt)
{
  uint32_t i;

  if ((pbuf == NULL) || (cnt == 0U))
  {
    return 1U;
  }

  if (((uint32_t)pbuf & 0x3U) == 0U)
  {
    /* Buffer is 4-byte aligned: read all sectors in one call */
    return (HAL_SD_ReadBlocks(&hsd, pbuf, sector, cnt, SDIO_TIMEOUT) == HAL_OK) ? 0U : 1U;
  }

  /* Buffer is not aligned: read each sector into the aligned staging buffer, then copy */
  for (i = 0U; i < cnt; i++)
  {
    if (HAL_SD_ReadBlocks(&hsd, g_alignBuf, sector + i, 1U, SDIO_TIMEOUT) != HAL_OK)
    {
      return 1U;
    }
    memcpy(&pbuf[i * SDIO_BLOCK_SIZE], g_alignBuf, SDIO_BLOCK_SIZE);
  }

  return 0U;
}

/**
  * @brief  Write sectors (512 bytes per sector)
  * @param  pbuf  : data buffer
  * @param  sector: start sector number
  * @param  cnt   : number of sectors
  * @retval 0 = success, non-zero = failure
  */
uint8_t SD_WriteDisk(uint8_t *pbuf, uint32_t sector, uint8_t cnt)
{
  uint32_t i;

  if ((pbuf == NULL) || (cnt == 0U))
  {
    return 1U;
  }

  if (((uint32_t)pbuf & 0x3U) == 0U)
  {
    /* Buffer is 4-byte aligned: write all sectors in one call */
    HAL_StatusTypeDef st = HAL_SD_WriteBlocks(&hsd, pbuf, sector, cnt, SDIO_TIMEOUT);

    if (st != HAL_OK)
    {
      printf("  wr err: st=%d ErrCode=0x%lx State=%d CardState=%d\r\n",
             (int)st, (unsigned long)hsd.ErrorCode, (int)hsd.State,
             (int)HAL_SD_GetCardState(&hsd));
      printf("  STA=%lx DCTRL=%lx DCOUNT=%lx CLKCR=%lx\r\n",
             (unsigned long)SDIO->STA, (unsigned long)SDIO->DCTRL,
             (unsigned long)SDIO->DCOUNT, (unsigned long)SDIO->CLKCR);
      return 1U;
    }

    return 0U;
  }

  /* Buffer is not aligned: copy into the aligned staging buffer, then write sector by sector */
  for (i = 0U; i < cnt; i++)
  {
    memcpy(g_alignBuf, &pbuf[i * SDIO_BLOCK_SIZE], SDIO_BLOCK_SIZE);

    if (HAL_SD_WriteBlocks(&hsd, g_alignBuf, sector + i, 1U, SDIO_TIMEOUT) != HAL_OK)
    {
      return 1U;
    }
  }

  return 0U;
}
