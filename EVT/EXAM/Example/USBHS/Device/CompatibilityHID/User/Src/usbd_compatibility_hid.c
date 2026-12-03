/********************************** (C) COPYRIGHT *******************************
 * File Name          : usbd_compatibility_hid.c
 * Author             : WCH
 * Version            : V1.0.0
 * Date               : 2026/01/19
 * Description        :
*********************************************************************************
* Copyright (c) 2026 Nanjing Qinheng Microelectronics Co., Ltd.
* Attention: This software (modified or not) and binary are used for 
* microcontroller manufactured by Nanjing Qinheng Microelectronics.
*******************************************************************************/

#include "ch32v407_usbhs_device.h"
#include "usbd_compatibility_hid.h"
#include "ch32v407_ll_gpio.h"
#include "ch32v407_ll_usart.h"
#include "ch32v407_ll_dma.h"
#include "ch32v407_ll_tim.h"
#include "ch32v407_ll_rcc.h"
#include <stdio.h>


/******************************************************************************/
/* Macro definitions */
#define DEF_UART                   USART2
#define DEF_UART_TX_DMA_CH         DMA1_Channel7
#define DEF_UART_RX_DMA_CH         DMA1_Channel6

__attribute__ ((aligned(4))) uint8_t UART_RxBuffer[DEF_UART_BUF_SIZE];          // UART Rx Buffer
__attribute__ ((aligned(4))) uint8_t  HID_Report_Buffer[DEF_USBD_HS_PACK_SIZE + 1]; // HID Report Buffer
volatile uint8_t HID_Set_Report_Flag = SET_REPORT_DEAL_OVER;                    // HID SetReport flag

volatile uint16_t UART_TimeOut;                                                 // UART RX timeout flag
volatile uint8_t  UART_Tx_Flag = 0;                                             // UART TX flag

volatile uint16_t UART_RX_CurCnt = 0;                                           // UART DMA current remain count
volatile uint16_t UART_RX_LastCnt = 0;                                          // UART DMA last remain count
volatile uint16_t UART_Rx_RemainLen = 0;                                        // UART RX data remain len
volatile uint16_t UART_Rx_Deal_Ptr = 0;                                         // UART RX data deal pointer

volatile uint16_t Data_Pack_Max_Len = 0;                                        // UART data packet length in hid packet
volatile uint16_t Head_Pack_Len = 0;                                            // UART head packet( valid data length ) length in hid packet
/*********************************************************************
 * @fn      TIM2_Init
 *
 * @brief   Timer2 100us initialisation
 *
 * @return  none
 */
void TIM2_Init( void )
{
    LL_PB1_EnableClock( LL_PB1_PERIPH_TIM2 );

    LL_TIM_SetCounterMode( TIM2, LL_TIM_COUNTERMODE_UP );
    LL_TIM_SetPrescaler( TIM2, SystemCoreClock / 1000000U - 1U );
    LL_TIM_SetAutoReload( TIM2, 100U - 1U );
    LL_TIM_GenerateEvent_UPDATE( TIM2 );
    LL_TIM_ClearFlag_UPDATE( TIM2 );

    LL_TIM_EnableIT_UPDATE( TIM2 );
    NVIC_SetPriority( TIM2_IRQn, 1U );
    NVIC_EnableIRQ( TIM2_IRQn );
    LL_TIM_EnableCounter( TIM2 );
}

/*********************************************************************
 * @fn      UART_OnTimerTick
 *
 * @brief   One 100us tick for the UART receive timeout, called from TIM2 IRQ.
 *
 * @return  none
 */
void UART_OnTimerTick( void )
{
    UART_TimeOut++;
}

/*********************************************************************
 * @fn      UART_DMA_Init
 *
 * @brief   UART DMA initialization
 *
 * @return  none
 */
