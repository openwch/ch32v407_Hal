/**
  ******************************************************************************
  * @file    ch32v407_hal_i3c.h
  * @author  MCU Application Team
  * @brief   Header file of the CH32V407 I3C HAL module.
  *          This file contains the exported types, constants, macros and
  *          function prototypes of the I3C HAL driver.
  *
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2017 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __CH32V407_HAL_I3C_H
#define __CH32V407_HAL_I3C_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "ch32v407_hal_def.h"

/* Naming helpers that the device header does not provide itself
 *
 * The device header uses the plain ST-style I3C spelling (member I3C->CFGR,
 * bit macro I3C_CFGR_EN), so no general naming bridge is needed. The helpers
 * below only cover what the header does not define:
 *
 *   - MTYPE is exposed as a 4-bit field mask only, so its individual bits are
 *     derived from I3C_CTLR_MTYPE_Pos;
 *   - the CCC field lives in the alternate view of CTLR (I3C_CTLR_ALTERNATE);
 *   - HAL_I3C_Ctrl_ConfigBusDevices uses the shared DEVRX_* spelling for the
 *     DEVR1..DEVR4 registers. DEVR1/DEVR2 expose IBIACK at bit16 while
 *     DEVR3/DEVR4 expose CRACK at bit17 and have no IBIACK, so DEVRX_* is taken
 *     from DEVR1 and the driver refuses IBI acknowledge for device index 3/4.
 */
#define I3C_CTLR_MTYPE_0                (0x1UL << (I3C_CTLR_MTYPE_Pos + 0U))
#define I3C_CTLR_MTYPE_1                (0x1UL << (I3C_CTLR_MTYPE_Pos + 1U))
#define I3C_CTLR_MTYPE_2                (0x1UL << (I3C_CTLR_MTYPE_Pos + 2U))
#define I3C_CTLR_MTYPE_3                (0x1UL << (I3C_CTLR_MTYPE_Pos + 3U))
#define I3C_CTLR_CCC                    I3C_CTLR_ALTERNATE_CCC
#define I3C_CTLR_CCC_Pos                I3C_CTLR_ALTERNATE_CCC_Pos
#define I3C_DEVRX_DA                    I3C_DEVR1_DA
#define I3C_DEVRX_IBIACK                I3C_DEVR1_IBIACK
#define I3C_DEVRX_IBIDEN                I3C_DEVR1_IBIDEN
#define I3C_DEVRX_SUSP                  I3C_DEVR1_SUSP
#define I3C_DEVRX_DIS                   I3C_DEVR1_DIS

/* Register bits, field positions and payload fields all come from the device
 * header with their plain I3C names (I3C_CFGR_EN, I3C_CTLR_RNW, I3C_EVR_CFEF,
 * I3C_IBIDR_IBIDB0, I3C_RESET_HST_SIE_RST, I3C_STATR_*, I3C_STATER_*,
 * I3C_RMR_*, I3C_INTENR_*, I3C_CEVR_*, I3C_DEVR0..4_*, I3C_TIMINGR0..2_*,
 * I3C_GETMDSR_TSCO), so no aliases are needed for them any more. */

/* EVR, INTENR, CEVR, STATR, STATER and RMR field macros are used with their
 * device-header names. */

/* EVR, INTENR and CEVR fields are used with their device-header names. */

/* DEVR0..DEVR4 fields are used with their device-header names; the shared
 * DEVRX_* helpers are defined with the other helpers above. */

/* TIMINGR0/1/2 and GETMDSR fields are used with their device-header names. */

/* Callback registration switch: the hal_conf template has no I3C entry, so it
 * is disabled by default; define it as 1U in `ch32v407_hal_conf.h` when needed. */
#ifndef USE_HAL_I3C_REGISTER_CALLBACKS
#define USE_HAL_I3C_REGISTER_CALLBACKS 0U
#endif

/** @defgroup I3C_Exported_Types I3C Exported Types
  * @{
  */

/** @brief Controller bus timing parameters (TIMINGR0 / TIMINGR1)
  *
  * Every Duration value is the raw register value (kernel clock cycles - 1),
  * not nanoseconds. Compute it with `HAL_I3C_Ctrl_CalcBusTiming()` instead of
  * filling it in by hand.
  */
typedef struct
{
  uint32_t SDAHoldTime;         /*!< HAL_I3C_SDA_HOLD_TIME_0_5 / _1_5 → TIMINGR1.SDA_HD  */
  uint32_t WaitTime;            /*!< HAL_I3C_OWN_ACTIVITY_STATE_0..3 → TIMINGR1.ASNCR     */
  uint8_t  SCLPPLowDuration;    /*!< push-pull SCL low period - 1 -> TIMINGR0.SCLL_PP */
  uint8_t  SCLI3CHighDuration;  /*!< I3C message SCL high period - 1 -> TIMINGR0.SCLH_I3C */
  uint8_t  SCLODLowDuration;    /*!< open-drain SCL low period - 1 -> TIMINGR0.SCLL_OD;
                                     the field serves both the legacy I2C and the I3C
                                     open-drain phase , so CalcBusTiming
                                     derives it from fSCL_I2C */
  uint8_t  SCLI2CHighDuration;  /*!< legacy I2C SCL high period - 1 -> TIMINGR0.SCLH_I2C */
  uint8_t  BusFreeDuration;     /*!< bus free/idle time in cycles -> TIMINGR1.FREE[6:0] */
  uint8_t  BusIdleDuration;     /*!< kernel cycles for 1 us, minus 1 -> TIMINGR1.AVAL[7:0] */
} I3C_CtrlBusConfTypeDef;

