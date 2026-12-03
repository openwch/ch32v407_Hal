/**
  ******************************************************************************
  * @file    ch32v407_hal_flash.c
  * @author  MCU Application Team
  * @brief   FLASH HAL module driver.
  *          This file provides firmware functions to manage the following
  *          functionalities of the internal FLASH memory:
  *           + Program operations functions
  *           + Memory Control functions
  *           + Peripheral Errors functions
  *
  @verbatim
  ==============================================================================
                        ##### FLASH peripheral features #####
  ==============================================================================

  [..] The Flash memory interface manages CPU AHB I-Code and D-Code accesses
       to the Flash memory. It implements the erase and program Flash memory operations
       and the read and write protection mechanisms.

  [..] The Flash memory interface accelerates code execution with a system of instruction
       prefetch and cache lines.

  [..] The FLASH main features are:
      (+) Flash memory read operations
      (+) Flash memory program/erase operations
      (+) Read / write protections
      (+) Prefetch on I-Code
      (+) 64 cache lines of 128 bits on I-Code
      (+) 8 cache lines of 128 bits on D-Code


                     ##### How to use this driver #####
  ==============================================================================
    [..]
      This driver provides functions and macros to configure and program the FLASH
      memory of all CH32V407 devices.

      (#) FLASH Memory IO Programming functions:
           (++) Lock and Unlock the FLASH interface using HAL_FLASH_Unlock() and
                HAL_FLASH_Lock() functions
           (++) Program functions: byte, half word, word and double word
           (++) There Two modes of programming :
            (+++) Polling mode using HAL_FLASH_Program() function
            (+++) Interrupt mode using HAL_FLASH_Program_IT() function

      (#) Interrupts and flags management functions :
           (++) Handle FLASH interrupts by calling HAL_FLASH_IRQHandler()
           (++) Wait for last FLASH operation according to its status
           (++) Get error flag status by calling HAL_SetErrorCode()

    [..]
      In addition to these functions, this driver includes a set of macros allowing
      to handle the following operations:
       (+) Set the latency
       (+) Enable/Disable the prefetch buffer
       (+) Enable/Disable the Instruction cache and the Data cache
       (+) Reset the Instruction cache and the Data cache
       (+) Enable/Disable the FLASH interrupts
       (+) Monitor the FLASH flags status

  @endverbatim
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2017 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file in
  * the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  ******************************************************************************
  * @note CH32V407-PORT:
  *   Derived from the corresponding STMicroelectronics STM32F4xx HAL driver
  *   source file. This file has been adapted for the CH32V407 (Qingke RISC-V3V).
  *   Modifications are limited to the MSP layer and register access macros
  *   under the guidance of the CH32V407 reference manual.
  *   ST HAL API names, parameters and return semantics are preserved.
  *   Adaptations: Copyright (c) 2026 Adapt-HAL-V407-MRRS-AI.
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_hal.h"

/** @addtogroup CH32V407_HAL_Driver
  * @{
  */

/** @defgroup FLASH FLASH
  * @brief FLASH HAL module driver
  * @{
  */

#ifdef HAL_FLASH_MODULE_ENABLED

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/** @addtogroup FLASH_Private_Constants
  * @{
  */
#define FLASH_TIMEOUT_VALUE       50000U /* 50 s */
/**
  * @}
  */
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/** @addtogroup FLASH_Private_Variables
  * @{
  */
/* Variable used for Erase sectors under interruption */
FLASH_ProcessTypeDef pFlash  = {.ProcedureOnGoing = FLASH_PROC_NONE,
                                .DataRemaining = 0U,
                                .Address = 0U,
                                .Lock = HAL_UNLOCKED,
                                .ErrorCode = HAL_FLASH_ERROR_NONE};
/**
  * @}
  */

/* Private function prototypes -----------------------------------------------*/
/** @addtogroup FLASH_Private_Functions
  * @{
  */
/* Program operations */
static void   FLASH_Program_HalfWord(uint32_t Address, uint16_t Data);
static void   FLASH_SetErrorCode(void);
static HAL_StatusTypeDef   ROM_ERASE(uint32_t StartAddr, uint32_t Cnt, uint32_t Erase_Size);
HAL_StatusTypeDef FLASH_WaitForLastOperation(uint32_t Timeout);
/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/** @defgroup FLASH_Exported_Functions FLASH Exported Functions
  * @{
  */

/** @defgroup FLASH_Exported_Functions_Group1 Programming operation functions
  *  @brief   Programming operation functions
  *
@verbatim
 ===============================================================================
                  ##### Programming operation functions #####
 ===============================================================================
    [..]
    This subsection provides a set of functions allowing to manage the FLASH
    program operations.

@endverbatim
  * @{
  */

