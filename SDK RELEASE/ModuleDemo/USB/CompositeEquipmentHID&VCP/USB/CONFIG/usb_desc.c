/**
 * @file    usb_desc.c
 * @brief   USB Composite HID + CDC VCP descriptors for MH22xx.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "tusb.h"
#include "usb_desc.h"

const uint8_t comp_device_desc[COMP_DEV_DESC_SIZE] = {
    0x12,                    /* bLength */
    TUSB_DESC_DEVICE,         /* bDescriptorType: Device */
    0x00, 0x02,              /* bcdUSB = 2.00 */
    0xEF,                    /* bDeviceClass: Miscellaneous (IAD) */
    0x02,                    /* bDeviceSubClass: Common Class */
    0x01,                    /* bDeviceProtocol: Interface Association */
    CFG_TUD_ENDPOINT0_SIZE,        /* bMaxPacketSize0 */
    0x55, 0xF0,              /* idVendor = 0xF055 (unassigned test VID) */
    0x03, 0x22,              /* idProduct = 0x2203 */
    0x00, 0x02,              /* bcdDevice = 2.00 */
    0x01,                    /* iManufacturer */
    0x02,                    /* iProduct */
    0x03,                    /* iSerialNumber */
    0x01                     /* bNumConfigurations */
};

const uint8_t comp_config_desc[COMP_CFG_DESC_SIZE] = {
    /* Configuration Descriptor (9 bytes, offset 0) */
    0x09, TUSB_DESC_CONFIGURATION,
    COMP_CFG_DESC_SIZE, 0x00,
    0x03,                    /* bNumInterfaces: 3 (HID + CDC Ctrl + CDC Data) */
    0x01,                    /* bConfigurationValue */
    0x00,                    /* iConfiguration */
    0xC0,                    /* bmAttributes: Self powered */
    0x32,                    /* bMaxPower: 100 mA */

    /* IAD: Custom HID (8 bytes, offset 9) */
    0x08, 0x0B, 0x00, 0x01, 0x03, 0x00, 0x00, 0x01,

    /* Interface 0: Custom HID (9 bytes, offset 17) */
    0x09, TUSB_DESC_INTERFACE,
    0x00, 0x00, 0x02,        /* bInterfaceNumber=0, bAlt=0, bNumEndpoints=2 */
    0x03, 0x00, 0x00,        /* Class=HID */
    0x00,

    /* HID Descriptor (9 bytes, offset 26 == COMP_HID_DESC_OFFSET) */
    0x09, HID_DESC_TYPE_HID,
    0x10, 0x01,              /* bcdHID = 1.10 */
    0x00,                    /* bCountryCode */
    0x01,                    /* bNumDescriptors */
    HID_DESC_TYPE_REPORT,
    COMP_HID_REPORT_DESC_SIZE, 0x00,

    /* Endpoint 1 IN (Interrupt, 2B) */
    0x07, TUSB_DESC_ENDPOINT,
    0x81, 0x03, COMP_HID_MAX_PKT, 0x00, 0x20,

    /* Endpoint 1 OUT (Interrupt, 2B) */
    0x07, TUSB_DESC_ENDPOINT,
    0x01, 0x03, COMP_HID_MAX_PKT, 0x00, 0x20,

    /* IAD: CDC ACM (8 bytes) */
    0x08, 0x0B, 0x01, 0x02, 0x02, 0x02, 0x01, 0x02,

    /* Interface 1: CDC Communication Interface */
    0x09, TUSB_DESC_INTERFACE,
    0x01, 0x00, 0x00,        /* bInterfaceNumber=1, bAlt=0, bNumEndpoints=0 */
    0x02, 0x02, 0x01,        /* Class=CDC, SubClass=ACM, Protocol=AT */
    0x00,

    /* CDC Functional Descriptors */
    0x05, 0x24, 0x00, 0x10, 0x01, /* Header */
    0x05, 0x24, 0x01, 0x00, 0x01, /* Call Management */
    0x04, 0x24, 0x02, 0x02,       /* ACM */
    0x05, 0x24, 0x06, 0x01, 0x02, /* Union: master=1, slave=2 */

    /* Interface 2: CDC Data Interface */
    0x09, TUSB_DESC_INTERFACE,
    0x02, 0x00, 0x02,        /* bInterfaceNumber=2, bAlt=0, bNumEndpoints=2 */
    0x0A, 0x00, 0x00,        /* Class=CDC Data */
    0x00,

    /* Endpoint 7 OUT (Bulk, 64B) */
    0x07, TUSB_DESC_ENDPOINT,
    0x07, 0x02, COMP_VCP_DATA_MAX_PKT, 0x00, 0x00,

    /* Endpoint 7 IN (Bulk, 64B) */
    0x07, TUSB_DESC_ENDPOINT,
    0x87, 0x02, COMP_VCP_DATA_MAX_PKT, 0x00, 0x00
};

