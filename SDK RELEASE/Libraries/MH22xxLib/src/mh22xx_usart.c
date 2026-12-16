/**
 * @file    mh22xx_usart.c
 * @brief   USART peripheral driver implementation for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#include "mh22xx_usart.h"
#include "mh22xx_rcc.h"

#define USART_CR2_ADD_MASK        (0x000FU)
#define USART_CR2_LBDL_MASK       ((uint16_t)MH_BIT(5U))
#define USART_CR2_LBCL_MASK       ((uint16_t)MH_BIT(8U))
#define USART_CR2_CPHA_MASK       ((uint16_t)MH_BIT(9U))
#define USART_CR2_CPOL_MASK       ((uint16_t)MH_BIT(10U))
#define USART_CR2_CLKEN_MASK      ((uint16_t)MH_BIT(11U))
#define USART_CR2_LINEN_MASK      ((uint16_t)MH_BIT(14U))
#define USART_CR2_CLOCK_MASK      (USART_CR2_LBCL_MASK | USART_CR2_CPHA_MASK | \
                                   USART_CR2_CPOL_MASK | USART_CR2_CLKEN_MASK)
#define USART_CR3_IREN_MASK       ((uint16_t)MH_BIT(1U))
#define USART_CR3_IRLP_MASK       ((uint16_t)MH_BIT(2U))
#define USART_CR3_HDSEL_MASK      ((uint16_t)MH_BIT(3U))
#define USART_CR3_NACK_MASK       ((uint16_t)MH_BIT(4U))
#define USART_CR3_SCEN_MASK       ((uint16_t)MH_BIT(5U))
#define USART_CR3_ONEBIT_MASK     ((uint16_t)MH_BIT(11U))
#define USART_GTPR_GT_POS         (8U)
#define USART_GTPR_GT_MASK        (0xFFU << USART_GTPR_GT_POS)
#define USART_GTPR_PSC_MASK       (0x00FFU)

#define USART_CR1_CFG_MASK        (0x160CU)
#define USART_CR2_STOP_MASK       (0x3000U)
#define USART_CR2_LBDIE_MASK      (0x0040U)
#define USART_CR3_EIE_MASK        (0x0001U)
#define USART_CR3_FLOW_MASK       (0x0300U)
#define USART_CR3_CTSIE_MASK      (0x0400U)
#define USART_DR_DATA_MASK        (0x01FFU)
#define USART_BRR_OVER8_FRAC_MASK (0x07UL)
#define USART_BRR_MAX             (0xFFFFUL)
#define USART_DMA_ALL_MASK        (USART_DMA_RX | USART_DMA_TX)
#define USART_CR1_IT_ALL_MASK     (USART_IT_IDLE | USART_IT_RXNE | USART_IT_TC | USART_IT_TXE | USART_IT_PE)
#define USART_ERR_FLAGS_MASK      (USART_FLAG_ORE | USART_FLAG_NE | USART_FLAG_FE)

void usart_deinit(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));

    if (usart == USART1) {
        rcc_apb2_reset_enable(RCC_APB2_USART1);
        rcc_apb2_reset_disable(RCC_APB2_USART1);
    } else if (usart == USART2) {
        rcc_apb1_reset_enable(RCC_APB1_USART2);
        rcc_apb1_reset_disable(RCC_APB1_USART2);
    } else if (usart == USART3) {
        rcc_apb1_reset_enable(RCC_APB1_USART3);
        rcc_apb1_reset_disable(RCC_APB1_USART3);
    } else if (usart == UART4) {
        rcc_apb1_reset_enable(RCC_APB1_UART4);
        rcc_apb1_reset_disable(RCC_APB1_UART4);
    } else if (usart == UART5) {
        rcc_apb1_reset_enable(RCC_APB1_UART5);
        rcc_apb1_reset_disable(RCC_APB1_UART5);
    }
}

void usart_cfg_default(usart_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->baudrate  = 115200UL;
    cfg->word_len  = USART_WORD_LEN_8B;
    cfg->stop_bits = USART_STOP_BITS_1;
    cfg->parity    = USART_PARITY_NONE;
    cfg->mode      = USART_MODE_TX_RX;
    cfg->flow_ctrl = USART_FLOW_NONE;
}

void usart_baudrate_set(usart_reg_t *usart, uint32_t baudrate)
{
    rcc_clocks_t clocks;
    uint32_t     apb_clk;
    uint32_t     div_q;
    uint32_t     brr;

    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT(baudrate > 0UL);
    if ((usart == NULL) || (baudrate == 0UL)) {
        return;
    }

    rcc_clocks_get(&clocks);
    apb_clk = (usart == USART1) ? clocks.pclk2 : clocks.pclk1;

    /* Overflow-safe rounded division: round(apb_clk / baudrate) */
    div_q = (apb_clk + (baudrate / 2UL)) / baudrate;
    if (div_q == 0UL) {
        div_q = 1UL;
    }

    if ((usart->cr1 & (uint16_t)USART_CR1_OVER8_MASK) != 0U) {
        /* OVER8: mantissa in BRR[15:4], 3-bit fraction in BRR[2:0], bit 3 = 0 */
        brr = ((div_q & ~USART_BRR_OVER8_FRAC_MASK) << 1U) | (div_q & USART_BRR_OVER8_FRAC_MASK);
    } else {
        /* OVER16: mantissa in BRR[15:4], 4-bit fraction in BRR[3:0] */
        brr = div_q;
    }

    if (brr > USART_BRR_MAX) {
        brr = USART_BRR_MAX;
    }

    usart->brr = (uint16_t)brr;
}