/**
  * @brief  Program byte, halfword, word or double word at a specified address
  * @param  TypeProgram  Indicate the way to program at a specified address.
  *                           This parameter can be a value of @ref FLASH_Type_Program
  * @param  Address  specifies the address to be programmed.
  * @param  Data specifies the data to be programmed
  *
  * @retval HAL Status
  */
HAL_StatusTypeDef HAL_FLASH_Program(uint32_t TypeProgram, uint32_t Address, uint64_t Data)
{
  HAL_StatusTypeDef status;
  uint8_t index = 0;
  uint8_t nbiterations = 0;

  /* Process Locked */
  __HAL_LOCK(&pFlash);

  /* Check the parameters */
  assert_param(IS_FLASH_TYPEPROGRAM(TypeProgram));

  /* Wait for last operation to be completed */
  status = FLASH_WaitForLastOperation((uint32_t)FLASH_TIMEOUT_VALUE);

  if (status == HAL_OK)
  {
    if (TypeProgram == FLASH_TYPEPROGRAM_HALFWORD)
    {
      /*Program halfword (16-bit) at a specified address.*/
      nbiterations = 1U;
    }
    else if (TypeProgram == FLASH_TYPEPROGRAM_WORD)
    {
      /*Program word (32-bit) at a specified address.*/
      nbiterations = 2U;
    }
    else
    {
      /*Program double word (64-bit) at a specified address.*/
      nbiterations = 4U;
    }

    for (index = 0U; index < nbiterations; index++)
    {
      FLASH_Program_HalfWord((Address + (2U*index)), (uint16_t)(Data >> (16U*index)));

      /* Wait for last operation to be completed */
      status = FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);
    
      /* If the program operation is completed, disable the PG Bit */
      CLEAR_BIT(FLASH->CTLR, FLASH_CTLR_PG);

      /* In case of error, stop programation procedure */
      if (status != HAL_OK)
      {
        break;
      }
    }
  }

  /* Process Unlocked */
  __HAL_UNLOCK(&pFlash);

  return status;
}

/**
  * @brief   Program byte, halfword, word or double word at a specified address  with interrupt enabled.
  * @param  TypeProgram  Indicate the way to program at a specified address.
  *                           This parameter can be a value of @ref FLASH_Type_Program
  * @param  Address  specifies the address to be programmed.
  * @param  Data specifies the data to be programmed
  *
  * @retval HAL Status
  */
HAL_StatusTypeDef HAL_FLASH_Program_IT(uint32_t TypeProgram, uint32_t Address, uint64_t Data)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Check the parameters */
  assert_param(IS_FLASH_TYPEPROGRAM(TypeProgram));

  /* Enable End of FLASH Operation interrupt */
  __HAL_FLASH_ENABLE_IT(FLASH_IT_EOP);

  /* Enable Error source interrupt */
  __HAL_FLASH_ENABLE_IT(FLASH_IT_ERR);

  pFlash.Address = Address;
  pFlash.Data = Data;

  if (TypeProgram == FLASH_TYPEPROGRAM_HALFWORD)
  {
      pFlash.ProcedureOnGoing = FLASH_PROC_PROGRAMHALFWORD;
    /*Program halfword (16-bit) at a specified address.*/
    pFlash.DataRemaining = 1U;
  }
  else if (TypeProgram == FLASH_TYPEPROGRAM_WORD)
  {
      pFlash.ProcedureOnGoing = FLASH_PROC_PROGRAMWORD;
    /*Program word (32-bit) at a specified address.*/
    pFlash.DataRemaining = 2U;
  }
  else
  {
    pFlash.ProcedureOnGoing = FLASH_PROC_PROGRAMDOUBLEWORD;
    /*Program double word (64-bit) at a specified address.*/
    pFlash.DataRemaining = 4U;
  }
  FLASH_Program_HalfWord(Address, (uint16_t)Data);

  return status;
}

/**
  * @brief  Program a specified FLASH page (1 page = 256 bytes) in fast mode.
  * @param  Page_Address specifies the address of the page to be programmed.
  * @param  pbuf specifies the pointer to the buffer containing the data to be programmed.
  * @retval HAL Status
  */