/** @brief Controller configuration (TIMINGR2 / CFGR / DEVR0)
  *
  * ★ There is no H5 `HighKeeperSDA`: CFGR has no SDA high-keeper bit. The
  *   closest bit is `PULLUP_EN` (bit6, SDA pull-up enable), which has a
  *   different meaning, so the field is named after the hardware: `PullUpSDA`.
  */
typedef struct
{
  uint8_t         DynamicAddr;      /*!< controller own dynamic address 0..0x7F -> DEVR0.DA */
  uint8_t         StallTime;        /*!< clock stall cycles -> TIMINGR2.STALL */
  FunctionalState HotJoinAllowed;   /*!< hot-join request acknowledge -> CFGR.HJACK */
  FunctionalState ACKStallState;    /*!< stall during ACK -> TIMINGR2.STALLA */
  FunctionalState CCCStallState;    /*!< stall during CCC PAR -> TIMINGR2.STALLC */
  FunctionalState TxStallState;     /*!< stall during data PAR -> TIMINGR2.STALLD */
  FunctionalState RxStallState;     /*!< stall during data T bit -> TIMINGR2.STALLT */
  FunctionalState PullUpSDA;        /*!< SDA pull-up enable -> CFGR.PULLUP_EN */
} I3C_CtrlConfTypeDef;

/** @brief Initialization structure (the controller has a single role, so no
  *        TargetBusCharacteristic)
  *
  * `HAL_I3C_Init()` applies `CtrlBusCharacteristic` and `CtrlConf` before
  * enabling EN, matching the EVT order `I3C_Ctrl_Init()` + `I3C_Ctrl_Config()`
  * + `I3C_Cmd(ENABLE)` (nine initialization steps).
  */
typedef struct
{
  I3C_CtrlBusConfTypeDef CtrlBusCharacteristic;
  I3C_CtrlConfTypeDef    CtrlConf;
} I3C_InitTypeDef;

/** @brief FIFO configuration (there is no Status FIFO)
  *
  * `ControlFifo = HAL_I3C_CONTROLFIFO_ENABLE` is equivalent to `CFGR.TMODE=1`:
  * the C-FIFO/TX-FIFO are preloaded before a frame is started.
  */
typedef struct
{
  uint32_t RxFifoThreshold;  /*!< HAL_I3C_RXFIFO_THRESHOLD_1_4 / _4_4 → CFGR.RXTHRES */
  uint32_t TxFifoThreshold;  /*!< HAL_I3C_TXFIFO_THRESHOLD_1_4 / _4_4 → CFGR.TXTHRES */
  uint32_t ControlFifo;      /*!< HAL_I3C_CONTROLFIFO_DISABLE / ENABLE → CFGR.TMODE   */
} I3C_FifoConfTypeDef;

/** @brief Managed target configuration (DEVR1-4)
  *
  * Only meaningful in controller mode; `DeviceIndex` is 1..4 for DEVR1..DEVR4.
  * There is no `CtrlRoleReqAck`: bit17 is reserved while the
  * device header calls it `CRACK` for DEVR3/4. The conflict is unresolved
  * (Q-018), so the field is not provided and bit17 is never written.
  */
typedef struct
{
  uint8_t         DeviceIndex;        /*!< 1…4 → DEVR1…DEVR4                          */
  uint8_t         TargetDynamicAddr;  /*!< target dynamic address 0..0x7F -> DA[6:0] */
  FunctionalState IBIAck;              /*!< acknowledge IBI from this target -> IBIACK (bit16);
                                            DEVR1/DEVR2 only, refused for device index 3 and 4 */
  FunctionalState IBIPayload;         /*!< receive MDB after acknowledging IBI -> IBIDEN (bit18) */
  FunctionalState CtrlStopTransfer;   /*!< stop the transfer after an IBI -> SUSP (bit19) */
} I3C_DeviceConfTypeDef;

/** @brief Data buffer descriptor */
typedef struct
{
  uint8_t *pBuffer;
  uint32_t Size;
} I3C_DataTypeDef;

/** @brief CCC descriptor (broadcast or direct)
  *
  * - `CCC & 0x80`: direct CCC (send CCC + defining byte, then read/write
  *   `TargetAddr` after a repeated START); a defining byte is mandatory
  *   (`DefiningByteEnable = ENABLE`).
  * - `CCC & 0x80 == 0`: broadcast CCC (write only; broadcast read has no real
  *   use case).
  */
typedef struct
{
  uint8_t         TargetAddr;        /*!< target address of a direct CCC; ignored for broadcast */
  uint8_t         CCC;               /*!< CCC code; bit7=1 means direct CCC */
  FunctionalState DefiningByteEnable;/*!< send a defining byte (mandatory for a direct CCC) */
  uint8_t         DefiningByte;      /*!< defining byte / sub-command byte */
  uint32_t        Direction;         /*!< HAL_I3C_DIRECTION_WRITE / READ               */
  I3C_DataTypeDef CCCBuf;            /*!< CCC payload (write: transmit; read: receive) */
} I3C_CCCTypeDef;

/** @brief Private transfer descriptor
  *
  * `Direction` selects the frame layout:
  *   WRITE -> a single write message;
  *   READ  -> a single read message;
  *   BOTH  -> write message (MEND=0) + repeated START + read message (MEND=1),
  *            used for register reads.
  */
typedef struct
{
  uint8_t         TargetAddr;        /*!< target dynamic/static address 0..0x7F */
  uint32_t        Direction;         /*!< HAL_I3C_DIRECTION_WRITE / READ / BOTH        */
  I3C_DataTypeDef TxBuf;             /*!< transmit data (WRITE / BOTH) */
  I3C_DataTypeDef RxBuf;             /*!< receive data (READ / BOTH) */
} I3C_PrivateTypeDef;