void usart_init(usart_reg_t *usart, const usart_cfg_t *cfg)
{
    uint16_t cr1;
    uint16_t cr2;
    uint16_t cr3;

    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT(cfg != NULL);
    if ((usart == NULL) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(USART_WORD_LEN_VALID(cfg->word_len));
    MH_ASSERT(USART_STOP_BITS_VALID(cfg->stop_bits));
    MH_ASSERT(USART_PARITY_VALID(cfg->parity));
    MH_ASSERT(USART_MODE_VALID(cfg->mode));
    MH_ASSERT(USART_FLOW_CTRL_VALID(cfg->flow_ctrl));

    cr2        = (uint16_t)((usart->cr2 & (uint16_t)(~USART_CR2_STOP_MASK)) | (uint16_t)cfg->stop_bits);
    usart->cr2 = cr2;

    cr1 = (uint16_t)(usart->cr1 & (uint16_t)(~USART_CR1_CFG_MASK));
    if (cfg->word_len == USART_WORD_LEN_9B) {
        cr1 |= (uint16_t)USART_CR1_M_MASK;
    }
    cr1 |= (uint16_t)((uint16_t)cfg->parity | (uint16_t)cfg->mode);
    usart->cr1 = cr1;

    cr3        = (uint16_t)((usart->cr3 & (uint16_t)(~USART_CR3_FLOW_MASK)) | (uint16_t)cfg->flow_ctrl);
    usart->cr3 = cr3;

    usart_baudrate_set(usart, cfg->baudrate);
}

void usart_enable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    usart->cr1 |= (uint16_t)USART_CR1_UE_MASK;
}

void usart_disable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    usart->cr1 &= (uint16_t)(~USART_CR1_UE_MASK);
}

void usart_data_send(usart_reg_t *usart, uint16_t data)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    usart->dr = (uint16_t)(data & USART_DR_DATA_MASK);
}

uint16_t usart_data_recv(const usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    return (uint16_t)(usart->dr & USART_DR_DATA_MASK);
}

void usart_dma_enable(usart_reg_t *usart, usart_dma_mask_t dma_mask)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT(USART_DMA_VALID(dma_mask));
    usart->cr3 |= (uint16_t)(dma_mask & USART_DMA_ALL_MASK);
}

