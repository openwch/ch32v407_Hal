/********************************** (C) COPYRIGHT *******************************
* File Name          : IAP_Task.c
* Author             : WCH
* Version            : V1.0.0
* Date               : 2026/09/11
* Description        : IAP related functions.
*********************************************************************************
* Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
* Attention: This software (modified or not) and binary are used for 
* microcontroller manufactured by Nanjing Qinheng Microelectronics.
*******************************************************************************/
#include <stdio.h>
#include <string.h>

#include "main.h"
#include "wchnet.h"
#include "IAP_Task.h"

#define FLASH_ERASED_VALUE ((uint32_t)0xE339E339U)

_Static_assert(READ_DATA_LEN < IAP_STACK_SIZE,
               "READ_DATA_LEN exceeds IAP_STACK_SIZE in Ld/Link.ld");

__attribute__((aligned(4))) uint8_t dataDealBuf[RECE_BUF_LEN] = {0}; /* Ring buffer storage. */

__attribute__((aligned(4))) static uint8_t fileParaBuff[BIN_INF_LEN] = {0};
__attribute__((aligned(4))) static uint8_t saveFileBuff[RECE_BUF_LEN] = {0};

ethDataDeal dataDeal = {
   /* Ring buffer parameter initialization. */
   .readIndex = 0,
   .writeIndex = 0,
   .buffUsedLen = 0,
};

uint32_t fileDataLen = 0;     /* IAP file data length. */
uint32_t fileCheckSum = 0;    /* IAP file data checksum. */
uint32_t flashProgramLen = 0; /* Length of data written to backup area. */
iapFileHeader iapPara;        /* IAP file parameters. */

extern uint8_t SocketId;

/*********************************************************************
 * @fn      IAP_EEPROM_ERASE
 *
 * @brief   Erase FLASH. CH32V407 FLASH_ROM_ERASE requires 4KB alignment.
 *
 * @param   Page_Address - the address of the page being erased.
 *          Length - Erased data length, rounded up to 4KB.
 *
 * @return  HAL status
 */
HAL_StatusTypeDef IAP_EEPROM_ERASE(uint32_t Page_Address, uint32_t Length)
{
  uint32_t pageCount = (Length + FLASH_SECTOR_SIZE - 1U) / FLASH_SECTOR_SIZE;

  if (pageCount == 0U)
  {
    pageCount = 1U;
  }

  /* HAL_FLASH_ROM_WRITE() leaves fast mode locked. Unlocking only the normal
     FLASH interface makes HAL_FLASHEx_Erase() return without erasing, so use
     the ROM erase helper that unlocks both interfaces and reports status. */
  return HAL_FLASH_ROM_ERASE(Page_Address, pageCount * FLASH_SECTOR_SIZE);
}

/*********************************************************************
 * @fn      IAP_EEPROM_WRITE
 *
 * @brief   write Data-Flash data block
 *
 * @param   StartAddr - the address of the page being written.
 *          Buffer - data buff
 *          Length - written data length
 *
 * @return  none
 */
