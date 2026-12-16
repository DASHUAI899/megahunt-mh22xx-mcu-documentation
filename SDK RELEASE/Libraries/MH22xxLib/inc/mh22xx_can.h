/**
 * @file    mh22xx_can.h
 * @brief   CAN peripheral driver interface for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#ifndef MH22XX_CAN_H
#define MH22XX_CAN_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* Valid CAN peripheral instances */
#define CAN_INSTANCE_VALID(x) ((x) == CAN1)

/* CAN interrupt masks (in CAN->ier, combinable with bitwise OR) */
#define CAN_IT_TME            MH_BIT(0U)
#define CAN_IT_FMP0           MH_BIT(1U)
#define CAN_IT_FF0            MH_BIT(2U)
#define CAN_IT_FOV0           MH_BIT(3U)
#define CAN_IT_FMP1           MH_BIT(4U)
#define CAN_IT_FF1            MH_BIT(5U)
#define CAN_IT_FOV1           MH_BIT(6U)
#define CAN_IT_EWG            MH_BIT(8U)
#define CAN_IT_EPV            MH_BIT(9U)
#define CAN_IT_BOF            MH_BIT(10U)
#define CAN_IT_LEC            MH_BIT(11U)
#define CAN_IT_ERR            MH_BIT(15U)
#define CAN_IT_WKU            MH_BIT(16U)
#define CAN_IT_SLK            MH_BIT(17U)
typedef uint32_t can_it_mask_t;

#define CAN_IT_ALL_MASK (CAN_IT_TME | CAN_IT_FMP0 | CAN_IT_FF0 | CAN_IT_FOV0 | \
                         CAN_IT_FMP1 | CAN_IT_FF1 | CAN_IT_FOV1 | CAN_IT_EWG | \
                         CAN_IT_EPV | CAN_IT_BOF | CAN_IT_LEC | CAN_IT_ERR | \
                         CAN_IT_WKU | CAN_IT_SLK)
#define CAN_IT_VALID(x) (((x) != 0UL) && (((x) & ~CAN_IT_ALL_MASK) == 0UL))

#define CAN_TX_NO_MAILBOX     (0x04U)

#define CAN_MODE_VALID(x)       ((uint32_t)(x) <= (uint32_t)CAN_MODE_SILENT_LOOPBACK)
#define CAN_SJW_VALID(x)        ((uint32_t)(x) <= (uint32_t)CAN_SJW_4TQ)
#define CAN_BS1_VALID(x)        ((uint32_t)(x) <= (uint32_t)CAN_BS1_16TQ)
#define CAN_BS2_VALID(x)        ((uint32_t)(x) <= (uint32_t)CAN_BS2_8TQ)
#define CAN_PRESCALER_VALID(x)  (((x) >= 1U) && ((x) <= 1024U))
#define CAN_FIFO_VALID(x)       (((x) == CAN_FIFO_0) || ((x) == CAN_FIFO_1))
#define CAN_MAILBOX_VALID(x)    ((x) <= 2U)
#define CAN_FILTER_NUM_VALID(x) ((x) < 28U)
#define CAN_DLC_VALID(x)        ((x) <= 8U)

/**
 * @brief CAN operating mode.
 */
typedef enum {
    CAN_MODE_NORMAL          = 0U,
    CAN_MODE_LOOPBACK        = 1U,
    CAN_MODE_SILENT          = 2U,
    CAN_MODE_SILENT_LOOPBACK = 3U
} can_mode_t;

/**
 * @brief CAN resynchronization jump width (SJW).
 */
typedef enum {
    CAN_SJW_1TQ = 0U,
    CAN_SJW_2TQ = 1U,
    CAN_SJW_3TQ = 2U,
    CAN_SJW_4TQ = 3U
} can_sjw_t;

/**
 * @brief CAN time segment 1 (BS1: 1..16 TQ).
 */
typedef enum {
    CAN_BS1_1TQ  = 0U,
    CAN_BS1_2TQ  = 1U,
    CAN_BS1_3TQ  = 2U,
    CAN_BS1_4TQ  = 3U,
    CAN_BS1_5TQ  = 4U,
    CAN_BS1_6TQ  = 5U,
    CAN_BS1_7TQ  = 6U,
    CAN_BS1_8TQ  = 7U,
    CAN_BS1_9TQ  = 8U,
    CAN_BS1_10TQ = 9U,
    CAN_BS1_11TQ = 10U,
    CAN_BS1_12TQ = 11U,
    CAN_BS1_13TQ = 12U,
    CAN_BS1_14TQ = 13U,
    CAN_BS1_15TQ = 14U,
    CAN_BS1_16TQ = 15U
} can_bs1_t;

