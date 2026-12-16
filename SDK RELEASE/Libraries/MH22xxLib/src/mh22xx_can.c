/**
 * @file    mh22xx_can.c
 * @brief   CAN peripheral driver implementation for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#include "mh22xx_can.h"
#include "mh22xx_rcc.h"

#define CAN_MCR_INRQ_MASK      MH_BIT(0U)
#define CAN_MCR_SLEEP_MASK     MH_BIT(1U)
#define CAN_MCR_TXFP_MASK      MH_BIT(2U)
#define CAN_MCR_RFLM_MASK      MH_BIT(3U)
#define CAN_MCR_NART_MASK      MH_BIT(4U)
#define CAN_MCR_AWUM_MASK      MH_BIT(5U)
#define CAN_MCR_ABOM_MASK      MH_BIT(6U)
#define CAN_MCR_TTCM_MASK      MH_BIT(7U)
#define CAN_MCR_DBF_MASK       MH_BIT(16U)
#define CAN_MSR_INAK_MASK      MH_BIT(0U)
#define CAN_MSR_SLAK_MASK      MH_BIT(1U)
#define CAN_MSR_ERRI_MASK      MH_BIT(2U)
#define CAN_MSR_WKUI_MASK      MH_BIT(3U)
#define CAN_MSR_SLAKI_MASK     MH_BIT(4U)

#define CAN_ESR_EWG_MASK       MH_BIT(0U)
#define CAN_ESR_EPV_MASK       MH_BIT(1U)
#define CAN_ESR_BOF_MASK       MH_BIT(2U)
#define CAN_ESR_LEC_POS        (4U)
#define CAN_ESR_LEC_MASK       (0x07UL << CAN_ESR_LEC_POS)
#define CAN_ESR_TEC_POS        (16U)
#define CAN_ESR_REC_POS        (24U)
#define CAN_IT_ERROR_DETAIL_MASK (CAN_IT_EWG | CAN_IT_EPV | CAN_IT_BOF | CAN_IT_LEC)

#define CAN_BTR_BRP_POS        (0U)
#define CAN_BTR_BRP_MASK       (0x03FFUL << CAN_BTR_BRP_POS)
#define CAN_BTR_TS1_POS        (16U)
#define CAN_BTR_TS1_MASK       (0x0FUL << CAN_BTR_TS1_POS)
#define CAN_BTR_TS2_POS        (20U)
#define CAN_BTR_TS2_MASK       (0x07UL << CAN_BTR_TS2_POS)
#define CAN_BTR_SJW_POS        (24U)
#define CAN_BTR_SJW_MASK       (0x03UL << CAN_BTR_SJW_POS)
#define CAN_BTR_MODE_POS       (30U)
#define CAN_BTR_MODE_MASK      (0x03UL << CAN_BTR_MODE_POS)

#define CAN_FMR_FINIT_MASK     MH_BIT(0U)
#define CAN_FILTER_COUNT       (28U)

#define CAN_TSR_RQCP0_MASK     MH_BIT(0U)
#define CAN_TSR_TXOK0_MASK     MH_BIT(1U)
#define CAN_TSR_ABRQ0_MASK     MH_BIT(7U)
#define CAN_TSR_RQCP1_MASK     MH_BIT(8U)
#define CAN_TSR_TXOK1_MASK     MH_BIT(9U)
#define CAN_TSR_ABRQ1_MASK     MH_BIT(15U)
#define CAN_TSR_RQCP2_MASK     MH_BIT(16U)
#define CAN_TSR_TXOK2_MASK     MH_BIT(17U)
#define CAN_TSR_ABRQ2_MASK     MH_BIT(23U)
#define CAN_TSR_TME0_MASK      MH_BIT(26U)
#define CAN_TSR_TME1_MASK      MH_BIT(27U)
#define CAN_TSR_TME2_MASK      MH_BIT(28U)

#define CAN_TSR_RQCP_ALL_MASK (CAN_TSR_RQCP0_MASK | CAN_TSR_RQCP1_MASK | CAN_TSR_RQCP2_MASK)
#define CAN_RFXR_FMP_MASK      (0x03UL)
#define CAN_RFXR_FULL_MASK     MH_BIT(3U)
#define CAN_RFXR_FOVR_MASK     MH_BIT(4U)
#define CAN_RFXR_RFOM_MASK     MH_BIT(5U)

#define CAN_TIR_TXRQ_MASK      MH_BIT(0U)
#define CAN_TIR_RTR_POS        (1U)
#define CAN_TIR_RTR_MASK       MH_BIT(1U)
#define CAN_TIR_IDE_MASK       MH_BIT(2U)
#define CAN_TIR_EXID_POS       (3U)
#define CAN_TIR_EXID_MASK      (0x1FFFFFFFUL << CAN_TIR_EXID_POS)
#define CAN_TIR_STID_POS       (21U)
#define CAN_TIR_STID_MASK      (0x7FFUL << CAN_TIR_STID_POS)

#define CAN_TDTR_DLC_MASK      (0x0FUL)
#define CAN_TDTR_TGT_MASK      MH_BIT(8U)
#define CAN_RDTR_FMI_POS       (8U)
#define CAN_RDTR_FMI_MASK      (0xFFUL << CAN_RDTR_FMI_POS)

#define CAN_BYTE_MASK          (0xFFUL)
#define CAN_INIT_TIMEOUT       (0x0000FFFFUL)

void can_deinit(can_reg_t *can)
{
    MH_ASSERT(CAN_INSTANCE_VALID(can));

    if (can == CAN1) {
        rcc_apb1_reset_enable(RCC_APB1_CAN1);
        rcc_apb1_reset_disable(RCC_APB1_CAN1);
    }
}

void can_cfg_default(can_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->prescaler = 1U;
    cfg->mode      = CAN_MODE_NORMAL;
    cfg->sjw       = CAN_SJW_1TQ;
    cfg->bs1       = CAN_BS1_4TQ;
    cfg->bs2       = CAN_BS2_3TQ;
    cfg->ttcm      = false;
    cfg->abom      = false;
    cfg->awum      = false;
    cfg->nart      = false;
    cfg->rflm      = false;
    cfg->txfp      = false;
}

mh_status_t can_init(can_reg_t *can, const can_cfg_t *cfg)
{
    uint32_t timeout = CAN_INIT_TIMEOUT;

    MH_ASSERT(CAN_INSTANCE_VALID(can));
    MH_ASSERT(cfg != NULL);
    if ((can == NULL) || (cfg == NULL) || (cfg->prescaler == 0U)) {
        return MH_ERR_PARAM;
    }
    MH_ASSERT(CAN_PRESCALER_VALID(cfg->prescaler));
    MH_ASSERT(CAN_MODE_VALID(cfg->mode));
    MH_ASSERT(CAN_SJW_VALID(cfg->sjw));
    MH_ASSERT(CAN_BS1_VALID(cfg->bs1));
    MH_ASSERT(CAN_BS2_VALID(cfg->bs2));

    /* Exit sleep mode and request initialization mode */
    can->mcr &= ~CAN_MCR_SLEEP_MASK;
    can->mcr |= CAN_MCR_INRQ_MASK;

    while ((can->msr & CAN_MSR_INAK_MASK) == 0UL) {
        if (timeout == 0UL) {
            return MH_ERR_TIMEOUT;
        }
        timeout--;
    }

    MH_REG_MOD(can->mcr,
               CAN_MCR_TTCM_MASK | CAN_MCR_ABOM_MASK | CAN_MCR_AWUM_MASK |
                   CAN_MCR_NART_MASK | CAN_MCR_RFLM_MASK | CAN_MCR_TXFP_MASK,
               (cfg->ttcm ? CAN_MCR_TTCM_MASK : 0UL) |
                   (cfg->abom ? CAN_MCR_ABOM_MASK : 0UL) |
                   (cfg->awum ? CAN_MCR_AWUM_MASK : 0UL) |
                   (cfg->nart ? CAN_MCR_NART_MASK : 0UL) |
                   (cfg->rflm ? CAN_MCR_RFLM_MASK : 0UL) |
                   (cfg->txfp ? CAN_MCR_TXFP_MASK : 0UL));

    can->btr = MH_FIELD_PREP(CAN_BTR_MODE_MASK, CAN_BTR_MODE_POS, cfg->mode) |
               MH_FIELD_PREP(CAN_BTR_SJW_MASK, CAN_BTR_SJW_POS, cfg->sjw) |
               MH_FIELD_PREP(CAN_BTR_TS2_MASK, CAN_BTR_TS2_POS, cfg->bs2) |
               MH_FIELD_PREP(CAN_BTR_TS1_MASK, CAN_BTR_TS1_POS, cfg->bs1) |
               MH_FIELD_PREP(CAN_BTR_BRP_MASK, CAN_BTR_BRP_POS, (uint32_t)(cfg->prescaler - 1U));

    /* Leave initialization mode */
    can->mcr &= ~CAN_MCR_INRQ_MASK;

    timeout = CAN_INIT_TIMEOUT;
    while ((can->msr & CAN_MSR_INAK_MASK) != 0UL) {
        if (timeout == 0UL) {
            return MH_ERR_TIMEOUT;
        }
        timeout--;
    }

    return MH_OK;
}