HAL_StatusTypeDef IAP_EEPROM_WRITE(uint32_t StartAddr, uint8_t *Buffer, uint32_t Length)
{
  uint32_t address = StartAddr;
  uint16_t pageNum = Length / FLASH_PAGE_SIZE;
  uint16_t lastDataNum = Length % FLASH_PAGE_SIZE;
  uint16_t i;
  HAL_StatusTypeDef status = HAL_OK;

  if (pageNum) /* Write by page (256 B). */
  {
    /* HAL_FLASH_ProgramPage_Fast() does not unlock the fast-mode register
       (MODEKEYR), so it silently fails on this device. HAL_FLASH_ROM_WRITE()
       performs both the normal and fast-mode unlocks used by the FLASH
       example, then programs complete 256-byte pages. */
    status = HAL_FLASH_ROM_WRITE(address, (uint32_t *)Buffer,
                                 (uint32_t)pageNum * FLASH_PAGE_SIZE);
    if (status != HAL_OK)
    {
      return status;
    }
  }

  if (lastDataNum) /* Write the remaining data by half-word (2 B). */
  {
    uint8_t *p_buff1 = Buffer + FLASH_PAGE_SIZE * pageNum;
    uint16_t halfWordNum = (lastDataNum + 1) / 2; /* Round up to a half-word. */
    address = StartAddr + FLASH_PAGE_SIZE * pageNum;
    (void)HAL_FLASH_Unlock();

    for (i = 0; i < halfWordNum; i++)
    {
      /* The last half word is zero padded when Length is odd, so that the
         programmed data matches the zero padded file checksum. Reading the
         byte past the buffer would program whatever followed it instead. */
      uint16_t halfWord = (uint16_t)p_buff1[2 * i];
      if ((2 * i + 1) < lastDataNum)
      {
        halfWord |= (uint16_t)p_buff1[2 * i + 1] << 8;
      }
      status = HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, address + 2U * i, halfWord);
      if (status != HAL_OK)
      {
        break;
      }
    }

    (void)HAL_FLASH_Lock();
  }

  if (status == HAL_OK)
  {
    for (i = 0; i < Length; i++)
    {
      if (Buffer[i] != *(__IO uint8_t *)(StartAddr + i))
      {
        return HAL_ERROR;
      }
    }
  }

  return status;
}

/*********************************************************************
 * @fn      IAP_EEPROM_READ
 *
 * @brief   read Data-Flash data block
 *
 * @param   StartAddr - the address of the page being read.
 *          Buffer - data buff
 *          Length - read data length
 *
 * @return  none
 */
void IAP_EEPROM_READ(uint32_t StartAddr, uint8_t *Buffer, uint32_t Length)
{
  uint32_t address = StartAddr;
  uint32_t *p_buff = (uint32_t *)Buffer;

  while (address < (StartAddr + Length))
  {
    *p_buff = (*(uint32_t *)address);
    address += 4;
    p_buff++;
  }
}

/*********************************************************************
 * @fn      IAP_EEPROM_ERASE_USER
 *
 * @brief   Erase USER or BACKUP area (4KB aligned).
 *
 * @param   StartAddr - the address of the page being erased.
 *          Length - erased data length, rounded up to 4KB.
 *
 * @return  HAL status
 */
HAL_StatusTypeDef IAP_EEPROM_ERASE_USER(uint32_t StartAddr, uint32_t Length)
{
  return IAP_EEPROM_ERASE(StartAddr, Length);
}

/*********************************************************************
 * @fn      IAPParaInit
 *
 * @brief   IAP parameters initialize
 *
 * @return  none
 */
void IAPParaInit(void)
{
  iapPara.iapFileCheckSum = 0;
  memset(iapPara.iapFileFlag, 0, sizeof(iapPara.iapFileFlag));
  iapPara.iapFileLen = 0;
  dataDeal.buffUsedLen = 0;
  dataDeal.readIndex = 0;
  dataDeal.writeIndex = 0;
  fileDataLen = 0;
  fileCheckSum = 0;
  flashProgramLen = 0;
}

/*********************************************************************
 * @fn      IAPFileParaCheck
 *
 * @brief   Verify upgrade file parameters. The first BIN_INF_LEN bytes,
 *          which hold the file flag, the image length and the checksum,
 *          are read and checked; the socket is closed if the flag is
 *          wrong or if the image does not fit into the BACKUP area.
 *
 * @param   id - socket id.
 *
 * @return  none
 */