/** @brief Mode (no Target role) */
typedef enum
{
  HAL_I3C_MODE_NONE       = 0x00U,
  HAL_I3C_MODE_CONTROLLER = 0x01U
} HAL_I3C_ModeTypeDef;

/** @brief State */
typedef enum
{
  HAL_I3C_STATE_RESET      = 0x00U,  /*!< not initialized */
  HAL_I3C_STATE_READY      = 0x10U,  /*!< initialized, idle */
  HAL_I3C_STATE_BUSY       = 0x20U,  /*!< internal process (ready probe/arbitration) */
  HAL_I3C_STATE_BUSY_TX    = 0x21U,  /*!< transmitting */
  HAL_I3C_STATE_BUSY_RX    = 0x22U,  /*!< receiving */
  HAL_I3C_STATE_BUSY_TX_RX = 0x23U,  /*!< write-then-read (repeated START) */
  HAL_I3C_STATE_BUSY_DAA   = 0x24U,  /*!< dynamic address assignment */
  HAL_I3C_STATE_ABORT      = 0x60U,  /*!< aborting */
  HAL_I3C_STATE_ERROR      = 0xE0U   /*!< error (see ErrorCode below) */
} HAL_I3C_StateTypeDef;

/** @brief Internal frame structure: at most 2 messages per frame
  * @note  Public only so that `I3C_HandleTypeDef` can be allocated statically;
  *        applications must not modify it.
  */
#define I3C_MAX_MESSAGES   2U
#define I3C_MAX_TX_SEGMENT 2U

typedef struct
{
  const uint8_t *pBuffer;   /*!< segment start (defining byte or data) */
  uint16_t       Size;      /*!< segment length */
  uint16_t       Index;     /*!< bytes already sent */
} I3C_TxSegmentTypeDef;

typedef struct
{
  uint32_t              Ctrl;                              /*!< control word (written to CTLR) */
  I3C_TxSegmentTypeDef  Tx[I3C_MAX_TX_SEGMENT];            /*!< up to two segments: defining byte + data */
  uint8_t               TxSegCount;
  uint8_t              *pRx;
  uint16_t              RxSize;
  uint16_t              RxIndex;
} I3C_MessageTypeDef;

typedef struct
{
  I3C_MessageTypeDef Msg[I3C_MAX_MESSAGES];
  uint8_t            Count;
  uint8_t            Index;
} I3C_FrameTypeDef;

/** @brief Handle */
typedef struct __I3C_HandleTypeDef
{
  I3C_TypeDef            *Instance;      /*!< I3C only (0x40024C00) */
  I3C_InitTypeDef         Init;
  HAL_I3C_ModeTypeDef     Mode;

  I3C_FrameTypeDef        Frame;         /*!< current frame (internal) */

  const I3C_CCCTypeDef   *pCCC;          /*!< current CCC descriptor (valid during IT) */
  const I3C_PrivateTypeDef *pPrivate;    /*!< current private descriptor (valid during IT) */
  uint8_t                 DefiningByte;  /*!< stable copy of the defining byte (used by IT) */

  uint64_t               *pDAAPayload;   /*!< ENTDAA result array */
  uint8_t                 DAAMaxTargets;
  uint8_t                 DAACount;
  uint8_t                 DAANextAddr;   /*!< next address to assign */
  uint64_t                DAACurrentPayload;
  uint8_t                 DAARxCount;
  uint8_t                 DAAPhase;      /*!< 0=RSTDAA pending, 1=ENTDAA running, 2=done */

  HAL_LockTypeDef         Lock;
  __IO HAL_I3C_StateTypeDef State;
  __IO HAL_I3C_StateTypeDef PreviousState;
  __IO uint32_t           ErrorCode;
  uint32_t                NotificationMask; /*!< asynchronous interrupts enabled by ActivateNotification,
                                                 restored when the transfer ends so no stray ERRIE is left */

  uint32_t                ArbHeaderSaved;   /*!< IT: CFGR.NOARBH value before the transfer */
  uint8_t                 ArbHeaderActive;  /*!< IT: whether this transfer changed CFGR.NOARBH */

#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
  void (* CtrlTxCpltCallback)(struct __I3C_HandleTypeDef *hi3c);
  void (* CtrlRxCpltCallback)(struct __I3C_HandleTypeDef *hi3c);
  void (* CtrlMultipleXferCpltCallback)(struct __I3C_HandleTypeDef *hi3c);
  void (* CtrlDAACpltCallback)(struct __I3C_HandleTypeDef *hi3c);
  void (* IBICallback)(struct __I3C_HandleTypeDef *hi3c, uint8_t targetAddr,
                       uint32_t payload, uint8_t payloadSize);
  void (* HotJoinCallback)(struct __I3C_HandleTypeDef *hi3c);
  void (* ErrorCallback)(struct __I3C_HandleTypeDef *hi3c);
  void (* AbortCpltCallback)(struct __I3C_HandleTypeDef *hi3c);
  void (* MspInitCallback)(struct __I3C_HandleTypeDef *hi3c);
  void (* MspDeInitCallback)(struct __I3C_HandleTypeDef *hi3c);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS == 1U */
} I3C_HandleTypeDef;

#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
/** @brief Callback IDs (controller side only, no Tgt*) */
typedef enum
{
  HAL_I3C_CTRL_TX_COMPLETE_CB_ID            = 0x00U,
  HAL_I3C_CTRL_RX_COMPLETE_CB_ID            = 0x01U,
  HAL_I3C_CTRL_MULTIPLE_XFER_COMPLETE_CB_ID = 0x02U,
  HAL_I3C_CTRL_DAA_COMPLETE_CB_ID           = 0x03U,
  HAL_I3C_IBI_CB_ID                         = 0x04U,
  HAL_I3C_HOTJOIN_CB_ID                     = 0x05U,
  HAL_I3C_ERROR_CB_ID                       = 0x06U,
  HAL_I3C_ABORT_CB_ID                       = 0x07U,
  HAL_I3C_MSPINIT_CB_ID                     = 0x08U,
  HAL_I3C_MSPDEINIT_CB_ID                   = 0x09U
} HAL_I3C_CallbackIDTypeDef;

