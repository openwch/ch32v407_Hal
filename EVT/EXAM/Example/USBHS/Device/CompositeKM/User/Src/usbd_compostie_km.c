/********************************** (C) COPYRIGHT *******************************
 * File Name          : usbd_composite_km.c
 * Author             : WCH
 * Version            : V1.0.2
 * Date               : 2026/07/01
 * Description        : USB keyboard and mouse processing.
*********************************************************************************
* Copyright (c) 2026 Nanjing Qinheng Microelectronics Co., Ltd.
* Attention: This software (modified or not) and binary are used for 
* microcontroller manufactured by Nanjing Qinheng Microelectronics.
*******************************************************************************/

/*******************************************************************************/
/* Header Files */
#include <ch32v407_usbhs_device.h>
#include <usbd_composite_km.h>
#include <main.h>
#include <stdio.h>
#include "ch32v407_ll_gpio.h"
#include "ch32v407_ll_usart.h"
#include "ch32v407_ll_tim.h"
#include "ch32v407_ll_exti.h"
#include "ch32v407_ll_rcc.h"


/*******************************************************************************/
/* Variable Definition */

typedef struct
{
    GPIO_TypeDef *port;
    uint32_t      pin;
    uint32_t      port_src;
    uint8_t       code;
} KB_INPUT;

static const KB_INPUT s_KbInput[] =
{
    { GPIOB, LL_GPIO_PIN_11, EXTI_GPIOB, DEF_KEY_CHAR_W },
    { GPIOB, LL_GPIO_PIN_12, EXTI_GPIOB, DEF_KEY_CHAR_A },
    { GPIOB, LL_GPIO_PIN_13, EXTI_GPIOB, DEF_KEY_CHAR_S },
    { GPIOB, LL_GPIO_PIN_14, EXTI_GPIOB, DEF_KEY_CHAR_D },
};

#define KB_INPUT_NUM    ( sizeof( s_KbInput ) / sizeof( s_KbInput[0] ) )

typedef struct
{
    GPIO_TypeDef *port;
    uint32_t      pin;
    uint32_t      port_src;
    int8_t        dx;
    int8_t        dy;
} MS_INPUT;

static const MS_INPUT s_MsInput[] =
{
    { GPIOA, LL_GPIO_PIN_4, EXTI_GPIOA,          0,  DEF_MS_STEP },
    { GPIOA, LL_GPIO_PIN_5, EXTI_GPIOA,          0, -DEF_MS_STEP },
    { GPIOA, LL_GPIO_PIN_6, EXTI_GPIOA,  DEF_MS_STEP,  0 },
    { GPIOA, LL_GPIO_PIN_7, EXTI_GPIOA, -DEF_MS_STEP,  0 },
};

#define MS_INPUT_NUM    ( sizeof( s_MsInput ) / sizeof( s_MsInput[0] ) )

/* Mouse */
volatile uint8_t  MS_Scan_Done = 0x00;                                          // Mouse Movement Scan Done
volatile uint16_t MS_Scan_Result = ( 1U << MS_INPUT_NUM ) - 1U;                 // Mouse Movement Scan Result
uint8_t  MS_Data_Pack[ 4 ] = { 0x00 };                                          // Mouse IN Data Packet

/* Keyboard */
volatile uint8_t  KB_Scan_Done = 0x00;                                          // Keyboard Keys Scan Done
volatile uint16_t KB_Scan_Result = ( 1U << KB_INPUT_NUM ) - 1U;                 // Keyboard Keys Current Scan Result
volatile uint16_t KB_Scan_Last_Result = ( 1U << KB_INPUT_NUM ) - 1U;            // Keyboard Keys Last Scan Result
uint8_t  KB_Data_Pack[ 8 ] = { 0x00 };                                          // Keyboard IN Data Packet
volatile uint8_t  KB_LED_Last_Status = 0x00;                                    // Keyboard LED Last Result
volatile uint8_t  KB_LED_Cur_Status = 0x00;                                     // Keyboard LED Current Result

