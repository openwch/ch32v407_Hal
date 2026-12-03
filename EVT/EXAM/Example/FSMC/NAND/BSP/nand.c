/**
  ******************************************************************************
  * @file    nand.c
  * @brief   CH32V407 NAND FLASH driver (BSP layer, based on HAL_NAND)
  *          - HAL_NAND_MspInit: FSMC clock and GPIO configuration
  *          - NAND_Init      : FSMC Bank2 NAND setup, device configuration, ID read
  *          - NAND_EraseBlock / NAND_WritePage / NAND_ReadPage: block erase and page access
  ******************************************************************************
  */

#include "nand.h"
#include <stdio.h>
#include <string.h>

/* NAND handle and the timing of both spaces (common space / attribute space) */
static NAND_HandleTypeDef g_hnand;
static FMC_NAND_PCC_TimingTypeDef g_comSpaceTiming;
static FMC_NAND_PCC_TimingTypeDef g_attSpaceTiming;

/* Device ID (valid after NAND_Init) */
static uint32_t g_deviceId = 0U;

/**
  * @brief  Convert (block, page) into the HAL address structure
  * @note   Address mapping: page + (block + plane * PlaneSize) * BlockSize,
  *         with plane = blockNum / blocks-per-plane, which is identical to a
  *         linear block index
  * @retval None
  */
static void NAND_CalcAddress(uint32_t blockNum, uint32_t pageNum, NAND_AddressTypeDef *pAddress)
{
  pAddress->Plane = (uint16_t)(blockNum / NAND_BLOCK_PER_PLANE);
  pAddress->Block = (uint16_t)(blockNum % NAND_BLOCK_PER_PLANE);
  pAddress->Page  = (uint16_t)pageNum;
}

/**
  * @brief  NAND low level initialization (called back by HAL_NAND_Init)
  * @param  hnand: NAND handle
  * @retval None
  */
void HAL_NAND_MspInit(NAND_HandleTypeDef *hnand)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  (void)hnand;

  /* 1. FSMC peripheral clock (HB bus) and GPIO clocks */
  __HAL_RCC_FSMC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();

  /* 2. Control lines (RE#/WE#/CE#), address lines (CLE/ALE) and data lines:
   *    alternate function push-pull, pull-up, high speed */
  GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull      = GPIO_PULLUP;
  GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_HIGH;

  GPIO_InitStruct.Pin = NAND_CTRL_PINS;
  HAL_GPIO_Init(NAND_CTRL_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = NAND_DATA_PINS;
  HAL_GPIO_Init(NAND_DATA_PORT, &GPIO_InitStruct);

  /* 3. R/B# (FSMC_NWAIT): pull-up input */
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Pin  = NAND_RB_PIN;
  HAL_GPIO_Init(NAND_RB_PORT, &GPIO_InitStruct);
}

/**
  * @brief  Initialize NAND: FSMC Bank2 setup, device configuration, reset and ID read
  * @retval 0 = success, 1 = HAL init failed, 2 = device config failed,
  *         3 = reset failed, 4 = ID read failed
  */
uint8_t NAND_Init(void)
{
  NAND_IDTypeDef nandId = {0};
  NAND_DeviceConfigTypeDef deviceConfig = {0};

  /* 1. FSMC Bank2 NAND: 8-bit data bus, ECC disabled for plain read/write */
  g_hnand.Instance = FSMC_Bank2;

  g_hnand.Init.NandBank        = FSMC_NAND_BANK2;
  g_hnand.Init.Waitfeature     = FSMC_NAND_PCC_WAIT_FEATURE_DISABLE;
  g_hnand.Init.MemoryDataWidth = FSMC_NAND_PCC_MEM_BUS_WIDTH_8;
  g_hnand.Init.EccComputation  = FSMC_NAND_ECC_DISABLE;
  g_hnand.Init.ECCPageSize     = FSMC_NAND_ECC_PAGE_SIZE_512BYTE;
  g_hnand.Init.TCLRSetupTime   = NAND_TCLR_SETUP_TIME;
  g_hnand.Init.TARSetupTime    = NAND_TAR_SETUP_TIME;

  g_comSpaceTiming.SetupTime     = NAND_COM_SETUP_TIME;
  g_comSpaceTiming.WaitSetupTime = NAND_COM_WAIT_TIME;
  g_comSpaceTiming.HoldSetupTime = NAND_COM_HOLD_TIME;
  g_comSpaceTiming.HiZSetupTime  = NAND_COM_HIZ_TIME;

  g_attSpaceTiming.SetupTime     = NAND_ATT_SETUP_TIME;
  g_attSpaceTiming.WaitSetupTime = NAND_ATT_WAIT_TIME;
  g_attSpaceTiming.HoldSetupTime = NAND_ATT_HOLD_TIME;
  g_attSpaceTiming.HiZSetupTime  = NAND_ATT_HIZ_TIME;

  if (HAL_NAND_Init(&g_hnand, &g_comSpaceTiming, &g_attSpaceTiming) != HAL_OK)
  {
    return 1U;
  }

  /* 2. Device configuration: 2048+64 byte page, 64 pages per block, 1024 blocks;
   *    read operations need the extra 0x30 command */
  deviceConfig.PageSize           = NAND_PAGE_SIZE;
  deviceConfig.SpareAreaSize      = NAND_SPARE_SIZE;
  deviceConfig.BlockSize          = NAND_PAGE_PER_BLOCK;
  deviceConfig.BlockNbr           = NAND_BLOCK_PER_PLANE;
  deviceConfig.PlaneNbr           = NAND_PLANE_NUM;
  deviceConfig.PlaneSize          = NAND_BLOCK_PER_PLANE;
  deviceConfig.ExtraCommandEnable = ENABLE;

  if (HAL_NAND_ConfigDevice(&g_hnand, &deviceConfig) != HAL_OK)
  {
    return 2U;
  }

  /* 3. Reset the device and wait for it to become ready (100ms as in the official example) */
  if (HAL_NAND_Reset(&g_hnand) != HAL_OK)
  {
    return 3U;
  }
  HAL_Delay(100U);

  /* 4. Read the ID: the ID string is 0xEF 0xF1 0x00 0x95, the last three bytes
   *    build 0xF1009500 */
  if (HAL_NAND_Read_ID(&g_hnand, &nandId) != HAL_OK)
  {
    return 4U;
  }

  g_deviceId = ((uint32_t)nandId.Device_Id << 24) |
               ((uint32_t)nandId.Third_Id  << 16) |
               ((uint32_t)nandId.Fourth_Id << 8);

  return 0U;
}