typedef void (*pI3C_CallbackTypeDef)(I3C_HandleTypeDef *hi3c);
typedef void (*pI3C_IBICallbackTypeDef)(I3C_HandleTypeDef *hi3c, uint8_t targetAddr,
                                        uint32_t payload, uint8_t payloadSize);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS == 1U */

/**
  * @}
  */

/** @defgroup I3C_Exported_Constants I3C Exported Constants
  * @{
  */

/* ------------------------------ Direction ------------------------------- */
#define HAL_I3C_DIRECTION_WRITE     (0x00000000U)
#define HAL_I3C_DIRECTION_READ      I3C_CTLR_RNW
#define HAL_I3C_DIRECTION_BOTH      (I3C_CTLR_RNW | 0x00000001U)

/* --------------------------- Message type (MTYPE) ----------------------- */
#define HAL_I3C_CONTROLLER_MTYPE_RELEASE      (0x00000000U)
#define HAL_I3C_CONTROLLER_MTYPE_HEADER       I3C_CTLR_MTYPE_0
#define HAL_I3C_CONTROLLER_MTYPE_PRIVATE      I3C_CTLR_MTYPE_1
#define HAL_I3C_CONTROLLER_MTYPE_DIRECT       (I3C_CTLR_MTYPE_1 | I3C_CTLR_MTYPE_0)
#define HAL_I3C_CONTROLLER_MTYPE_LEGACY_I2C   I3C_CTLR_MTYPE_2
#define HAL_I3C_CONTROLLER_MTYPE_CCC          (I3C_CTLR_MTYPE_2 | I3C_CTLR_MTYPE_1)


#define I3C_OPERATION_TYPE_MASK       (0x78000000U)
#define I3C_RESTART_STOP_MASK         (0x80000000U)
#define I3C_ARBITRATION_HEADER_MASK   (0x00000004U)
#define I3C_DEFINE_BYTE_MASK          (0x00000001U)

#define I3C_PRIVATE_WITH_ARB_STOP             (0x90000000U)
#define I3C_PRIVATE_WITH_ARB_RESTART          (0x10000000U)
#define I3C_PRIVATE_WITHOUT_ARB_STOP          (0x90000004U)
#define I3C_PRIVATE_WITHOUT_ARB_RESTART       (0x10000004U)
#define I2C_PRIVATE_WITH_ARB_STOP             (0xA0000000U)
#define I2C_PRIVATE_WITH_ARB_RESTART          (0x20000000U)
#define I2C_PRIVATE_WITHOUT_ARB_STOP          (0xA0000004U)
#define I2C_PRIVATE_WITHOUT_ARB_RESTART       (0x20000004U)

/* ------------------------------ End mode -------------------------------- */
#define HAL_I3C_GENERATE_STOP       I3C_CTLR_MEND
#define HAL_I3C_GENERATE_RESTART    (0x00000000U)

/* ---------------------------- SDA hold time ----------------------------- */
#define HAL_I3C_SDA_HOLD_TIME_0_5   (0x00000000U)   /*!< 0.5 × tHCLK */
#define HAL_I3C_SDA_HOLD_TIME_1_5   I3C_TIMINGR1_SDA_HD

/* ---------------------------- Own activity ------------------------------ */
#define HAL_I3C_OWN_ACTIVITY_STATE_0  (0x00000000U)
#define HAL_I3C_OWN_ACTIVITY_STATE_1  (0x00000100U)  /*!< ASNCR[0] @bit8 */
#define HAL_I3C_OWN_ACTIVITY_STATE_2  (0x00000200U)  /*!< ASNCR[1] @bit9 */
#define HAL_I3C_OWN_ACTIVITY_STATE_3  (0x00000300U)

/* ------------------------------ FIFO threshold -------------------------- */
#define HAL_I3C_RXFIFO_THRESHOLD_1_4  (0x00000000U)
#define HAL_I3C_RXFIFO_THRESHOLD_4_4  I3C_CFGR_RXTHRES
#define HAL_I3C_TXFIFO_THRESHOLD_1_4  (0x00000000U)
#define HAL_I3C_TXFIFO_THRESHOLD_4_4  I3C_CFGR_TXTHRES

/* ------------------------------ Control FIFO ---------------------------- */
#define HAL_I3C_CONTROLFIFO_DISABLE   (0x00000000U)
#define HAL_I3C_CONTROLFIFO_ENABLE    I3C_CFGR_TMODE

/* ---------------------------- Dynamic address assignment ---------------- */
#define I3C_RSTDAA_THEN_ENTDAA        (0x00000001U)
#define I3C_ONLY_ENTDAA               (0x00000002U)

/* ------------------------------ Reset timing ---------------------------- */
#define HAL_I3C_RESET_PATTERN_DISABLE  (0x00000000U)
#define HAL_I3C_RESET_PATTERN_ENABLE   I3C_CFGR_RSTPTRN

/* ------------------------------ Interrupt bits -------------------------- */
#define HAL_I3C_IT_CFNFIE       I3C_INTENR_CFNFIE
#define HAL_I3C_IT_TXFNEIE      I3C_INTENR_TXFNFIE
#define HAL_I3C_IT_RXFNEIE      I3C_INTENR_RXFNEIE
#define HAL_I3C_IT_FCIE         I3C_INTENR_FCIE
#define HAL_I3C_IT_RXTGTENDIE   I3C_INTENR_RXTGTENDIE
#define HAL_I3C_IT_ERRIE        I3C_INTENR_ERRIE
#define HAL_I3C_IT_IBIIE        I3C_INTENR_IBIIE
#define HAL_I3C_IT_HJIE         I3C_INTENR_HJIE

