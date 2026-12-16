/**
 * @file    mh22xx_usbd_core.h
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

#ifndef MH22XX_USBD_CORE_H
#define MH22XX_USBD_CORE_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx_usbd_hw.h"

#define USBD_EP0_MAX_PKT     (64U)
#define USBD_EP0_RX_PMA_ADDR (0x0040U)
#define USBD_EP0_TX_PMA_ADDR (0x0080U)

/* USB 2.0 Standard Request Codes */
#define USB_REQ_GET_STATUS        (0x00U)
#define USB_REQ_CLEAR_FEATURE     (0x01U)
#define USB_REQ_SET_FEATURE       (0x03U)
#define USB_REQ_SET_ADDRESS       (0x05U)
#define USB_REQ_GET_DESCRIPTOR    (0x06U)
#define USB_REQ_SET_DESCRIPTOR    (0x07U)
#define USB_REQ_GET_CONFIGURATION (0x08U)
#define USB_REQ_SET_CONFIGURATION (0x09U)
#define USB_REQ_GET_INTERFACE     (0x0AU)
#define USB_REQ_SET_INTERFACE     (0x0BU)

/* USB 2.0 Request Types (bmRequestType[6:5]) */
#define USB_REQ_TYPE_MASK         (0x60U)
#define USB_REQ_TYPE_STANDARD     (0x00U)
#define USB_REQ_TYPE_CLASS        (0x20U)
#define USB_REQ_TYPE_VENDOR       (0x40U)

/* USB 2.0 Descriptor Types */
#define USB_DESC_DEVICE           (0x01U)
#define USB_DESC_CONFIG           (0x02U)
#define USB_DESC_STRING           (0x03U)
#define USB_DESC_INTERFACE        (0x04U)
#define USB_DESC_ENDPOINT         (0x05U)
#define USB_DESC_HID              (0x21U)
#define USB_DESC_HID_REPORT       (0x22U)

typedef enum {
    USBD_STATE_UNCONNECTED = 0U,
    USBD_STATE_ATTACHED    = 1U,
    USBD_STATE_DEFAULT     = 2U,
    USBD_STATE_ADDRESSED   = 3U,
    USBD_STATE_CONFIGURED  = 4U,
    USBD_STATE_SUSPENDED   = 5U
} usbd_state_t;

typedef struct {
    uint8_t  bm_request_type;
    uint8_t  b_request;
    uint16_t w_value;
    uint16_t w_index;
    uint16_t w_length;
} usbd_setup_pkt_t;

typedef struct {
    void (*on_reset)(void);
    void (*on_set_config)(uint8_t cfg_val);
    bool (*on_get_descriptor)(uint8_t desc_type, uint8_t desc_idx, uint16_t w_index,
                              const uint8_t **data, uint16_t *len);
    bool (*on_class_setup)(const usbd_setup_pkt_t *setup, uint8_t **data, uint16_t *len);
    void (*on_class_data_out)(const usbd_setup_pkt_t *setup, const uint8_t *data, uint16_t len);
    void (*on_ep_in)(uint8_t ep);
    void (*on_ep_out)(uint8_t ep);
    void (*on_sof)(void);
} usbd_class_ops_t;

void usbd_core_init(const usbd_class_ops_t *ops);
void usbd_core_irq_handler(void);
usbd_state_t usbd_core_state_get(void);
bool usbd_core_is_configured(void);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_USBD_CORE_H */