void can_filter_init(const can_filter_cfg_t *cfg)
{
    uint32_t bit_pos;

    MH_ASSERT((cfg != NULL) && (cfg->number < CAN_FILTER_COUNT));
    if ((cfg == NULL) || (cfg->number >= CAN_FILTER_COUNT)) {
        return;
    }

    bit_pos = MH_BIT((uint32_t)cfg->number);

    /* Enter filter init mode */
    CAN1->fmr |= CAN_FMR_FINIT_MASK;
    CAN1->fa1r &= ~bit_pos;

    if (cfg->scale == CAN_FILTER_SCALE_16BIT) {
        CAN1->fs1r &= ~bit_pos;
        CAN1->filter[cfg->number].fr1 = ((uint32_t)cfg->mask_id_low << 16U) | (uint32_t)cfg->id_low;
        CAN1->filter[cfg->number].fr2 = ((uint32_t)cfg->mask_id_high << 16U) | (uint32_t)cfg->id_high;
    } else {
        CAN1->fs1r |= bit_pos;
        CAN1->filter[cfg->number].fr1 = ((uint32_t)cfg->id_high << 16U) | (uint32_t)cfg->id_low;
        CAN1->filter[cfg->number].fr2 = ((uint32_t)cfg->mask_id_high << 16U) | (uint32_t)cfg->mask_id_low;
    }

    if (cfg->mode == CAN_FILTER_MODE_LIST) {
        CAN1->fm1r |= bit_pos;
    } else {
        CAN1->fm1r &= ~bit_pos;
    }

    if (cfg->fifo == CAN_FIFO_1) {
        CAN1->ffa1r |= bit_pos;
    } else {
        CAN1->ffa1r &= ~bit_pos;
    }

    if (cfg->enable) {
        CAN1->fa1r |= bit_pos;
    }

    /* Exit filter init mode */
    CAN1->fmr &= ~CAN_FMR_FINIT_MASK;
}

