/**
 * @file    mh22xx_usbd_core.c
 * @brief   Clean-room USB 2.0 Device Core (EP0 state machine & dispatcher) for MH22xx MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 */

#include <string.h>
#include "mh22xx_usbd_core.h"

typedef enum {
    EP0_IDLE = 0U,
    EP0_DATA_IN,
    EP0_DATA_OUT,
    EP0_STATUS_IN,
    EP0_STATUS_OUT
} ep0_stage_t;

static const usbd_class_ops_t *s_ops = NULL;
static volatile usbd_state_t   s_dev_state = USBD_STATE_UNCONNECTED;
static ep0_stage_t             s_ep0_stage = EP0_IDLE;
static usbd_setup_pkt_t        s_setup;
static uint8_t                 s_pending_addr = 0U;
static uint8_t                 s_cur_config   = 0U;

static const uint8_t          *s_in_ptr     = NULL;
static uint16_t                s_in_rem     = 0U;
static bool                    s_in_zlp     = false;

static uint8_t                 s_out_buf[64];
static uint16_t                s_out_expect = 0U;
static uint16_t                s_out_rcvd   = 0U;
static uint8_t                 s_std_reply[2];

static void ep0_stall(void)
{
    s_ep0_stage = EP0_IDLE;
    usbd_hw_ep_tx_status_set(0U, USBD_EP_STAT_STALL);
    usbd_hw_ep_rx_status_set(0U, USBD_EP_STAT_VALID);
}

static void ep0_send_next_chunk(void)
{
    uint16_t chunk = (s_in_rem > USBD_EP0_MAX_PKT) ? USBD_EP0_MAX_PKT : s_in_rem;

    usbd_hw_ep_send(0U, s_in_ptr, chunk);
    if (s_in_ptr != NULL) {
        s_in_ptr += chunk;
    }
    s_in_rem -= chunk;

    if ((s_in_rem == 0U) && !s_in_zlp) {
        s_ep0_stage = EP0_STATUS_OUT;
        usbd_hw_ep_rx_status_set(0U, USBD_EP_STAT_VALID);
    } else if ((s_in_rem == 0U) && (chunk == 0U)) {
        s_in_zlp    = false;
        s_ep0_stage = EP0_STATUS_OUT;
        usbd_hw_ep_rx_status_set(0U, USBD_EP_STAT_VALID);
    }
}

static void ep0_start_data_in(const uint8_t *data, uint16_t len)
{
    uint16_t xfer_len = (len > s_setup.w_length) ? s_setup.w_length : len;

    s_in_ptr    = data;
    s_in_rem    = xfer_len;
    s_in_zlp    = (xfer_len < s_setup.w_length) && ((xfer_len % USBD_EP0_MAX_PKT) == 0U);
    s_ep0_stage = EP0_DATA_IN;
    ep0_send_next_chunk();
}

static void ep0_send_status_in(void)
{
    s_ep0_stage = EP0_STATUS_IN;
    usbd_hw_ep_send(0U, NULL, 0U);
}

static bool handle_standard_setup(void)
{
    const uint8_t *desc_data = NULL;
    uint16_t       desc_len  = 0U;

    switch (s_setup.b_request) {
    case USB_REQ_GET_DESCRIPTOR:
        if ((s_ops != NULL) && (s_ops->on_get_descriptor != NULL) &&
            s_ops->on_get_descriptor((uint8_t)(s_setup.w_value >> 8U),
                                     (uint8_t)(s_setup.w_value & 0xFFU),
                                     s_setup.w_index, &desc_data, &desc_len)) {
            ep0_start_data_in(desc_data, desc_len);
            return true;
        }
        return false;

    case USB_REQ_SET_ADDRESS:
        s_pending_addr = (uint8_t)(s_setup.w_value & 0x7FU);
        ep0_send_status_in();
        return true;

    case USB_REQ_SET_CONFIGURATION:
        s_cur_config = (uint8_t)(s_setup.w_value & 0xFFU);
        s_dev_state  = (s_cur_config != 0U) ? USBD_STATE_CONFIGURED : USBD_STATE_ADDRESSED;
        if ((s_ops != NULL) && (s_ops->on_set_config != NULL)) {
            s_ops->on_set_config(s_cur_config);
        }
        ep0_send_status_in();
        return true;

    case USB_REQ_GET_CONFIGURATION:
        s_std_reply[0] = s_cur_config;
        ep0_start_data_in(s_std_reply, 1U);
        return true;

    case USB_REQ_GET_STATUS:
        s_std_reply[0] = 0x00U;
        s_std_reply[1] = 0x00U;
        ep0_start_data_in(s_std_reply, 2U);
        return true;

    case USB_REQ_CLEAR_FEATURE:
    case USB_REQ_SET_FEATURE:
    case USB_REQ_SET_INTERFACE:
        ep0_send_status_in();
        return true;

    case USB_REQ_GET_INTERFACE:
        s_std_reply[0] = 0x00U;
        ep0_start_data_in(s_std_reply, 1U);
        return true;

    default:
        return false;
    }
}

