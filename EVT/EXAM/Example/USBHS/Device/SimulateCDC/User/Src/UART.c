/********************************** (C) COPYRIGHT *******************************
* File Name          : UART.C
* Author             : WCH
* Version            : V1.0.2
* Date               : 2026/05/20
* Description        : uart serial port related initialization and processing
*******************************************************************************
* Copyright (c) 2026 Nanjing Qinheng Microelectronics Co., Ltd.
* Attention: This software (modified or not) and binary are used for
* microcontroller manufactured by Nanjing Qinheng Microelectronics.
*******************************************************************************/

#include "UART.h"
#include "ch32v407_ll_usbhs.h"
#include "ch32v407_usbhs_device.h"
#include "ch32v407_ll_gpio.h"
#include "ch32v407_ll_rcc.h"
#include "ch32v407_ll_usart.h"
#include "ch32v407_ll_dma.h"
#include "ch32v407_ll_tim.h"
#include "ch32v407_ll_bus.h"

/*******************************************************************************/
/* Variable Definition */
/* Global */

/* The following are serial port transmit and receive related variables and buffers */
volatile UART_CTL Uart;

__attribute__ ((aligned(4))) uint8_t  UART_Tx_Buf[ DEF_UARTx_TX_BUF_LEN ];  /* Serial port 2 transmit data buffer */
__attribute__ ((aligned(4))) uint8_t  UART_Rx_Buf[ DEF_UARTx_RX_BUF_LEN ];  /* Serial port 2 receive data buffer */
volatile uint32_t UARTx_Rx_DMACurCount;                       /* Serial port receive dma current counter */
volatile uint32_t UARTx_Rx_DMALastCount;                      /* Serial port receive dma last value counter  */

/*********************************************************************
 * @fn      UART_TimerInit
 *
 * @brief   100uS Timer used by the CDC timeouts
 *
 * @return  none
 */
static void UART_TimerInit( void )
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
 * @fn      UART_GpioInit
 *
 * @brief   Uart2 GPIO configuration (PA2 TX, PA3 RX)
 *
 * @return  none
 */
static void UART_GpioInit( void )
{
    LL_PB2_EnableClock( LL_PB2_PERIPH_IOPA );

    /* Keep TX high before switching to alternate function */
    LL_GPIO_SetPinConfig( GPIOA, LL_GPIO_PIN_2,
                          LL_GPIO_CONFIG_OUTPUT_PP | LL_GPIO_SPEED_50MHZ );
    LL_GPIO_SetOutputPin( GPIOA, LL_GPIO_PIN_2 );

    /* PA3 = USART2_RX, input pull-up */
    LL_GPIO_SetPinConfig( GPIOA, LL_GPIO_PIN_3, LL_GPIO_CONFIG_INPUT_PULL );
    LL_GPIO_SetPinPull( GPIOA, LL_GPIO_PIN_3, LL_GPIO_PULL_UP );

    /* PA2 = USART2_TX, alternate function push-pull */
    LL_GPIO_SetPinConfig( GPIOA, LL_GPIO_PIN_2,
                          LL_GPIO_CONFIG_AF_PP | LL_GPIO_SPEED_50MHZ );
}

/*********************************************************************
 * @fn      UART_DmaInit
 *
 * @brief   Uart2 TX/RX DMA channel configuration
 *
 * @return  none
 */