/**
 * @brief CAN time segment 2 (BS2: 1..8 TQ).
 */
typedef enum {
    CAN_BS2_1TQ = 0U,
    CAN_BS2_2TQ = 1U,
    CAN_BS2_3TQ = 2U,
    CAN_BS2_4TQ = 3U,
    CAN_BS2_5TQ = 4U,
    CAN_BS2_6TQ = 5U,
    CAN_BS2_7TQ = 6U,
    CAN_BS2_8TQ = 7U
} can_bs2_t;

/**
 * @brief CAN identifier type (standard 11-bit or extended 29-bit).
 */
typedef enum {
    CAN_ID_STD = 0U,
    CAN_ID_EXT = 1U
} can_id_type_t;

/**
 * @brief CAN remote transmission request type.
 */
typedef enum {
    CAN_RTR_DATA   = 0U,
    CAN_RTR_REMOTE = 1U
} can_rtr_t;

/**
 * @brief CAN receive FIFO selection.
 */
typedef enum {
    CAN_FIFO_0 = 0U,
    CAN_FIFO_1 = 1U
} can_fifo_t;

/**
 * @brief CAN filter operating mode.
 */
typedef enum {
    CAN_FILTER_MODE_MASK = 0U,
    CAN_FILTER_MODE_LIST = 1U
} can_filter_mode_t;

/**
 * @brief CAN filter scale configuration.
 */
typedef enum {
    CAN_FILTER_SCALE_16BIT = 0U,
    CAN_FILTER_SCALE_32BIT = 1U
} can_filter_scale_t;

/**
 * @brief CAN transmit mailbox status.
 */
typedef enum {
    CAN_TX_FAILED  = 0U,
    CAN_TX_OK      = 1U,
    CAN_TX_PENDING = 2U
} can_tx_status_t;

/**
 * @brief CAN initialization configuration structure.
 */
typedef struct {
    uint16_t   prescaler; /*!< Bit timing prescaler (1..1024) */
    can_mode_t mode;      /*!< Operating mode */
    can_sjw_t  sjw;       /*!< Resynchronization jump width */
    can_bs1_t  bs1;       /*!< Time segment 1 (CAN_BS1_1TQ..CAN_BS1_16TQ) */
    can_bs2_t  bs2;       /*!< Time segment 2 (CAN_BS2_1TQ..CAN_BS2_8TQ) */
    bool       ttcm;      /*!< Time triggered communication mode */
    bool       abom;      /*!< Automatic bus-off management */
    bool       awum;      /*!< Automatic wakeup mode */
    bool       nart;      /*!< No automatic retransmission */
    bool       rflm;      /*!< Receive FIFO locked mode */
    bool       txfp;      /*!< Transmit FIFO priority */
} can_cfg_t;

/**
 * @brief CAN filter bank configuration structure.
 */
typedef struct {
    uint16_t           id_high;      /*!< Filter identification high 16 bits */
    uint16_t           id_low;       /*!< Filter identification low 16 bits */
    uint16_t           mask_id_high; /*!< Filter mask/ID2 high 16 bits */
    uint16_t           mask_id_low;  /*!< Filter mask/ID2 low 16 bits */
    can_fifo_t         fifo;         /*!< Target receive FIFO (CAN_FIFO_0 or CAN_FIFO_1) */
    uint8_t            number;       /*!< Filter bank index (0..27) */
    can_filter_mode_t  mode;         /*!< Mask or identifier list mode */
    can_filter_scale_t scale;        /*!< Dual 16-bit or single 32-bit scale */
    bool               enable;       /*!< Activate filter bank */
} can_filter_cfg_t;

/**
 * @brief CAN transmit frame structure.
 */