/* USART */
volatile uint8_t  USART_Recv_Dat = 0x00;
volatile uint8_t  USART_Send_Flag = 0x00;
volatile uint8_t  USART_Send_Cnt = 0x00;

/*********************************************************************
 * @fn      EXTILine_SourceConfig
 *
 * @brief   Routes an EXTI line to GPIOB through AFIO_EXTICR.
 *
 * @param   pin - EXTI line number, 0..15
 *
 * @return  none
 */
static void EXTILine_SourceConfig( uint32_t port_src, uint32_t pin_mask )
{
    uint32_t pin   = (uint32_t)__builtin_ctz( pin_mask );
    uint32_t shift = 4U * ( pin & 0x03U );

    AFIO->EXTICR[ pin >> 2 ] = ( AFIO->EXTICR[ pin >> 2 ] & ~( 0x0FU << shift ) )
                             | ( port_src << shift );
}

/*********************************************************************
 * @fn      TIM3_Init
 *
 * @brief   Initialize timer3 for keyboard and mouse scan.
 *
 * @param   arr - The specific period value
 *          psc - The specifies prescaler value
 *
 * @return  none
 */
void TIM3_Init( uint16_t arr, uint16_t psc )
{
    /* Enable Timer3 Clock */
    LL_PB1_EnableClock( LL_PB1_PERIPH_TIM3 );

    /* Initialize Timer3 */
    LL_TIM_SetCounterMode( TIM3, LL_TIM_COUNTERMODE_UP );
    LL_TIM_SetPrescaler( TIM3, psc );
    LL_TIM_SetAutoReload( TIM3, arr );
    LL_TIM_GenerateEvent_UPDATE( TIM3 );
    LL_TIM_ClearFlag_UPDATE( TIM3 );
    LL_TIM_EnableIT_UPDATE( TIM3 );
    NVIC_EnableIRQ( TIM3_IRQn );

    /* Enable Timer3 */
    LL_TIM_EnableCounter( TIM3 );
}

/*********************************************************************
 * @fn      USART4_Init
 *
 * @brief   Initialize UART4 to receive keyboard data sent through the
 *          PC serial software.
 *
 * @param   baudrate - Serial baud rate
 *
 * @return  none
 */
void USART4_Init( uint32_t baudrate )
{
    LL_USART_InitTypeDef usart = {0};

    LL_PB2_EnableClock( LL_PB2_PERIPH_IOPC );
    LL_PB1_EnableClock( LL_PB1_PERIPH_USART4 );

    /* PC10 = USART4_TX, PC11 = USART4_RX */
    LL_GPIO_SetPinConfig( GPIOC, LL_GPIO_PIN_10,
                          LL_GPIO_CONFIG_OUTPUT_PP | LL_GPIO_SPEED_50MHZ );
    LL_GPIO_SetOutputPin( GPIOC, LL_GPIO_PIN_10 );
    LL_GPIO_SetPinConfig( GPIOC, LL_GPIO_PIN_10,
                          LL_GPIO_CONFIG_AF_PP | LL_GPIO_SPEED_50MHZ );
    LL_GPIO_SetPinConfig( GPIOC, LL_GPIO_PIN_11, LL_GPIO_CONFIG_INPUT_PULL );
    LL_GPIO_SetPinPull( GPIOC, LL_GPIO_PIN_11, LL_GPIO_PULL_UP );

    /* USART4 configuration */
    LL_USART_Disable( USART4 );
    LL_USART_StructInit( &usart );
    usart.BaudRate            = baudrate;
    usart.DataWidth           = LL_USART_DATAWIDTH_8B;
    usart.StopBits            = LL_USART_STOPBITS_1;
    usart.Parity              = LL_USART_PARITY_NONE;
    usart.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
    usart.TransferDirection   = LL_USART_DIRECTION_TX_RX;
    usart.OverSampling        = LL_USART_OVERSAMPLING_16;
    (void)LL_USART_Init( USART4, &usart );

    LL_USART_EnableIT_RXNE( USART4 );
    NVIC_EnableIRQ( USART4_IRQn );
    LL_USART_Enable( USART4 );
}

/*********************************************************************
 * @fn      USART4_Receive_Handle
 *
 * @brief   This function handles the key value received from USART4.
 *
 * @return  none
 */
