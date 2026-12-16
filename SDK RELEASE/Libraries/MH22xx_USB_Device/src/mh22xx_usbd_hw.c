/**
 * @file    mh22xx_usbd_hw.c
 * @brief   Clean-room USB Full-Speed device hardware & PMA driver implementation for MH22xx MCUs.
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

#include "mh22xx_usbd_hw.h"

/* Access a 16-bit entry in PMA (each 16-bit PMA halfword maps to a 32-bit APB slot) */
static inline __IO uint32_t *usbd_pma_slot(uint16_t pma_byte_offset)
{
    return (__IO uint32_t *)(USBD_PMA_BASE + ((uint32_t)pma_byte_offset * 2UL));
}

static inline uint16_t usbd_btable_entry_offset(uint8_t ep, uint8_t field)
{
    return (uint16_t)((USBD_FS->btable & 0xFFF8UL) + ((uint32_t)ep * 8UL) + ((uint32_t)field * 2UL));
}

static uint16_t usbd_encode_rx_count(uint16_t max_pkt)
{
    uint16_t blocks;

    if (max_pkt > 62U) {
        blocks = (uint16_t)((max_pkt + 31U) / 32U);
        if (blocks > 0U) {
            blocks--;
        }
        return (uint16_t)(0x8000U | ((blocks & 0x1FU) << 10U));
    }

    blocks = (uint16_t)((max_pkt + 1U) / 2U);
    return (uint16_t)((blocks & 0x1FU) << 10U);
}

void usbd_hw_init(uint32_t irq_mask)
{
    /* Exit power-down while holding USB reset */
    USBD_FS->cntr = USBD_CNTR_FRES;
    USBD_FS->istr = 0UL;
    /* Release reset and enable requested interrupts */
    USBD_FS->cntr = irq_mask;
}

void usbd_hw_deinit(void)
{
    USBD_FS->cntr  = USBD_CNTR_FRES | USBD_CNTR_PDWN;
    USBD_FS->istr  = 0UL;
    USBD_FS->daddr = 0UL;
}

void usbd_hw_btable_set(uint16_t offset)
{
    USBD_FS->btable = (uint32_t)(offset & 0xFFF8U);
}

void usbd_hw_address_set(uint8_t addr, bool enable)
{
    USBD_FS->daddr = ((uint32_t)(addr & 0x7FU)) | (enable ? USBD_DADDR_EF : 0UL);
}

void usbd_hw_ep_config(uint8_t ep, usbd_ep_type_t type, uint16_t tx_addr,
                       uint16_t rx_addr, uint16_t rx_max_pkt)
{
    uint32_t epr;

    if (ep >= USBD_MAX_EP) {
        return;
    }

    /* Program endpoint address and type, preserving CTR bits as 1 (no-op) */
    epr = (USBD_FS->epr[ep] & USBD_EPR_RW_MASK);
    epr = (epr & ~(USBD_EPR_EA_MASK | USBD_EPR_EP_TYPE_MSK)) |
          ((uint32_t)ep & USBD_EPR_EA_MASK) |
          (((uint32_t)type << USBD_EPR_EP_TYPE_POS) & USBD_EPR_EP_TYPE_MSK);
    USBD_FS->epr[ep] = epr | USBD_EPR_CTR_RX | USBD_EPR_CTR_TX;

    /* Clear data toggles */
    usbd_hw_ep_dtog_tx_clear(ep);
    usbd_hw_ep_dtog_rx_clear(ep);

    /* Program BTABLE entries */
    *usbd_pma_slot(usbd_btable_entry_offset(ep, 0U)) = (uint32_t)tx_addr;
    *usbd_pma_slot(usbd_btable_entry_offset(ep, 1U)) = 0UL;
    *usbd_pma_slot(usbd_btable_entry_offset(ep, 2U)) = (uint32_t)rx_addr;
    *usbd_pma_slot(usbd_btable_entry_offset(ep, 3U)) = (uint32_t)usbd_encode_rx_count(rx_max_pkt);
}

void usbd_hw_ep_tx_status_set(uint8_t ep, usbd_ep_stat_t stat)
{
    uint32_t cur    = USBD_FS->epr[ep];
    uint32_t toggle = (cur ^ ((uint32_t)stat << USBD_EPR_STAT_TX_POS)) & USBD_EPR_STAT_TX_MSK;

    USBD_FS->epr[ep] = (cur & USBD_EPR_RW_MASK) | toggle | USBD_EPR_CTR_RX | USBD_EPR_CTR_TX;
}

