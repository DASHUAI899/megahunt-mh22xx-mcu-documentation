/**
 * @file    usb_desc.c
 * @brief   USB Printer Class descriptors for MH22xx.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "tusb.h"
#include "usb_desc.h"

const uint8_t prt_device_desc[PRT_DEV_DESC_SIZE] = {
    0x12,                    /* bLength */
    TUSB_DESC_DEVICE,         /* bDescriptorType: Device */
    0x00, 0x02,              /* bcdUSB = 2.00 */
    0x00,                    /* bDeviceClass: Defined at Interface level */
    0x00,                    /* bDeviceSubClass */
    0x00,                    /* bDeviceProtocol */
    CFG_TUD_ENDPOINT0_SIZE,        /* bMaxPacketSize0 */
    0x55, 0xF0,              /* idVendor = 0xF055 (unassigned test VID) */
    0x02, 0x22,              /* idProduct = 0x2202 */
    0x01, 0x00,              /* bcdDevice = 0.01 */
    0x01,                    /* iManufacturer */
    0x02,                    /* iProduct */
    0x03,                    /* iSerialNumber */
    0x01                     /* bNumConfigurations */
};

const uint8_t prt_config_desc[PRT_CFG_DESC_SIZE] = {
    /* Configuration Descriptor */
    0x09, TUSB_DESC_CONFIGURATION,
    PRT_CFG_DESC_SIZE, 0x00, /* wTotalLength */
    0x01,                    /* bNumInterfaces */
    0x01,                    /* bConfigurationValue */
    0x00,                    /* iConfiguration */
    0xC0,                    /* bmAttributes: Self powered */
    0x00,                    /* bMaxPower: 0 mA */

    /* Interface 0: Printer Class (Bi-directional) */
    0x09, TUSB_DESC_INTERFACE,
    0x00, 0x00, 0x02,        /* bInterfaceNumber=0, bAlt=0, bNumEndpoints=2 */
    0x07, 0x01, 0x02,        /* Class=Printer(0x07), SubClass=Printers(0x01), Protocol=Bi-Dir(0x02) */
    0x00,

    /* Endpoint 2 OUT (Bulk) */
    0x07, TUSB_DESC_ENDPOINT,
    0x02, 0x02, PRT_DATA_MAX_PKT, 0x00, 0x00,

    /* Endpoint 1 IN (Bulk) */
    0x07, TUSB_DESC_ENDPOINT,
    0x81, 0x02, PRT_DATA_MAX_PKT, 0x00, 0x00
};

const uint8_t prt_string_langid[PRT_STR_LANGID_SIZE] = {
    PRT_STR_LANGID_SIZE, TUSB_DESC_STRING,
    0x09, 0x04 /* English (US) */
};

const uint8_t prt_string_vendor[PRT_STR_VENDOR_SIZE] = {
    PRT_STR_VENDOR_SIZE, TUSB_DESC_STRING,
    'm', 0, 'e', 0, 'g', 0, 'a', 0, 'h', 0, 'u', 0, 'n', 0, 't', 0,
    'm', 0, 'i', 0, 'c', 0, 'r', 0, 'o', 0
};

const uint8_t prt_string_product[PRT_STR_PRODUCT_SIZE] = {
    PRT_STR_PRODUCT_SIZE, TUSB_DESC_STRING,
    'M', 0, 'e', 0, 'g', 0, 'a', 0, 'h', 0, 'u', 0, 'n', 0, 't', 0,
    ' ', 0, 'P', 0, 'r', 0, 'i', 0, 'n', 0, 't', 0, 'e', 0, 'r', 0
};

uint8_t prt_string_serial[PRT_STR_SERIAL_SIZE] = {
    PRT_STR_SERIAL_SIZE, TUSB_DESC_STRING,
    'M', 0, 'H', 0, '2', 0, '2', 0, '0', 0, '3', 0,
    '0', 0, '0', 0, '0', 0, '0', 0, '0', 0, '2', 0
};

uint8_t const *tud_descriptor_device_cb(void)
{
    return prt_device_desc;
}

uint8_t const *tud_descriptor_configuration_cb(uint8_t index)
{
    return index == 0 ? prt_config_desc : NULL;
}

uint16_t const *tud_descriptor_string_cb(uint8_t index, uint16_t langid)
{
    static uint16_t desc[32];
    static const uint8_t *const strings[] = {
        prt_string_langid, prt_string_vendor, prt_string_product, prt_string_serial
    };
    (void)langid;

    if (index >= TU_ARRAY_SIZE(strings)) {
        return NULL;
    }
    memcpy(desc, strings[index], strings[index][0]);
    if (index == 3) {
        static const char hex[] = "0123456789ABCDEF";
        const volatile uint32_t *uid = (const volatile uint32_t *)0x1FFFF7E8u;
        const uint32_t first = uid[0] + uid[2];
        for (unsigned i = 0; i < 8; ++i) {
            desc[i + 1] = hex[(first >> (28 - 4 * i)) & 0x0f];
        }
        for (unsigned i = 0; i < 4; ++i) {
            desc[i + 9] = hex[(uid[1] >> (28 - 4 * i)) & 0x0f];
        }
    }
    return desc;
}