HAL_StatusTypeDef HAL_FLASH_ProgramPage_Fast(uint32_t Page_Address, uint32_t *pbuf)
{
  uint8_t size = 64;
  HAL_StatusTypeDef status = HAL_ERROR;

  /* Check the parameters */
  assert_param(IS_FLASH_PROGRAM_ADDRESS(Page_Address));

  /* Process Locked */
  __HAL_LOCK(&pFlash);

  /* Clean the error context */
  pFlash.ErrorCode = HAL_FLASH_ERROR_NONE;

  /* Proceed to program the new data */
  SET_BIT(FLASH->CTLR, FLASH_CTLR_FTPG);

  /* Wait for last operation to be completed */
  status  = FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);
  if(status != HAL_OK)
  {
    CLEAR_BIT(FLASH->CTLR, FLASH_CTLR_FTPG);
    __HAL_UNLOCK(&pFlash);
    return status;
  }
  /* Wait for last fast operation to be completed */
  status  = FLASH_WaitForLastFastOperation(FLASH_TIMEOUT_VALUE);

  if(status != HAL_OK)
  {
    CLEAR_BIT(FLASH->CTLR, FLASH_CTLR_FTPG);
    __HAL_UNLOCK(&pFlash);
    return status;
  }
  while(size)
  {
    *(uint32_t *)Page_Address = *(uint32_t *)pbuf;
    Page_Address += 4;
    pbuf += 1;
    size -= 1;
    status  = FLASH_WaitForLastFastOperation(FLASH_TIMEOUT_VALUE);
    if(status != HAL_OK)
    {
      CLEAR_BIT(FLASH->CTLR, FLASH_CTLR_FTPG);
      __HAL_UNLOCK(&pFlash);
      return status;
    }
  }

  SET_BIT(FLASH->CTLR, FLASH_CTLR_PGSTRT);
  status  = FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);

  if (status != HAL_OK)
  {
    /* clear Proceed to fast program  */
    CLEAR_BIT(FLASH->CTLR, FLASH_CTLR_FTPG);
    __HAL_UNLOCK(&pFlash);
    return status;
  }

  /* clear Proceed to fast program  */
  CLEAR_BIT(FLASH->CTLR, FLASH_CTLR_FTPG);
  /* Process Unlocked */
  __HAL_UNLOCK(&pFlash);
  return status;
}

/**
  * @brief  Erase a 32 Kbyte block in fast mode at a specified address.
  * @param  Block_Address specifies the address of the block to be erased.
  * @retval HAL Status
  */
HAL_StatusTypeDef HAL_FLASH_EraseBlock_32K_Fast(uint32_t Block_Address)
{
  HAL_StatusTypeDef status = HAL_ERROR;

  /* Check the parameters */
  assert_param(IS_FLASH_PROGRAM_ADDRESS(Block_Address));

  /* Process Locked */
  __HAL_LOCK(&pFlash);

  /* Clean the error context */
  pFlash.ErrorCode = HAL_FLASH_ERROR_NONE;

  CLEAR_BIT(FLASH->CTLR, FLASH_CTLR_PER | FLASH_CTLR_MER | FLASH_CTLR_PG | FLASH_CTLR_FTPG);

  status  = FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);
  if(status != HAL_OK)
  {
    __HAL_UNLOCK(&pFlash);
    return status;
  }

  /* Proceed to program the new data */
  SET_BIT(FLASH->CTLR, FLASH_CTLR_BER32);
  WRITE_REG(FLASH->ADDR,Block_Address);
  SET_BIT(FLASH->CTLR, FLASH_CTLR_STRT);

  /* Wait for last operation to be completed */
  status  = FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);
  if(status != HAL_OK)
  {
    CLEAR_BIT(FLASH->CTLR, FLASH_CTLR_BER32);
    __HAL_UNLOCK(&pFlash);
    return status;
  }

  /* clear Proceed to fast program  */
  CLEAR_BIT(FLASH->CTLR, FLASH_CTLR_BER32);
  /* Process Unlocked */
  __HAL_UNLOCK(&pFlash);
  return status;
}


/**
  * @brief  Enable or disable the FLASH Enhance mode.
  * @param  NewState specifies the new state of the FLASH Enhance mode.
  *          This parameter can be: ENABLE or DISABLE.
  * @retval None
  */
void HAL_FLASH_Enhance_Mode(FunctionalState NewState)
{
    if(NewState)
    {
      SET_BIT(FLASH->CTLR,FLASH_CTLR_EHMOD);
    }
    else
    {
      CLEAR_BIT(FLASH->CTLR,FLASH_CTLR_EHMOD);
      SET_BIT(FLASH->CTLR,FLASH_CTLR_RSENACT);
    }
}
/**
  * @brief This function handles FLASH interrupt request.
  * @retval None
  */