void usbd_hw_ep_rx_status_set(uint8_t ep, usbd_ep_stat_t stat)
{
    uint32_t cur    = USBD_FS->epr[ep];
    uint32_t toggle = (cur ^ ((uint32_t)stat << USBD_EPR_STAT_RX_POS)) & USBD_EPR_STAT_RX_MSK;

    USBD_FS->epr[ep] = (cur & USBD_EPR_RW_MASK) | toggle | USBD_EPR_CTR_RX | USBD_EPR_CTR_TX;
}

void usbd_hw_ep_ctr_tx_clear(uint8_t ep)
{
    uint32_t cur = USBD_FS->epr[ep] & USBD_EPR_RW_MASK;
    USBD_FS->epr[ep] = cur | USBD_EPR_CTR_RX;
}

void usbd_hw_ep_ctr_rx_clear(uint8_t ep)
{
    uint32_t cur = USBD_FS->epr[ep] & USBD_EPR_RW_MASK;
    USBD_FS->epr[ep] = cur | USBD_EPR_CTR_TX;
}

void usbd_hw_ep_dtog_tx_clear(uint8_t ep)
{
    uint32_t cur = USBD_FS->epr[ep];
    if ((cur & USBD_EPR_DTOG_TX) != 0UL) {
        USBD_FS->epr[ep] = (cur & USBD_EPR_RW_MASK) | USBD_EPR_DTOG_TX |
                           USBD_EPR_CTR_RX | USBD_EPR_CTR_TX;
    }
}

void usbd_hw_ep_dtog_rx_clear(uint8_t ep)
{
    uint32_t cur = USBD_FS->epr[ep];
    if ((cur & USBD_EPR_DTOG_RX) != 0UL) {
        USBD_FS->epr[ep] = (cur & USBD_EPR_RW_MASK) | USBD_EPR_DTOG_RX |
                           USBD_EPR_CTR_RX | USBD_EPR_CTR_TX;
    }
}

void usbd_hw_pma_write(uint16_t pma_addr, const uint8_t *src, uint16_t len)
{
    uint16_t       n_words = (uint16_t)((len + 1U) >> 1U);
    __IO uint32_t *dst     = usbd_pma_slot(pma_addr);
    uint16_t       i;

    for (i = 0U; i < n_words; i++) {
        uint16_t lo = (uint16_t)src[i * 2U];
        uint16_t hi = (((i * 2U) + 1U) < len) ? (uint16_t)src[(i * 2U) + 1U] : 0U;
        dst[i]      = (uint32_t)(lo | (uint16_t)(hi << 8U));
    }
}

void usbd_hw_pma_read(uint16_t pma_addr, uint8_t *dst, uint16_t len)
{
    uint16_t       n_words = (uint16_t)((len + 1U) >> 1U);
    __IO uint32_t *src     = usbd_pma_slot(pma_addr);
    uint16_t       i;

    for (i = 0U; i < n_words; i++) {
        uint16_t val = (uint16_t)src[i];
        dst[i * 2U]  = (uint8_t)(val & 0xFFU);
        if (((i * 2U) + 1U) < len) {
            dst[(i * 2U) + 1U] = (uint8_t)(val >> 8U);
        }
    }
}

void usbd_hw_ep_tx_count_set(uint8_t ep, uint16_t count)
{
    *usbd_pma_slot(usbd_btable_entry_offset(ep, 1U)) = (uint32_t)(count & 0x03FFU);
}

uint16_t usbd_hw_ep_rx_count_get(uint8_t ep)
{
    return (uint16_t)(*usbd_pma_slot(usbd_btable_entry_offset(ep, 3U)) & 0x03FFUL);
}

void usbd_hw_ep_send(uint8_t ep, const uint8_t *buf, uint16_t len)
{
    uint16_t tx_addr = (uint16_t)(*usbd_pma_slot(usbd_btable_entry_offset(ep, 0U)) & 0xFFFFUL);

    if ((buf != NULL) && (len > 0U)) {
        usbd_hw_pma_write(tx_addr, buf, len);
    }
    usbd_hw_ep_tx_count_set(ep, len);
    usbd_hw_ep_tx_status_set(ep, USBD_EP_STAT_VALID);
}

uint16_t usbd_hw_ep_recv(uint8_t ep, uint8_t *buf, uint16_t max_len)
{
    uint16_t rx_addr = (uint16_t)(*usbd_pma_slot(usbd_btable_entry_offset(ep, 2U)) & 0xFFFFUL);
    uint16_t count   = usbd_hw_ep_rx_count_get(ep);

    if (count > max_len) {
        count = max_len;
    }
    if ((buf != NULL) && (count > 0U)) {
        usbd_hw_pma_read(rx_addr, buf, count);
    }
    return count;
}
