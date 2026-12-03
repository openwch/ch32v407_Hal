/********************************** (C) COPYRIGHT *******************************
* File Name          : psram.c
* Description        : BSP layer for the CH32V407 built-in PSRAM.
*                      Ported from the WCH PSRAM example
*                      (EXAM/PSRAM/PSRAM/User/PSRAM.c) onto the project HAL layer
*                      (ch32v407_hal_psram.h / ch32v407_hal_psram.c).
*******************************************************************************/
#include "psram.h"
#include "ch32v407_hal.h"      /* HAL_Delay() */

/* PSRAM handle owned by the BSP layer */
static HAL_PSRAM_HandleTypeDef g_PSRAM_Handle;

/*********************************************************************
 * @fn      PSRAM_Init
 *
 * @brief   Controller initialization (equivalent to PSRAM_INIT in the
 *          official example):
 *          clock -> reset -> CTLR/TIMING -> stability wait ->
 *          200MHz read/write latency level
 *
 * @return  none
 */
void PSRAM_Init(void)
{
    PSRAM_TimingInitTypeDef timing = {0};

    timing.PSRAM_trc   = PSRAM_TIMING_TRC_INT;
    timing.PSRAM_tcph  = PSRAM_TIMING_TCPH_INT;
    timing.PSRAM_txlpd = PSRAM_TIMING_TXLPD_INT;

    g_PSRAM_Handle.Instance               = PSRAM;
    g_PSRAM_Handle.Init.PSRAM_cfifo       = PSRAM_CFIFO_SEL;
    g_PSRAM_Handle.Init.PSRAM_cap_cfg     = PSRAM_CAP_CFG;
    g_PSRAM_Handle.Init.PSRAM_exti_lpmd   = PSRAM_EXIT_LPMD;
    g_PSRAM_Handle.Init.PSRAMTimingStruct = &timing;
    g_PSRAM_Handle.State                  = HAL_PSRAM_STATE_RESET;

    /* Clock / controller reset / CTLR / TIMING / stability wait */
    if (HAL_PSRAM_Init(&g_PSRAM_Handle) != HAL_OK)
    {
        return;
    }

    /* Read/write latency: MR4 write latency / MR0 read latency + controller LATENCY register */
    SetWrLatency(MR4_Write_200M, Latency_200M);
    SetRdLatency(MR0_Read_200M, Latency_200M, Read_Variable);
}

/*********************************************************************
 * @fn      Wait_Busy_0
 *
 * @brief   Wait until the BUSY bit is cleared by the controller
 *
 * @return  none
 */
void Wait_Busy_0(void)
{
    while (HAL_PSRAM_IsBusy(&g_PSRAM_Handle) != 0U)
    {
    }
}

/*********************************************************************
 * @fn      PSRAMWriteReg
 *
 * @brief   Write a PSRAM mode register
 *
 * @param   Addr - CMD_MR_ADDR_0/1/2/4/6/8
 *          Data - data to write
 *
 * @return  none
 */
void PSRAMWriteReg(uint32_t Addr, uint16_t Data)
{
    Wait_Busy_0();
    HAL_PSRAM_SetData(&g_PSRAM_Handle, Data);
    HAL_PSRAM_SetMRAddr(&g_PSRAM_Handle, (uint8_t)Addr);
    HAL_PSRAM_SetCMD(&g_PSRAM_Handle, (uint8_t)CMD_MR_WRITE);
    HAL_PSRAM_SetBusy(&g_PSRAM_Handle, ENABLE);
    HAL_PSRAM_SetMW(&g_PSRAM_Handle, ENABLE);
    Wait_Busy_0();
}

/*********************************************************************
 * @fn      ReadReg
 *
 * @brief   Read a PSRAM mode register
 *
 * @param   Addr - CMD_MR_ADDR_0/1/2/4/6/8
 *
 * @return  register data
 */
uint32_t ReadReg(uint32_t Addr)
{
    uint16_t data = 0U;

    HAL_PSRAM_SetMRAddr(&g_PSRAM_Handle, (uint8_t)Addr);
    HAL_PSRAM_SetCMD(&g_PSRAM_Handle, (uint8_t)CMD_MR_READ);
    HAL_PSRAM_SetBusy(&g_PSRAM_Handle, ENABLE);
    HAL_PSRAM_SetMW(&g_PSRAM_Handle, DISABLE);
    Wait_Busy_0();
    (void)HAL_PSRAM_GetData(&g_PSRAM_Handle, &data);
    return (uint32_t)data;
}

/*********************************************************************
 * @fn      SetWrLatency
 *
 * @brief   Set write latency: write MR4 and configure the controller write latency
 *
 * @param   PSRAM_Fre      - MR4_Write_133M / 166M / 200M
 *          Write_Latency  - Latency_66M ... Latency_200M
 *
 * @return  none
 */
void SetWrLatency(uint32_t PSRAM_Fre, uint32_t Write_Latency)
{
    HAL_PSRAM_SetData(&g_PSRAM_Handle, (uint16_t)(PSRAM_Fre << 5));
    HAL_PSRAM_SetWriteLatency(&g_PSRAM_Handle, Write_Latency);
    HAL_PSRAM_SetMRAddr(&g_PSRAM_Handle, (uint8_t)CMD_MR_ADDR_4);
    HAL_PSRAM_SetCMD(&g_PSRAM_Handle, (uint8_t)CMD_MR_WRITE);
    HAL_PSRAM_SetBusy(&g_PSRAM_Handle, ENABLE);
    HAL_PSRAM_SetMW(&g_PSRAM_Handle, ENABLE);
    Wait_Busy_0();
}