void USART4_Receive_Handle( void )
{
    static uint8_t flag = 0x00;

    if( flag == 0 )
    {
        /* Store the received specified key value into the keyboard data buffer */
        if( ( USART_Recv_Dat == DEF_KEY_CHAR_A ) ||
            ( USART_Recv_Dat == DEF_KEY_CHAR_W ) ||
            ( USART_Recv_Dat == DEF_KEY_CHAR_S ) ||
            ( USART_Recv_Dat == DEF_KEY_CHAR_D ) )
        {
            memset( KB_Data_Pack, 0x00, sizeof( KB_Data_Pack ) );
            KB_Data_Pack[ 2 ] = USART_Recv_Dat;
            flag = 1;
        }
    }
    else if( flag == 1 )
    {
        /* Load keyboard data to endpoint 1 */
        if((USBHSD->UEP1_TX_CTRL & USBHS_UEP_T_RES_MASK) == USBHS_UEP_T_RES_NAK)
        {
            memcpy(USBHSD_UEP_TXBUF(DEF_UEP1), KB_Data_Pack, sizeof( KB_Data_Pack ));
            USBHSD->UEP1_TX_LEN = sizeof( KB_Data_Pack );
            USBHSD->UEP1_TX_CTRL = (USBHSD->UEP1_TX_CTRL &= ~USBHS_UEP_T_RES_MASK) | USBHS_UEP_T_RES_ACK;

            /* Enable timing for uploading the key value */
            USART_Send_Cnt = 0;
            USART_Send_Flag = 1;
            flag = 2;

        }
    }
    else if( flag == 2 )
    {
        /* Delay 10ms to ensure that the key value is successfully uploaded,
         * and prepare the data packet indicating the key release.
         */
        if( USART_Send_Cnt >= 50 )
        {
            USART_Send_Flag = 0;
            memset( KB_Data_Pack, 0x00, sizeof( KB_Data_Pack ) );
            flag = 3;
        }
    }
    else if( flag == 3 )
    {
        /* Load keyboard data to endpoint 1 */
        if((USBHSD->UEP1_TX_CTRL & USBHS_UEP_T_RES_MASK) == USBHS_UEP_T_RES_NAK)
        {
            memcpy(USBHSD_UEP_TXBUF(DEF_UEP1), KB_Data_Pack, sizeof( KB_Data_Pack ));
            USBHSD->UEP1_TX_LEN = sizeof( KB_Data_Pack );
            USBHSD->UEP1_TX_CTRL = (USBHSD->UEP1_TX_CTRL &= ~USBHS_UEP_T_RES_MASK) | USBHS_UEP_T_RES_ACK;

            /* Clear variables for next reception */
            USART_Recv_Dat = 0;
            flag = 0;

        }
    }
}

/*********************************************************************
 * @fn      KB_Scan_Init
 *
 * @brief   Initialize IO for keyboard scan.
 *
 * @return  none
 */
void KB_Scan_Init( void )
{
    LL_PB2_EnableClock( LL_PB2_PERIPH_IOPB );

    for( uint8_t i = 0; i < KB_INPUT_NUM; i++ )
    {
        LL_GPIO_SetPinConfig( s_KbInput[i].port, s_KbInput[i].pin,
                              LL_GPIO_CONFIG_INPUT_PULL );
        LL_GPIO_SetPinPull( s_KbInput[i].port, s_KbInput[i].pin, LL_GPIO_PULL_UP );
    }
}

/*********************************************************************
 * @fn      KB_Sleep_Wakeup_Cfg
 *
 * @brief   Configure keyboard wake up mode.
 *
 * @return  none
 */
void KB_Sleep_Wakeup_Cfg( void )
{
    LL_EXTI_InitTypeDef exti = {0};
    uint32_t            line = 0;

    for( uint8_t i = 0; i < KB_INPUT_NUM; i++ )
    {
        EXTILine_SourceConfig( s_KbInput[i].port_src, s_KbInput[i].pin );
        line |= s_KbInput[i].pin;
    }

    exti.Line_0_31   = line;
    exti.Mode        = LL_EXTI_MODE_EVENT;
    exti.Trigger     = LL_EXTI_TRIGGER_FALLING;
    exti.LineCommand = ENABLE;
    (void)LL_EXTI_Init( &exti );

    LL_EXTI_EnableIT_0_31( line );
}