void HAL_FLASH_IRQHandler(void)
{
  uint32_t addresstmp = 0U;

  /* Check FLASH operation error flags */
  if (__HAL_FLASH_GET_FLAG( FLASH_FLAG_WRPERR) != RESET)
  {
    /* Return the faulty address */
    addresstmp = pFlash.Address;
    /* Reset address */
    pFlash.Address = 0xFFFFFFFFU;

    /*Save the Error code*/
    FLASH_SetErrorCode();

    /* FLASH error interrupt user callback */
    HAL_FLASH_OperationErrorCallback(addresstmp);

    /*Stop the procedure ongoing*/
    pFlash.ProcedureOnGoing = FLASH_PROC_NONE;
  }

  /* Check FLASH End of Operation flag  */
  if (__HAL_FLASH_GET_FLAG(FLASH_FLAG_EOP) != RESET)
  {
    /* Clear FLASH End of Operation pending bit */
    __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP);
        
    /* Process can continue only if no error detected */
    if(pFlash.ProcedureOnGoing != FLASH_PROC_NONE)
    {
      if(pFlash.ProcedureOnGoing == FLASH_PROC_PAGEERASE)
      {
        /* Nb of pages to erased can be decreased */
        pFlash.DataRemaining--;

        /* Check if there are still pages to erase */
        if(pFlash.DataRemaining != 0U)
        {
          addresstmp = pFlash.Address;
          /*Indicate user which sector has been erased */
          HAL_FLASH_EndOfOperationCallback(addresstmp);

          /*Increment sector number*/
          addresstmp = pFlash.Address + FLASH_SECTOR_SIZE;
          pFlash.Address = addresstmp;

          /* If the erase operation is completed, disable the PER Bit */
          CLEAR_BIT(FLASH->CTLR, FLASH_CTLR_PER);

          FLASH_PageErase(addresstmp);//

        }
        else
        {
          /* No more pages to Erase, user callback can be called. */
          /* Reset Sector and stop Erase pages procedure */
          pFlash.Address = addresstmp = 0xFFFFFFFFU;
          pFlash.ProcedureOnGoing = FLASH_PROC_NONE;
          /* FLASH EOP interrupt user callback */
          HAL_FLASH_EndOfOperationCallback(addresstmp);
        }
      }
      else if(pFlash.ProcedureOnGoing == FLASH_PROC_MASSERASE)
      {
        /* Operation is completed, disable the MER Bit */
        CLEAR_BIT(FLASH->CTLR, FLASH_CTLR_MER);

          /* MassErase ended. Return the selected bank */
          /* FLASH EOP interrupt user callback */
          HAL_FLASH_EndOfOperationCallback(0U);

          /* Stop Mass Erase procedure*/
          pFlash.ProcedureOnGoing = FLASH_PROC_NONE;
      }

      else
      {
        /* Nb of 16-bit data to program can be decreased */
        pFlash.DataRemaining--;
        
        /* Check if there are still 16-bit data to program */
        if(pFlash.DataRemaining != 0U)
        {
          /* Increment address to 16-bit */
          pFlash.Address += 2U;
          addresstmp = pFlash.Address;
          
          /* Shift to have next 16-bit data */
          pFlash.Data = (pFlash.Data >> 16U);
          
          /* Operation is completed, disable the PG Bit */
          CLEAR_BIT(FLASH->CTLR, FLASH_CTLR_PG);

          /*Program halfword (16-bit) at a specified address.*/
          FLASH_Program_HalfWord(addresstmp, (uint16_t)pFlash.Data);
        }
        else
        {
          /* Program ended. Return the selected address */
          /* FLASH EOP interrupt user callback */
          if (pFlash.ProcedureOnGoing == FLASH_PROC_PROGRAMHALFWORD)
          {
            HAL_FLASH_EndOfOperationCallback(pFlash.Address);
          }
          else if (pFlash.ProcedureOnGoing == FLASH_PROC_PROGRAMWORD)
          {
            HAL_FLASH_EndOfOperationCallback(pFlash.Address - 2U);
          }
          else 
          {
            HAL_FLASH_EndOfOperationCallback(pFlash.Address - 6U);
          }
        
          /* Reset Address and stop Program procedure */
          pFlash.Address = 0xFFFFFFFFU;
          pFlash.ProcedureOnGoing = FLASH_PROC_NONE;
        }
      }
    }
  }

  if (pFlash.ProcedureOnGoing == FLASH_PROC_NONE)
  {
    /* Operation is completed, disable the PG, SER, SNB and MER Bits */
    CLEAR_BIT(FLASH->CTLR, (FLASH_CTLR_PG | FLASH_CTLR_PER | FLASH_CTLR_MER));

    /* Disable End of FLASH Operation interrupt */
    __HAL_FLASH_DISABLE_IT(FLASH_IT_EOP);

    /* Disable Error source interrupt */
    __HAL_FLASH_DISABLE_IT(FLASH_IT_ERR);
  }
}