void UART_DMA_Init( void )
{
    LL_DMA_InitTypeDef dma = {0};

    LL_HB_EnableClock( LL_HB_PERIPH_DMA1 );

    dma.PeriphInc           = LL_DMA_PERIPH_NOINCREMENT;
    dma.MemInc              = LL_DMA_MEMORY_INCREMENT;
    dma.PeriphDataAlignment = LL_DMA_PDATAALIGN_BYTE;
    dma.MemDataAlignment    = LL_DMA_MDATAALIGN_BYTE;
    dma.Priority            = LL_DMA_PRIORITY_MEDIUM;

    /* UART Tx DMA initialization */
    LL_DMA_DisableChannel( DEF_UART_TX_DMA_CH );
    LL_DMA_DeInit( DEF_UART_TX_DMA_CH );
    dma.Direction = LL_DMA_DIRECTION_MEMORY_TO_PERIPH;
    dma.Mode      = LL_DMA_MODE_NORMAL;
    (void)LL_DMA_Init( DEF_UART_TX_DMA_CH, &dma );
    LL_DMA_SetPeriphAddress( DEF_UART_TX_DMA_CH, (uint32_t)&DEF_UART->DATAR );

    /* UART Rx DMA initialization */
    LL_DMA_DisableChannel( DEF_UART_RX_DMA_CH );
    LL_DMA_DeInit( DEF_UART_RX_DMA_CH );
    dma.Direction = LL_DMA_DIRECTION_PERIPH_TO_MEMORY;
    dma.Mode      = LL_DMA_MODE_CIRCULAR;
    (void)LL_DMA_Init( DEF_UART_RX_DMA_CH, &dma );
    LL_DMA_SetPeriphAddress( DEF_UART_RX_DMA_CH, (uint32_t)&DEF_UART->DATAR );
    LL_DMA_SetMemoryAddress( DEF_UART_RX_DMA_CH, (uint32_t)UART_RxBuffer );
    LL_DMA_SetDataLength( DEF_UART_RX_DMA_CH, DEF_UART_BUF_SIZE );
    LL_DMA_EnableChannel( DEF_UART_RX_DMA_CH );
    LL_USART_EnableDMAReq_RX( DEF_UART );
}


/*********************************************************************
 * @fn      UART_Init
 *
 * @brief   UART DMA initialization
 *
 * @return  none
 */
void UART_Init( void )
{
    LL_USART_InitTypeDef usart = {0};

    LL_PB2_EnableClock( LL_PB2_PERIPH_IOPA );
    LL_PB1_EnableClock( LL_PB1_PERIPH_USART2 );

    /* UART GPIO Init: PA2 USART2_TX, PA3 USART2_RX */
    LL_GPIO_SetPinConfig( GPIOA, LL_GPIO_PIN_2,
                          LL_GPIO_CONFIG_OUTPUT_PP | LL_GPIO_SPEED_50MHZ );
    LL_GPIO_SetOutputPin( GPIOA, LL_GPIO_PIN_2 );
    LL_GPIO_SetPinConfig( GPIOA, LL_GPIO_PIN_2,
                          LL_GPIO_CONFIG_AF_PP | LL_GPIO_SPEED_50MHZ );
    LL_GPIO_SetPinConfig( GPIOA, LL_GPIO_PIN_3, LL_GPIO_CONFIG_INPUT_PULL );
    LL_GPIO_SetPinPull( GPIOA, LL_GPIO_PIN_3, LL_GPIO_PULL_UP );

    /* UART Init */
    LL_USART_Disable( DEF_UART );
    LL_USART_StructInit( &usart );
    usart.BaudRate            = 115200;
    usart.DataWidth           = LL_USART_DATAWIDTH_8B;
    usart.StopBits            = LL_USART_STOPBITS_1;
    usart.Parity              = LL_USART_PARITY_NONE;
    usart.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
    usart.TransferDirection   = LL_USART_DIRECTION_TX_RX;
    usart.OverSampling        = LL_USART_OVERSAMPLING_16;
    (void)LL_USART_Init( DEF_UART, &usart );

    LL_USART_ClearFlag_TC( DEF_UART );
    LL_USART_Enable( DEF_UART );
}

void UART_DMA_Tx(uint8_t *pbuf,uint16_t len)
{
    LL_USART_ClearFlag_TC( DEF_UART );
    LL_DMA_DisableChannel( DEF_UART_TX_DMA_CH );
    LL_DMA_SetMemoryAddress( DEF_UART_TX_DMA_CH, (uint32_t)pbuf );
    LL_DMA_SetDataLength( DEF_UART_TX_DMA_CH, len );
    LL_DMA_EnableChannel( DEF_UART_TX_DMA_CH );
    LL_USART_EnableDMAReq_TX( DEF_UART );
}