void IAPFileParaCheck(uint8_t id)
{
  uint32_t len;
  len = WCHNET_SocketRecvLen(id, NULL);
  if (BIN_INF_LEN <= len) /* The first 512 bytes hold the binary file parameters. */
  {
    uint8_t buffIndex;
    uint32_t recLen = BIN_INF_LEN;

    WCHNET_SocketRecv(id, fileParaBuff, &recLen);

    /* The fields are parsed with '=', a header received while the previous
       one is still pending must not accumulate into them. */
    iapPara.iapFileLen = 0;
    iapPara.iapFileCheckSum = 0;
    memcpy(iapPara.iapFileFlag, fileParaBuff, 8);
    buffIndex = 8;
    iapPara.iapFileLen = *(fileParaBuff + buffIndex++);
    iapPara.iapFileLen |= *(fileParaBuff + buffIndex++) << 8;
    iapPara.iapFileLen |= *(fileParaBuff + buffIndex++) << 16;
    iapPara.iapFileLen |= *(fileParaBuff + buffIndex++) << 24;

    iapPara.iapFileCheckSum = *(fileParaBuff + buffIndex++);
    iapPara.iapFileCheckSum |= *(fileParaBuff + buffIndex++) << 8;
    iapPara.iapFileCheckSum |= *(fileParaBuff + buffIndex++) << 16;
    iapPara.iapFileCheckSum |= *(fileParaBuff + buffIndex++) << 24;
    fileDataLen += recLen;

    if (memcmp(iapPara.iapFileFlag, FILE_FLAG, strlen(FILE_FLAG)))
    {
      printf("The file's flag is wrong!\r\n");
      IAPParaInit();
      WCHNET_SocketClose(SocketId, TCP_CLOSE_NORMAL);
      return;
    }
    /* The image goes to the BACKUP area, which ends below the module
       configuration and update-flag pages, so the data part must not exceed
       BACKUP_IMAGE_MAX_DATA_SIZE. Reject an oversized file here, before any
       byte has been written. */
    if ((iapPara.iapFileLen < BIN_INF_LEN)
        || ((iapPara.iapFileLen - BIN_INF_LEN) > BACKUP_IMAGE_MAX_DATA_SIZE))
    {
      printf("The file is too large!\r\n");
      IAPParaInit();
      WCHNET_SocketClose(SocketId, TCP_CLOSE_NORMAL);
    }
  }
}

/*
 * Ring buffer data distribution.
 *
 * Case 1: readIndex < writeIndex
 * start --- readIndex --- writeIndex --- end
 *       writable | readable  | writable
 *
 * Case 2: writeIndex < readIndex
 * start --- writeIndex --- readIndex --- end
 *       readable | writable  | readable
 */

/*********************************************************************
 * @fn      receUpdatedFile
 *
 * @brief   ETH receive data and save it to ring buff.
 *
 * @param   id - socket id.
 *
 * @return  none
 */
void receUpdatedFile(uint8_t id)
{
  uint32_t len, remainLen, recLen;
  int8_t receive_state = -1;

  len = WCHNET_SocketRecvLen(id, NULL);    /* Query the received length. */
  if (dataDeal.buffUsedLen < RECE_BUF_LEN) /* Ring buffer has free space. */
  {
    if (dataDeal.readIndex <= dataDeal.writeIndex)
    {
      remainLen = RECE_BUF_LEN - dataDeal.writeIndex;
      if (len <= remainLen)
      {
        recLen = len;
      }
      else
      {
        recLen = remainLen;
      }
      receive_state = WCHNET_SocketRecv(id, &dataDealBuf[dataDeal.writeIndex], &recLen);
      if (receive_state == WCHNET_ERR_SUCCESS)
      {
        dataDeal.writeIndex = (dataDeal.writeIndex + recLen) % RECE_BUF_LEN;
        dataDeal.buffUsedLen += recLen;
        fileDataLen += recLen;

        if (len > remainLen)
        {
          remainLen = RECE_BUF_LEN - dataDeal.buffUsedLen;
          len -= recLen;
          if (len <= remainLen)
          {
            remainLen = len;
          }
          receive_state = WCHNET_SocketRecv(id, &dataDealBuf[dataDeal.writeIndex], &remainLen);
          if (receive_state == WCHNET_ERR_SUCCESS)
          {
            dataDeal.writeIndex = (dataDeal.writeIndex + remainLen) % RECE_BUF_LEN;
            dataDeal.buffUsedLen += remainLen;
            fileDataLen += remainLen;
          }
        }
      }
    }
    else
    {
      remainLen = dataDeal.readIndex - dataDeal.writeIndex;
      if (len <= remainLen)
      {
        remainLen = len;
      }
      receive_state = WCHNET_SocketRecv(id, &dataDealBuf[dataDeal.writeIndex], &remainLen);
      if (receive_state == WCHNET_ERR_SUCCESS)
      {
        dataDeal.writeIndex = (dataDeal.writeIndex + remainLen) % RECE_BUF_LEN;
        dataDeal.buffUsedLen += remainLen;
        fileDataLen += remainLen;
      }
    }
  }
  else
  {
    printf("ETH receive buff busy\n");
  }
}