void usart_dma_disable(usart_reg_t *usart, usart_dma_mask_t dma_mask)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT(USART_DMA_VALID(dma_mask));
    usart->cr3 &= (uint16_t)(~(dma_mask & USART_DMA_ALL_MASK));
}

void usart_it_enable(usart_reg_t *usart, usart_it_mask_t it_mask)
{
    uint32_t cr1_bits;

    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT(USART_IT_VALID(it_mask));

    cr1_bits = it_mask & USART_CR1_IT_ALL_MASK;
    if (cr1_bits != 0UL) {
        usart->cr1 |= (uint16_t)cr1_bits;
    }
    if ((it_mask & USART_IT_LBD) != 0UL) {
        usart->cr2 |= USART_CR2_LBDIE_MASK;
    }
    if ((it_mask & USART_IT_ERR) != 0UL) {
        usart->cr3 |= USART_CR3_EIE_MASK;
    }
    if ((it_mask & USART_IT_CTS) != 0UL) {
        usart->cr3 |= USART_CR3_CTSIE_MASK;
    }
}

void usart_it_disable(usart_reg_t *usart, usart_it_mask_t it_mask)
{
    uint32_t cr1_bits;

    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT(USART_IT_VALID(it_mask));

    cr1_bits = it_mask & USART_CR1_IT_ALL_MASK;
    if (cr1_bits != 0UL) {
        usart->cr1 &= (uint16_t)(~cr1_bits);
    }
    if ((it_mask & USART_IT_LBD) != 0UL) {
        usart->cr2 &= (uint16_t)(~USART_CR2_LBDIE_MASK);
    }
    if ((it_mask & USART_IT_ERR) != 0UL) {
        usart->cr3 &= (uint16_t)(~USART_CR3_EIE_MASK);
    }
    if ((it_mask & USART_IT_CTS) != 0UL) {
        usart->cr3 &= (uint16_t)(~USART_CR3_CTSIE_MASK);
    }
}

bool usart_flag_get(const usart_reg_t *usart, usart_flag_mask_t flag)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT(USART_FLAG_VALID(flag));
    return (usart->sr & (uint16_t)flag) != 0U;
}

void usart_flag_clear(usart_reg_t *usart, usart_flag_mask_t flags)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT(USART_FLAG_VALID(flags));
    usart->sr = (uint16_t)(~flags);
}

bool usart_it_flag_get(const usart_reg_t *usart, usart_it_mask_t it_flag)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT(USART_IT_VALID(it_flag));

    if ((it_flag & USART_IT_RXNE) != 0UL) {
        return ((usart->cr1 & (uint16_t)USART_IT_RXNE) != 0U) &&
               ((usart->sr & (uint16_t)USART_FLAG_RXNE) != 0U);
    }
    if ((it_flag & USART_IT_TXE) != 0UL) {
        return ((usart->cr1 & (uint16_t)USART_IT_TXE) != 0U) &&
               ((usart->sr & (uint16_t)USART_FLAG_TXE) != 0U);
    }
    if ((it_flag & USART_IT_TC) != 0UL) {
        return ((usart->cr1 & (uint16_t)USART_IT_TC) != 0U) &&
               ((usart->sr & (uint16_t)USART_FLAG_TC) != 0U);
    }
    if ((it_flag & USART_IT_IDLE) != 0UL) {
        return ((usart->cr1 & (uint16_t)USART_IT_IDLE) != 0U) &&
               ((usart->sr & (uint16_t)USART_FLAG_IDLE) != 0U);
    }
    if ((it_flag & USART_IT_PE) != 0UL) {
        return ((usart->cr1 & (uint16_t)USART_IT_PE) != 0U) &&
               ((usart->sr & (uint16_t)USART_FLAG_PE) != 0U);
    }
    if ((it_flag & USART_IT_LBD) != 0UL) {
        return ((usart->cr2 & USART_CR2_LBDIE_MASK) != 0U) &&
               ((usart->sr & (uint16_t)USART_FLAG_LBD) != 0U);
    }
    if ((it_flag & USART_IT_CTS) != 0UL) {
        return ((usart->cr3 & USART_CR3_CTSIE_MASK) != 0U) &&
               ((usart->sr & (uint16_t)USART_FLAG_CTS) != 0U);
    }
    if ((it_flag & USART_IT_ERR) != 0UL) {
        return ((usart->cr3 & USART_CR3_EIE_MASK) != 0U) &&
               ((usart->sr & (uint16_t)USART_ERR_FLAGS_MASK) != 0U);
    }
    return false;
}