static void UART_DmaInit( void )
{
    LL_DMA_InitTypeDef dma = {0};

    LL_HB_EnableClock( LL_HB_PERIPH_DMA1 );

    dma.Direction           = LL_DMA_DIRECTION_MEMORY_TO_PERIPH;
    dma.Mode                = LL_DMA_MODE_NORMAL;
    dma.PeriphInc           = LL_DMA_PERIPH_NOINCREMENT;
    dma.MemInc              = LL_DMA_MEMORY_INCREMENT;
    dma.PeriphDataAlignment = LL_DMA_PDATAALIGN_BYTE;
    dma.MemDataAlignment    = LL_DMA_MDATAALIGN_BYTE;
    dma.Priority            = LL_DMA_PRIORITY_MEDIUM;
    (void)LL_DMA_Init( DEF_UART_TX_DMA_CH, &dma );
    LL_DMA_SetPeriphAddress( DEF_UART_TX_DMA_CH, (uint32_t)&DEF_UART->DATAR );

    dma.Direction = LL_DMA_DIRECTION_PERIPH_TO_MEMORY;
    dma.Mode      = LL_DMA_MODE_CIRCULAR;
    (void)LL_DMA_Init( DEF_UART_RX_DMA_CH, &dma );
    LL_DMA_SetPeriphAddress( DEF_UART_RX_DMA_CH, (uint32_t)&DEF_UART->DATAR );
}

/*********************************************************************
 * @fn      UART_ConfigInit
 *
 * @brief   Uart2 configuration initialization
 *
 * @return  none
 */
static void UART_ConfigInit( uint32_t baudrate, uint8_t stopbits, uint8_t parity )
{
    LL_USART_InitTypeDef usart = {0};

    LL_PB1_EnableClock( LL_PB1_PERIPH_USART2 );
    UART_GpioInit();
    UART_DmaInit();

    LL_USART_Disable( DEF_UART );
    LL_USART_StructInit( &usart );

    usart.BaudRate            = baudrate;
    usart.DataWidth           = ( parity == 0U ) ? LL_USART_DATAWIDTH_8B : LL_USART_DATAWIDTH_9B;
    usart.StopBits            = ( stopbits == 1U ) ? LL_USART_STOPBITS_1_5 :
                                ( stopbits == 2U ) ? LL_USART_STOPBITS_2 : LL_USART_STOPBITS_1;
    usart.Parity              = ( parity == 1U ) ? LL_USART_PARITY_ODD :
                                ( parity == 2U ) ? LL_USART_PARITY_EVEN : LL_USART_PARITY_NONE;
    usart.TransferDirection   = LL_USART_DIRECTION_TX_RX;
    usart.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
    usart.OverSampling        = LL_USART_OVERSAMPLING_16;

    (void)LL_USART_Init( DEF_UART, &usart );
    LL_USART_Enable( DEF_UART );
}

/*********************************************************************
 * @fn      UART_StartTx
 *
 * @brief   Start a DMA transmission on Uart2 TX
 *
 * @return  none
 */
static void UART_StartTx( const uint8_t *buf, uint16_t len )
{
    LL_DMA_DisableChannel( DEF_UART_TX_DMA_CH );
    LL_DMA_SetMemoryAddress( DEF_UART_TX_DMA_CH, (uint32_t)buf );
    LL_DMA_SetDataLength( DEF_UART_TX_DMA_CH, len );
    LL_USART_ClearFlag_TC( DEF_UART );
    LL_DMA_EnableChannel( DEF_UART_TX_DMA_CH );
    LL_USART_EnableDMAReq_TX( DEF_UART );
}

static uint8_t UART_TxDone( void )
{
    return ( LL_USART_IsActiveFlag_TC( DEF_UART ) != 0U ) ? 1U : 0U;
}

static void UART_TxDoneClear( void )
{
    LL_USART_ClearFlag_TC( DEF_UART );
    LL_USART_DisableDMAReq_TX( DEF_UART );
}

static uint16_t UART_TxRemain( void )
{
    return (uint16_t)LL_DMA_GetDataLength( DEF_UART_TX_DMA_CH );
}

/*********************************************************************
 * @fn      UART_StartRx
 *
 * @brief   Start a circular DMA reception on Uart2 RX
 *
 * @return  none
 */
static void UART_StartRx( uint8_t *buf, uint16_t len )
{
    LL_DMA_DisableChannel( DEF_UART_RX_DMA_CH );
    LL_DMA_SetMemoryAddress( DEF_UART_RX_DMA_CH, (uint32_t)buf );
    LL_DMA_SetDataLength( DEF_UART_RX_DMA_CH, len );
    LL_DMA_EnableChannel( DEF_UART_RX_DMA_CH );
    LL_USART_EnableDMAReq_RX( DEF_UART );
}