/*********************************************************************
 * @fn      KB_Scan
 *
 * @brief   Perform keyboard scan.
 *
 * @return  none
 */
static uint16_t KB_Scan_Port( void )
{
    uint16_t result = 0;

    for( uint8_t i = 0; i < KB_INPUT_NUM; i++ )
    {
        if( LL_GPIO_IsInputPinSet( s_KbInput[i].port, s_KbInput[i].pin ) != 0U )
        {
            result |= (uint16_t)( 1U << i );
        }
    }

    return result;
}

void KB_Scan( void )
{
    static uint16_t scan_cnt = 0;
    static uint16_t scan_result = 0;

    scan_cnt++;
    if( ( scan_cnt % 10 ) == 0 )
    {
        scan_cnt = 0;

        if( scan_result == KB_Scan_Port() )
        {
            KB_Scan_Result = scan_result;
            KB_Scan_Done = 1;
        }
    }
    else if( ( scan_cnt % 5 ) == 0 )
    {
        scan_result = KB_Scan_Port();
    }
}

/*********************************************************************
 * @fn      KB_Scan_Handle
 *
 * @brief   Handle keyboard scan data.
 *
 * @return  none
 */
void KB_Scan_Handle( void )
{
    uint8_t i, j;
    static uint8_t key_cnt = 0x00;
    static uint8_t flag = 0x00;

    if( KB_Scan_Done )
    {
        KB_Scan_Done = 0;

        if( KB_Scan_Result != KB_Scan_Last_Result )
        {
            for( i = 0; i < KB_INPUT_NUM; i++ )
            {
                if( ( KB_Scan_Result & ( 1U << i ) ) == ( KB_Scan_Last_Result & ( 1U << i ) ) )
                {
                    continue;
                }

                if( KB_Scan_Result & ( 1U << i ) )
                {
                    for( j = 2; j < 8; j++ )
                    {
                        if( KB_Data_Pack[ j ] == s_KbInput[ i ].code )
                        {
                            break;
                        }
                    }

                    if( j == 8 )
                    {
                        KB_Data_Pack[ 5 ] = 0;
                    }
                    else
                    {
                        memmove( &KB_Data_Pack[ j ], &KB_Data_Pack[ j + 1 ], ( 8 - j - 1 ) );
                        KB_Data_Pack[ 7 ] = 0;
                    }
                    if( key_cnt )
                    {
                        key_cnt--;
                    }
                }
                else
                {
                    KB_Data_Pack[ 2 + key_cnt ] = s_KbInput[ i ].code;
                    key_cnt++;
                }
            }

            /* Copy the keyboard data to the buffer of endpoint 1 and set the data uploading flag */
            KB_Scan_Last_Result = KB_Scan_Result;
            flag = 1;
        }
    }

    if( flag )
    {
        /* Load keyboard data to endpoint 1 */
        if((USBHSD->UEP1_TX_CTRL & USBHS_UEP_T_RES_MASK) == USBHS_UEP_T_RES_NAK)
        {
            memcpy(USBHSD_UEP_TXBUF(DEF_UEP1), KB_Data_Pack, sizeof( KB_Data_Pack ));
            USBHSD->UEP1_TX_LEN = sizeof( KB_Data_Pack );
            USBHSD->UEP1_TX_CTRL = (USBHSD->UEP1_TX_CTRL &= ~USBHS_UEP_T_RES_MASK) | USBHS_UEP_T_RES_ACK;

            /* Clear flag after successful loading */
            flag = 0;
        }
    }
}

/*********************************************************************
 * @fn      KB_LED_Handle
 *
 * @brief   Handle keyboard lighting.
 *
 * @return  none
 */