/*********************************************************************
 * @fn      saveUpdatedFile
 *
 * @brief   Save the upgrade file to the backup area: whole pages are taken
 *          from the ring buffer and programmed, then the checksum of the
 *          received image is compared with the one in the file header and
 *          the update flag is set on success (the module is reset), the
 *          socket being closed if the checksum does not match.
 *
 * @return  none
 */
void saveUpdatedFile(void)
{
  uint8_t *pBuff = NULL, pageCnt = 0;
  uint16_t writableDataLen = 0, tempLen = 0;
  uint32_t remainLen = 0;

  if (dataDeal.buffUsedLen)
  {
    pageCnt = dataDeal.buffUsedLen / FLASH_PAGE_SIZE; /* Number of complete data pages. */
    if (pageCnt)
    {
      writableDataLen = pageCnt * FLASH_PAGE_SIZE; /* At least one page. */
    }
    else if (iapPara.iapFileLen == fileDataLen)
    { /* Extract the final partial page. */
      writableDataLen = dataDeal.buffUsedLen;
    }
    else
    {
      return;
    }

    /* Second bound check, this one does not rely on the file header: the
       image must stay inside the BACKUP area, which ends below the module
       configuration and update-flag pages. */
    if ((flashProgramLen + writableDataLen) > BACKUP_IMAGE_MAX_DATA_SIZE)
    {
      printf("The file is too large!\r\n");
      WCHNET_SocketClose(SocketId, TCP_CLOSE_NORMAL);
      return;
    }

    pBuff = saveFileBuff;
    if (dataDeal.writeIndex <= dataDeal.readIndex)
    {
      remainLen = RECE_BUF_LEN - dataDeal.readIndex;
      if (writableDataLen <= remainLen)
      {
        tempLen = writableDataLen;
      }
      else
      {
        tempLen = remainLen;
      }

      memcpy(pBuff, &dataDealBuf[dataDeal.readIndex], tempLen);
      dataDeal.readIndex = (dataDeal.readIndex + tempLen) % RECE_BUF_LEN;
      dataDeal.buffUsedLen -= tempLen;

      if (remainLen < writableDataLen)
      {
        remainLen = writableDataLen - tempLen;
        memcpy((pBuff + tempLen), &dataDealBuf[dataDeal.readIndex], remainLen);
        dataDeal.readIndex = (dataDeal.readIndex + remainLen) % RECE_BUF_LEN;
        dataDeal.buffUsedLen -= remainLen;
      }
      if (IAP_EEPROM_WRITE((BACKUP_IMAGE_START_ADD + flashProgramLen), pBuff,
                           writableDataLen) != HAL_OK)
      {
        printf("BACKUP write failed!\r\n");
        WCHNET_SocketClose(SocketId, TCP_CLOSE_NORMAL);
        return;
      }
    }
    else
    {
      memcpy(pBuff, &dataDealBuf[dataDeal.readIndex], writableDataLen);
      dataDeal.readIndex = (dataDeal.readIndex + writableDataLen) % RECE_BUF_LEN;
      dataDeal.buffUsedLen -= writableDataLen;

      if (IAP_EEPROM_WRITE((BACKUP_IMAGE_START_ADD + flashProgramLen), pBuff,
                           writableDataLen) != HAL_OK)
      {
        printf("BACKUP write failed!\r\n");
        WCHNET_SocketClose(SocketId, TCP_CLOSE_NORMAL);
        return;
      }
    }
    flashProgramLen += writableDataLen;

    for (uint16_t i = 0; i < (writableDataLen / 4); i++) /* Accumulate the checksum. */
      fileCheckSum += *((uint32_t *)pBuff + i);

    /*Calculate the checksum of data less than 4 bytes at the end of the file*/
    if ((writableDataLen % 4) != 0)
    {
      uint8_t lastDataLen = writableDataLen % 4;
      uint8_t temBuff[4] = {0};
      memcpy(temBuff, (pBuff + writableDataLen - lastDataLen), lastDataLen);
      fileCheckSum += *(uint32_t *)temBuff;
    }

    /*After the data is saved, compare the checksum. If the checksum is correct,
         * update the upgrade flag. Disconnect if checksum error.*/
    if (iapPara.iapFileLen == (flashProgramLen + BIN_INF_LEN))
    {
      if (fileCheckSum == iapPara.iapFileCheckSum)
      {
        printf("FileCheckSum is right!\r\n");
        uint32_t updateFlag = IMAGE_FLAG_UPDATE;
        if (IAP_EEPROM_ERASE(UPDATA_FLAG_STORAGE_ADD, FLASH_BLOCK_SIZE) != HAL_OK)
        {
          printf("Update flag erase failed!\r\n");
          WCHNET_SocketClose(SocketId, TCP_CLOSE_NORMAL);
          return;
        }
        if (IAP_EEPROM_WRITE(UPDATA_FLAG_STORAGE_ADD, (uint8_t *)&updateFlag, 4) != HAL_OK)
        {
          printf("Update flag write failed!\r\n");
          WCHNET_SocketClose(SocketId, TCP_CLOSE_NORMAL);
          return;
        }
        WCHNET_SocketClose(SocketId, TCP_CLOSE_RST);
        HAL_NVIC_SystemReset();
      }
      else
      {
        printf("FileCheckSum is wrong!\r\n");
        WCHNET_SocketClose(SocketId, TCP_CLOSE_NORMAL);
      }
    }
  }
}