/**
  * @brief  Get the device ID
  * @retval ID
  */
uint32_t NAND_GetID(void)
{
  return g_deviceId;
}

/**
  * @brief  Get the device name
  * @retval name string
  */
const char *NAND_GetDeviceName(void)
{
  return (g_deviceId == NAND_DEV_ID_W29N01HV) ? "W29N01HV" : "unknown";
}

/**
  * @brief  Get the device capacity
  * @retval capacity in MB
  */
uint32_t NAND_GetCapacityMB(void)
{
  uint32_t totalBytes = (uint32_t)(NAND_BLOCK_TOTAL * NAND_PAGE_PER_BLOCK * NAND_PAGE_SIZE);

  return totalBytes / (1024U * 1024U);
}

/**
  * @brief  Erase one block
  * @param  blockNum: block index
  * @retval 0 = success, non-zero = failure
  */
uint8_t NAND_EraseBlock(uint32_t blockNum)
{
  NAND_AddressTypeDef address;

  if (blockNum >= NAND_BLOCK_TOTAL)
  {
    return 1U;
  }

  NAND_CalcAddress(blockNum, 0U, &address);

  return (HAL_NAND_Erase_Block(&g_hnand, &address) == HAL_OK) ? 0U : 2U;
}

/**
  * @brief  Write page data
  * @param  blockNum: block index
  * @param  pageNum : page index inside the block
  * @param  pBuf    : data to write
  * @param  len     : data length in bytes (must be a multiple of the page size)
  * @retval 0 = success, non-zero = failure
  */
uint8_t NAND_WritePage(uint32_t blockNum, uint32_t pageNum, const uint8_t *pBuf, uint32_t len)
{
  NAND_AddressTypeDef address;
  uint32_t pageNumToWrite;

  if ((pBuf == NULL) || (blockNum >= NAND_BLOCK_TOTAL) ||
      (pageNum >= NAND_PAGE_PER_BLOCK) || (len == 0U) ||
      ((len % NAND_PAGE_SIZE) != 0U))
  {
    return 1U;
  }

  pageNumToWrite = len / NAND_PAGE_SIZE;
  if ((pageNum + pageNumToWrite) > NAND_PAGE_PER_BLOCK)
  {
    return 1U;
  }

  NAND_CalcAddress(blockNum, pageNum, &address);

  return (HAL_NAND_Write_Page_8b(&g_hnand, &address, pBuf, pageNumToWrite) == HAL_OK) ? 0U : 2U;
}

/**
  * @brief  Read page data
  * @param  blockNum: block index
  * @param  pageNum : page index inside the block
  * @param  pBuf    : destination buffer
  * @param  len     : data length in bytes (must be a multiple of the page size)
  * @retval 0 = success, non-zero = failure
  */
uint8_t NAND_ReadPage(uint32_t blockNum, uint32_t pageNum, uint8_t *pBuf, uint32_t len)
{
  NAND_AddressTypeDef address;
  uint32_t pageNumToRead;

  if ((pBuf == NULL) || (blockNum >= NAND_BLOCK_TOTAL) ||
      (pageNum >= NAND_PAGE_PER_BLOCK) || (len == 0U) ||
      ((len % NAND_PAGE_SIZE) != 0U))
  {
    return 1U;
  }

  pageNumToRead = len / NAND_PAGE_SIZE;
  if ((pageNum + pageNumToRead) > NAND_PAGE_PER_BLOCK)
  {
    return 1U;
  }

  NAND_CalcAddress(blockNum, pageNum, &address);

  return (HAL_NAND_Read_Page_8b(&g_hnand, &address, pBuf, pageNumToRead) == HAL_OK) ? 0U : 2U;
}

/**
  * @brief  Get the NAND handle
  * @retval pointer to NAND_HandleTypeDef
  */
NAND_HandleTypeDef *NAND_GetHandle(void)
{
  return &g_hnand;
}