void KB_LED_Handle( void )
{
    if( KB_LED_Cur_Status != KB_LED_Last_Status )
    {
        if( ( KB_LED_Cur_Status & 0x01 ) != ( KB_LED_Last_Status & 0x01 ) )
        {
            if( KB_LED_Cur_Status & 0x01 )
            {
                printf("Turn on the NUM LED\r\n");
            }
            else
            {
                printf("Turn off the NUM LED\r\n");
            }
        }
        if( ( KB_LED_Cur_Status & 0x02 ) != ( KB_LED_Last_Status & 0x02 ) )
        {
            if( KB_LED_Cur_Status & 0x02 )
            {
                printf("Turn on the CAPS LED\r\n");
            }
            else
            {
                printf("Turn off the CAPS LED\r\n");
            }
        }
        if( ( KB_LED_Cur_Status & 0x04 ) != ( KB_LED_Last_Status & 0x04 ) )
        {
            if( KB_LED_Cur_Status & 0x04 )
            {
                printf("Turn on the SCROLL LED\r\n");
            }
            else
            {
                printf("Turn off the SCROLL LED\r\n");
            }
        }
        KB_LED_Last_Status = KB_LED_Cur_Status;
    }
}


/*********************************************************************
 * @fn      MS_Scan_Init
 *
 * @brief   Initialize IO for mouse scan.
 *
 * @return  none
 */
void MS_Scan_Init( void )
{
    LL_PB2_EnableClock( LL_PB2_PERIPH_IOPA );

    for( uint8_t i = 0; i < MS_INPUT_NUM; i++ )
    {
        LL_GPIO_SetPinConfig( s_MsInput[i].port, s_MsInput[i].pin,
                              LL_GPIO_CONFIG_INPUT_PULL );
        LL_GPIO_SetPinPull( s_MsInput[i].port, s_MsInput[i].pin, LL_GPIO_PULL_UP );
    }
}

/*********************************************************************
 * @fn      MS_Sleep_Wakeup_Cfg
 *
 * @brief   Configure mouse wake up mode.
 *
 * @return  none
 */
void MS_Sleep_Wakeup_Cfg( void )
{
    LL_EXTI_InitTypeDef exti = {0};
    uint32_t            line = 0;

    for( uint8_t i = 0; i < MS_INPUT_NUM; i++ )
    {
        EXTILine_SourceConfig( s_MsInput[i].port_src, s_MsInput[i].pin );
        line |= s_MsInput[i].pin;
    }

    exti.Line_0_31   = line;
    exti.Mode        = LL_EXTI_MODE_EVENT;
    exti.Trigger     = LL_EXTI_TRIGGER_FALLING;
    exti.LineCommand = ENABLE;
    (void)LL_EXTI_Init( &exti );

    LL_EXTI_EnableIT_0_31( line );
}

/*********************************************************************
 * @fn      MS_Scan
 *
 * @brief   Perform mouse scan.
 *
 * @return  none
 */
static uint16_t MS_Scan_Port( void )
{
    uint16_t result = 0;

    for( uint8_t i = 0; i < MS_INPUT_NUM; i++ )
    {
        if( LL_GPIO_IsInputPinSet( s_MsInput[i].port, s_MsInput[i].pin ) != 0U )
        {
            result |= (uint16_t)( 1U << i );
        }
    }

    return result;
}

void MS_Scan( void )
{
    static uint16_t scan_cnt = 0;
    static uint16_t scan_result = 0;

    scan_cnt++;
    if( scan_cnt >= 2 )
    {
        scan_cnt = 0;

        if( scan_result == MS_Scan_Port() )
        {
            MS_Scan_Result = scan_result;
            MS_Scan_Done = 1;
        }
    }
    else if( scan_cnt >= 1 )
    {
        scan_result = MS_Scan_Port();
    }
}

/*********************************************************************
 * @fn      MS_Scan_Handle
 *
 * @brief   Handle mouse scan data.
 *
 * @return  none
 */