/*********************************************************************
 * @fn      UART_Rx_Service
 *
 * @brief   UART rx service routine that sends the data received by
 *          uart via USB-HID.
 *
 * @return  none
 */
void UART_Rx_Service( void )
{
    uint16_t pkg_len;
    uint16_t u16_temp;
    uint16_t remain_len;

    /* Get uart rx data */
    UART_RX_CurCnt = (uint16_t)LL_DMA_GetDataLength(DEF_UART_RX_DMA_CH);                              // Get DMA remaining count
    if (UART_RX_LastCnt != UART_RX_CurCnt)
    {
        if (UART_RX_LastCnt > UART_RX_CurCnt)
        {
            u16_temp = UART_RX_LastCnt - UART_RX_CurCnt;
        }
        else
        {
            u16_temp = UART_RX_LastCnt + ( DEF_UART_BUF_SIZE - UART_RX_CurCnt );
        }

        UART_RX_LastCnt = UART_RX_CurCnt;

        if ((UART_Rx_RemainLen + u16_temp) > DEF_UART_BUF_SIZE )
        {
            printf("Uart RX_buffer overflow\n");                                           // overflow: New data overwrites old data
        }
        else
        {
            UART_Rx_RemainLen += u16_temp;
        }
        UART_TimeOut = 0;
    }

    /* Pass-through uart data to USB-HID  */
    if (UART_Rx_RemainLen)
    {
        /* Determine if the USB endpoint is allowed to upload */
        if ( (USBHSD->UEP2_TX_CTRL & USBHS_UEP_T_RES_MASK) == USBHS_UEP_T_RES_NAK )
        {
            /* Calculate the length of this packet upload via USB. */
            remain_len = UART_Rx_RemainLen;
            pkg_len = 0x00;

            if (remain_len >= Data_Pack_Max_Len)
            {
                remain_len = Data_Pack_Max_Len;
                pkg_len = remain_len;
            }
            else
            {
                if (UART_TimeOut > DEF_UART_TOUT_TIME)
                {
                    pkg_len = remain_len;
                }
            }

            if ( pkg_len > ( DEF_UART_BUF_SIZE - UART_Rx_Deal_Ptr )  )
            {
                pkg_len = ( DEF_UART_BUF_SIZE - UART_Rx_Deal_Ptr );                       // The data at the end of the buffer will be sent directly.
            }

            /* Upload packet via USB. */
            if (pkg_len)
            {
                memset(USBHS_EP2_Tx_Buf, 0, (USBHS_DevSpeed == USBHS_SPEED_HIGH) ? DEF_USBD_HS_PACK_SIZE : DEF_USBD_FS_PACK_SIZE);
                USBHS_EP2_Tx_Buf[0] = (uint8_t)pkg_len;
                if (USBHS_DevSpeed == USBHS_SPEED_HIGH)
                {
                    USBHS_EP2_Tx_Buf[1] = (uint8_t)(pkg_len >> 8) ;
                }
                memcpy(USBHS_EP2_Tx_Buf + Head_Pack_Len,&UART_RxBuffer[UART_Rx_Deal_Ptr],pkg_len);
                USBHSD->UEP2_TX_DMA  = (uint32_t)(uint8_t *)USBHS_EP2_Tx_Buf;
                USBHSD->UEP2_TX_LEN = (USBHS_DevSpeed == USBHS_SPEED_HIGH) ? DEF_USBD_HS_PACK_SIZE : DEF_USBD_FS_PACK_SIZE;
                USBHSD->UEP2_TX_CTRL = ((USBHSD->UEP2_TX_CTRL) & ~USBHS_UEP_T_RES_MASK) | USBHS_UEP_T_RES_ACK;
                UART_Rx_RemainLen -= pkg_len;
                UART_Rx_Deal_Ptr += pkg_len;
                if (UART_Rx_Deal_Ptr >= DEF_UART_BUF_SIZE)
                {
                    UART_Rx_Deal_Ptr = 0x00;
                }

            }
        }
    }

}