/*********************************************************************
 * @fn      IAPCopyFlashDeal
 *
 * @brief   Move the BACKUP area code to the USER area.
 *          Write in 2KB units.
 *
 * @return  upgrade status
 */
HAL_StatusTypeDef IAPCopyFlashDeal(void)
{
  uint16_t i, j;
  uint32_t *pBuf;
  uint32_t flashAddr;
  uint32_t backupAddr;
  static uint32_t updataBuff[READ_DATA_LEN / 4];

  pBuf = updataBuff;

  if (IAP_EEPROM_ERASE_USER(USER_IMAGE_START_ADD, USER_IMAGE_MAX_SIZE) != HAL_OK)
  {
    return HAL_ERROR;
  }

  for (i = 0; i < (BACKUP_IMAGE_MAX_SIZE / READ_DATA_LEN); i++)
  {
    flashAddr = USER_IMAGE_START_ADD + i * READ_DATA_LEN;
    backupAddr = BACKUP_IMAGE_START_ADD + i * READ_DATA_LEN;

    IAP_EEPROM_READ(backupAddr, (uint8_t *)pBuf, READ_DATA_LEN);

    if (IAP_EEPROM_WRITE(flashAddr, (uint8_t *)pBuf, READ_DATA_LEN) != HAL_OK)
    {
      return HAL_ERROR;
    }

    /* Check data. */
    for (j = 0; j < (READ_DATA_LEN / 4); j++)
    {
      if (pBuf[j] != *(uint32_t *)(flashAddr + 4 * j))
      {
        return HAL_ERROR;
      }
    }
  }

  /* Clear the flag before erasing BACKUP.  If power is lost after the flag is
     cleared, the application is already complete and the stale backup is
     harmless.  The reverse order could leave a set flag with an erased BACKUP,
     causing the next reset to overwrite the application with blank flash. */
  if (IAP_EEPROM_ERASE(UPDATA_FLAG_STORAGE_ADD, FLASH_BLOCK_SIZE) != HAL_OK)
  {
    return HAL_ERROR;
  }
  {
    uint32_t clearedFlag = 0U;

    IAP_EEPROM_READ(UPDATA_FLAG_STORAGE_ADD, (uint8_t *)&clearedFlag, 4U);
    if (clearedFlag != FLASH_ERASED_VALUE)
    {
      return HAL_ERROR;
    }
  }

  if (IAP_EEPROM_ERASE_USER(BACKUP_IMAGE_START_ADD, BACKUP_IMAGE_MAX_SIZE) != HAL_OK)
  {
    return HAL_ERROR;
  }
  return HAL_OK;
}
