/**
  ******************************************************************************
  * @file    sdio.h
  * @brief   CH32V407 eMMC 驱动（BSP 层，基于 HAL_MMC）
  *          接口参考官方 EXAM/SDIO/SDIO_eMMC 例程：SDIO 重映射引脚组 + 8 位数据总线，
  *          底层实现全部调用 HAL 库
  ******************************************************************************
  */

#ifndef __BSP_SDIO_H
#define __BSP_SDIO_H

#ifdef __cplusplus
extern "C" {
#endif

/* ch32v407_hal.h 会依次引入 ch32v407_hal_conf.h 与已使能的模块头（含 MMC/RCC/GPIO），
 * ch32v407_hal_mmc.h 内部以 "#if defined(SDIO)" 为开关，因此必须先引入 HAL 聚合头 */
#include "ch32v407_hal.h"

/* ----------------------------------------------------------------------------
 * SDIO 引脚映射选择（CH32V407 共两组，D2 / D3 / D4 / D5 位置相同）
 *   EMMC_PIN_REMAP_OFF —— 默认组（SDIO_RM = 0）：
 *        SDIO_CK : PC12   SDIO_CMD : PD2
 *        SDIO_D0 : PC8    SDIO_D1  : PC9    SDIO_D2 : PC10   SDIO_D3 : PC11
 *        SDIO_D4 : PB8    SDIO_D5  : PB9    SDIO_D6 : PC6    SDIO_D7 : PC7
 *   EMMC_PIN_REMAP_ON  —— 重映射组（AFIO_PCFR2.SDIO_RM = 1，官方 eMMC 例程使用）：
 *        SDIO_CK : PC12   SDIO_CMD : PD2
 *        SDIO_D0 : PB14   SDIO_D1  : PB15   SDIO_D2 : PC10   SDIO_D3 : PC11
 *        SDIO_D4 : PB8    SDIO_D5  : PB9    SDIO_D6 : PA9    SDIO_D7 : PA10
 *   8 位总线需要 D0~D7 全部连接；4 位总线只需 D0~D3；1 位总线只需 D0
 * ---------------------------------------------------------------------------- */
#define EMMC_PIN_REMAP_OFF      (0U)
#define EMMC_PIN_REMAP_ON       (1U)

#define EMMC_PIN_REMAP          EMMC_PIN_REMAP_ON

#define EMMC_CK_PORT        GPIOC
#define EMMC_CK_PIN         GPIO_PIN_12
#define EMMC_CMD_PORT       GPIOD
#define EMMC_CMD_PIN        GPIO_PIN_2
#define EMMC_D2_PORT        GPIOC
#define EMMC_D2_PIN         GPIO_PIN_10
#define EMMC_D3_PORT        GPIOC
#define EMMC_D3_PIN         GPIO_PIN_11
#define EMMC_D4_PORT        GPIOB
#define EMMC_D4_PIN         GPIO_PIN_8
#define EMMC_D5_PORT        GPIOB
#define EMMC_D5_PIN         GPIO_PIN_9

#if (EMMC_PIN_REMAP == EMMC_PIN_REMAP_ON)
#define EMMC_D0_PORT        GPIOB
#define EMMC_D0_PIN         GPIO_PIN_14
#define EMMC_D1_PORT        GPIOB
#define EMMC_D1_PIN         GPIO_PIN_15
#define EMMC_D6_PORT        GPIOA
#define EMMC_D6_PIN         GPIO_PIN_9
#define EMMC_D7_PORT        GPIOA
#define EMMC_D7_PIN         GPIO_PIN_10
#else
#define EMMC_D0_PORT        GPIOC
#define EMMC_D0_PIN         GPIO_PIN_8
#define EMMC_D1_PORT        GPIOC
#define EMMC_D1_PIN         GPIO_PIN_9
#define EMMC_D6_PORT        GPIOC
#define EMMC_D6_PIN         GPIO_PIN_6
#define EMMC_D7_PORT        GPIOC
#define EMMC_D7_PIN         GPIO_PIN_7
#endif

/* 数据传输时钟目标值（Hz）：SDIO_CK = HCLK / (ClockDiv + 2)
 *   eMMC 默认（兼容）模式 SDIO_CK 上限 26MHz，此处取 25MHz；
 *   高速度模式（HS，52MHz）需要额外用 CMD6 切换 HS_TIMING，本例程不切换；
 *   识别阶段由 HAL 自动使用最低时钟档（SDIO_INIT_CLK_DIV） */
#define EMMC_TRANSFER_CLK_HZ    (25000000U)

/* 数据总线宽度（eMMC 支持 8 位）：
 *   SDIO_BUS_WIDE_8B —— 8 位总线，需 D0~D7 全部连接（与硬件一致）
 *   SDIO_BUS_WIDE_4B —— 4 位总线，只需 D0~D3
 *   SDIO_BUS_WIDE_1B —— 1 位总线，只需 D0
 * 总线宽度由 HAL_MMC_Init 内部通过 CMD6（SWITCH）切换 */
#define EMMC_BUS_WIDTH          SDIO_BUS_WIDE_8B

/* eMMC 扇区大小（固定 512 字节） */
#define EMMC_BLOCK_SIZE         (512U)

/* 单次读写的超时时间（ms） */
#define EMMC_TIMEOUT            (5000U)

/**
  * @brief  eMMC 初始化：引脚/时钟配置、卡识别、切换到 8 位总线
  * @retval 0 = 成功，非 0 = 失败（1：初始化失败，2：获取卡信息失败）
  */
uint8_t EMMC_Init(void);

/**
  * @brief  打印卡信息（类型、Class、RCA、容量、扇区数等），依赖 printf 重定向
  * @retval None
  */
void EMMC_ShowCardInfo(void);

/**
  * @brief  获取卡容量
  * @retval 容量，单位 MB
  */
uint32_t EMMC_GetCapacityMB(void);

/**
  * @brief  获取卡当前状态
  * @retval eMMC 卡状态（HAL_MMC_CardStateTypeDef）
  */
HAL_MMC_CardStateTypeDef EMMC_GetCardState(void);

/**
  * @brief  获取 eMMC 句柄（需要 EXT_CSD / IT / DMA 等高级用法时使用）
  * @retval MMC_HandleTypeDef 指针
  */
MMC_HandleTypeDef *EMMC_GetHandle(void);

/**
  * @brief  读扇区
  * @param  pbuf  : 数据缓冲区
  * @param  sector: 起始扇区号（每扇区 512 字节）
  * @param  cnt   : 扇区个数
  * @retval 0 = 成功，非 0 = 失败
  */
uint8_t EMMC_ReadDisk(uint8_t *pbuf, uint32_t sector, uint8_t cnt);

/**
  * @brief  写扇区
  * @param  pbuf  : 数据缓冲区
  * @param  sector: 起始扇区号（每扇区 512 字节）
  * @param  cnt   : 扇区个数
  * @retval 0 = 成功，非 0 = 失败
  */
uint8_t EMMC_WriteDisk(uint8_t *pbuf, uint32_t sector, uint8_t cnt);

#ifdef __cplusplus
}
#endif

#endif /* __BSP_SDIO_H */