static uint16_t UART_RxCount( void )
{
    return (uint16_t)LL_DMA_GetDataLength( DEF_UART_RX_DMA_CH );
}

/*********************************************************************
 * @fn      UART_ParaInit
 *
 * @brief   CDC2 parameters initialization
 *          mode = 0 : Used in usb modify initialization
 *          mode = 1 : Used in default initializations
 * @return  none
 */
void UART_ParaInit( uint8_t mode )
{
    uint8_t i;

    Uart.Rx_LoadPtr = 0x00;
    Uart.Rx_DealPtr = 0x00;
    Uart.Rx_RemainLen = 0x00;
    Uart.Rx_TimeOut = 0x00;
    Uart.Rx_TimeOutMax = 30;

    Uart.Tx_LoadNum = 0x00;
    Uart.Tx_DealNum = 0x00;
    Uart.Tx_RemainNum = 0x00;
    for( i = 0; i < DEF_UARTx_TX_BUF_NUM_MAX; i++ )
    {
        Uart.Tx_PackLen[ i ] = 0x00;
    }
    Uart.Tx_Flag = 0x00;
    Uart.Tx_CurPackLen = 0x00;
    Uart.Tx_CurPackPtr = 0x00;

    Uart.USB_Up_IngFlag = 0x00;
    Uart.USB_Up_TimeOut = 0x00;
    Uart.USB_Up_Pack0_Flag = 0x00;
    Uart.USB_Down_StopFlag = 0x00;
    UARTx_Rx_DMACurCount = 0x00;
    UARTx_Rx_DMALastCount = 0x00;

    if( mode )
    {
        Uart.Com_Cfg[ 0 ] = (uint8_t)( DEF_UARTx_BAUDRATE );
        Uart.Com_Cfg[ 1 ] = (uint8_t)( DEF_UARTx_BAUDRATE >> 8 );
        Uart.Com_Cfg[ 2 ] = (uint8_t)( DEF_UARTx_BAUDRATE >> 16 );
        Uart.Com_Cfg[ 3 ] = (uint8_t)( DEF_UARTx_BAUDRATE >> 24 );
        Uart.Com_Cfg[ 4 ] = DEF_UARTx_STOPBIT;
        Uart.Com_Cfg[ 5 ] = DEF_UARTx_PARITY;
        Uart.Com_Cfg[ 6 ] = DEF_UARTx_DATABIT;
        Uart.Com_Cfg[ 7 ] = DEF_UARTx_RX_TIMEOUT;
    }
}

/*********************************************************************
 * @fn      UART_Init
 *
 * @brief   CDC total initialization
 *          mode     : See the usage of UART_ParaInit( mode )
 *          baudrate : Serial port 2 default baud rate
 *          stopbits : Serial port 2 default stop bits
 *          parity   : Serial port 2 default parity
 *
 * @return  none
 */
void UART_Init( uint8_t mode, uint32_t baudrate, uint8_t stopbits, uint8_t parity )
{
    UART_TimerInit();
    UART_ConfigInit( baudrate, stopbits, parity );
    UART_StartRx( &UART_Rx_Buf[ 0 ], DEF_UARTx_RX_BUF_LEN );
    UART_ParaInit( mode );
}

void UART_OnTimerTick( void )
{
    Uart.Rx_TimeOut++;
    Uart.USB_Up_TimeOut++;
}

/*********************************************************************
 * @fn      UART_USB_Init
 *
 * @brief   CDC2 initialization in usb interrupt
 *
 * @return  none
 */