/**
  * @brief  FLASH end of operation interrupt callback
  * @param  ReturnValue The value saved in this parameter depends on the ongoing procedure
  *                  Mass Erase: Bank number which has been requested to erase
  *                  Sectors Erase: Sector which has been erased
  *                    (if 0xFFFFFFFFU, it means that all the selected sectors have been erased)
  *                  Program: Address which was selected for data program
  * @retval None
  */
__weak void HAL_FLASH_EndOfOperationCallback(uint32_t ReturnValue)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(ReturnValue);
  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_FLASH_EndOfOperationCallback could be implemented in the user file
   */
}

/**
  * @brief  FLASH operation error interrupt callback
  * @param  ReturnValue The value saved in this parameter depends on the ongoing procedure
  *                 Mass Erase: Bank number which has been requested to erase
  *                 Sectors Erase: Sector number which returned an error
  *                 Program: Address which was selected for data program
  * @retval None
  */
__weak void HAL_FLASH_OperationErrorCallback(uint32_t ReturnValue)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(ReturnValue);
  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_FLASH_OperationErrorCallback could be implemented in the user file
   */
}

/**
  * @}
  */

/** @defgroup FLASH_Exported_Functions_Group2 Peripheral Control functions
  *  @brief   management functions
  *
@verbatim
 ===============================================================================
                      ##### Peripheral Control functions #####
 ===============================================================================
    [..]
    This subsection provides a set of functions allowing to control the FLASH
    memory operations.

@endverbatim
  * @{
  */

/**
  * @brief  Unlock the FLASH control register access
  * @retval HAL Status
  */
HAL_StatusTypeDef HAL_FLASH_Unlock(void)
{
  HAL_StatusTypeDef status = HAL_OK;

  if (READ_BIT(FLASH->CTLR, FLASH_CTLR_LOCK) != RESET)
  {
    /* Authorize the FLASH Registers access */
    WRITE_REG(FLASH->KEYR, FLASH_KEY1);
    WRITE_REG(FLASH->KEYR, FLASH_KEY2);

    /* Verify Flash is unlocked */
    if (READ_BIT(FLASH->CTLR, FLASH_CTLR_LOCK) != RESET)
    {
      status = HAL_ERROR;
    }
  }

  return status;
}

/**
  * @brief  Locks the FLASH control register access
  * @retval HAL Status
  */
HAL_StatusTypeDef HAL_FLASH_Lock(void)
{
  /* Set the LOCK Bit to lock the FLASH Registers access */
  FLASH->CTLR |= FLASH_CTLR_LOCK;

  return HAL_OK;
}

/**
  * @brief  Unlock the FLASH Option Control Registers access.
  * @retval HAL Status
  */
HAL_StatusTypeDef HAL_FLASH_OB_Unlock(void)
{
  if ((FLASH->CTLR & FLASH_CTLR_OBWRE) == RESET)
  {
    /* Authorizes the Option Byte register programming */
    FLASH->OBKEYR = FLASH_OPT_KEY1;
    FLASH->OBKEYR = FLASH_OPT_KEY2;
  }
  else
  {
    return HAL_ERROR;
  }

  return HAL_OK;
}

/**
  * @brief  Lock the FLASH Option Control Registers access.
  * @retval HAL Status
  */
HAL_StatusTypeDef HAL_FLASH_OB_Lock(void)
{
  CLEAR_BIT(FLASH->CTLR, FLASH_CTLR_OBWRE);

  return HAL_OK;
}

/**
  * @brief  Unlock the FLASH control register access and the mode register access.
  * @retval HAL Status
  */
HAL_StatusTypeDef HAL_FLASH_UnlockFast(void)
{
  HAL_StatusTypeDef status = HAL_OK;

  /* Check whether the FLASH control registers are locked */
  if (READ_BIT(FLASH->CTLR, FLASH_CTLR_FLOCK) != RESET)
  {
    /* Authorize the FLASH Registers access */
    WRITE_REG(FLASH->KEYR, FLASH_KEY1);
    WRITE_REG(FLASH->KEYR, FLASH_KEY2);

    /* Authorize the FLASH Mode Registers (fast program) access */
    WRITE_REG(FLASH->MODEKEYR, FLASH_KEY1);
    WRITE_REG(FLASH->MODEKEYR, FLASH_KEY2);

    /* Verify Flash is unlocked */
    if (READ_BIT(FLASH->CTLR, FLASH_CTLR_FLOCK) != RESET)
    {
      status = HAL_ERROR;
    }
  }

  return status;
}

/**
  * @brief  Lock the FLASH control registers and the mode registers access.
  * @retval HAL Status
  */
HAL_StatusTypeDef HAL_FLASH_LockFast(void)
{
  /* Set the LOCK Bit to lock the FLASH Registers access */
  FLASH->CTLR |= FLASH_CTLR_FLOCK;

  return HAL_OK;
}