/** Interrupts used automatically during a transfer (CFNFIE is only needed for
 *  multi-message frames and is always enabled) */
#define HAL_I3C_IT_XFER  (HAL_I3C_IT_CFNFIE | HAL_I3C_IT_TXFNEIE | HAL_I3C_IT_RXFNEIE | \
                          HAL_I3C_IT_FCIE   | HAL_I3C_IT_ERRIE)
/** Interrupts disabled at the end of a frame (ERRIE stays enabled so errors are
 *  still reported asynchronously) */
#define HAL_I3C_IT_XFER_DONE  (HAL_I3C_IT_CFNFIE | HAL_I3C_IT_TXFNEIE | \
                               HAL_I3C_IT_RXFNEIE | HAL_I3C_IT_FCIE)
/** Notifications the application can enable asynchronously (IBI / hot join) */
#define HAL_I3C_ALL_NOTIFY_ITS  (HAL_I3C_IT_IBIIE | HAL_I3C_IT_HJIE | \
                                 HAL_I3C_IT_RXTGTENDIE | HAL_I3C_IT_ERRIE)

/* ------------------------------ Flags ----------------------------------- */
#define HAL_I3C_FLAG_CFEF       I3C_EVR_CFEF
#define HAL_I3C_FLAG_TXFEF      I3C_EVR_TXFEF
#define HAL_I3C_FLAG_CFNFF      I3C_EVR_CFNFF
#define HAL_I3C_FLAG_TXFNFF     I3C_EVR_TXFNFF
#define HAL_I3C_FLAG_RXFNEF     I3C_EVR_RXFNEF
#define HAL_I3C_FLAG_TXLASTF    I3C_EVR_TXLASTF
#define HAL_I3C_FLAG_RXLASTF    I3C_EVR_RXLASTF
#define HAL_I3C_FLAG_FCF        I3C_EVR_FCF
#define HAL_I3C_FLAG_RXTGTENDF  I3C_EVR_RXTGTENDF
#define HAL_I3C_FLAG_ERRF       I3C_EVR_ERRF
#define HAL_I3C_FLAG_IBIF       I3C_EVR_IBIF
#define HAL_I3C_FLAG_HJF        I3C_EVR_HJF

/* ------------------------------ Error codes -----------------------------
 * One-to-one with the STATER bits ; CE0 leaves CODERR=0000, so CE0
 * only has PERR. There is no H5 HAL_I3C_ERROR_STALL (STATER has no STALL) and
 * no DMA-related error.
 */
#define HAL_I3C_ERROR_NONE            (0x00000000U)
#define HAL_I3C_ERROR_PERR            I3C_STATER_PERR
#define HAL_I3C_ERROR_CE0             (I3C_STATER_PERR)
#define HAL_I3C_ERROR_CE1             (I3C_STATER_PERR | 0x00000001U)
#define HAL_I3C_ERROR_CE2             (I3C_STATER_PERR | 0x00000002U)
#define HAL_I3C_ERROR_CE3             (I3C_STATER_PERR | 0x00000003U)
#define HAL_I3C_ERROR_DERR            I3C_STATER_DERR
#define HAL_I3C_ERROR_DATA_HAND_OFF   I3C_STATER_DERR
#define HAL_I3C_ERROR_DNACK           I3C_STATER_DNACK
#define HAL_I3C_ERROR_DATA_NACK       I3C_STATER_DNACK
#define HAL_I3C_ERROR_ANACK           I3C_STATER_ANACK
#define HAL_I3C_ERROR_ADDRESS_NACK    I3C_STATER_ANACK
#define HAL_I3C_ERROR_COVR            I3C_STATER_COVR
#define HAL_I3C_ERROR_DOVR            I3C_STATER_DOVR
#define HAL_I3C_ERROR_TIMEOUT         (0x00010000U)
#define HAL_I3C_ERROR_INVALID_PARAM   (0x00020000U)
#define HAL_I3C_ERROR_SIZE            (0x00040000U)
#define HAL_I3C_ERROR_NOT_ALLOWED     (0x00080000U)
#define HAL_I3C_ERROR_DYNAMIC_ADDR    (0x00100000U)
#define HAL_I3C_ERROR_INVALID_CALLBACK (0x00200000U)

/* ---------------------- Standard CCC whitelist --------------------------
 * RM 19.1 states MIPI I3C v1.1 support, but the manual only documents the
 * values used by ENTDAA/RSTDAA (0x06/0x07 in the EVT). The remaining codes come
 * from the I3C v1.1 CCC table and were cross-checked against the H5
 * `I3C_BROADCAST_*` definitions; a direct CCC code is `0x80 | broadcast code`.
 * Broadcast CCCs that are not listed are rejected; vendor commands go through
 * private read/write (MTYPE=0010) instead of being disguised as CCCs. The
 * values still need an on-board EVT comparison (Q-022).
 */