static uint8_t can_transmit_frame(can_reg_t *can, const can_tx_msg_t *msg, uint32_t tx_flags)
{
    uint8_t  mbox;
    uint32_t tir;

    MH_ASSERT(CAN_INSTANCE_VALID(can));
    MH_ASSERT(msg != NULL);
    if ((can == NULL) || (msg == NULL)) {
        return CAN_TX_NO_MAILBOX;
    }
    MH_ASSERT(CAN_DLC_VALID(msg->dlc));

    if ((can->tsr & CAN_TSR_TME0_MASK) != 0UL) {
        mbox = 0U;
    } else if ((can->tsr & CAN_TSR_TME1_MASK) != 0UL) {
        mbox = 1U;
    } else if ((can->tsr & CAN_TSR_TME2_MASK) != 0UL) {
        mbox = 2U;
    } else {
        return CAN_TX_NO_MAILBOX;
    }

    if (msg->ide == CAN_ID_STD) {
        tir = MH_FIELD_PREP(CAN_TIR_STID_MASK, CAN_TIR_STID_POS, msg->std_id) |
              MH_FIELD_PREP(CAN_TIR_RTR_MASK, CAN_TIR_RTR_POS, msg->rtr);
    } else {
        tir = MH_FIELD_PREP(CAN_TIR_EXID_MASK, CAN_TIR_EXID_POS, msg->ext_id) |
              CAN_TIR_IDE_MASK |
              MH_FIELD_PREP(CAN_TIR_RTR_MASK, CAN_TIR_RTR_POS, msg->rtr);
    }

    can->tx_mailbox[mbox].tdtr = ((uint32_t)msg->dlc & CAN_TDTR_DLC_MASK) | tx_flags;
    can->tx_mailbox[mbox].tdlr = ((uint32_t)msg->data[3] << 24U) |
                                 ((uint32_t)msg->data[2] << 16U) |
                                 ((uint32_t)msg->data[1] << 8U) |
                                 (uint32_t)msg->data[0];
    can->tx_mailbox[mbox].tdhr = ((uint32_t)msg->data[7] << 24U) |
                                 ((uint32_t)msg->data[6] << 16U) |
                                 ((uint32_t)msg->data[5] << 8U) |
                                 (uint32_t)msg->data[4];
    can->tx_mailbox[mbox].tir  = tir | CAN_TIR_TXRQ_MASK;
    return mbox;
}