void usart_it_flag_clear(usart_reg_t *usart, usart_it_mask_t it_mask)
{
    uint16_t sr_clr = 0U;

    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT(USART_IT_VALID(it_mask));

    if ((it_mask & USART_IT_RXNE) != 0UL) {
        sr_clr |= (uint16_t)USART_FLAG_RXNE;
    }
    if ((it_mask & USART_IT_TC) != 0UL) {
        sr_clr |= (uint16_t)USART_FLAG_TC;
    }
    if ((it_mask & USART_IT_LBD) != 0UL) {
        sr_clr |= (uint16_t)USART_FLAG_LBD;
    }
    if ((it_mask & USART_IT_CTS) != 0UL) {
        sr_clr |= (uint16_t)USART_FLAG_CTS;
    }
    usart->sr = (uint16_t)(~sr_clr);
}

void usart_clock_cfg_default(usart_clock_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg != NULL) {
        cfg->enable         = false;
        cfg->idle_high      = false;
        cfg->second_edge    = false;
        cfg->last_bit_clock = false;
    }
}

void usart_clock_config(usart_reg_t *usart, const usart_clock_cfg_t *cfg)
{
    uint16_t bits;

    MH_ASSERT(USART_SYNC_INSTANCE_VALID(usart));
    MH_ASSERT(cfg != NULL);
    if (!USART_SYNC_INSTANCE_VALID(usart) || (cfg == NULL)) {
        return;
    }

    bits = (cfg->enable ? USART_CR2_CLKEN_MASK : 0U) |
           (cfg->idle_high ? USART_CR2_CPOL_MASK : 0U) |
           (cfg->second_edge ? USART_CR2_CPHA_MASK : 0U) |
           (cfg->last_bit_clock ? USART_CR2_LBCL_MASK : 0U);
    MH_REG_MOD(usart->cr2, USART_CR2_CLOCK_MASK, bits);
}

void usart_address_set(usart_reg_t *usart, uint8_t address)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT(address <= USART_CR2_ADD_MASK);
    if (address <= USART_CR2_ADD_MASK) {
        MH_REG_MOD(usart->cr2, USART_CR2_ADD_MASK, address);
    }
}

void usart_wakeup_set(usart_reg_t *usart, usart_wakeup_t source)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((source == USART_WAKEUP_IDLE_LINE) || (source == USART_WAKEUP_ADDRESS_MARK));
    if ((source == USART_WAKEUP_IDLE_LINE) || (source == USART_WAKEUP_ADDRESS_MARK)) {
        MH_REG_MOD(usart->cr1, USART_CR1_WAKE_MASK,
                   (source == USART_WAKEUP_ADDRESS_MARK) ? USART_CR1_WAKE_MASK : 0U);
    }
}

void usart_lin_break_length_set(usart_reg_t *usart, usart_lin_break_t length)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((length == USART_LIN_BREAK_10B) || (length == USART_LIN_BREAK_11B));
    if ((length == USART_LIN_BREAK_10B) || (length == USART_LIN_BREAK_11B)) {
        MH_REG_MOD(usart->cr2, USART_CR2_LBDL_MASK,
                   (length == USART_LIN_BREAK_11B) ? USART_CR2_LBDL_MASK : 0U);
    }
}

void usart_break_send(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    usart->cr1 |= USART_CR1_SBK_MASK;
}

