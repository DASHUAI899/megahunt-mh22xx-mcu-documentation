/**
 * @file    mh22xx_usbd_hw.h
 * @brief   Clean-room USB Full-Speed device hardware & PMA driver interface for MH22xx MCUs.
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

#ifndef MH22XX_USBD_HW_H
#define MH22XX_USBD_HW_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* USB Full-Speed peripheral and Packet Memory Area (PMA) base addresses */
#define USBD_REG_BASE (0x40005C00UL)
#define USBD_PMA_BASE (0x40006000UL)
#define USBD_MAX_EP   (8U)

/* USB_CNTR bit masks */
#define USBD_CNTR_FRES    MH_BIT(0U)
#define USBD_CNTR_PDWN    MH_BIT(1U)
#define USBD_CNTR_LPMODE  MH_BIT(2U)
#define USBD_CNTR_FSUSP   MH_BIT(3U)
#define USBD_CNTR_RESUME  MH_BIT(4U)
#define USBD_CNTR_ESOFM   MH_BIT(8U)
#define USBD_CNTR_SOFM    MH_BIT(9U)
#define USBD_CNTR_RESETM  MH_BIT(10U)
#define USBD_CNTR_SUSPM   MH_BIT(11U)
#define USBD_CNTR_WKUPM   MH_BIT(12U)
#define USBD_CNTR_ERRM    MH_BIT(13U)
#define USBD_CNTR_PMAOVRM MH_BIT(14U)
#define USBD_CNTR_CTRM    MH_BIT(15U)

/* USB_ISTR bit masks */
#define USBD_ISTR_EP_ID_MASK (0x000FUL)
#define USBD_ISTR_DIR        MH_BIT(4U)
#define USBD_ISTR_ESOF       MH_BIT(8U)
#define USBD_ISTR_SOF        MH_BIT(9U)
#define USBD_ISTR_RESET      MH_BIT(10U)
#define USBD_ISTR_SUSP       MH_BIT(11U)
#define USBD_ISTR_WKUP       MH_BIT(12U)
#define USBD_ISTR_ERR        MH_BIT(13U)
#define USBD_ISTR_PMAOVR     MH_BIT(14U)
#define USBD_ISTR_CTR        MH_BIT(15U)

/* USB_DADDR bit masks */
#define USBD_DADDR_EF        MH_BIT(7U)
#define USBD_DADDR_ADD_MASK  (0x007FUL)

/* USB_EPR bit masks */
#define USBD_EPR_EA_MASK     (0x000FUL)
#define USBD_EPR_STAT_TX_POS (4U)
#define USBD_EPR_STAT_TX_MSK (0x0030UL)
#define USBD_EPR_DTOG_TX     MH_BIT(6U)
#define USBD_EPR_CTR_TX      MH_BIT(7U)
#define USBD_EPR_EP_KIND     MH_BIT(8U)
#define USBD_EPR_EP_TYPE_POS (9U)
#define USBD_EPR_EP_TYPE_MSK (0x0600UL)
#define USBD_EPR_SETUP       MH_BIT(11U)
#define USBD_EPR_STAT_RX_POS (12U)
#define USBD_EPR_STAT_RX_MSK (0x3000UL)
#define USBD_EPR_DTOG_RX     MH_BIT(14U)
#define USBD_EPR_CTR_RX      MH_BIT(15U)
#define USBD_EPR_RW_MASK     (USBD_EPR_EA_MASK | USBD_EPR_EP_KIND | USBD_EPR_EP_TYPE_MSK)

typedef struct {
    __IO uint32_t epr[8];       /* 0x00-0x1C: Endpoint 0..7 registers */
    uint32_t      reserved[8];  /* 0x20-0x3C: Reserved */
    __IO uint32_t cntr;         /* 0x40: Control register */
    __IO uint32_t istr;         /* 0x44: Interrupt status register */
    __IO uint32_t fnr;          /* 0x48: Frame number register */
    __IO uint32_t daddr;        /* 0x4C: Device address register */
    __IO uint32_t btable;       /* 0x50: Buffer table address register */
    __IO uint32_t dp_pullup;    /* 0x54: Internal D+ pull-up control register */
} usbd_fs_reg_t;

#define USBD_FS ((usbd_fs_reg_t *)USBD_REG_BASE)
#define DP_PUUP (USBD_FS->dp_pullup)

typedef enum {
    USBD_EP_TYPE_BULK = 0U,
    USBD_EP_TYPE_CTRL = 1U,
    USBD_EP_TYPE_ISO  = 2U,
    USBD_EP_TYPE_INTR = 3U
} usbd_ep_type_t;

typedef enum {
    USBD_EP_STAT_DISABLED = 0U,
    USBD_EP_STAT_STALL    = 1U,
    USBD_EP_STAT_NAK      = 2U,
    USBD_EP_STAT_VALID    = 3U
} usbd_ep_stat_t;

void usbd_hw_init(uint32_t irq_mask);
void usbd_hw_deinit(void);
void usbd_hw_btable_set(uint16_t offset);
void usbd_hw_address_set(uint8_t addr, bool enable);

void usbd_hw_ep_config(uint8_t ep, usbd_ep_type_t type, uint16_t tx_addr,
                       uint16_t rx_addr, uint16_t rx_max_pkt);
void usbd_hw_ep_tx_status_set(uint8_t ep, usbd_ep_stat_t stat);
void usbd_hw_ep_rx_status_set(uint8_t ep, usbd_ep_stat_t stat);
void usbd_hw_ep_ctr_tx_clear(uint8_t ep);
void usbd_hw_ep_ctr_rx_clear(uint8_t ep);
void usbd_hw_ep_dtog_tx_clear(uint8_t ep);
void usbd_hw_ep_dtog_rx_clear(uint8_t ep);

void usbd_hw_pma_write(uint16_t pma_addr, const uint8_t *src, uint16_t len);
void usbd_hw_pma_read(uint16_t pma_addr, uint8_t *dst, uint16_t len);
void usbd_hw_ep_tx_count_set(uint8_t ep, uint16_t count);
uint16_t usbd_hw_ep_rx_count_get(uint8_t ep);
void usbd_hw_ep_send(uint8_t ep, const uint8_t *buf, uint16_t len);
uint16_t usbd_hw_ep_recv(uint8_t ep, uint8_t *buf, uint16_t max_len);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_USBD_HW_H */