#define HAL_I3C_CCC_ENEC          (0x00U)
#define HAL_I3C_CCC_DISEC         (0x01U)
#define HAL_I3C_CCC_ENTAS0        (0x02U)
#define HAL_I3C_CCC_ENTAS1        (0x03U)
#define HAL_I3C_CCC_ENTAS2        (0x04U)
#define HAL_I3C_CCC_ENTAS3        (0x05U)
#define HAL_I3C_CCC_RSTDAA        (0x06U)
#define HAL_I3C_CCC_ENTDAA        (0x07U)
#define HAL_I3C_CCC_SETMWL        (0x09U)
#define HAL_I3C_CCC_SETMRL        (0x0AU)
#define HAL_I3C_CCC_RSTACT        (0x15U)
#define HAL_I3C_CCC_GETMWL        (0x8BU)
#define HAL_I3C_CCC_GETMRL        (0x8CU)
#define HAL_I3C_CCC_GETPID        (0x8DU)
#define HAL_I3C_CCC_GETBCR        (0x8EU)
#define HAL_I3C_CCC_GETDCR        (0x8FU)
#define HAL_I3C_CCC_GETSTATUS     (0x90U)
#define HAL_I3C_CCC_SETNEWDA      (0x93U)   /*!< direct CCC only, no broadcast form */
#define HAL_I3C_CCC_GETMXDS       (0x94U)
#define HAL_I3C_CCC_GETCAPS       (0x97U)

/* --------------------- IBI decoding (RMR / IBIDR) --- */
#define HAL_I3C_IBI_MAX_PAYLOAD   (4U)

/* Callback convention (`I3C_HandleIBI` normalizes to this):
 *   payloadSize = IBIRDCNT + 1 (IBIRDCNT extra bytes follow the MDB), 1..4;
 *   payload is in time order with byte0 in the lowest byte: a target sending
 *   C3 C4 C5 C6 yields payloadSize=4 and payload=0xC6C5C4C3; sending only C3
 *   yields payloadSize=1 and payload=0xC3. In hardware IBIDB3[31:24] holds the
 *   newest byte and older bytes shift down ; that is converted here. */

/**
  * @}
  */

/** @defgroup I3C_Exported_Macros I3C Exported Macros
  * @{
  */
#define __HAL_I3C_RESET_HANDLE_STATE(__HANDLE__)  ((__HANDLE__)->State = HAL_I3C_STATE_RESET)
#define __HAL_I3C_ENABLE_IT(__HANDLE__, __IT__)   ((__HANDLE__)->Instance->INTENR |= (__IT__))
#define __HAL_I3C_DISABLE_IT(__HANDLE__, __IT__)  ((__HANDLE__)->Instance->INTENR &= ~(__IT__))
#define __HAL_I3C_GET_FLAG(__HANDLE__, __FLAG__)  \
  ((((__HANDLE__)->Instance->EVR & (__FLAG__)) == (__FLAG__)) ? SET : RESET)
#define __HAL_I3C_GET_IT_SOURCE(__HANDLE__, __IT__) \
  ((((__HANDLE__)->Instance->INTENR & (__IT__)) == (__IT__)) ? SET : RESET)
#define __HAL_I3C_CLEAR_FLAG(__HANDLE__, __FLAG__) ((__HANDLE__)->Instance->CEVR = (__FLAG__))
/**
  * @}
  */

/** @defgroup I3C_Exported_Functions I3C Exported Functions
  * @{
  */
HAL_StatusTypeDef HAL_I3C_Init(I3C_HandleTypeDef *hi3c);
HAL_StatusTypeDef HAL_I3C_DeInit(I3C_HandleTypeDef *hi3c);
void HAL_I3C_MspInit(I3C_HandleTypeDef *hi3c);
void HAL_I3C_MspDeInit(I3C_HandleTypeDef *hi3c);

#if (USE_HAL_I3C_REGISTER_CALLBACKS == 1U)
HAL_StatusTypeDef HAL_I3C_RegisterCallback(I3C_HandleTypeDef *hi3c,
                                           HAL_I3C_CallbackIDTypeDef callbackID,
                                           pI3C_CallbackTypeDef pCallback);
HAL_StatusTypeDef HAL_I3C_RegisterIBICallback(I3C_HandleTypeDef *hi3c,
                                              pI3C_IBICallbackTypeDef pCallback);
HAL_StatusTypeDef HAL_I3C_UnRegisterCallback(I3C_HandleTypeDef *hi3c,
                                             HAL_I3C_CallbackIDTypeDef callbackID);
#endif /* USE_HAL_I3C_REGISTER_CALLBACKS == 1U */

HAL_StatusTypeDef HAL_I3C_ActivateNotification(I3C_HandleTypeDef *hi3c, uint32_t interruptMask);
HAL_StatusTypeDef HAL_I3C_DeactivateNotification(I3C_HandleTypeDef *hi3c, uint32_t interruptMask);

void HAL_I3C_CtrlTxCpltCallback(I3C_HandleTypeDef *hi3c);
void HAL_I3C_CtrlRxCpltCallback(I3C_HandleTypeDef *hi3c);
void HAL_I3C_CtrlMultipleXferCpltCallback(I3C_HandleTypeDef *hi3c);
void HAL_I3C_CtrlDAACpltCallback(I3C_HandleTypeDef *hi3c);
void HAL_I3C_IBICallback(I3C_HandleTypeDef *hi3c, uint8_t targetAddr,
                         uint32_t payload, uint8_t payloadSize);
void HAL_I3C_HotJoinCallback(I3C_HandleTypeDef *hi3c);
void HAL_I3C_ErrorCallback(I3C_HandleTypeDef *hi3c);
void HAL_I3C_AbortCpltCallback(I3C_HandleTypeDef *hi3c);
void HAL_I3C_EV_IRQHandler(I3C_HandleTypeDef *hi3c);
void HAL_I3C_ER_IRQHandler(I3C_HandleTypeDef *hi3c);

/* Configuration */
HAL_StatusTypeDef HAL_I3C_Ctrl_BusCharacteristicConfig(I3C_HandleTypeDef *hi3c,
                                                       const I3C_CtrlBusConfTypeDef *pConfig);