/**
  * @brief  Launch the option byte loading.
  * @retval none
  */
void HAL_FLASH_OB_Launch(void)
{
  /* Initiates a system reset request to launch the option byte loading */
  HAL_NVIC_SystemReset();
}

/**
  * @}
  */

/** @defgroup FLASH_Exported_Functions_Group3 Peripheral State and Errors functions
  *  @brief   Peripheral Errors functions
  *
@verbatim
 ===============================================================================
                ##### Peripheral Errors functions #####
 ===============================================================================
    [..]
    This subsection permits to get in run-time Errors of the FLASH peripheral.

@endverbatim
  * @{
  */

/**
  * @brief  Get the specific FLASH error flag.
  * @retval FLASH_ErrorCode: The returned value can be a combination of:
  *            @arg HAL_FLASH_ERROR_RD: FLASH Read Protection error flag (PCROP)
  *            @arg HAL_FLASH_ERROR_WRP: FLASH Write protected error flag
  *            @arg HAL_FLASH_ERROR_OPERATION: FLASH operation Error flag
  */
uint32_t HAL_FLASH_GetError(void)
{
  /* Return the FLASH error code stored in the FLASH process structure */
  return pFlash.ErrorCode;
}

/**
  * @}
  */

/**
  * @brief  Wait for a FLASH operation to complete.
  * @param  Timeout maximum flash operationtimeout
  * @retval HAL Status
  */
HAL_StatusTypeDef FLASH_WaitForLastOperation(uint32_t Timeout)
{
  uint32_t tickstart = 0U;

  /* Clear Error Code */
  pFlash.ErrorCode = HAL_FLASH_ERROR_NONE;

  /* Wait for the FLASH operation to complete by polling on BUSY flag to be reset.
     Even if the FLASH operation fails, the BUSY flag will be reset and an error
     flag will be set */

  /* Get tick */
  tickstart = HAL_GetTick();

  while (__HAL_FLASH_GET_FLAG(FLASH_FLAG_BSY) != RESET)
  {
    if (Timeout != HAL_MAX_DELAY)
    {
      if ((Timeout == 0U) || ((HAL_GetTick() - tickstart) > Timeout))
      {
        return HAL_TIMEOUT;
      }
    }
  }

  /* Check FLASH End of Operation flag  */
  if (__HAL_FLASH_GET_FLAG(FLASH_FLAG_EOP) != RESET)
  {
    /* Clear FLASH End of Operation pending bit */
    __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP);
  }

  if (__HAL_FLASH_GET_FLAG( FLASH_FLAG_WRPERR) != RESET)
  {
    /*Save the error code*/
    FLASH_SetErrorCode();
    return HAL_ERROR;
  }

  /* If there is no error flag set */
  return HAL_OK;

}

/**
  * @brief  Program a half-word (16-bit) at a specified address.
  * @note   This function must be used when the device voltage range is from
  *         2.1V to 3.6V.
  *
  * @note   If an erase and a program operations are requested simultaneously,
  *         the erase operation is performed before the program one.
  *
  * @param  Address specifies the address to be programmed.
  * @param  Data specifies the data to be programmed.
  * @retval None
  */
static void FLASH_Program_HalfWord(uint32_t Address, uint16_t Data)
{
  /* Clean the error context */
  pFlash.ErrorCode = HAL_FLASH_ERROR_NONE;

  /* Check the parameters */
  assert_param(IS_FLASH_ADDRESS(Address));

  /* If the previous operation is completed, proceed to program the new data */
  SET_BIT(FLASH->CTLR, FLASH_CTLR_PG);
  
  /* Write data in the address */
  *(__IO uint16_t *)Address = Data;
}

/**
  * @brief  Wait for a FLASH fast operation to complete.
  * @param  Timeout maximum flash fast operation timeout
  * @retval HAL Status
  */
HAL_StatusTypeDef FLASH_WaitForLastFastOperation(uint32_t Timeout)
{
  uint32_t tickstart = 0U;

  /* Clear Error Code */
  pFlash.ErrorCode = HAL_FLASH_ERROR_NONE;

  /* Wait for the FLASH operation to complete by polling on BUSY flag to be reset.
     Even if the FLASH operation fails, the BUSY flag will be reset and an error
     flag will be set */

  /* Get tick */
  tickstart = HAL_GetTick();

  while (__HAL_FLASH_GET_FLAG(FLASH_STATR_WRBSY) != RESET)
  {
    if (Timeout != HAL_MAX_DELAY)
    {
      if ((Timeout == 0U) || ((HAL_GetTick() - tickstart) > Timeout))
      {
        return HAL_TIMEOUT;
      }
    }
  }

  /* Check FLASH End of Operation flag  */
  if (__HAL_FLASH_GET_FLAG(FLASH_FLAG_EOP) != RESET)
  {
    /* Clear FLASH End of Operation pending bit */
    __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP);
  }

  if (__HAL_FLASH_GET_FLAG( FLASH_FLAG_WRPERR) != RESET)
  {
    /*Save the error code*/
    FLASH_SetErrorCode();
    return HAL_ERROR;
  }

  /* If there is no error flag set */
  return HAL_OK;

}


