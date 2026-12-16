/**
 * @file    usb_desc.h
 * @brief   USB Composite HID + CDC VCP descriptors for MH22xx.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef USB_DESC_H
#define USB_DESC_H

#include <stdint.h>

#define COMP_VCP_DATA_MAX_PKT       (64U)
#define COMP_HID_MAX_PKT            (2U)

#define COMP_DEV_DESC_SIZE          (18U)
#define COMP_CFG_DESC_SIZE          (108U)
#define COMP_HID_DESC_OFFSET        (26U)
#define COMP_HID_DESC_SIZE          (9U)
#define COMP_HID_REPORT_DESC_SIZE   (163U)

#define COMP_STR_LANGID_SIZE        (4U)
#define COMP_STR_VENDOR_SIZE        (18U)
#define COMP_STR_PRODUCT_SIZE       (32U)
#define COMP_STR_SERIAL_SIZE        (26U)

extern const uint8_t comp_device_desc[COMP_DEV_DESC_SIZE];
extern const uint8_t comp_config_desc[COMP_CFG_DESC_SIZE];
extern const uint8_t comp_hid_report_desc[COMP_HID_REPORT_DESC_SIZE];
extern const uint8_t comp_string_langid[COMP_STR_LANGID_SIZE];
extern const uint8_t comp_string_vendor[COMP_STR_VENDOR_SIZE];
extern const uint8_t comp_string_product[COMP_STR_PRODUCT_SIZE];
extern uint8_t       comp_string_serial[COMP_STR_SERIAL_SIZE];

#endif /* USB_DESC_H */