void MS_Scan_Handle( void )
{
    uint8_t i;
    static uint8_t flag = 0x00;

    if( MS_Scan_Done )
    {
        MS_Scan_Done = 0;

        memset( MS_Data_Pack, 0x00, sizeof( MS_Data_Pack ) );

        for( i = 0; i < MS_INPUT_NUM; i++ )
        {
            if( ( MS_Scan_Result & ( 1U << i ) ) == 0 )
            {
                MS_Data_Pack[ 1 ] = (uint8_t)( MS_Data_Pack[ 1 ] + s_MsInput[ i ].dy );
                MS_Data_Pack[ 2 ] = (uint8_t)( MS_Data_Pack[ 2 ] + s_MsInput[ i ].dx );

                flag = 1;
            }
        }
    }

    if( flag )
    {
        /* Load mouse data to endpoint 2 */
        if((USBHSD->UEP2_TX_CTRL & USBHS_UEP_T_RES_MASK) == USBHS_UEP_T_RES_NAK)
        {
            memcpy(USBHSD_UEP_TXBUF(DEF_UEP2), MS_Data_Pack, sizeof( MS_Data_Pack ));
            USBHSD->UEP2_TX_LEN = sizeof( MS_Data_Pack );
            USBHSD->UEP2_TX_CTRL = (USBHSD->UEP2_TX_CTRL &= ~USBHS_UEP_T_RES_MASK) | USBHS_UEP_T_RES_ACK;

            /* Clear flag after successful loading */
            flag = 0;
        }
    }
}

/*********************************************************************
 * @fn      USB_Sleep_Wakeup_CFG
 *
 * @brief   Configure USB wake up mode
 *
 * @return  none
 */
void USB_Sleep_Wakeup_CFG( void )
{
    LL_EXTI_InitTypeDef exti = {0};

    exti.Line_0_31   = USBHS_EXTI_Line;
    exti.Mode        = LL_EXTI_MODE_EVENT;
    exti.Trigger     = LL_EXTI_TRIGGER_RISING_FALLING;
    exti.LineCommand = ENABLE;
    (void)LL_EXTI_Init( &exti );
}

/*********************************************************************
 * @fn      MCU_Sleep_Wakeup_Operate
 *
 * @brief   Perform sleep operation
 *
 * @return  none
 */
void MCU_Sleep_Wakeup_Operate( void )
{
    printf( "Sleep\r\n" );
    __disable_irq( );
    USBHSD->CONTROL &= ~USBHS_UH_PHY_SUSPENDM;
    LL_EXTI_ClearFlag_0_31( LL_EXTI_LINE_11 | LL_EXTI_LINE_12 | LL_EXTI_LINE_13 | LL_EXTI_LINE_14 );
    LL_EXTI_ClearFlag_0_31( LL_EXTI_LINE_4 | LL_EXTI_LINE_5 | LL_EXTI_LINE_6 | LL_EXTI_LINE_7 );

    HAL_PWR_EnterSTOPMode( PWR_LOWPOWERREGULATOR_ON, PWR_STOPENTRY_WFE );

    USBHSD->CONTROL |= USBHS_UD_PHY_SUSPENDM;

    /* Restore the system clock and the HAL time base, STOP leaves HSI running */
    SystemClock_Config();

    USBHS_RCC_Init(ENABLE);

    if( LL_EXTI_IsActiveFlag_0_31( LL_EXTI_LINE_11 | LL_EXTI_LINE_12 | LL_EXTI_LINE_13 | LL_EXTI_LINE_14 ) != 0U )
    {
        LL_EXTI_ClearFlag_0_31( LL_EXTI_LINE_11 | LL_EXTI_LINE_12 | LL_EXTI_LINE_13 | LL_EXTI_LINE_14 );
        USBHS_Send_Resume( );
    }
    else if( LL_EXTI_IsActiveFlag_0_31( LL_EXTI_LINE_4 | LL_EXTI_LINE_5 | LL_EXTI_LINE_6 | LL_EXTI_LINE_7 ) != 0U )
    {
        LL_EXTI_ClearFlag_0_31( LL_EXTI_LINE_4 | LL_EXTI_LINE_5 | LL_EXTI_LINE_6 | LL_EXTI_LINE_7 );
        USBHS_Send_Resume( );
    }
    __enable_irq( );
    printf( "Wake\r\n" );
}