void usart_guard_time_set(usart_reg_t *usart, uint8_t guard_time)
{
    MH_ASSERT(USART_SYNC_INSTANCE_VALID(usart));
    if (USART_SYNC_INSTANCE_VALID(usart)) {
        MH_REG_MOD(usart->gtpr, USART_GTPR_GT_MASK, (uint16_t)guard_time << USART_GTPR_GT_POS);
    }
}

void usart_prescaler_set(usart_reg_t *usart, uint8_t prescaler)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_REG_MOD(usart->gtpr, USART_GTPR_PSC_MASK, prescaler);
}

void usart_irda_power_set(usart_reg_t *usart, usart_irda_power_t power)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((power == USART_IRDA_NORMAL_POWER) || (power == USART_IRDA_LOW_POWER));
    if ((power == USART_IRDA_NORMAL_POWER) || (power == USART_IRDA_LOW_POWER)) {
        MH_REG_MOD(usart->cr3, USART_CR3_IRLP_MASK,
                   (power == USART_IRDA_LOW_POWER) ? USART_CR3_IRLP_MASK : 0U);
    }
}

void usart_receiver_wakeup_enable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    usart->cr1 |= USART_CR1_RWU_MASK;
}

void usart_receiver_wakeup_disable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    usart->cr1 &= (uint16_t)~USART_CR1_RWU_MASK;
}

void usart_lin_enable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    usart->cr2 |= USART_CR2_LINEN_MASK;
}

void usart_lin_disable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    usart->cr2 &= (uint16_t)~USART_CR2_LINEN_MASK;
}

void usart_smartcard_enable(usart_reg_t *usart)
{
    MH_ASSERT(USART_SYNC_INSTANCE_VALID(usart));
    if (USART_SYNC_INSTANCE_VALID(usart)) {
        usart->cr3 |= USART_CR3_SCEN_MASK;
    }
}

void usart_smartcard_disable(usart_reg_t *usart)
{
    MH_ASSERT(USART_SYNC_INSTANCE_VALID(usart));
    if (USART_SYNC_INSTANCE_VALID(usart)) {
        usart->cr3 &= (uint16_t)~USART_CR3_SCEN_MASK;
    }
}

void usart_smartcard_nack_enable(usart_reg_t *usart)
{
    MH_ASSERT(USART_SYNC_INSTANCE_VALID(usart));
    if (USART_SYNC_INSTANCE_VALID(usart)) {
        usart->cr3 |= USART_CR3_NACK_MASK;
    }
}

void usart_smartcard_nack_disable(usart_reg_t *usart)
{
    MH_ASSERT(USART_SYNC_INSTANCE_VALID(usart));
    if (USART_SYNC_INSTANCE_VALID(usart)) {
        usart->cr3 &= (uint16_t)~USART_CR3_NACK_MASK;
    }
}

void usart_half_duplex_enable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    usart->cr3 |= USART_CR3_HDSEL_MASK;
}

void usart_half_duplex_disable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    usart->cr3 &= (uint16_t)~USART_CR3_HDSEL_MASK;
}

void usart_oversampling8_enable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((usart->cr1 & USART_CR1_UE_MASK) == 0U);
    if ((usart->cr1 & USART_CR1_UE_MASK) == 0U) {
        usart->cr1 |= USART_CR1_OVER8_MASK;
    }
}

void usart_oversampling8_disable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((usart->cr1 & USART_CR1_UE_MASK) == 0U);
    if ((usart->cr1 & USART_CR1_UE_MASK) == 0U) {
        usart->cr1 &= (uint16_t)~USART_CR1_OVER8_MASK;
    }
}

void usart_one_bit_sampling_enable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    usart->cr3 |= USART_CR3_ONEBIT_MASK;
}

void usart_one_bit_sampling_disable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    usart->cr3 &= (uint16_t)~USART_CR3_ONEBIT_MASK;
}

void usart_irda_enable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    usart->cr3 |= USART_CR3_IREN_MASK;
}

void usart_irda_disable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    usart->cr3 &= (uint16_t)~USART_CR3_IREN_MASK;
}
