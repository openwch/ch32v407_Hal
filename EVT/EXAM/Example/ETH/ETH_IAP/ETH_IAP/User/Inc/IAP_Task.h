/**
  ******************************************************************************
  * @file    IAP_Task.h
  * @brief   Ethernet IAP task interface.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef IAP_TASK_H
#define IAP_TASK_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

#include "main.h"
#include "ch32v407_it.h"

#ifndef WCHNETTIMERPERIOD
#define WCHNETTIMERPERIOD           10U
#endif

/* Exported constants --------------------------------------------------------*/
/*
 * IAP layout within the first 512 KiB (RAM 200 KiB option byte MODE0):
 * 0x08000000  64 KB   BIM
 * 0x08010000 224 KB   USER
 * 0x08048000 216 KB   BACKUP
 * 0x0807E000   4 KB   module configuration
 * 0x0807F000   4 KB   update flag
 *
 * BACKUP ends at 0x0807E000, directly below the module configuration page,
 * so an upgrade can never erase the stored network parameters or the flag.
 */
#define BIM_IMAGE_START_ADD         ((uint32_t)0x08000000U)
#define BIM_IMAGE_MAX_SIZE          0x10000U

#define USER_IMAGE_START_ADD        ((uint32_t)0x08010000U)
#define USER_IMAGE_MAX_SIZE         0x38000U

#define BACKUP_IMAGE_START_ADD      ((uint32_t)0x08048000U)
#define BACKUP_IMAGE_MAX_SIZE       0x36000U

#define UPDATA_FLAG_STORAGE_ADD     ((uint32_t)0x0807F000U)

#define FLASH_BLOCK_SIZE            4096U
#define READ_DATA_LEN               2048U
#define FLASH_PAGE_SIZE             256U

#define BACKUP_IMAGE_MAX_DATA_SIZE  (BACKUP_IMAGE_MAX_SIZE)
#define IAP_STACK_SIZE              4096U

#define BIN_INF_LEN                 512U
#define FILE_FLAG                   "WCHNET"
#define IMAGE_FLAG_UPDATE           0x57434820U

  /* Exported types ------------------------------------------------------------*/
  typedef struct
  {
    uint8_t iapFileFlag[8];
    uint32_t iapFileLen;
    uint32_t iapFileCheckSum;
  } iapFileHeader;

  typedef struct
  {
    uint16_t readIndex;
    uint16_t writeIndex;
    uint16_t buffUsedLen;
  } ethDataDeal;

  /* Exported variables --------------------------------------------------------*/
  extern ethDataDeal dataDeal;
  extern iapFileHeader iapPara;
  extern uint32_t fileDataLen;
  extern uint32_t fileCheckSum;

  /* Exported functions --------------------------------------------------------*/
  void IAPParaInit(void);
  void saveUpdatedFile(void);
  void receUpdatedFile(uint8_t id);
  void IAPFileParaCheck(uint8_t id);
  HAL_StatusTypeDef IAP_EEPROM_ERASE_USER(uint32_t StartAddr, uint32_t Length);
  void IAP_EEPROM_READ(uint32_t StartAddr, uint8_t *Buffer, uint32_t Length);
  HAL_StatusTypeDef IAP_EEPROM_ERASE(uint32_t Page_Address, uint32_t Length);
  HAL_StatusTypeDef IAP_EEPROM_WRITE(uint32_t StartAddr, uint8_t *Buffer, uint32_t Length);
  HAL_StatusTypeDef IAPCopyFlashDeal(void);

#ifdef __cplusplus
}
#endif

#endif /* IAP_TASK_H */