/*********************************************************************
 * @fn      UART_Tx_Service
 *
 * @brief   UART tx service routine that sends the data received by
 *          USB-HID via uart.
 *
 * @return  none
 */
void UART_Tx_Service( void )
{
    uint16_t pkg_len = 0;
    uint8_t *pbuf;
    if (UART_Tx_Flag)
    {
        if (LL_USART_IsActiveFlag_TC(DEF_UART))                                  // Check whether uart has finished sending.
        {
            LL_USART_ClearFlag_TC(DEF_UART);
            LL_USART_DisableDMAReq_TX(DEF_UART);
            UART_Tx_Flag = 0;
            NVIC_DisableIRQ(USBHS_IRQn);                                                  // Disable USB interrupts
            RingBuffer_Comm.RemainPack--;
            RingBuffer_Comm.DealPtr++;
            if(RingBuffer_Comm.DealPtr == DEF_Ring_Buffer_Max_Blks)
            {
                RingBuffer_Comm.DealPtr = 0;
            }
            NVIC_EnableIRQ(USBHS_IRQn);                                                   // Enable USB interrupts
        }
    }
    else
    {
        /* Pass-through USB-HID data to uart */
        if(RingBuffer_Comm.RemainPack)
        {
            if ( USBHS_DevSpeed == USBHS_SPEED_HIGH )
            {
                pkg_len = *(uint16_t*)&Data_Buffer[(RingBuffer_Comm.DealPtr) * DEF_USBD_HS_PACK_SIZE];      // Get the valid data length
            }
            else
            {
                pkg_len = (uint16_t)Data_Buffer[(RingBuffer_Comm.DealPtr) * DEF_USBD_HS_PACK_SIZE];                   // Get the valid data length
            }

            if (pkg_len)
            {
                if (pkg_len > Data_Pack_Max_Len )
                {
                    pkg_len = Data_Pack_Max_Len;                                                        // Limit the length of this transmission
                }
                pbuf = &Data_Buffer[(RingBuffer_Comm.DealPtr) * DEF_USBD_HS_PACK_SIZE] + Head_Pack_Len;
                UART_DMA_Tx( pbuf, pkg_len );
                UART_Tx_Flag = 1;
            }
            else
            {
                /* drop out */
                NVIC_DisableIRQ(USBHS_IRQn);                                                  // Disable USB interrupts
                RingBuffer_Comm.RemainPack--;
                RingBuffer_Comm.DealPtr++;
                if(RingBuffer_Comm.DealPtr == DEF_Ring_Buffer_Max_Blks)
                {
                    RingBuffer_Comm.DealPtr = 0;
                }
                NVIC_EnableIRQ(USBHS_IRQn);                                                   // Enable USB interrupts
            }

        }
    }

    /* Monitor whether the remaining space is available for further downloads */
    if(RingBuffer_Comm.RemainPack < (DEF_Ring_Buffer_Max_Blks - DEF_RING_BUFFER_RESTART))
    {
        if(RingBuffer_Comm.StopFlag)
        {
            RingBuffer_Comm.StopFlag = 0;
            USBHSD->UEP1_RX_CTRL = (USBHSD->UEP1_RX_CTRL & ~USBHS_UEP_R_RES_MASK) | USBHS_UEP_R_RES_ACK;
        }
    }

}

/*********************************************************************
 * @fn      HID_Set_Report_Deal
 *
 * @brief   print hid set report data
 *
 * @return  none
 */
void HID_Set_Report_Deal( void )
{
    uint16_t i;
    if (HID_Set_Report_Flag == SET_REPORT_WAIT_DEAL)
    {
        printf("Set Report:\n");
        for (i = 0; i < USBHS_DevMaxPackLen; ++i)
        {
            printf("%02x ",HID_Report_Buffer[i]);
        }
        printf("\n");
        HID_Set_Report_Flag = SET_REPORT_DEAL_OVER;
        USBHSD->UEP0_TX_LEN = 0;
        USBHSD->UEP0_TX_CTRL = (USBHSD->UEP0_TX_CTRL & USBHS_UEP_T_TOG_MASK) | USBHS_UEP_T_RES_ACK;
    }
}