uint8_t can_transmit(can_reg_t *can, const can_tx_msg_t *msg)
{
    return can_transmit_frame(can, msg, 0UL);
}

uint8_t can_transmit_timestamped(can_reg_t *can, const can_tx_msg_t *msg)
{
    MH_ASSERT(CAN_INSTANCE_VALID(can));
    MH_ASSERT((msg != NULL) && (msg->dlc == 8U) && (msg->rtr == CAN_RTR_DATA));
    if (!CAN_INSTANCE_VALID(can) || (msg == NULL) || (msg->dlc != 8U) ||
        (msg->rtr != CAN_RTR_DATA) || ((can->mcr & CAN_MCR_TTCM_MASK) == 0UL)) {
        return CAN_TX_NO_MAILBOX;
    }
    return can_transmit_frame(can, msg, CAN_TDTR_TGT_MASK);
}

can_tx_status_t can_transmit_status(const can_reg_t *can, uint8_t mailbox)
{
    uint32_t rqcp_mask;
    uint32_t txok_mask;
    uint32_t tme_mask;

    MH_ASSERT(CAN_INSTANCE_VALID(can));
    MH_ASSERT(CAN_MAILBOX_VALID(mailbox));

    if (mailbox == 0U) {
        rqcp_mask = CAN_TSR_RQCP0_MASK;
        txok_mask = CAN_TSR_TXOK0_MASK;
        tme_mask  = CAN_TSR_TME0_MASK;
    } else if (mailbox == 1U) {
        rqcp_mask = CAN_TSR_RQCP1_MASK;
        txok_mask = CAN_TSR_TXOK1_MASK;
        tme_mask  = CAN_TSR_TME1_MASK;
    } else if (mailbox == 2U) {
        rqcp_mask = CAN_TSR_RQCP2_MASK;
        txok_mask = CAN_TSR_TXOK2_MASK;
        tme_mask  = CAN_TSR_TME2_MASK;
    } else {
        return CAN_TX_FAILED;
    }

    if ((can->tsr & rqcp_mask) == 0UL) {
        return CAN_TX_PENDING;
    }
    if ((can->tsr & (txok_mask | tme_mask)) == (txok_mask | tme_mask)) {
        return CAN_TX_OK;
    }
    return CAN_TX_FAILED;
}

void can_transmit_cancel(can_reg_t *can, uint8_t mailbox)
{
    MH_ASSERT(CAN_INSTANCE_VALID(can));
    MH_ASSERT(CAN_MAILBOX_VALID(mailbox));

    if (mailbox == 0U) {
        can->tsr = CAN_TSR_ABRQ0_MASK;
    } else if (mailbox == 1U) {
        can->tsr = CAN_TSR_ABRQ1_MASK;
    } else if (mailbox == 2U) {
        can->tsr = CAN_TSR_ABRQ2_MASK;
    }
}