/*********************************************************************
 * @fn      SetRdLatency
 *
 * @brief   Set read latency: write MR0 and configure the controller read latency
 *
 * @param   PSRAM_Fre          - MR0_Read_133M / 166M / 200M
 *          Read_Latency       - Latency_66M ... Latency_200M
 *          Read_Latency_Type  - Read_Variable / Read_Fixed
 *
 * @return  none
 */
void SetRdLatency(uint32_t PSRAM_Fre, uint32_t Read_Latency, uint32_t Read_Latency_Type)
{
    (void)Read_Latency_Type;
    HAL_PSRAM_SetData(&g_PSRAM_Handle, (uint16_t)(PSRAM_Fre << 2));
    HAL_PSRAM_SetReadLatency(&g_PSRAM_Handle, Read_Latency);
    HAL_PSRAM_SetMRAddr(&g_PSRAM_Handle, (uint8_t)CMD_MR_ADDR_0);
    HAL_PSRAM_SetCMD(&g_PSRAM_Handle, (uint8_t)CMD_MR_WRITE);
    HAL_PSRAM_SetBusy(&g_PSRAM_Handle, ENABLE);
    HAL_PSRAM_SetMW(&g_PSRAM_Handle, ENABLE);
    Wait_Busy_0();
}

/*********************************************************************
 * @fn      PSRAMDMAWrite
 *
 * @brief   DMA write to PSRAM: memory -> PSRAM
 *
 * @param   pBuffer   - source data
 *          WriteAddr - PSRAM address (starting from 0x80000000)
 *          n         - number of data items
 *          dataWidth - PSRAM_MEMORYSIZE_16bit / 32bit
 *          ONEBL     - DMA_BRST_NUM2 / 4 / 6 / 8 / 16
 *          TOUT      - DMA_PAUSE_TIM0 ... 15
 *
 * @return  none
 */
void PSRAMDMAWrite(uint32_t *pBuffer, uint32_t WriteAddr, uint32_t n,
                   uint32_t dataWidth, uint32_t ONEBL, uint32_t TOUT)
{
    PSRAM_DMATypeDef dma = {0};

    dma.PSRAM_DMA_DAT_DIR     = HAL_PSRAM_DMA_DIR_PSRAM;   /* 1 = MEM -> PSRAM */
    dma.PSRAM_DMA_DATA_NUM    = n;
    dma.PSRAM_DMA_DMA_ONEBL   = ONEBL;
    dma.PSRAM_DMA_MEMORY_SIZE = dataWidth;
    dma.PSRAM_DMA_TOWBL_TOUT  = TOUT;

    if (HAL_PSRAM_DMA_Start(&g_PSRAM_Handle, pBuffer, WriteAddr, &dma) != HAL_OK)
    {
        return;
    }

    while (HAL_PSRAM_GetTranFlagStatus(&g_PSRAM_Handle, HAL_PSRAM_IT_DMA) == RESET)
    {
    }

    HAL_PSRAM_ClearITPendingBit(&g_PSRAM_Handle, HAL_PSRAM_IT_DMA);
    (void)HAL_PSRAM_DMA_Stop(&g_PSRAM_Handle);
}

/*********************************************************************
 * @fn      PSRAMDMARead
 *
 * @brief   DMA read from PSRAM: PSRAM -> memory
 *
 * @param   pBuffer  - destination buffer
 *          ReadAddr - PSRAM address (starting from 0x80000000)
 *          n / dataWidth / ONEBL / TOUT same as PSRAMDMAWrite
 *
 * @return  none
 */
void PSRAMDMARead(uint32_t *pBuffer, uint32_t ReadAddr, uint32_t n,
                  uint32_t dataWidth, uint32_t ONEBL, uint32_t TOUT)
{
    PSRAM_DMATypeDef dma = {0};

    dma.PSRAM_DMA_DAT_DIR     = HAL_PSRAM_DMA_DIR_MEM;     /* 0 = PSRAM -> MEM */
    dma.PSRAM_DMA_DATA_NUM    = n;
    dma.PSRAM_DMA_DMA_ONEBL   = ONEBL;
    dma.PSRAM_DMA_MEMORY_SIZE = dataWidth;
    dma.PSRAM_DMA_TOWBL_TOUT  = TOUT;

    if (HAL_PSRAM_DMA_Start(&g_PSRAM_Handle, pBuffer, ReadAddr, &dma) != HAL_OK)
    {
        return;
    }

    while (HAL_PSRAM_GetTranFlagStatus(&g_PSRAM_Handle, HAL_PSRAM_IT_DMA) == RESET)
    {
    }

    HAL_PSRAM_ClearITPendingBit(&g_PSRAM_Handle, HAL_PSRAM_IT_DMA);
    (void)HAL_PSRAM_DMA_Stop(&g_PSRAM_Handle);
}

/*********************************************************************
 * @fn      Global_RST_Set
 *
 * @brief   Global PSRAM reset (the reset requires at least 2us)
 *
 * @return  none
 */
void Global_RST_Set(void)
{
    (void)HAL_PSRAM_SetCMD(&g_PSRAM_Handle, (uint8_t)CMD_MR_RESET);
    (void)HAL_PSRAM_SetBusy(&g_PSRAM_Handle, ENABLE);
    /* The official example uses Delay_Us(20); HAL_Delay has a 1ms resolution,
       so 1ms is used to guarantee a sufficient delay */
    HAL_Delay(1);
}
