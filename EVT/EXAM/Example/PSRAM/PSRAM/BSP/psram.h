/********************************** (C) COPYRIGHT *******************************
* File Name          : psram.h
* Description        : BSP layer for the CH32V407 built-in PSRAM.
*                      Chip level API ported from the WCH PSRAM example
*                      (EXAM/PSRAM/PSRAM/User/PSRAM.h) onto the project HAL layer
*                      (ch32v407_hal_psram.h).
*******************************************************************************/
#ifndef __PSRAM_H
#define __PSRAM_H

#ifdef __cplusplus
extern "C" {
#endif

#include "ch32v407_hal_psram.h"

/* ==================================================================
 * 1. Capacity
 * ================================================================== */
#define Memory32Mb                  (0U)
#define Memory64Mb                  (1U)

/* CH32V407VET / CH32V407WEU: 64Mb; CH32V407RET: 32Mb */
#define PSRAM_Memory                Memory64Mb

/* ==================================================================
 * 2. MR address
 * ================================================================== */
#define CMD_MR_ADDR_0               HAL_PSRAM_MR_ADDR_0
#define CMD_MR_ADDR_1               HAL_PSRAM_MR_ADDR_1
#define CMD_MR_ADDR_2               HAL_PSRAM_MR_ADDR_2
#define CMD_MR_ADDR_4               HAL_PSRAM_MR_ADDR_4
#define CMD_MR_ADDR_6               HAL_PSRAM_MR_ADDR_6
#define CMD_MR_ADDR_8               HAL_PSRAM_MR_ADDR_8

/* ==================================================================
 * 3. Command codes (read back from CMD1_CFG at runtime, same as the
 *    official example)
 * ================================================================== */
#define CMD_MR_RESET                HAL_PSRAM_CMD_MR_RESET
#define CMD_MR_READ                 HAL_PSRAM_CMD_MR_READ
#define CMD_MR_WRITE                HAL_PSRAM_CMD_MR_WRITE

/* ==================================================================
 * 4. Frequency / latency encoding
 * ================================================================== */
#define Hfreq_En                    (0x01U)

#define Fre_133M                    HAL_PSRAM_FRE_133M
#define Fre_166M                    HAL_PSRAM_FRE_166M
#define Fre_200M                    HAL_PSRAM_FRE_200M
#define Fre_225M                    HAL_PSRAM_FRE_225M
#define Fre_250M                    HAL_PSRAM_FRE_250M
#define Fre_300M                    HAL_PSRAM_FRE_300M

#define MR4_Write_133M              HAL_PSRAM_MR4_WR_133M
#define MR4_Write_166M              HAL_PSRAM_MR4_WR_166M
#define MR4_Write_200M              HAL_PSRAM_MR4_WR_200M
#define MR4_Write_225M              HAL_PSRAM_MR0_RD_225M
#define MR4_Write_250M              HAL_PSRAM_MR0_RD_250M
#define MR4_Write_300M              HAL_PSRAM_MR0_RD_300M

#define MR0_Read_133M               HAL_PSRAM_MR0_RD_133M
#define MR0_Read_166M               HAL_PSRAM_MR0_RD_166M
#define MR0_Read_200M               HAL_PSRAM_MR0_RD_200M
#define MR0_Read_225M               HAL_PSRAM_LAT_225M
#define MR0_Read_250M               HAL_PSRAM_LAT_250M
#define MR0_Read_300M               HAL_PSRAM_LAT_300M


#define Latency_66M                 HAL_PSRAM_LAT_66M
#define Latency_109M                HAL_PSRAM_LAT_109M
#define Latency_133M                HAL_PSRAM_LAT_133M
#define Latency_166M                HAL_PSRAM_LAT_166M
#define Latency_200M                HAL_PSRAM_LAT_200M
#define Latency_225M                HAL_PSRAM_LAT_225M
#define Latency_250M                HAL_PSRAM_LAT_250M
#define Latency_300M                HAL_PSRAM_LAT_300M


#define Read_Variable               HAL_PSRAM_RD_VARIABLE
#define Read_Fixed                  HAL_PSRAM_RD_FIXED

/* ==================================================================
 * 5. Controller initialization parameters (same as PSRAM_INIT in the
 *    official example)
 * ================================================================== */
#define PSRAM_CFIFO_SEL             PSRAM_CFIFO_BTWWRRD
#define PSRAM_EXIT_LPMD             HAL_PSRAM_LPMD_Disable
#define PSRAM_TIMING_TRC_INT        (0x14U)
#define PSRAM_TIMING_TCPH_INT       (0x0CU)
#define PSRAM_TIMING_TXLPD_INT      (0x07U)

/* Capacity encoding (the official example uses the PSRAM_CAPCFG_xx spelling) */
#define PSRAM_CAPCFG_32M            PSRAM_CAP_32M
#define PSRAM_CAPCFG_64M            PSRAM_CAP_64M

#if (PSRAM_Memory == Memory32Mb)
#define PSRAM_CAP_CFG               PSRAM_CAPCFG_32M
#else
#define PSRAM_CAP_CFG               PSRAM_CAPCFG_64M
#endif

/* DMA data width (the official example uses the PSRAM_MEMORYSIZE_xx spelling) */
#define PSRAM_MEMORYSIZE_16bit      HAL_PSRAM_DMA_SIZE_16BIT
#define PSRAM_MEMORYSIZE_32bit      HAL_PSRAM_DMA_SIZE_32BIT

/* DMA burst length (the official example uses the DMA_BRST_xx spelling) */
#define DMA_BRST_NUM2               PSRAM_DMA_BRST_NUM2
#define DMA_BRST_NUM4               PSRAM_DMA_BRST_NUM4
#define DMA_BRST_NUM6               PSRAM_DMA_BRST_NUM6
#define DMA_BRST_NUM8               PSRAM_DMA_BRST_NUM8
#define DMA_BRST_NUM16              PSRAM_DMA_BRST_NUM16

/* DMA pause time (the official example uses the DMA_PAUSE_TIMxx spelling) */
#define DMA_PAUSE_TIM0              PSRAM_DMA_PAUSE_TIM0
#define DMA_PAUSE_TIM1              PSRAM_DMA_PAUSE_TIM1
#define DMA_PAUSE_TIM2              PSRAM_DMA_PAUSE_TIM2
#define DMA_PAUSE_TIM3              PSRAM_DMA_PAUSE_TIM3
#define DMA_PAUSE_TIM4              PSRAM_DMA_PAUSE_TIM4
#define DMA_PAUSE_TIM5              PSRAM_DMA_PAUSE_TIM5
#define DMA_PAUSE_TIM6              PSRAM_DMA_PAUSE_TIM6
#define DMA_PAUSE_TIM7              PSRAM_DMA_PAUSE_TIM7
#define DMA_PAUSE_TIM8              PSRAM_DMA_PAUSE_TIM8
#define DMA_PAUSE_TIM9              PSRAM_DMA_PAUSE_TIM9
#define DMA_PAUSE_TIM10             PSRAM_DMA_PAUSE_TIM10
#define DMA_PAUSE_TIM11             PSRAM_DMA_PAUSE_TIM11
#define DMA_PAUSE_TIM12             PSRAM_DMA_PAUSE_TIM12
#define DMA_PAUSE_TIM13             PSRAM_DMA_PAUSE_TIM13
#define DMA_PAUSE_TIM14             PSRAM_DMA_PAUSE_TIM14
#define DMA_PAUSE_TIM15             PSRAM_DMA_PAUSE_TIM15

/* ==================================================================
 * 6. BSP API (same names and parameters as the official PSRAM.c/h,
 *    internally calling the HAL layer)
 * ================================================================== */
/* Controller init: clock / reset / CTLR / TIMING / stability wait / 200MHz latency level */
void     PSRAM_Init(void);

/* Mode register read/write */
void     Wait_Busy_0(void);
void     PSRAMWriteReg(uint32_t Addr, uint16_t Data);
uint32_t ReadReg(uint32_t Addr);

/* Read/write latency setup (writes both the MR register and the controller LATENCY register) */
void     SetWrLatency(uint32_t PSRAM_Fre, uint32_t Write_Latency);
void     SetRdLatency(uint32_t PSRAM_Fre, uint32_t Read_Latency, uint32_t Read_Latency_Type);

/* Blocking DMA read/write */
void     PSRAMDMAWrite(uint32_t *pBuffer, uint32_t WriteAddr, uint32_t n,
                       uint32_t dataWidth, uint32_t ONEBL, uint32_t TOUT);
void     PSRAMDMARead (uint32_t *pBuffer, uint32_t ReadAddr, uint32_t n,
                       uint32_t dataWidth, uint32_t ONEBL, uint32_t TOUT);

/* Global reset */
void     Global_RST_Set(void);

#ifdef __cplusplus
}
#endif
#endif /* __PSRAM_H */