void can_receive(can_reg_t *can, can_fifo_t fifo, can_rx_msg_t *msg)
{
    uint32_t rir;
    uint32_t rdtr;
    uint32_t rdlr;
    uint32_t rdhr;

    MH_ASSERT(CAN_INSTANCE_VALID(can));
    MH_ASSERT(CAN_FIFO_VALID(fifo));
    MH_ASSERT(msg != NULL);
    if ((can == NULL) || (msg == NULL)) {
        return;
    }

    rir  = can->fifo_mailbox[fifo].rir;
    rdtr = can->fifo_mailbox[fifo].rdtr;
    rdlr = can->fifo_mailbox[fifo].rdlr;
    rdhr = can->fifo_mailbox[fifo].rdhr;

    msg->ide = ((rir & CAN_TIR_IDE_MASK) != 0UL) ? CAN_ID_EXT : CAN_ID_STD;
    msg->rtr = ((rir & CAN_TIR_RTR_MASK) != 0UL) ? CAN_RTR_REMOTE : CAN_RTR_DATA;
    if (msg->ide == CAN_ID_STD) {
        msg->std_id = MH_FIELD_GET(CAN_TIR_STID_MASK, CAN_TIR_STID_POS, rir);
        msg->ext_id = 0UL;
    } else {
        msg->std_id = 0UL;
        msg->ext_id = MH_FIELD_GET(CAN_TIR_EXID_MASK, CAN_TIR_EXID_POS, rir);
    }

    msg->dlc     = (uint8_t)(rdtr & CAN_TDTR_DLC_MASK);
    msg->fmi     = (uint8_t)MH_FIELD_GET(CAN_RDTR_FMI_MASK, CAN_RDTR_FMI_POS, rdtr);
    msg->data[0] = (uint8_t)(rdlr & CAN_BYTE_MASK);
    msg->data[1] = (uint8_t)((rdlr >> 8U) & CAN_BYTE_MASK);
    msg->data[2] = (uint8_t)((rdlr >> 16U) & CAN_BYTE_MASK);
    msg->data[3] = (uint8_t)((rdlr >> 24U) & CAN_BYTE_MASK);
    msg->data[4] = (uint8_t)(rdhr & CAN_BYTE_MASK);
    msg->data[5] = (uint8_t)((rdhr >> 8U) & CAN_BYTE_MASK);
    msg->data[6] = (uint8_t)((rdhr >> 16U) & CAN_BYTE_MASK);
    msg->data[7] = (uint8_t)((rdhr >> 24U) & CAN_BYTE_MASK);

    can_fifo_release(can, fifo);
}

void can_fifo_release(can_reg_t *can, can_fifo_t fifo)
{
    MH_ASSERT(CAN_INSTANCE_VALID(can));
    MH_ASSERT(CAN_FIFO_VALID(fifo));

    if (fifo == CAN_FIFO_0) {
        can->rf0r = CAN_RFXR_RFOM_MASK;
    } else {
        can->rf1r = CAN_RFXR_RFOM_MASK;
    }
}

uint8_t can_rx_pending_get(const can_reg_t *can, can_fifo_t fifo)
{
    MH_ASSERT(CAN_INSTANCE_VALID(can));
    MH_ASSERT(CAN_FIFO_VALID(fifo));

    if (fifo == CAN_FIFO_0) {
        return (uint8_t)(can->rf0r & CAN_RFXR_FMP_MASK);
    }
    return (uint8_t)(can->rf1r & CAN_RFXR_FMP_MASK);
}

void can_it_enable(can_reg_t *can, can_it_mask_t it_mask)
{
    MH_ASSERT(CAN_INSTANCE_VALID(can));
    MH_ASSERT(CAN_IT_VALID(it_mask));
    can->ier |= it_mask & CAN_IT_ALL_MASK;
}

void can_it_disable(can_reg_t *can, can_it_mask_t it_mask)
{
    MH_ASSERT(CAN_INSTANCE_VALID(can));
    MH_ASSERT(CAN_IT_VALID(it_mask));
    can->ier &= ~(it_mask & CAN_IT_ALL_MASK);
}

mh_status_t can_operating_mode_set(can_reg_t *can, can_state_t state)
{
    static const uint32_t request[] = {0UL, CAN_MCR_INRQ_MASK, CAN_MCR_SLEEP_MASK};
    static const uint32_t ack[] = {0UL, CAN_MSR_INAK_MASK, CAN_MSR_SLAK_MASK};
    uint32_t timeout = CAN_INIT_TIMEOUT;

    MH_ASSERT(CAN_INSTANCE_VALID(can));
    MH_ASSERT((uint32_t)state <= (uint32_t)CAN_STATE_SLEEP);
    if (!CAN_INSTANCE_VALID(can) || ((uint32_t)state > (uint32_t)CAN_STATE_SLEEP)) {
        return MH_ERR_PARAM;
    }

    MH_REG_MOD(can->mcr, CAN_MCR_INRQ_MASK | CAN_MCR_SLEEP_MASK, request[state]);
    while ((can->msr & (CAN_MSR_INAK_MASK | CAN_MSR_SLAK_MASK)) != ack[state]) {
        if (timeout == 0UL) {
            return MH_ERR_TIMEOUT;
        }
        timeout--;
    }
    return MH_OK;
}