static void handle_ep0_setup(void)
{
    uint8_t  raw[8];
    uint8_t  req_type;
    bool     handled = false;
    uint8_t *cls_data = NULL;
    uint16_t cls_len  = 0U;

    (void)usbd_hw_ep_recv(0U, raw, 8U);
    s_setup.bm_request_type = raw[0];
    s_setup.b_request       = raw[1];
    s_setup.w_value         = (uint16_t)raw[2] | ((uint16_t)raw[3] << 8U);
    s_setup.w_index         = (uint16_t)raw[4] | ((uint16_t)raw[5] << 8U);
    s_setup.w_length        = (uint16_t)raw[6] | ((uint16_t)raw[7] << 8U);

    req_type = s_setup.bm_request_type & USB_REQ_TYPE_MASK;

    if (req_type == USB_REQ_TYPE_STANDARD) {
        handled = handle_standard_setup();
    } else if ((s_ops != NULL) && (s_ops->on_class_setup != NULL)) {
        if (s_ops->on_class_setup(&s_setup, &cls_data, &cls_len)) {
            handled = true;
            if (s_setup.w_length == 0U) {
                ep0_send_status_in();
            } else if ((s_setup.bm_request_type & 0x80U) != 0U) {
                ep0_start_data_in(cls_data, cls_len);
            } else {
                s_out_expect = (s_setup.w_length > sizeof(s_out_buf))
                                   ? (uint16_t)sizeof(s_out_buf)
                                   : s_setup.w_length;
                s_out_rcvd   = 0U;
                s_ep0_stage  = EP0_DATA_OUT;
                usbd_hw_ep_rx_status_set(0U, USBD_EP_STAT_VALID);
            }
        }
    }

    if (!handled) {
        ep0_stall();
    }
}

static void handle_ep0_out(void)
{
    if (s_ep0_stage == EP0_DATA_OUT) {
        uint16_t rem = (uint16_t)(s_out_expect - s_out_rcvd);
        uint16_t got = usbd_hw_ep_recv(0U, &s_out_buf[s_out_rcvd], rem);
        s_out_rcvd += got;

        if ((s_out_rcvd >= s_out_expect) || (got < USBD_EP0_MAX_PKT)) {
            if ((s_ops != NULL) && (s_ops->on_class_data_out != NULL)) {
                s_ops->on_class_data_out(&s_setup, s_out_buf, s_out_rcvd);
            }
            ep0_send_status_in();
        } else {
            usbd_hw_ep_rx_status_set(0U, USBD_EP_STAT_VALID);
        }
    } else {
        /* Status OUT ZLP complete */
        (void)usbd_hw_ep_recv(0U, NULL, 0U);
        s_ep0_stage = EP0_IDLE;
        usbd_hw_ep_rx_status_set(0U, USBD_EP_STAT_VALID);
    }
}

static void handle_ep0_in(void)
{
    if (s_ep0_stage == EP0_DATA_IN) {
        ep0_send_next_chunk();
    } else if (s_ep0_stage == EP0_STATUS_IN) {
        if (s_pending_addr != 0U) {
            usbd_hw_address_set(s_pending_addr, true);
            s_pending_addr = 0U;
            s_dev_state    = USBD_STATE_ADDRESSED;
        }
        s_ep0_stage = EP0_IDLE;
        usbd_hw_ep_rx_status_set(0U, USBD_EP_STAT_VALID);
    }
}

