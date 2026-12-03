/********************************** (C) COPYRIGHT *******************************
 * File Name          : main.c
 * Author             : WCH
 * Version            : V1.0.0
 * Date               : 2026/11/10
 * Description        :
 *********************************************************************************
 * Copyright (c) 2026 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/

 /*
 * @Note
 * Composite Keyboard and Mouse Example:
 * This example uses PB11-PB14 and PA4-PA7 to simulate keyboard key pressing and mouse
 * movement respectively, active low.
 * At the same time, it also uses USART4 to receive the specified data sent from
 * the host to simulate the pressing and releasing of the following specific keyboard
 * keys. Data is sent in hexadecimal format and 1 byte at a time.
 * 'W' -> 0x1A
 * 'A' -> 0x04
 * 'S' -> 0x16
 * 'D' -> 0x07
 */

#include "main.h"
#include <stdio.h>

UART_HandleTypeDef huart1;

/*********************************************************************
 * @fn      SystemClock_Config
 *
 * @brief   Configures SYSCLK to 400 MHz and HCLK to 200 MHz.
 *
 * @note    HSE 25 MHz -> main PLL x16 -> SYSPLL (PLL_DIVMUL, /1);
 *          USBHSPLL is set up by LL_USBHS_Init().
 *
 * @return  none
 */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    RCC_OscInitStruct.OscillatorType      = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState            = RCC_HSE_ON;
    RCC_OscInitStruct.PLL.PLLState        = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource       = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLMUL          = RCC_PLLMUL_16;
    RCC_OscInitStruct.SYSPLL.SYSPLLState  = RCC_SYSPLL_ON;
    RCC_OscInitStruct.SYSPLL.SYSPLLSource = RCC_SYSPLLSOURCE_PLL_DIVMUL;
    RCC_OscInitStruct.SYSPLL.SYSPLLDIV    = RCC_SYSPLLDIV_NONE;

    if(HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    RCC_ClkInitStruct.ClockType      = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                                       RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource   = RCC_SYSCLKSOURCE_SYSPLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider  = RCC_SYSCLK_DIV2;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if(HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
    {
        Error_Handler();
    }
}

/*********************************************************************
 * @fn      Error_Handler
 *
 * @brief   This function is executed in case of error occurrence.
 *
 * @return  none
 */
void Error_Handler(void)
{
    while (1)
    {
    }
}

/*********************************************************************
 * @fn      USART_Printf_Init
 *
 * @brief   Initializes the debug UART used by printf (USART1).
 *
 * @param   baudrate - baudrate of the debug UART
 *
 * @return  none
 */
void USART_Printf_Init(uint32_t baudrate)
{
    huart1.Instance          = USART1;
    huart1.Init.BaudRate     = baudrate;
    huart1.Init.WordLength   = UART_WORDLENGTH_8B;
    huart1.Init.StopBits     = UART_STOPBITS_1;
    huart1.Init.Parity       = UART_PARITY_NONE;
    huart1.Init.Mode         = UART_MODE_TX_RX;
    huart1.Init.HwFlowCtl    = UART_HWCONTROL_NONE;

    if (HAL_UART_Init(&huart1) != HAL_OK)
    {
        Error_Handler();
    }
}

/*********************************************************************
 * @fn      __io_putchar
 *
 * @brief   Redirects printf output to the debug UART.
 *
 * @param   ch - character to send
 *
 * @return  the character sent
 */
int __io_putchar(int ch)
{
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
}

/*********************************************************************
 * @fn      main
 *
 * @brief   Main program.
 *
 * @return  none
 */
int main(void)
{
    HAL_Init();

    SystemClock_Config();

    USART_Printf_Init(921600);

    printf("SystemClk:%d\r\n", HAL_RCC_GetSysClockFreq());
    printf("SystemCoreClk:%d\r\n", SystemCoreClock);
    printf( "USBHS Composite KM Device Test\r\n" );

    /* Initialize USART4 for receiving the specified keyboard data */
    USART4_Init( 115200 );
    printf( "USART4 Init OK!\r\n" );

    /* Initialize GPIO for keyboard scan */
    KB_Scan_Init( );
    KB_Sleep_Wakeup_Cfg( );
    printf( "KB Scan Init OK!\r\n" );

    /* Initialize GPIO for mouse scan */
    MS_Scan_Init( );
    MS_Sleep_Wakeup_Cfg( );
    printf( "MS Scan Init OK!\r\n" );

    /* Initialize timer for Keyboard and mouse scan timing */
    TIM3_Init( 1, SystemCoreClock / 10000 - 1 );
    printf( "TIM3 Init OK!\r\n" );

    USBHS_Device_Init(ENABLE);
    USB_Sleep_Wakeup_CFG( );

    while(1)
    {
        if( USBHS_DevEnumStatus )
        {
            /* Handle keyboard scan data */
            KB_Scan_Handle(  );

            /* Handle keyboard lighting */
            KB_LED_Handle( );

            /* Handle mouse scan data */
            MS_Scan_Handle( );

            /* Handle USART4 receiving data */
            USART4_Receive_Handle( );
        }
    }

}
