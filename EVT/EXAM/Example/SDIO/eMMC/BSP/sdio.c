/**
  ******************************************************************************
  * @file    sdio.c
  * @brief   CH32V407 eMMC 驱动（BSP 层，基于 HAL_MMC）
  *          - HAL_MMC_MspInit：SDIO 时钟、引脚重映射、GPIO 配置（重映射组 D0~D7）
  *          - EMMC_Init      ：识别卡并使能 8 位总线
  *          - EMMC_ReadDisk / EMMC_WriteDisk：按 512 字节扇区读写（轮询方式）
  ******************************************************************************
  */

#include "sdio.h"
#include <stdio.h>
#include <string.h>

/* eMMC 句柄 */
static MMC_HandleTypeDef hmmc;

/* 卡信息（初始化后有效） */
static HAL_MMC_CardInfoTypeDef g_cardInfo;

/* 非 4 字节对齐缓冲区的中转缓冲（SDIO FIFO 要求 4 字节对齐访问） */
__attribute__((aligned(4))) static uint8_t g_alignBuf[EMMC_BLOCK_SIZE];

/**
  * @brief  由传输时钟目标值反算 CLKCR.CLKDIV：SDIO_CK = HCLK / (CLKDIV + 2)
  * @retval CLKDIV（0 ~ 255）
  */
