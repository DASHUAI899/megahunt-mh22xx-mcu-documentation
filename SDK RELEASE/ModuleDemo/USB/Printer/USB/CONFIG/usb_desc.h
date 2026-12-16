/**
 * @file    usb_desc.h
 * @brief   USB Printer Class descriptors for MH22xx.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef USB_DESC_H
#define USB_DESC_H

#include <stdint.h>

#define PRT_DATA_MAX_PKT        (64U)

#define PRT_DEV_DESC_SIZE       (18U)
#define PRT_CFG_DESC_SIZE       (32U)
#define PRT_STR_LANGID_SIZE     (4U)
#define PRT_STR_VENDOR_SIZE     (28U)
#define PRT_STR_PRODUCT_SIZE    (34U)
#define PRT_STR_SERIAL_SIZE     (26U)

extern const uint8_t prt_device_desc[PRT_DEV_DESC_SIZE];
extern const uint8_t prt_config_desc[PRT_CFG_DESC_SIZE];
extern const uint8_t prt_string_langid[PRT_STR_LANGID_SIZE];
extern const uint8_t prt_string_vendor[PRT_STR_VENDOR_SIZE];
extern const uint8_t prt_string_product[PRT_STR_PRODUCT_SIZE];
extern uint8_t       prt_string_serial[PRT_STR_SERIAL_SIZE];

#endif /* USB_DESC_H */