typedef struct {
    uint32_t      std_id;  /*!< Standard 11-bit identifier (0..0x7FF) */
    uint32_t      ext_id;  /*!< Extended 29-bit identifier (0..0x1FFFFFFF) */
    can_id_type_t ide;     /*!< Identifier type (CAN_ID_STD or CAN_ID_EXT) */
    can_rtr_t     rtr;     /*!< Data or remote frame */
    uint8_t       dlc;     /*!< Payload length in bytes (0..8) */
    uint8_t       data[8]; /*!< Payload bytes */
} can_tx_msg_t;

/**
 * @brief CAN receive frame structure.
 */
typedef struct {
    uint32_t      std_id;  /*!< Standard 11-bit identifier */
    uint32_t      ext_id;  /*!< Extended 29-bit identifier */
    can_id_type_t ide;     /*!< Identifier type */
    can_rtr_t     rtr;     /*!< Data or remote frame */
    uint8_t       dlc;     /*!< Payload length in bytes (0..8) */
    uint8_t       data[8]; /*!< Payload bytes */
    uint8_t       fmi;     /*!< Filter match index */
} can_rx_msg_t;

/**
 * @brief  Reset the specified CAN peripheral to its default state.
 * @param  can  Pointer to CAN instance (CAN1).
 */
void can_deinit(can_reg_t *can);

/**
 * @brief  Fill a can_cfg_t structure with default configuration values.
 * @param  cfg  Pointer to the CAN configuration structure.
 */
void can_cfg_default(can_cfg_t *cfg);

/**
 * @brief  Initialize the CAN peripheral bit timing and operating mode.
 * @param  can  Pointer to CAN instance (CAN1).
 * @param  cfg  Pointer to an initialized can_cfg_t structure.
 * @return MH_OK on success, MH_ERR_PARAM on invalid arguments, or MH_ERR_TIMEOUT on init timeout.
 */
mh_status_t can_init(can_reg_t *can, const can_cfg_t *cfg);

/**
 * @brief  Configure and optionally activate a CAN acceptance filter bank (0..27).
 * @param  cfg  Pointer to an initialized can_filter_cfg_t structure.
 */
void can_filter_init(const can_filter_cfg_t *cfg);

/**
 * @brief  Queue a CAN frame into the first available transmit mailbox (0..2).
 * @param  can  Pointer to CAN instance (CAN1).
 * @param  msg  Pointer to the transmit frame descriptor.
 * @return Mailbox index (0..2), or CAN_TX_NO_MAILBOX if all mailboxes are busy.
 */
uint8_t can_transmit(can_reg_t *can, const can_tx_msg_t *msg);

/**
 * @brief  Query the transmission status of a transmit mailbox.
 * @param  can      Pointer to CAN instance (CAN1).
 * @param  mailbox  Transmit mailbox index (0..2).
 * @return CAN_TX_OK, CAN_TX_PENDING, or CAN_TX_FAILED.
 */
can_tx_status_t can_transmit_status(const can_reg_t *can, uint8_t mailbox);

/**
 * @brief  Abort a pending transmission request in the specified mailbox.
 * @param  can      Pointer to CAN instance (CAN1).
 * @param  mailbox  Transmit mailbox index (0..2).
 */
void can_transmit_cancel(can_reg_t *can, uint8_t mailbox);

/**
 * @brief  Read one received frame from the specified FIFO and release the FIFO slot.
 * @param  can   Pointer to CAN instance (CAN1).
 * @param  fifo  Source receive FIFO (CAN_FIFO_0 or CAN_FIFO_1).
 * @param  msg   Pointer to the destination receive frame descriptor.
 */
void can_receive(can_reg_t *can, can_fifo_t fifo, can_rx_msg_t *msg);

/**
 * @brief  Release the output mailbox of the specified receive FIFO.
 * @param  can   Pointer to CAN instance (CAN1).
 * @param  fifo  Target receive FIFO (CAN_FIFO_0 or CAN_FIFO_1).
 */
void can_fifo_release(can_reg_t *can, can_fifo_t fifo);

/**
 * @brief  Return the number of pending messages in the specified receive FIFO (0..3).
 * @param  can   Pointer to CAN instance (CAN1).
 * @param  fifo  Target receive FIFO (CAN_FIFO_0 or CAN_FIFO_1).
 * @return Number of pending frames (0..3).
 */
uint8_t can_rx_pending_get(const can_reg_t *can, can_fifo_t fifo);