mh_status_t can_sleep(can_reg_t *can)
{
    return can_operating_mode_set(can, CAN_STATE_SLEEP);
}

mh_status_t can_wakeup(can_reg_t *can)
{
    return can_operating_mode_set(can, CAN_STATE_NORMAL);
}

void can_debug_freeze_enable(can_reg_t *can)
{
    MH_ASSERT(CAN_INSTANCE_VALID(can));
    can->mcr |= CAN_MCR_DBF_MASK;
}

void can_debug_freeze_disable(can_reg_t *can)
{
    MH_ASSERT(CAN_INSTANCE_VALID(can));
    can->mcr &= ~CAN_MCR_DBF_MASK;
}

void can_ttcm_enable(can_reg_t *can)
{
    MH_ASSERT(CAN_INSTANCE_VALID(can));
    can->mcr |= CAN_MCR_TTCM_MASK;
}

void can_ttcm_disable(can_reg_t *can)
{
    MH_ASSERT(CAN_INSTANCE_VALID(can));
    can->mcr &= ~CAN_MCR_TTCM_MASK;
}

uint8_t can_last_error_code_get(const can_reg_t *can)
{
    MH_ASSERT(CAN_INSTANCE_VALID(can));
    return (uint8_t)MH_FIELD_GET(CAN_ESR_LEC_MASK, CAN_ESR_LEC_POS, can->esr);
}

uint8_t can_rx_error_counter_get(const can_reg_t *can)
{
    MH_ASSERT(CAN_INSTANCE_VALID(can));
    return (uint8_t)(can->esr >> CAN_ESR_REC_POS);
}

uint8_t can_tx_error_counter_get(const can_reg_t *can)
{
    MH_ASSERT(CAN_INSTANCE_VALID(can));
    return (uint8_t)(can->esr >> CAN_ESR_TEC_POS);
}

bool can_flag_get(const can_reg_t *can, can_flag_mask_t flags)
{
    uint32_t tsr;
    uint32_t msr;
    uint32_t esr;
    uint32_t rf0r;
    uint32_t rf1r;
    can_flag_mask_t pending = 0UL;

    MH_ASSERT(CAN_INSTANCE_VALID(can));
    tsr = can->tsr;
    msr = can->msr;
    esr = can->esr;
    rf0r = can->rf0r;
    rf1r = can->rf1r;

    pending |= (tsr & CAN_TSR_RQCP_ALL_MASK) ? CAN_FLAG_TX_COMPLETE : 0UL;
    pending |= (tsr & CAN_TSR_RQCP0_MASK) ? CAN_FLAG_RQCP0 : 0UL;
    pending |= (tsr & CAN_TSR_RQCP1_MASK) ? CAN_FLAG_RQCP1 : 0UL;
    pending |= (tsr & CAN_TSR_RQCP2_MASK) ? CAN_FLAG_RQCP2 : 0UL;
    pending |= (msr & CAN_MSR_ERRI_MASK) ? CAN_FLAG_ERR : 0UL;
    pending |= (msr & CAN_MSR_WKUI_MASK) ? CAN_FLAG_WKU : 0UL;
    pending |= (msr & CAN_MSR_SLAKI_MASK) ? CAN_FLAG_SLK : 0UL;
    pending |= (msr & CAN_MSR_SLAK_MASK) ? CAN_FLAG_SLAK : 0UL;
    pending |= (esr & CAN_ESR_EWG_MASK) ? CAN_FLAG_EWG : 0UL;
    pending |= (esr & CAN_ESR_EPV_MASK) ? CAN_FLAG_EPV : 0UL;
    pending |= (esr & CAN_ESR_BOF_MASK) ? CAN_FLAG_BOF : 0UL;
    pending |= (esr & CAN_ESR_LEC_MASK) ? CAN_FLAG_LEC : 0UL;
    pending |= (rf0r & CAN_RFXR_FMP_MASK) ? CAN_FLAG_FMP0 : 0UL;
    pending |= (rf0r & CAN_RFXR_FULL_MASK) ? CAN_FLAG_FF0 : 0UL;
    pending |= (rf0r & CAN_RFXR_FOVR_MASK) ? CAN_FLAG_FOV0 : 0UL;
    pending |= (rf1r & CAN_RFXR_FMP_MASK) ? CAN_FLAG_FMP1 : 0UL;
    pending |= (rf1r & CAN_RFXR_FULL_MASK) ? CAN_FLAG_FF1 : 0UL;
    pending |= (rf1r & CAN_RFXR_FOVR_MASK) ? CAN_FLAG_FOV1 : 0UL;
    return (pending & flags) != 0UL;
}