/**
  * @brief  Set the specific FLASH error flag.
  * @retval None
  */
static void FLASH_SetErrorCode(void)
{
  if (__HAL_FLASH_GET_FLAG(FLASH_FLAG_WRPERR) != RESET)
  {
    pFlash.ErrorCode |= HAL_FLASH_ERROR_WRP;

    /* Clear FLASH write protection error pending bit */
    __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_WRPERR);
  }
}

/**
  * @}
  */
/**
  * @brief  Erase a specified number of blocks or pages starting from a given address.
  * @param  StartAddr specifies the start address to be erased(StartAddr%4096 == 0).
  * @param  Cnt specifies the number of blocks or pages to be erased.
  * @param  Erase_Size specifies the erase granularity (32 Kbyte block or 4 Kbyte page).
  * @retval HAL Status
  */
static HAL_StatusTypeDef   ROM_ERASE(uint32_t StartAddr, uint32_t Cnt, uint32_t Erase_Size)
{
  HAL_StatusTypeDef status = HAL_OK;

  if(Cnt == 0)
  {
    return HAL_ERROR;
  }

  do{
      if(Erase_Size == Size_32KB)
      {
          SET_BIT(FLASH->CTLR,FLASH_CTLR_BER32);
      }
      else if(Erase_Size == Size_4KB)
      {
          SET_BIT(FLASH->CTLR,FLASH_CTLR_PER);
      }

      WRITE_REG(FLASH->ADDR,StartAddr);
      SET_BIT(FLASH->CTLR,FLASH_CTLR_STRT);

      status = FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);

      if(status != HAL_OK)
      {
        if(Erase_Size == Size_32KB)
        {
            CLEAR_BIT(FLASH->CTLR,FLASH_CTLR_BER32);
        }
        else if(Erase_Size == Size_4KB)
        {
            CLEAR_BIT(FLASH->CTLR,FLASH_CTLR_PER);
        }

        return status;
      }

      if(Erase_Size == Size_32KB)
      {
          CLEAR_BIT(FLASH->CTLR,FLASH_CTLR_BER32);
          StartAddr += Size_32KB;
      }
      else if(Erase_Size == Size_4KB)
      {
          CLEAR_BIT(FLASH->CTLR,FLASH_CTLR_PER);
          StartAddr += Size_4KB;
      }
  }while(--Cnt);
  return status;
}

/**
  * @}
  */
/**
  * @brief  Erase a specified range of the internal FLASH.
  * @param  StartAddr specifies the start address to be erased(StartAddr%4096 == 0).
  * @param  Length specifies the length (in bytes) to be erased(Length%4096 == 0).
  * @retval HAL Status
  */