static void handle_bus_reset(void)
{
    s_cur_config   = 0U;
    s_pending_addr = 0U;
    s_ep0_stage    = EP0_IDLE;
    s_dev_state    = USBD_STATE_DEFAULT;

    usbd_hw_btable_set(0x0000U);
    usbd_hw_ep_config(0U, USBD_EP_TYPE_CTRL, USBD_EP0_TX_PMA_ADDR,
                      USBD_EP0_RX_PMA_ADDR, USBD_EP0_MAX_PKT);
    usbd_hw_ep_rx_status_set(0U, USBD_EP_STAT_VALID);
    usbd_hw_ep_tx_status_set(0U, USBD_EP_STAT_NAK);

    if ((s_ops != NULL) && (s_ops->on_reset != NULL)) {
        s_ops->on_reset();
    }

    usbd_hw_address_set(0U, true);
}

void usbd_core_init(const usbd_class_ops_t *ops)
{
    s_ops       = ops;
    s_dev_state = USBD_STATE_ATTACHED;
    usbd_hw_init(USBD_CNTR_CTRM | USBD_CNTR_RESETM | USBD_CNTR_SOFM |
                 USBD_CNTR_SUSPM | USBD_CNTR_WKUPM);
}

void usbd_core_irq_handler(void)
{
    uint32_t istr = USBD_FS->istr;

    if ((istr & USBD_ISTR_RESET) != 0UL) {
        USBD_FS->istr = ~USBD_ISTR_RESET;
        handle_bus_reset();
    }

    if ((istr & USBD_ISTR_SUSP) != 0UL) {
        USBD_FS->istr = ~USBD_ISTR_SUSP;
        USBD_FS->cntr |= USBD_CNTR_FSUSP;
        s_dev_state = USBD_STATE_SUSPENDED;
    }

    if ((istr & USBD_ISTR_WKUP) != 0UL) {
        USBD_FS->istr = ~USBD_ISTR_WKUP;
        USBD_FS->cntr &= ~USBD_CNTR_FSUSP;
        s_dev_state = (s_cur_config != 0U) ? USBD_STATE_CONFIGURED : USBD_STATE_DEFAULT;
    }

    if ((istr & USBD_ISTR_SOF) != 0UL) {
        USBD_FS->istr = ~USBD_ISTR_SOF;
        if ((s_ops != NULL) && (s_ops->on_sof != NULL)) {
            s_ops->on_sof();
        }
    }

    while ((USBD_FS->istr & USBD_ISTR_CTR) != 0UL) {
        uint32_t cur_istr = USBD_FS->istr;
        uint8_t  ep       = (uint8_t)(cur_istr & USBD_ISTR_EP_ID_MASK);
        uint32_t epr      = USBD_FS->epr[ep];

        if (ep == 0U) {
            if ((cur_istr & USBD_ISTR_DIR) != 0UL) {
                /* OUT or SETUP transaction on EP0 */
                usbd_hw_ep_ctr_rx_clear(0U);
                if ((epr & USBD_EPR_SETUP) != 0UL) {
                    handle_ep0_setup();
                } else {
                    handle_ep0_out();
                }
            } else {
                /* IN transaction on EP0 */
                usbd_hw_ep_ctr_tx_clear(0U);
                handle_ep0_in();
            }
        } else {
            if ((epr & USBD_EPR_CTR_RX) != 0UL) {
                usbd_hw_ep_ctr_rx_clear(ep);
                if ((s_ops != NULL) && (s_ops->on_ep_out != NULL)) {
                    s_ops->on_ep_out(ep);
                }
            }
            if ((epr & USBD_EPR_CTR_TX) != 0UL) {
                usbd_hw_ep_ctr_tx_clear(ep);
                if ((s_ops != NULL) && (s_ops->on_ep_in != NULL)) {
                    s_ops->on_ep_in(ep);
                }
            }
        }
    }
}

usbd_state_t usbd_core_state_get(void)
{
    return s_dev_state;
}

bool usbd_core_is_configured(void)
{
    return s_dev_state == USBD_STATE_CONFIGURED;
}