HAL_StatusTypeDef HAL_I3C_Ctrl_Config(I3C_HandleTypeDef *hi3c, const I3C_CtrlConfTypeDef *pConfig);
HAL_StatusTypeDef HAL_I3C_Ctrl_GetConfig(I3C_HandleTypeDef *hi3c,
                                         I3C_CtrlBusConfTypeDef *pBus,
                                         I3C_CtrlConfTypeDef *pConf,
                                         I3C_FifoConfTypeDef *pFifo);
HAL_StatusTypeDef HAL_I3C_Ctrl_ConfigBusDevices(I3C_HandleTypeDef *hi3c,
                                                const I3C_DeviceConfTypeDef *pDesc,
                                                uint8_t nbDevice);
HAL_StatusTypeDef HAL_I3C_SetConfigFifo(I3C_HandleTypeDef *hi3c, const I3C_FifoConfTypeDef *pConfig);
HAL_StatusTypeDef HAL_I3C_GetConfigFifo(I3C_HandleTypeDef *hi3c, I3C_FifoConfTypeDef *pConfig);
HAL_StatusTypeDef HAL_I3C_Ctrl_SetConfigResetPattern(I3C_HandleTypeDef *hi3c, uint32_t resetPattern);
HAL_StatusTypeDef HAL_I3C_Ctrl_GetConfigResetPattern(I3C_HandleTypeDef *hi3c, uint32_t *pResetPattern);

/* Timing calculation  */
HAL_StatusTypeDef HAL_I3C_Ctrl_CalcBusTiming(uint32_t kernelFreqHz,
                                             uint32_t sclI3cFreqHz,
                                             uint32_t sclI2cFreqHz,
                                             I3C_CtrlBusConfTypeDef *pBus);
HAL_StatusTypeDef HAL_I3C_Ctrl_SetBusTiming(I3C_HandleTypeDef *hi3c,
                                            uint32_t kernelFreqHz,
                                            uint32_t sclI3cFreqHz,
                                            uint32_t sclI2cFreqHz);

/* FIFO management */
HAL_StatusTypeDef HAL_I3C_FlushAllFifo(I3C_HandleTypeDef *hi3c);
HAL_StatusTypeDef HAL_I3C_FlushTxFifo(I3C_HandleTypeDef *hi3c);
HAL_StatusTypeDef HAL_I3C_FlushRxFifo(I3C_HandleTypeDef *hi3c);
HAL_StatusTypeDef HAL_I3C_FlushControlFifo(I3C_HandleTypeDef *hi3c);
HAL_StatusTypeDef HAL_I3C_ClearConfigFifo(I3C_HandleTypeDef *hi3c);

/* Controller transfer (polling) */
HAL_StatusTypeDef HAL_I3C_Ctrl_TransmitCCC(I3C_HandleTypeDef *hi3c,
                                           const I3C_CCCTypeDef *pCCC,
                                           uint32_t timeout);
HAL_StatusTypeDef HAL_I3C_Ctrl_ReceiveCCC(I3C_HandleTypeDef *hi3c,
                                          const I3C_CCCTypeDef *pCCC,
                                          uint32_t timeout);
/* Controller transfer (polling)
 *
 * `option` selects the message type and header (see the option encoding above):
 *   - `I3C_PRIVATE_WITH_ARB_STOP`: private I3C write/read (default, the 0x7E
 *     header is sent after START);
 *   - `I2C_PRIVATE_WITHOUT_ARB_STOP`: legacy I2C write/read (no 0x7E header,
 *     ends with STOP).
 * The single-message path only accepts MEND=1 options; use
 * `Ctrl_TransmitThenReceive()` for a write-then-read (repeated START).
 * For legacy I2C, `TargetAddr` is a 7-bit address (0..0x7F), `Direction` must be
 * WRITE (Transmit) or READ (Receive), and `size` must be > 0 .
 */
HAL_StatusTypeDef HAL_I3C_Ctrl_Transmit(I3C_HandleTypeDef *hi3c,
                                        const I3C_PrivateTypeDef *pDesc,
                                        uint32_t option,
                                        uint32_t timeout);
HAL_StatusTypeDef HAL_I3C_Ctrl_Receive(I3C_HandleTypeDef *hi3c,
                                       const I3C_PrivateTypeDef *pDesc,
                                       uint32_t option,
                                       uint32_t timeout);
/* Write-then-read (repeated START): the usual register-read form, equivalent to
 * a private transfer with Direction=BOTH */
HAL_StatusTypeDef HAL_I3C_Ctrl_TransmitThenReceive(I3C_HandleTypeDef *hi3c,
                                                   uint8_t targetAddr,
                                                   const uint8_t *pTx, uint16_t txSize,
                                                   uint8_t *pRx, uint16_t rxSize,
                                                   uint32_t timeout);

/* Controller transfer (interrupt) */
HAL_StatusTypeDef HAL_I3C_Ctrl_TransmitCCC_IT(I3C_HandleTypeDef *hi3c,
                                              const I3C_CCCTypeDef *pCCC);
HAL_StatusTypeDef HAL_I3C_Ctrl_ReceiveCCC_IT(I3C_HandleTypeDef *hi3c,
                                             const I3C_CCCTypeDef *pCCC);
HAL_StatusTypeDef HAL_I3C_Ctrl_Transmit_IT(I3C_HandleTypeDef *hi3c,
                                           const I3C_PrivateTypeDef *pDesc,
                                           uint32_t option);
HAL_StatusTypeDef HAL_I3C_Ctrl_Receive_IT(I3C_HandleTypeDef *hi3c,
                                          const I3C_PrivateTypeDef *pDesc,
                                          uint32_t option);
HAL_StatusTypeDef HAL_I3C_Ctrl_TransmitThenReceive_IT(I3C_HandleTypeDef *hi3c,
                                                      uint8_t targetAddr,
                                                      const uint8_t *pTx, uint16_t txSize,
                                                      uint8_t *pRx, uint16_t rxSize);