void UART_USB_Init( void )
{
    uint32_t baudrate;
    uint8_t  stopbits;
    uint8_t  parity;

    baudrate = ( uint32_t )( Uart.Com_Cfg[ 3 ] << 24 ) + ( uint32_t )( Uart.Com_Cfg[ 2 ] << 16 );
    baudrate += ( uint32_t )( Uart.Com_Cfg[ 1 ] << 8 ) + ( uint32_t )( Uart.Com_Cfg[ 0 ] );
    stopbits = Uart.Com_Cfg[ 4 ];
    parity = Uart.Com_Cfg[ 5 ];

    UART_Init( 0, baudrate, stopbits, parity );

    /* restart usb receive  */
    USBHSD->UEP2_RX_DMA = (uint32_t)(uint8_t *)&UART_Tx_Buf[ 0 ];
    USBHSD->UEP2_RX_CTRL &= ~USBHS_UEP_R_RES_MASK;
    USBHSD->UEP2_RX_CTRL |= USBHS_UEP_R_RES_ACK;
}

/*********************************************************************
 * @fn      UART_DataTx_Deal
 *
 * @brief   CDC2 data transmission processing
 *
 * @return  none
 */
void UART_DataTx_Deal( void )
{
    uint16_t  count;

    /* uart transmission processing */
    if( Uart.Tx_Flag )
    {
        /* Query whether the DMA transmission of the serial port is completed */
        if( UART_TxDone() )
        {
            UART_TxDoneClear();

            Uart.Tx_Flag = 0x00;

            NVIC_DisableIRQ( USBHS_IRQn );

            /* Calculate the variables of last data */
            count = Uart.Tx_CurPackLen - UART_TxRemain();
            Uart.Tx_CurPackLen -= count;
            Uart.Tx_CurPackPtr += count;
            if( Uart.Tx_CurPackLen == 0x00 )
            {
                Uart.Tx_PackLen[ Uart.Tx_DealNum ] = 0x0000;
                Uart.Tx_DealNum++;
                if( Uart.Tx_DealNum >= DEF_UARTx_TX_BUF_NUM_MAX )
                {
                    Uart.Tx_DealNum = 0x00;
                }
                Uart.Tx_RemainNum--;
            }

            /* If the current serial port has suspended the downlink, restart the driver downlink */
            if( ( Uart.USB_Down_StopFlag == 0x01 ) && ( Uart.Tx_RemainNum < 2 ) )
            {
                USBHSD->UEP2_RX_CTRL = (USBHSD->UEP2_RX_CTRL & ~USBHS_UEP_R_RES_MASK) | USBHS_UEP_R_RES_ACK;
                Uart.USB_Down_StopFlag = 0x00;
            }

            NVIC_EnableIRQ( USBHS_IRQn );
        }
    }
    else
    {
        /* Load data from the serial port send buffer to send  */
        if( Uart.Tx_RemainNum )
        {
            /* Determine whether to load from the last unsent buffer or from a new buffer */
            if( Uart.Tx_CurPackLen == 0x00 )
            {
                Uart.Tx_CurPackLen = Uart.Tx_PackLen[ Uart.Tx_DealNum ];
                Uart.Tx_CurPackPtr = ( Uart.Tx_DealNum * DEF_USB_HS_PACK_LEN );
            }

            UART_StartTx( &UART_Tx_Buf[ Uart.Tx_CurPackPtr ], Uart.Tx_CurPackLen );
            Uart.Tx_Flag = 0x01;
        }
    }
}

/*********************************************************************
 * @fn      UART_DataRx_Deal
 *
 * @brief   Uart data receiving processing
 *
 * @return  none
 */
