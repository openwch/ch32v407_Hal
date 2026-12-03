/**
  ******************************************************************************
  * @file    sdio.h
  * @brief   CH32V407 SD 卡驱动（BSP 层，基于 HAL_SD）
  *          接口参考官方 EXAM/SDIO/SDIO_SD 例程，底层实现全部调用 HAL 库
  ******************************************************************************
  */

#ifndef __BSP_SDIO_H
#define __BSP_SDIO_H

#ifdef __cplusplus
extern "C" {
#endif

/* ch32v407_hal.h 会依次引入 ch32v407_hal_conf.h 与已使能的模块头（含 SD/RCC/GPIO），
 * ch32v407_hal_sd.h 内部以 "#if defined(SDIO)" 为开关，因此必须先引入 HAL 聚合头 */
#include "ch32v407_hal.h"

/* ----------------------------------------------------------------------------
 * SDIO 引脚映射选择（CH32V407 共两组：CK / CMD / D2 / D3 位置相同，仅 D0 / D1 不同）
 *   SDIO_PIN_REMAP_OFF —— 默认组（SDIO_RM = 0）：
 *        SDIO_CK : PC12   SDIO_CMD : PD2
 *        SDIO_D0 : PC8    SDIO_D1  : PC9
 *        SDIO_D2 : PC10   SDIO_D3  : PC11
 *   SDIO_PIN_REMAP_ON  —— 重映射组（AFIO_PCFR2.SDIO_RM = 1）：
 *        SDIO_CK : PC12   SDIO_CMD : PD2
 *        SDIO_D0 : PB14   SDIO_D1  : PB15
 *        SDIO_D2 : PC10   SDIO_D3  : PC11
 *   仅使用 1 位总线时只需 CK / CMD / D0，D1~D3 可不接
 * ---------------------------------------------------------------------------- */
#define SDIO_PIN_REMAP_OFF      (0U)
#define SDIO_PIN_REMAP_ON       (1U)

#define SDIO_PIN_REMAP          SDIO_PIN_REMAP_ON

#define SDIO_CK_PORT        GPIOC
#define SDIO_CK_PIN         GPIO_PIN_12
#define SDIO_CMD_PORT       GPIOD
#define SDIO_CMD_PIN        GPIO_PIN_2
#define SDIO_D2_PORT        GPIOC
#define SDIO_D2_PIN         GPIO_PIN_10
#define SDIO_D3_PORT        GPIOC
#define SDIO_D3_PIN         GPIO_PIN_11

#if (SDIO_PIN_REMAP == SDIO_PIN_REMAP_ON)
#define SDIO_D0_PORT        GPIOB
#define SDIO_D0_PIN         GPIO_PIN_14
#define SDIO_D1_PORT        GPIOB
#define SDIO_D1_PIN         GPIO_PIN_15
#else
#define SDIO_D0_PORT        GPIOC
#define SDIO_D0_PIN         GPIO_PIN_8
#define SDIO_D1_PORT        GPIOC
#define SDIO_D1_PIN         GPIO_PIN_9
#endif

/* 数据传输时钟目标值（Hz）：SDIO_CK = HCLK / (ClockDiv + 2)
 *   4 位总线 SDIO_CK 上限 80MHz，此处取 25MHz；
 *   识别阶段由 HAL 自动使用最低时钟档（SDIO_INIT_CLK_DIV） */
#define SDIO_TRANSFER_CLK_HZ    (8000000U)

/* 数据总线宽度：
 *   SDIO_BUS_WIDE_1B —— 1 位总线，只需 CK / CMD / D0 三根线
 *   SDIO_BUS_WIDE_4B —— 4 位总线，需 D0~D3 全部连接，速率更高
 * 若 4 位模式下读写异常，请确认 D1(DAT1)/D2(DAT2)/D3(DAT3) 已可靠连接 */
#define SDIO_BUS_WIDTH          SDIO_BUS_WIDE_4B

/* SD 卡扇区大小（固定 512 字节） */
#define SDIO_BLOCK_SIZE         (512U)

/* 单次读写的超时时间（ms） */
#define SDIO_TIMEOUT            (5000U)

/**
  * @brief  SDIO 初始化：引脚/时钟配置、卡识别、切换到 4 位总线
  * @retval 0 = 成功，非 0 = 失败（1：初始化失败，2：获取卡信息失败）
  */
uint8_t SD_Init(void);

/**
  * @brief  打印卡信息（类型、版本、容量、扇区数等），依赖 printf 重定向
  * @retval None
  */
void SDIO_ShowCardInfo(void);

/**
  * @brief  获取卡容量
  * @retval 容量，单位 MB
  */
uint32_t SDIO_GetCapacityMB(void);

/**
  * @brief  获取卡当前状态
  * @retval SD 卡状态（HAL_SD_CardStateTypeDef）
  */
HAL_SD_CardStateTypeDef SDIO_GetCardState(void);

/**
  * @brief  获取 SD 句柄（需要 IT / DMA 等高级用法时使用）
  * @retval SD_HandleTypeDef 指针
  */
SD_HandleTypeDef *SDIO_GetHandle(void);

/**
  * @brief  读扇区
  * @param  pbuf  : 数据缓冲区
  * @param  sector: 起始扇区号（每扇区 512 字节）
  * @param  cnt   : 扇区个数
  * @retval 0 = 成功，非 0 = 失败
  */
uint8_t SD_ReadDisk(uint8_t *pbuf, uint32_t sector, uint8_t cnt);

/**
  * @brief  写扇区
  * @param  pbuf  : 数据缓冲区
  * @param  sector: 起始扇区号（每扇区 512 字节）
  * @param  cnt   : 扇区个数
  * @retval 0 = 成功，非 0 = 失败
  */
uint8_t SD_WriteDisk(uint8_t *pbuf, uint32_t sector, uint8_t cnt);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_SDIO_H */