const uint8_t comp_hid_report_desc[COMP_HID_REPORT_DESC_SIZE] = {
    0x06, 0xFF, 0x00,        /* USAGE_PAGE (Vendor 0xFF00) */
    0x09, 0x01,              /* USAGE (Demo Kit) */
    0xA1, 0x01,              /* COLLECTION (Application) */

    /* LED 1 (Report ID 1) */
    0x85, 0x01, 0x09, 0x01, 0x15, 0x00, 0x25, 0x01, 0x75, 0x08, 0x95, 0x01, 0xB1, 0x82,
    0x85, 0x01, 0x09, 0x01, 0x91, 0x82,

    /* LED 2 (Report ID 2) */
    0x85, 0x02, 0x09, 0x02, 0x15, 0x00, 0x25, 0x01, 0x75, 0x08, 0x95, 0x01, 0xB1, 0x82,
    0x85, 0x02, 0x09, 0x02, 0x91, 0x82,

    /* LED 3 (Report ID 3) */
    0x85, 0x03, 0x09, 0x03, 0x15, 0x00, 0x25, 0x01, 0x75, 0x08, 0x95, 0x01, 0xB1, 0x82,
    0x85, 0x03, 0x09, 0x03, 0x91, 0x82,

    /* LED 4 (Report ID 4) */
    0x85, 0x04, 0x09, 0x04, 0x15, 0x00, 0x25, 0x01, 0x75, 0x08, 0x95, 0x01, 0xB1, 0x82,
    0x85, 0x04, 0x09, 0x04, 0x91, 0x82,

    /* Key 1 Push Button (Report ID 5) */
    0x85, 0x05, 0x09, 0x05, 0x15, 0x00, 0x25, 0x01, 0x75, 0x01, 0x81, 0x82,
    0x09, 0x05, 0x75, 0x01, 0xB1, 0x82, 0x75, 0x07, 0x81, 0x83,
    0x85, 0x05, 0x75, 0x07, 0xB1, 0x83,

    /* Key 2 Push Button (Report ID 6) */
    0x85, 0x06, 0x09, 0x06, 0x15, 0x00, 0x25, 0x01, 0x75, 0x01, 0x81, 0x82,
    0x09, 0x06, 0x75, 0x01, 0xB1, 0x82, 0x75, 0x07, 0x81, 0x83,
    0x85, 0x06, 0x75, 0x07, 0xB1, 0x83,

    /* ADC Input (Report ID 7) */
    0x85, 0x07, 0x09, 0x07, 0x15, 0x00, 0x26, 0xFF, 0x00, 0x75, 0x08, 0x81, 0x82,
    0x85, 0x07, 0x09, 0x07, 0xB1, 0x82,

    0xC0                     /* END_COLLECTION */
};

const uint8_t comp_string_langid[COMP_STR_LANGID_SIZE] = {
    COMP_STR_LANGID_SIZE, TUSB_DESC_STRING,
    0x09, 0x04 /* English (US) */
};

const uint8_t comp_string_vendor[COMP_STR_VENDOR_SIZE] = {
    COMP_STR_VENDOR_SIZE, TUSB_DESC_STRING,
    'M', 0, 'e', 0, 'g', 0, 'a', 0, 'h', 0, 'u', 0, 'n', 0, 't', 0
};

const uint8_t comp_string_product[COMP_STR_PRODUCT_SIZE] = {
    COMP_STR_PRODUCT_SIZE, TUSB_DESC_STRING,
    'M', 0, 'H', 0, '2', 0, '2', 0, 'x', 0, 'x', 0, ' ', 0,
    'H', 0, 'I', 0, 'D', 0, '+', 0, 'V', 0, 'C', 0, 'P', 0, ' ', 0
};

uint8_t comp_string_serial[COMP_STR_SERIAL_SIZE] = {
    COMP_STR_SERIAL_SIZE, TUSB_DESC_STRING,
    'M', 0, 'H', 0, '2', 0, '2', 0, '0', 0, '3', 0,
    '0', 0, '0', 0, '0', 0, '0', 0, '0', 0, '3', 0
};

uint8_t const *tud_descriptor_device_cb(void)
{
    return comp_device_desc;
}

uint8_t const *tud_descriptor_configuration_cb(uint8_t index)
{
    return index == 0 ? comp_config_desc : NULL;
}

uint16_t const *tud_descriptor_string_cb(uint8_t index, uint16_t langid)
{
    static uint16_t desc[32];
    static const uint8_t *const strings[] = {
        comp_string_langid, comp_string_vendor, comp_string_product, comp_string_serial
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

uint8_t const *tud_hid_descriptor_report_cb(uint8_t instance)
{
    return instance == 0 ? comp_hid_report_desc : NULL;
}