static void can_fifo_flags_clear(__IO uint32_t *fifo, bool full, bool overrun)
{
    const uint32_t clear = (full ? CAN_RFXR_FULL_MASK : 0UL) |
                           (overrun ? CAN_RFXR_FOVR_MASK : 0UL);
    if (clear != 0UL) {
        *fifo = clear;
    }
}

void can_flag_clear(can_reg_t *can, can_flag_mask_t flags)
{
    uint32_t tsr_clear = 0UL;
    uint32_t msr_clear = 0UL;

    MH_ASSERT(CAN_INSTANCE_VALID(can));
    tsr_clear |= (flags & (CAN_FLAG_TX_COMPLETE | CAN_FLAG_RQCP0)) ? CAN_TSR_RQCP0_MASK : 0UL;
    tsr_clear |= (flags & (CAN_FLAG_TX_COMPLETE | CAN_FLAG_RQCP1)) ? CAN_TSR_RQCP1_MASK : 0UL;
    tsr_clear |= (flags & (CAN_FLAG_TX_COMPLETE | CAN_FLAG_RQCP2)) ? CAN_TSR_RQCP2_MASK : 0UL;
    if (tsr_clear != 0UL) {
        can->tsr = tsr_clear;
    }

    can_fifo_flags_clear(&can->rf0r, (flags & CAN_FLAG_FF0) != 0UL, (flags & CAN_FLAG_FOV0) != 0UL);
    can_fifo_flags_clear(&can->rf1r, (flags & CAN_FLAG_FF1) != 0UL, (flags & CAN_FLAG_FOV1) != 0UL);
    if ((flags & CAN_FLAG_LEC) != 0UL) {
        can->esr = 0UL;
    }

    msr_clear |= (flags & CAN_FLAG_ERR) ? CAN_MSR_ERRI_MASK : 0UL;
    msr_clear |= (flags & CAN_FLAG_WKU) ? CAN_MSR_WKUI_MASK : 0UL;
    msr_clear |= (flags & CAN_FLAG_SLK) ? CAN_MSR_SLAKI_MASK : 0UL;
    if (msr_clear != 0UL) {
        can->msr = msr_clear;
    }
}

bool can_it_flag_get(const can_reg_t *can, can_it_mask_t it_mask)
{
    uint32_t enabled;
    can_it_mask_t pending_mask;

    MH_ASSERT(CAN_INSTANCE_VALID(can));
    MH_ASSERT(CAN_IT_VALID(it_mask));
    enabled = can->ier;
    pending_mask = enabled & it_mask & CAN_IT_ALL_MASK;
    if (((enabled & CAN_IT_ERR) == 0UL) || ((can->msr & CAN_MSR_ERRI_MASK) == 0UL)) {
        pending_mask &= ~CAN_IT_ERROR_DETAIL_MASK;
    }

    return (pending_mask != 0UL) && can_flag_get(can, pending_mask);
}

void can_it_flag_clear(can_reg_t *can, can_it_mask_t it_mask)
{
    can_flag_mask_t flags = it_mask & CAN_IT_ALL_MASK;

    MH_ASSERT(CAN_INSTANCE_VALID(can));
    MH_ASSERT(CAN_IT_VALID(it_mask));
    if ((flags & CAN_IT_ERROR_DETAIL_MASK) != 0UL) {
        flags |= CAN_FLAG_ERR;
    }
    can_flag_clear(can, flags);
}