static uint32_t EMMC_TransferClockDiv(void)
{
  uint32_t hclk = HAL_RCC_GetHCLKFreq();
  uint32_t div  = (hclk + EMMC_TRANSFER_CLK_HZ - 1U) / EMMC_TRANSFER_CLK_HZ;  /* 向上取整 = CLKDIV + 2 */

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
  * @brief  SDIO 底层初始化（HAL_MMC_Init 内部回调）
  * @param  hmmc: eMMC 句柄
  * @retval None
  */
void HAL_MMC_MspInit(MMC_HandleTypeDef *hmmc)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  (void)hmmc;

  /* 1. SDIO 外设时钟（HB 总线） */
  __HAL_RCC_SDIO_CLK_ENABLE();

  /* 2. GPIO 时钟：PA / PB / PC / PD 及 AFIO（重映射寄存器） */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_AFIO_CLK_ENABLE();

  /* 3. 引脚重映射：重映射组需要置 AFIO_PCFR2.SDIO_RM = 1 */
#if (EMMC_PIN_REMAP == EMMC_PIN_REMAP_ON)
  AFIO->PCFR2 |= AFIO_PCFR2_SDIO_RM_Msk;
#endif

  /* 4. SDIO_CK / CMD / D0~D7：复用推挽输出 + 高速（与官方 eMMC 例程一致） */
  GPIO_InitStruct.Mode  = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull  = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

  GPIO_InitStruct.Pin = EMMC_CK_PIN;
  HAL_GPIO_Init(EMMC_CK_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = EMMC_CMD_PIN;
  HAL_GPIO_Init(EMMC_CMD_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = EMMC_D0_PIN;
  HAL_GPIO_Init(EMMC_D0_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = EMMC_D1_PIN;
  HAL_GPIO_Init(EMMC_D1_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = EMMC_D2_PIN;
  HAL_GPIO_Init(EMMC_D2_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = EMMC_D3_PIN;
  HAL_GPIO_Init(EMMC_D3_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = EMMC_D4_PIN;
  HAL_GPIO_Init(EMMC_D4_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = EMMC_D5_PIN;
  HAL_GPIO_Init(EMMC_D5_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = EMMC_D6_PIN;
  HAL_GPIO_Init(EMMC_D6_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = EMMC_D7_PIN;
  HAL_GPIO_Init(EMMC_D7_PORT, &GPIO_InitStruct);
}

/**
  * @brief  eMMC 初始化（识别卡 + 8 位总线 + 传输时钟）
  * @retval 0 = 成功，非 0 = 失败
  */
uint8_t EMMC_Init(void)
{
  hmmc.Instance = SDIO;

  hmmc.Init.ClockEdge           = SDIO_CLOCK_EDGE_RISING;
  hmmc.Init.ClockBypass         = SDIO_CLOCK_BYPASS_DISABLE;
  hmmc.Init.ClockPowerSave      = SDIO_CLOCK_POWER_SAVE_DISABLE;
  hmmc.Init.HardwareFlowControl = SDIO_HARDWARE_FLOW_CONTROL_ENABLE;
  hmmc.Init.BusWide             = EMMC_BUS_WIDTH;
  hmmc.Init.ClockDiv            = EMMC_TransferClockDiv();

  /* HAL_MMC_Init：识别卡（低速）→ 通过 CMD6(SWITCH) 切换总线宽度 → 切换到传输时钟 */
  if (HAL_MMC_Init(&hmmc) != HAL_OK)
  {
    /* eMMC 的总线宽度（EXT_CSD[183]）是掉电保持的非易失设置：上一次运行切到 8 位后，
     * 本次若仍按 1 位去读 EXT_CSD（CMD8）就会失败（ErrCode 常见 0x20 RX_OVERRUN，
     * 或 CMD13 超时 0x04）。此时卡的 RCA 已分配且处于选中状态（命令线通信正常），
     * 先用 CMD6 把总线宽度写回 1 位，再重新初始化一次即可恢复 */
    printf("eMMC init: reset bus width to 1 bit, then retry\r\n");

    if ((HAL_MMC_ConfigWideBusOperation(&hmmc, SDIO_BUS_WIDE_1B) != HAL_OK) ||
        (HAL_MMC_Init(&hmmc) != HAL_OK))
    {
      printf("eMMC init err: State=%d ErrCode=0x%lx HCLK=%d Div=%d\r\n",
             (int)hmmc.State, (unsigned long)hmmc.ErrorCode,
             (int)HAL_RCC_GetHCLKFreq(), (int)hmmc.Init.ClockDiv);
      printf("  POWER=%lx CLKCR=%lx STA=%lx RESPCMD=%lx RESP1=%lx\r\n",
             (unsigned long)SDIO->POWER, (unsigned long)SDIO->CLKCR,
             (unsigned long)SDIO->STA, (unsigned long)SDIO->RESPCMD,
             (unsigned long)SDIO->RESP1);
      return 1U;
    }
  }

  if (HAL_MMC_GetCardInfo(&hmmc, &g_cardInfo) != HAL_OK)
  {
    return 2U;
  }

  return 0U;
}

/**
  * @brief  获取 eMMC 句柄
  * @retval MMC_HandleTypeDef 指针
  */
MMC_HandleTypeDef *EMMC_GetHandle(void)
{
  return &hmmc;
}

/**
  * @brief  获取卡当前状态
  * @retval eMMC 卡状态
  */
HAL_MMC_CardStateTypeDef EMMC_GetCardState(void)
{
  return HAL_MMC_GetCardState(&hmmc);
}

/**
  * @brief  获取卡容量
  * @retval 容量，单位 MB
  */
uint32_t EMMC_GetCapacityMB(void)
{
  uint64_t capacity = (uint64_t)g_cardInfo.BlockNbr * (uint64_t)g_cardInfo.BlockSize;

  return (uint32_t)(capacity >> 20);
}

/**
  * @brief  打印卡信息
  * @retval None
  */
void EMMC_ShowCardInfo(void)
{
  const char *typeStr;

  if (g_cardInfo.CardType == MMC_HIGH_CAPACITY_CARD)
  {
    typeStr = "MMC High Capacity";
  }
  else
  {
    typeStr = "MMC Low Capacity";
  }

  printf("Card Type    : %s\r\n", typeStr);
  printf("Card Class   : %d\r\n", (int)g_cardInfo.Class);
  printf("RCA          : %d\r\n", (int)g_cardInfo.RelCardAdd);
  printf("Block Size   : %d Byte\r\n", (int)g_cardInfo.BlockSize);
  printf("Block Count  : %d\r\n", (int)g_cardInfo.BlockNbr);
  printf("Log Block    : %d Byte x %d\r\n", (int)g_cardInfo.LogBlockSize, (int)g_cardInfo.LogBlockNbr);
  printf("Capacity     : %d MB\r\n", (int)EMMC_GetCapacityMB());
}

/**
  * @brief  读扇区（每扇区 512 字节）
  * @param  pbuf  : 数据缓冲区
  * @param  sector: 起始扇区号
  * @param  cnt   : 扇区个数
  * @retval 0 = 成功，非 0 = 失败
  */
uint8_t EMMC_ReadDisk(uint8_t *pbuf, uint32_t sector, uint8_t cnt)
{
  uint32_t i;

  if ((pbuf == NULL) || (cnt == 0U))
  {
    return 1U;
  }

  /* 清除上一次操作遗留的标志，避免命令阶段被误判为超时/CRC 错误 */
  __SDIO_CLEAR_FLAG(SDIO, SDIO_STATIC_FLAGS);

  if (((uint32_t)pbuf & 0x3U) == 0U)
  {
    /* 缓冲区 4 字节对齐：多扇区一次读完 */
    HAL_StatusTypeDef st = HAL_MMC_ReadBlocks(&hmmc, pbuf, sector, cnt, EMMC_TIMEOUT);

    if (st != HAL_OK)
    {
      printf("  rd err: st=%d ErrCode=0x%lx State=%d Context=0x%lx\r\n",
             (int)st, (unsigned long)hmmc.ErrorCode, (int)hmmc.State,
             (unsigned long)hmmc.Context);
      printf("  STA=%lx DCTRL=%lx DCOUNT=%lx DLEN=%lx DTIMER=%lx CLKCR=%lx\r\n",
             (unsigned long)SDIO->STA, (unsigned long)SDIO->DCTRL,
             (unsigned long)SDIO->DCOUNT, (unsigned long)SDIO->DLEN,
             (unsigned long)SDIO->DTIMER, (unsigned long)SDIO->CLKCR);
      return 1U;
    }

    return 0U;
  }

  /* 缓冲区未对齐：逐扇区读入对齐中转缓冲后再拷贝 */
  for (i = 0U; i < cnt; i++)
  {
    if (HAL_MMC_ReadBlocks(&hmmc, g_alignBuf, sector + i, 1U, EMMC_TIMEOUT) != HAL_OK)
    {
      return 1U;
    }
    memcpy(&pbuf[i * EMMC_BLOCK_SIZE], g_alignBuf, EMMC_BLOCK_SIZE);
  }

  return 0U;
}

/**
  * @brief  写扇区（每扇区 512 字节）
  * @param  pbuf  : 数据缓冲区
  * @param  sector: 起始扇区号
  * @param  cnt   : 扇区个数
  * @retval 0 = 成功，非 0 = 失败
  */
uint8_t EMMC_WriteDisk(uint8_t *pbuf, uint32_t sector, uint8_t cnt)
{
  uint32_t i;

  if ((pbuf == NULL) || (cnt == 0U))
  {
    return 1U;
  }

  /* 清除上一次操作遗留的标志（含 CTIMEOUT），避免 SDMMC_GetCmdResp1 误判为命令超时 */
  __SDIO_CLEAR_FLAG(SDIO, SDIO_STATIC_FLAGS);

  if (((uint32_t)pbuf & 0x3U) == 0U)
  {
    /* 缓冲区 4 字节对齐：多扇区一次写完 */
    HAL_StatusTypeDef st = HAL_MMC_WriteBlocks(&hmmc, pbuf, sector, cnt, EMMC_TIMEOUT);

    if (st != HAL_OK)
    {
      uint32_t cardState;

      printf("  wr err: st=%d ErrCode=0x%lx State=%d Context=0x%lx\r\n",
             (int)st, (unsigned long)hmmc.ErrorCode, (int)hmmc.State,
             (unsigned long)hmmc.Context);
      printf("  STA=%lx DCTRL=%lx DCOUNT=%lx DLEN=%lx DTIMER=%lx CLKCR=%lx\r\n",
             (unsigned long)SDIO->STA, (unsigned long)SDIO->DCTRL,
             (unsigned long)SDIO->DCOUNT, (unsigned long)SDIO->DLEN,
             (unsigned long)SDIO->DTIMER, (unsigned long)SDIO->CLKCR);
      cardState = HAL_MMC_GetCardState(&hmmc);
      printf("  CardState=%d ErrCode2=0x%lx\r\n", (int)cardState, (unsigned long)hmmc.ErrorCode);
      return 1U;
    }

    return 0U;
  }

  /* 缓冲区未对齐：先拷贝到对齐中转缓冲再逐扇区写 */
  for (i = 0U; i < cnt; i++)
  {
    memcpy(g_alignBuf, &pbuf[i * EMMC_BLOCK_SIZE], EMMC_BLOCK_SIZE);

    if (HAL_MMC_WriteBlocks(&hmmc, g_alignBuf, sector + i, 1U, EMMC_TIMEOUT) != HAL_OK)
    {
      return 1U;
    }
  }

  return 0U;
}