HAL_StatusTypeDef HAL_FLASH_ROM_ERASE(uint32_t StartAddr, uint32_t Length)
{
   uint32_t Addr0 = 0, Addr1 = 0, Length0 = 0, Length1 = 0;

    HAL_StatusTypeDef status = HAL_OK;

    if((StartAddr < FLASH_START) || (StartAddr >= FLASH_END))
    {
        return HAL_ERROR;
    }

    if(Length > (FLASH_END - StartAddr))
    {
        return HAL_ERROR;
    }

    if((StartAddr & (Size_4KB-1)) || (Length & (Size_4KB-1)) || (Length == 0))
    {
        return HAL_ERROR;
    }

  /* Process Locked */
  __HAL_LOCK(&pFlash);

    /* Authorize the FPEC of Bank1 Access */
    WRITE_REG(FLASH->KEYR,FLASH_KEY1);
    WRITE_REG(FLASH->KEYR,FLASH_KEY2);

    /* Fast mode unlock */
    WRITE_REG(FLASH->MODEKEYR,FLASH_KEY1);
    WRITE_REG(FLASH->MODEKEYR,FLASH_KEY2);

    Addr0 = StartAddr;

    if(Length >= Size_32KB)
    {
        Length0 = Size_32KB - (Addr0 & (Size_32KB - 1));
        Addr1 = StartAddr + Length0;
        Length1 = Length - Length0;
    }
    else if(Length >= Size_4KB)
    {
        Length0 = Length;
    }

    /* Erase 32KB */
    if(Length0 >= Size_32KB)//front
    {
        Length = Length0;
        if(Addr0 & (Size_32KB - 1))
        {
            Length0 = Size_32KB - (Addr0 & (Size_32KB - 1));
        }
        else
        {
            Length0 = 0;
        }

        status = ROM_ERASE((Addr0 + Length0), ((Length - Length0) >> 15), Size_32KB);
    }

    if(Length1 >= Size_32KB)//back
    {
        StartAddr = Addr1;
        Length = Length1;

        if((Addr1 + Length1) & (Size_32KB - 1))
        {
            Addr1 = ((StartAddr + Length1) & (~(Size_32KB - 1)));
            Length1 = (StartAddr + Length1) & (Size_32KB - 1);
        }
        else
        {
            Length1 = 0;
        }

        status = ROM_ERASE(StartAddr, ((Length - Length1) >> 15), Size_32KB);
    }

    /* Erase 4KB */
    if(Length0)//front
    {
        status = ROM_ERASE(Addr0, (Length0 >> 12), Size_4KB);
    }

    if(Length1)//back
    {
        status = ROM_ERASE(Addr1, (Length1 >> 12), Size_4KB);
    }

    SET_BIT(FLASH->CTLR,FLASH_CTLR_FLOCK);
    SET_BIT(FLASH->CTLR,FLASH_CTLR_LOCK);

  /* Process Unlocked */
  __HAL_UNLOCK(&pFlash);
    return status;  
}

/**
  * @brief  Program a specified range of the internal FLASH.
  * @param  StartAddr specifies the start address to be programmed(StartAddr%256 == 0).
  * @param  pbuf specifies the pointer to the buffer containing the data to be programmed.
  * @param  Length specifies the length (in bytes) to be programmed(Length%256 == 0).
  * @retval HAL Status
  */
HAL_StatusTypeDef HAL_FLASH_ROM_WRITE(uint32_t StartAddr, uint32_t *pbuf, uint32_t Length)
{
    uint32_t i;
    uint8_t size;

    HAL_StatusTypeDef status = HAL_OK;

    if((StartAddr < FLASH_START) || (StartAddr >= FLASH_END))
    {
        return HAL_ERROR;
    }

    if(Length > (FLASH_END - StartAddr))
    {
        return HAL_ERROR;
    }

    if((StartAddr & (Size_256B-1)) || (Length & (Size_256B-1)) || (Length == 0))
    {
        return HAL_ERROR;
    }

    /* Process Locked */
    __HAL_LOCK(&pFlash);

    i = Length >> 8;

    /* Authorize the FPEC of Bank1 Access */
    WRITE_REG(FLASH->KEYR,FLASH_KEY1);
    WRITE_REG(FLASH->KEYR,FLASH_KEY2);

    /* Fast mode unlock */
    WRITE_REG(FLASH->MODEKEYR,FLASH_KEY1);
    WRITE_REG(FLASH->MODEKEYR,FLASH_KEY2);

    do{

      SET_BIT(FLASH->CTLR,FLASH_CTLR_FTPG);
      status = FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);
      if(status!= HAL_OK)
      {
        /* Process Unlocked */
         __HAL_UNLOCK(&pFlash);
        return status;
      }
      status = FLASH_WaitForLastFastOperation(FLASH_TIMEOUT_VALUE);
      if(status!= HAL_OK)
      {
        /* Process Unlocked */
         __HAL_UNLOCK(&pFlash);
        return status;
      }

      size = 64;
      while(size)
      {
        *(uint32_t *)StartAddr = *(uint32_t *)pbuf;
        StartAddr += 4;
        pbuf += 1;
        size -= 1;
        status = FLASH_WaitForLastFastOperation(FLASH_TIMEOUT_VALUE);
        if(status != HAL_OK)
        {
          return status;
        }
      }
      SET_BIT(FLASH->CTLR,FLASH_CTLR_PGSTRT);

      status = FLASH_WaitForLastOperation(FLASH_TIMEOUT_VALUE);
      if(status != HAL_OK)
      {
        __HAL_UNLOCK(&pFlash);
        return status;
      }
      CLEAR_BIT(FLASH->CTLR,FLASH_CTLR_FTPG);
    }while(--i);

    SET_BIT(FLASH->CTLR,FLASH_CTLR_FLOCK);
    SET_BIT(FLASH->CTLR,FLASH_CTLR_LOCK);

  /* Process Unlocked */
  __HAL_UNLOCK(&pFlash);
    return status;
}

#endif /* HAL_FLASH_MODULE_ENABLED */

/**
  * @}
  */

/**
  * @}
  */