/**
 * @brief  Enable one or more CAN interrupt sources.
 * @param  can      Pointer to CAN instance (CAN1).
 * @param  it_mask  Bitwise OR of CAN_IT_* masks.
 */
void can_it_enable(can_reg_t *can, can_it_mask_t it_mask);

/**
 * @brief  Disable one or more CAN interrupt sources.
 * @param  can      Pointer to CAN instance (CAN1).
 * @param  it_mask  Bitwise OR of CAN_IT_* masks.
 */
void can_it_disable(can_reg_t *can, can_it_mask_t it_mask);

/** @brief Requested controller state, separate from the bit-timing test mode. */
typedef enum {
    CAN_STATE_NORMAL = 0U,
    CAN_STATE_INIT,
    CAN_STATE_SLEEP
} can_state_t;

/* Logical status masks. The driver maps them to TSR, RFxR, ESR, and MSR. */
#define CAN_FLAG_TX_COMPLETE MH_BIT(0U)
#define CAN_FLAG_FMP0        MH_BIT(1U)
#define CAN_FLAG_FF0         MH_BIT(2U)
#define CAN_FLAG_FOV0        MH_BIT(3U)
#define CAN_FLAG_FMP1        MH_BIT(4U)
#define CAN_FLAG_FF1         MH_BIT(5U)
#define CAN_FLAG_FOV1        MH_BIT(6U)
#define CAN_FLAG_EWG         MH_BIT(8U)
#define CAN_FLAG_EPV         MH_BIT(9U)
#define CAN_FLAG_BOF         MH_BIT(10U)
#define CAN_FLAG_LEC         MH_BIT(11U)
#define CAN_FLAG_ERR         MH_BIT(15U)
#define CAN_FLAG_WKU         MH_BIT(16U)
#define CAN_FLAG_SLK         MH_BIT(17U)
#define CAN_FLAG_RQCP0       MH_BIT(18U)
#define CAN_FLAG_RQCP1       MH_BIT(19U)
#define CAN_FLAG_RQCP2       MH_BIT(20U)
#define CAN_FLAG_SLAK        MH_BIT(21U)
typedef uint32_t can_flag_mask_t;

/** @brief Request normal, initialization, or sleep state and wait for its acknowledgement. */
mh_status_t can_operating_mode_set(can_reg_t *can, can_state_t state);
/** @brief Request and wait for sleep mode. */
mh_status_t can_sleep(can_reg_t *can);
/** @brief Leave sleep mode and wait for normal operation. */
mh_status_t can_wakeup(can_reg_t *can);
/** @brief Enable the CAN controller's debug freeze. */
void can_debug_freeze_enable(can_reg_t *can);
/** @brief Disable the CAN controller's debug freeze. */
void can_debug_freeze_disable(can_reg_t *can);
/** @brief Enable time-triggered communication mode. */
void can_ttcm_enable(can_reg_t *can);
/** @brief Disable time-triggered communication mode. */
void can_ttcm_disable(can_reg_t *can);
/** @brief Transmit an 8-byte TTCM data frame with the timestamp in bytes 6 and 7.
 *  @return Mailbox index or CAN_TX_NO_MAILBOX if the request cannot be queued.
 */
uint8_t can_transmit_timestamped(can_reg_t *can, const can_tx_msg_t *msg);
/** @brief Read the unshifted three-bit last error code. */
uint8_t can_last_error_code_get(const can_reg_t *can);
/** @brief Read the receive error counter. */
uint8_t can_rx_error_counter_get(const can_reg_t *can);
/** @brief Read the low eight bits of the transmit error counter. */
uint8_t can_tx_error_counter_get(const can_reg_t *can);
/** @brief Test whether any selected CAN status flag is active. */
bool can_flag_get(const can_reg_t *can, can_flag_mask_t flags);
/** @brief Clear selected software-clearable CAN flags. */
void can_flag_clear(can_reg_t *can, can_flag_mask_t flags);
/** @brief Test whether any selected CAN interrupt is enabled and pending. */
bool can_it_flag_get(const can_reg_t *can, can_it_mask_t it_mask);
/** @brief Clear pending CAN interrupts that have software-clearable flags. */
void can_it_flag_clear(can_reg_t *can, can_it_mask_t it_mask);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_CAN_H */