/* Dynamic address assignment */
HAL_StatusTypeDef HAL_I3C_Ctrl_DynAddrAssign(I3C_HandleTypeDef *hi3c,
                                             uint64_t *pPayload,
                                             uint8_t maxTargets,
                                             uint8_t firstAddr,
                                             uint32_t dynOption,
                                             uint8_t *pAssignedCount,
                                             uint32_t timeout);
HAL_StatusTypeDef HAL_I3C_Ctrl_DynAddrAssign_IT(I3C_HandleTypeDef *hi3c,
                                                uint64_t *pPayload,
                                                uint8_t maxTargets,
                                                uint8_t firstAddr,
                                                uint32_t dynOption);
uint8_t HAL_I3C_Ctrl_GetDAACount(const I3C_HandleTypeDef *hi3c);
HAL_StatusTypeDef HAL_I3C_Ctrl_SetDynAddr(I3C_HandleTypeDef *hi3c, uint8_t devAddress);

/* Ready probe / arbitration */
HAL_StatusTypeDef HAL_I3C_Ctrl_IsDeviceI3C_Ready(I3C_HandleTypeDef *hi3c, uint8_t devAddress,
                                                 uint32_t trials, uint32_t timeout);
HAL_StatusTypeDef HAL_I3C_Ctrl_IsDeviceI2C_Ready(I3C_HandleTypeDef *hi3c, uint8_t devAddress,
                                                 uint32_t trials, uint32_t timeout);
HAL_StatusTypeDef HAL_I3C_Ctrl_GenerateArbitration(I3C_HandleTypeDef *hi3c, uint32_t timeout);

/* Common */
HAL_StatusTypeDef HAL_I3C_Abort(I3C_HandleTypeDef *hi3c);
HAL_StatusTypeDef HAL_I3C_Abort_IT(I3C_HandleTypeDef *hi3c);
HAL_I3C_StateTypeDef HAL_I3C_GetState(const I3C_HandleTypeDef *hi3c);
HAL_I3C_ModeTypeDef  HAL_I3C_GetMode(const I3C_HandleTypeDef *hi3c);
uint32_t HAL_I3C_GetError(const I3C_HandleTypeDef *hi3c);
HAL_StatusTypeDef HAL_I3C_Ctrl_IsCCCAllowed(uint8_t ccc, uint32_t direction);
/**
  * @}
  */

/* Private macros ------------------------------------------------------------*/
#define IS_I3C_ALL_INSTANCE(__INSTANCE__) ((__INSTANCE__) == I3C)

#define IS_I3C_MODE(__MODE__) (((__MODE__) == HAL_I3C_MODE_NONE) || \
                               ((__MODE__) == HAL_I3C_MODE_CONTROLLER))

#define IS_I3C_DIRECTION(__DIRECTION__) (((__DIRECTION__) == HAL_I3C_DIRECTION_WRITE) || \
                                         ((__DIRECTION__) == HAL_I3C_DIRECTION_READ)  || \
                                         ((__DIRECTION__) == HAL_I3C_DIRECTION_BOTH))

#define IS_I3C_ENTDAA_OPTION(__OPTION__) (((__OPTION__) == I3C_RSTDAA_THEN_ENTDAA) || \
                                          ((__OPTION__) == I3C_ONLY_ENTDAA))

#define IS_I3C_SDA_HOLD_TIME(__VALUE__) (((__VALUE__) == HAL_I3C_SDA_HOLD_TIME_0_5) || \
                                         ((__VALUE__) == HAL_I3C_SDA_HOLD_TIME_1_5))

#define IS_I3C_OWN_ACTIVITY_STATE(__VALUE__) (((__VALUE__) == HAL_I3C_OWN_ACTIVITY_STATE_0) || \
                                              ((__VALUE__) == HAL_I3C_OWN_ACTIVITY_STATE_1) || \
                                              ((__VALUE__) == HAL_I3C_OWN_ACTIVITY_STATE_2) || \
                                              ((__VALUE__) == HAL_I3C_OWN_ACTIVITY_STATE_3))

#define IS_I3C_DEVICE_INDEX(__INDEX__) (((__INDEX__) >= 1U) && ((__INDEX__) <= 4U))
#define IS_I3C_DYNAMIC_ADDRESS(__ADDR__) ((__ADDR__) <= 0x7FU)

#define IS_I3C_FIFO_THRESHOLD(__VALUE__) (((__VALUE__) == HAL_I3C_RXFIFO_THRESHOLD_1_4) || \
                                          ((__VALUE__) == HAL_I3C_RXFIFO_THRESHOLD_4_4) || \
                                          ((__VALUE__) == HAL_I3C_TXFIFO_THRESHOLD_1_4) || \
                                          ((__VALUE__) == HAL_I3C_TXFIFO_THRESHOLD_4_4))

#define IS_I3C_CONTROLFIFO(__VALUE__) (((__VALUE__) == HAL_I3C_CONTROLFIFO_DISABLE) || \
                                       ((__VALUE__) == HAL_I3C_CONTROLFIFO_ENABLE))

#define IS_I3C_RESET_PATTERN(__VALUE__) (((__VALUE__) == HAL_I3C_RESET_PATTERN_DISABLE) || \
                                         ((__VALUE__) == HAL_I3C_RESET_PATTERN_ENABLE))

#define IS_I3C_IT(__IT__) ((((__IT__) & ~(HAL_I3C_IT_XFER | HAL_I3C_ALL_NOTIFY_ITS)) == 0U) && \
                           ((__IT__) != 0U))

#define IS_I3C_FREQUENCY(__FREQ__) ((__FREQ__) > 0U)

#ifdef __cplusplus
}
#endif

#endif /* __CH32V407_HAL_I3C_H */
