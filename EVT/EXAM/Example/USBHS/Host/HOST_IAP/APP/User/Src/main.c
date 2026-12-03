/********************************** (C) COPYRIGHT *******************************
 * File Name          : main.c
 * Author             : WCH
 * Version            : V1.0.0
 * Date               : 2026/11/10
 * Description        : Main program body.
 *********************************************************************************
 * Copyright (c) 2026 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/

/*
 *@Note
  With HOST_IAP, with as IAP's supporting APP use. The generated Hex file needs to be converted to a bin file.
*/

#include "main.h"
#include <stdio.h>
#include <string.h>
#include "ch32v407_ll_gpio.h"
#include "ch32v407_ll_rcc.h"

/*******************************************************************************/
/* Macro Definitions */
#define DEF_FLASH_PAGE_SIZE               0x100
#define DEF_FLASH_SECTOR_SIZE             8192

/* APP CODE ADDR Setting */
#define DEF_APP_CODE_START_ADDR           0x08008000                             /* IAP Flash Operation start address, user code start address */
#define DEF_APP_CODE_END_ADDR             0x08010000                             /* IAP Flash Operation end address, user code end address */
                                                                                 /* Please refer to link.ld file for accuracy flash size, the size here is the smallest available size */

#define DEF_APP_CODE_MAXLEN               (DEF_APP_CODE_END_ADDR-DEF_APP_CODE_START_ADDR) /* IAP Flash Operation size, user code max size */

/* Verify CODE ADDR Setting */
#define DEF_VERIFY_CODE_START_ADDR        0x08007000                             /* IAP Flash verify-code start address */
#define DEF_VERIFY_CODE_END_ADDR          0x08008000                             /* IAP Flash verify-code end address */
#define DEF_VERIFY_CODE_MAXLEN            (DEF_VERIFY_CODE_END_ADDR-DEF_VERIFY_CODE_START_ADDR) /* IAP Flash verify-code max size */
#define DEF_VERIFY_CODE_LEN               0x10                                   /* IAP Flash verify-code actual length, be careful not to exceed the DEF_VERIFY_CODE_MAXLEN */

/* Flash Operation Key Setting */
#define DEF_FLASH_OPERATION_KEY_CODE_0    0x1A86FF00                             /* IAP Flash operation Key-code 0 */
#define DEF_FLASH_OPERATION_KEY_CODE_1    0x55AA55AA                             /* IAP Flash operation Key-code 1 */

/*******************************************************************************/
/* Flash Operation Key */
volatile uint32_t Flash_Operation_Key0;
volatile uint32_t Flash_Operation_Key1;

UART_HandleTypeDef huart1;

/*******************************************************************************/
/* Function Statement */
void    GPIO_Cfg_init( void );
uint8_t PA0_Check( void );
uint8_t IAP_VerifyCode_Erase( void );
uint8_t IAP_Flash_Erase( uint32_t address, uint32_t length );

/*********************************************************************
 * @fn      SystemClock_Config
 *
 * @brief   Configures SYSCLK to 400 MHz and HCLK to 200 MHz.
 *
 * @note    HSE 25 MHz -> main PLL x16 -> SYSPLL (PLL_DIVMUL, /1).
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
    uint8_t ret;

    HAL_Init();

    SystemClock_Config();

    HAL_Delay(500);

    USART_Printf_Init(921600);

    printf("SystemClk:%d\r\n", HAL_RCC_GetSysClockFreq());
    printf("This is a APP code for a IAP application\n" );
    GPIO_Cfg_init( );

    Flash_Operation_Key0 = DEF_FLASH_OPERATION_KEY_CODE_0;

    while(1)
    {
        ret = PA0_Check( );
        if( ret )
        {
            printf( "Reset Chip, prepare to Jump To IAP\r\n" );
            printf( "Erase Verify-Code\r\n" );
            IAP_VerifyCode_Erase( );
            NVIC_SystemReset( );
        }
        HAL_Delay( 200 );
        printf( "USER Code\r\n" );
    }
}

/*********************************************************************
 * @fn      IAP_Flash_Erase
 *
 * @brief   Erase Flash In page(256 bytes),Specify length & address,
 *          Based On Fast Flash Operation,
 *          With address protection and program runaway protection.
 *
 * @return  0: Operation Success
 *          See notes for other errors
 */
uint8_t IAP_Flash_Erase( uint32_t address, uint32_t length )
{
    /* Verify Keys, No flash operation if keys are not correct */
    if( (Flash_Operation_Key0 != DEF_FLASH_OPERATION_KEY_CODE_0) || (Flash_Operation_Key1 != DEF_FLASH_OPERATION_KEY_CODE_1) )
    {
        /* ERR: Risk of code running away */
        return 0xFF;
    }
    /* Verify Address, No flash operation if the address is out of range */
    if((address >= DEF_VERIFY_CODE_START_ADDR) && ((address + length - 1) <= DEF_VERIFY_CODE_END_ADDR))
    {
        (void)HAL_FLASH_ROM_ERASE(address,length);
    }
    else
    {
        return 0xC0;
    }

    return 0;
}

/*********************************************************************
 * @fn      IAP_VerifyCode_Erase
 *
 * @brief   Erase IAP VerifyCode, Based on Fast Flash Operation.
 *          With address protection and program runaway protection.
 *
 * @return  ret : The meaning of 'ret' can be found in the notes of the
 *          corresponding function.
 */
uint8_t  IAP_VerifyCode_Erase( void )
{
    uint8_t ret;

    /* Verify Code Erase */
    Flash_Operation_Key1 = DEF_FLASH_OPERATION_KEY_CODE_1;
    ret = IAP_Flash_Erase( DEF_VERIFY_CODE_START_ADDR, DEF_VERIFY_CODE_MAXLEN );
    Flash_Operation_Key1 = 0;
    if( ret != 0 )
    {
        return ret;
    }

    return 0;
}

/*********************************************************************
 * @fn      GPIO_Cfg_init
 *
 * @brief   GPIO init
 *
 * @return  none
 */
void GPIO_Cfg_init( void )
{
    LL_PB2_EnableClock( LL_PB2_PERIPH_IOPA );
    LL_GPIO_SetPinConfig( GPIOA, LL_GPIO_PIN_0, LL_GPIO_CONFIG_INPUT_PULL );
    LL_GPIO_SetPinPull( GPIOA, LL_GPIO_PIN_0, LL_GPIO_PULL_UP );
}

/*********************************************************************
 * @fn      PA0_Check
 *
 * @brief   Check PA0 state
 *
 * @return  0 - not Press Down
 *          1 - Press Down
 */
uint8_t PA0_Check( void )
{
    uint8_t i;

    GPIO_Cfg_init();
    i = (uint8_t)LL_GPIO_IsInputPinSet( GPIOA, LL_GPIO_PIN_0 );
    if (i == 0)
    {
        HAL_Delay(200);
        i = (uint8_t)LL_GPIO_IsInputPinSet( GPIOA, LL_GPIO_PIN_0 );
        if (i == 0)
        {
            return 1;
        }
    }
    return 0;
}