void UART_DataRx_Deal( void )
{
    uint16_t temp16;
    uint32_t remain_len;
    uint16_t packlen;

    /* Serial port data DMA receive processing */
    NVIC_DisableIRQ( USBHS_IRQn );
    UARTx_Rx_DMACurCount = UART_RxCount();
    if( UARTx_Rx_DMALastCount != UARTx_Rx_DMACurCount )
    {
        if( UARTx_Rx_DMALastCount > UARTx_Rx_DMACurCount )
        {
            temp16 = UARTx_Rx_DMALastCount - UARTx_Rx_DMACurCount;
        }
        else
        {
            temp16 = DEF_UARTx_RX_BUF_LEN - UARTx_Rx_DMACurCount;
            temp16 += UARTx_Rx_DMALastCount;
        }
        UARTx_Rx_DMALastCount = UARTx_Rx_DMACurCount;
        if( ( Uart.Rx_RemainLen + temp16 ) > DEF_UARTx_RX_BUF_LEN )
        {
            /* Overflow handling */
            /* Save frame error status */
            printf("U0_O:%08lx\n",(uint32_t)Uart.Rx_RemainLen);
        }
        else
        {
            Uart.Rx_RemainLen += temp16;
        }

        /* Setting reception status */
        Uart.Rx_TimeOut = 0x00;
    }
    NVIC_EnableIRQ( USBHS_IRQn );

    /*****************************************************************/
    /* Serial port data processing via USB upload and reception */
    if( Uart.Rx_RemainLen )
    {
        if( Uart.USB_Up_IngFlag == 0 )
        {
            /* Calculate the length of this upload */
            remain_len = Uart.Rx_RemainLen;
            packlen = 0x00;
            if( remain_len >= DEF_USBD_HS_PACK_SIZE )
            {
                packlen = DEF_USBD_HS_PACK_SIZE;
            }
            else
            {
                if( Uart.Rx_TimeOut >= Uart.Rx_TimeOutMax )
                {
                    packlen = remain_len;
                }
            }
            if( packlen > ( DEF_UARTx_RX_BUF_LEN - Uart.Rx_DealPtr ) )
            {
                packlen = ( DEF_UARTx_RX_BUF_LEN - Uart.Rx_DealPtr );
            }

            /* Upload serial data via usb */
            if( packlen )
            {
                NVIC_DisableIRQ( USBHS_IRQn );
                Uart.USB_Up_IngFlag = 0x01;
                Uart.USB_Up_TimeOut = 0x00;
                USBHSD->UEP2_TX_DMA = (uint32_t)(uint8_t *)&UART_Rx_Buf[ Uart.Rx_DealPtr ];
                USBHSD->UEP2_TX_LEN  = packlen;
                USBHSD->UEP2_TX_CTRL &= ~USBHS_UEP_T_RES_MASK;
                USBHSD->UEP2_TX_CTRL |= USBHS_UEP_T_RES_ACK;
                NVIC_EnableIRQ( USBHS_IRQn );

                /* Calculate the variables of interest */
                Uart.Rx_RemainLen -= packlen;
                Uart.Rx_DealPtr += packlen;
                if( Uart.Rx_DealPtr >= DEF_UARTx_RX_BUF_LEN )
                {
                    Uart.Rx_DealPtr = 0x00;
                }

                /* Start 0-length packet timeout timer */
                if( packlen == DEF_USBD_HS_PACK_SIZE )
                {
                    Uart.USB_Up_Pack0_Flag = 0x01;
                }
            }
        }
        else
        {
            /* Set the upload success flag directly if the upload is not successful after the timeout */
            if( Uart.USB_Up_TimeOut >= DEF_UARTx_USB_UP_TIMEOUT )
            {
                Uart.USB_Up_IngFlag = 0x00;
            }
        }
    }

    /*****************************************************************/
    /* Determine if a 0-length packet needs to be uploaded (required for CDC mode) */
    if( Uart.USB_Up_Pack0_Flag )
    {
        if( Uart.USB_Up_IngFlag == 0 )
        {
            if( Uart.USB_Up_TimeOut >= ( DEF_UARTx_RX_TIMEOUT * 20 ) )
            {
                NVIC_DisableIRQ( USBHS_IRQn );
                Uart.USB_Up_IngFlag = 0x01;
                Uart.USB_Up_TimeOut = 0x00;
                USBHSD->UEP2_TX_LEN  = 0x00;
                USBHSD->UEP2_TX_CTRL &= ~USBHS_UEP_T_RES_MASK;
                USBHSD->UEP2_TX_CTRL |= USBHS_UEP_T_RES_ACK;
                Uart.USB_Up_IngFlag = 0;
                NVIC_EnableIRQ( USBHS_IRQn );
                Uart.USB_Up_Pack0_Flag = 0x00;
            }
        }
    }
}
