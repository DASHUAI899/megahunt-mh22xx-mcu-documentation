/**
 * @file    mh22xx_i2c.c
 * @brief   I2C peripheral driver implementation for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#include "mh22xx_i2c.h"
#include "mh22xx_rcc.h"

#define I2C_CR1_PE_MASK        (0x0001U)
#define I2C_CR1_CFG_MASK       (0x040AU)
#define I2C_CR1_START_MASK     (0x0100U)
#define I2C_CR1_STOP_MASK      (0x0200U)
#define I2C_CR1_ACK_MASK       (0x0400U)
#define I2C_CR1_SWRST_MASK     (0x8000U)

#define I2C_CR2_FREQ_MASK      (0x003FU)
#define I2C_CR2_DMAEN_MASK     (0x0800U)
#define I2C_IT_ALL_MASK        (I2C_IT_ERR | I2C_IT_EVT | I2C_IT_BUF)

#define I2C_TRISE_MAX          (0x003FU)
#define I2C_CCR_DIV_MIN_SM     (4UL)
#define I2C_CCR_DIV_MAX        (0x0FFFUL)
#define I2C_CCR_FS_MASK        (0x8000U)
#define I2C_SM_MAX_SPEED_HZ    (100000UL)

#define I2C_ADDR_RW_BIT        (0x01U)
#define I2C_SR2_FLAG_SEL       (0x10000000UL)
#define I2C_EVENT_MASK         (0x00FFFFFFUL)
#define I2C_FLAG_VALUE_MASK    (0x0000FFFFUL)
#define I2C_SR1_CLEARABLE_MASK (I2C_FLAG_BERR | I2C_FLAG_ARLO | I2C_FLAG_AF | I2C_FLAG_OVR | \
                               I2C_FLAG_PECERR | I2C_FLAG_TIMEOUT | I2C_FLAG_SMBALERT)
#define I2C_SR1_EVENT_MASK     (I2C_FLAG_SB | I2C_FLAG_ADDR | I2C_FLAG_BTF | \
                               I2C_FLAG_ADD10 | I2C_FLAG_STOPF)
#define I2C_CR1_ENARP_MASK     ((uint16_t)MH_BIT(4U))
#define I2C_CR1_ENPEC_MASK     ((uint16_t)MH_BIT(5U))
#define I2C_CR1_ENGC_MASK      ((uint16_t)MH_BIT(6U))
#define I2C_CR1_NOSTRETCH_MASK ((uint16_t)MH_BIT(7U))
#define I2C_CR1_POS_MASK       ((uint16_t)MH_BIT(11U))
#define I2C_CR1_PEC_MASK       ((uint16_t)MH_BIT(12U))
#define I2C_CR1_ALERT_MASK     ((uint16_t)MH_BIT(13U))
#define I2C_CR2_LAST_MASK      ((uint16_t)MH_BIT(12U))
#define I2C_OAR2_ENDUAL_MASK   ((uint16_t)MH_BIT(0U))
#define I2C_OAR2_ADD2_POS      (1U)
#define I2C_OAR2_ADD2_MASK     (0x7FU << I2C_OAR2_ADD2_POS)
#define I2C_SR2_PEC_POS        (8U)

void i2c_deinit(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));

    if (i2c == I2C1) {
        rcc_apb1_reset_enable(RCC_APB1_I2C1);
        rcc_apb1_reset_disable(RCC_APB1_I2C1);
    } else if (i2c == I2C2) {
        rcc_apb1_reset_enable(RCC_APB1_I2C2);
        rcc_apb1_reset_disable(RCC_APB1_I2C2);
    }
}

void i2c_cfg_default(i2c_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->clock_speed = I2C_SM_MAX_SPEED_HZ;
    cfg->mode        = I2C_MODE_I2C;
    cfg->duty_cycle  = I2C_DUTY_2;
    cfg->own_addr1   = 0U;
    cfg->ack_enable  = true;
    cfg->addr_mode   = I2C_ADDR_7BIT;
}

void i2c_init(i2c_reg_t *i2c, const i2c_cfg_t *cfg)
{
    rcc_clocks_t clocks;
    uint32_t     pclk1;
    uint16_t     freq_mhz;
    uint16_t     ccr;

    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(cfg != NULL);
    if ((i2c == NULL) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(I2C_CLOCK_SPEED_VALID(cfg->clock_speed));
    MH_ASSERT(I2C_MODE_VALID(cfg->mode));
    MH_ASSERT(I2C_DUTY_VALID(cfg->duty_cycle));
    MH_ASSERT(I2C_ADDR_MODE_VALID(cfg->addr_mode));
    if (cfg->clock_speed == 0UL) {
        return;
    }

    rcc_clocks_get(&clocks);
    pclk1    = clocks.pclk1;
    freq_mhz = (uint16_t)(pclk1 / 1000000UL);
    if (freq_mhz > I2C_CR2_FREQ_MASK) {
        freq_mhz = I2C_CR2_FREQ_MASK;
    }

    /* Configure peripheral input clock frequency (6-bit FREQ field) */
    i2c->cr2 = (uint16_t)((i2c->cr2 & (uint16_t)(~I2C_CR2_FREQ_MASK)) | freq_mhz);

    /* Disable peripheral to configure CCR and TRISE */
    i2c->cr1 &= (uint16_t)(~I2C_CR1_PE_MASK);

    if (cfg->clock_speed <= I2C_SM_MAX_SPEED_HZ) {
        uint32_t res   = pclk1 / (cfg->clock_speed * 2UL);
        uint16_t trise = (uint16_t)(freq_mhz + 1U);
        if (res < I2C_CCR_DIV_MIN_SM) {
            res = I2C_CCR_DIV_MIN_SM;
        } else if (res > I2C_CCR_DIV_MAX) {
            res = I2C_CCR_DIV_MAX;
        }
        if (trise > I2C_TRISE_MAX) {
            trise = I2C_TRISE_MAX;
        }
        ccr        = (uint16_t)res;
        i2c->trise = trise;
    } else {
        uint32_t res;
        uint16_t trise = (uint16_t)(((freq_mhz * 300U) / 1000U) + 1U);
        if (cfg->duty_cycle == I2C_DUTY_2) {
            res = pclk1 / (cfg->clock_speed * 3UL);
        } else {
            res = pclk1 / (cfg->clock_speed * 25UL);
        }
        if (res == 0UL) {
            res = 1UL;
        } else if (res > I2C_CCR_DIV_MAX) {
            res = I2C_CCR_DIV_MAX;
        }
        if (trise > I2C_TRISE_MAX) {
            trise = I2C_TRISE_MAX;
        }
        ccr        = (uint16_t)(res | I2C_CCR_FS_MASK | (uint16_t)cfg->duty_cycle);
        i2c->trise = trise;
    }

    i2c->ccr  = ccr;
    i2c->cr1  = (uint16_t)((i2c->cr1 & (uint16_t)(~I2C_CR1_CFG_MASK)) | (uint16_t)cfg->mode |
                           (cfg->ack_enable ? I2C_CR1_ACK_MASK : 0U) | I2C_CR1_PE_MASK);
    i2c->oar1 = (uint16_t)((uint16_t)cfg->addr_mode | cfg->own_addr1);
}

void i2c_enable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 |= I2C_CR1_PE_MASK;
}

void i2c_disable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 &= (uint16_t)(~I2C_CR1_PE_MASK);
}

void i2c_start_generate(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 |= I2C_CR1_START_MASK;
}

void i2c_start_clear(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 &= (uint16_t)~I2C_CR1_START_MASK;
}

void i2c_stop_generate(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 |= I2C_CR1_STOP_MASK;
}

void i2c_stop_clear(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 &= (uint16_t)~I2C_CR1_STOP_MASK;
}

void i2c_ack_enable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 |= I2C_CR1_ACK_MASK;
}

void i2c_ack_disable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 &= (uint16_t)(~I2C_CR1_ACK_MASK);
}

void i2c_sw_reset_enable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 |= I2C_CR1_SWRST_MASK;
}

void i2c_sw_reset_disable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 &= (uint16_t)(~I2C_CR1_SWRST_MASK);
}

void i2c_7bit_addr_send(i2c_reg_t *i2c, uint8_t addr, i2c_dir_t dir)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(I2C_DIR_VALID(dir));
    if (dir == I2C_DIR_RX) {
        i2c->dr = (uint16_t)(addr | I2C_ADDR_RW_BIT);
    } else {
        i2c->dr = (uint16_t)(addr & (uint8_t)(~I2C_ADDR_RW_BIT));
    }
}

void i2c_data_send(i2c_reg_t *i2c, uint8_t data)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->dr = (uint16_t)data;
}

uint8_t i2c_data_recv(const i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    return (uint8_t)i2c->dr;
}

void i2c_dma_enable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr2 |= I2C_CR2_DMAEN_MASK;
}

void i2c_dma_disable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr2 &= (uint16_t)(~I2C_CR2_DMAEN_MASK);
}

void i2c_it_enable(i2c_reg_t *i2c, i2c_it_mask_t it_mask)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(I2C_IT_VALID(it_mask));
    i2c->cr2 |= (uint16_t)(it_mask & I2C_IT_ALL_MASK);
}

void i2c_it_disable(i2c_reg_t *i2c, i2c_it_mask_t it_mask)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(I2C_IT_VALID(it_mask));
    i2c->cr2 &= (uint16_t)(~(it_mask & I2C_IT_ALL_MASK));
}

bool i2c_event_check(const i2c_reg_t *i2c, i2c_event_t event)
{
    MH_ASSERT(I2C_EVENT_VALID(event));
    return (i2c_event_get(i2c) & event) == event;
}

bool i2c_flag_get(const i2c_reg_t *i2c, i2c_flag_mask_t flag)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(I2C_FLAG_VALID(flag));

    if ((flag & I2C_SR2_FLAG_SEL) != 0UL) {
        return (i2c->sr2 & (uint16_t)(flag & I2C_FLAG_VALUE_MASK)) != 0U;
    }
    return (i2c->sr1 & (uint16_t)(flag & I2C_FLAG_VALUE_MASK)) != 0U;
}

void i2c_flag_clear(i2c_reg_t *i2c, i2c_flag_mask_t flags)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(I2C_FLAG_VALID(flags));
    if (((flags & I2C_SR2_FLAG_SEL) == 0UL) && ((flags & I2C_SR1_CLEARABLE_MASK) != 0UL)) {
        i2c->sr1 = (uint16_t)~(flags & I2C_SR1_CLEARABLE_MASK);
    }
}

void i2c_own_addr2_set(i2c_reg_t *i2c, uint8_t address)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(address <= 0x7FU);
    if (address <= 0x7FU) {
        MH_REG_MOD(i2c->oar2, I2C_OAR2_ADD2_MASK, (uint16_t)address << I2C_OAR2_ADD2_POS);
    }
}

void i2c_receive_position_set(i2c_reg_t *i2c, i2c_rx_position_t position)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT((position == I2C_RX_POSITION_CURRENT) || (position == I2C_RX_POSITION_NEXT));
    if ((position == I2C_RX_POSITION_CURRENT) || (position == I2C_RX_POSITION_NEXT)) {
        MH_REG_MOD(i2c->cr1, I2C_CR1_POS_MASK,
                   (position == I2C_RX_POSITION_NEXT) ? I2C_CR1_POS_MASK : 0U);
    }
}

void i2c_smbus_alert_set(i2c_reg_t *i2c, bool asserted)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_REG_MOD(i2c->cr1, I2C_CR1_ALERT_MASK, asserted ? I2C_CR1_ALERT_MASK : 0U);
}

uint8_t i2c_pec_get(const i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    return (uint8_t)(i2c->sr2 >> I2C_SR2_PEC_POS);
}

i2c_event_t i2c_event_get(const i2c_reg_t *i2c)
{
    uint32_t sr1;
    uint32_t sr2;

    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    sr1 = (uint32_t)i2c->sr1;
    sr2 = (uint32_t)i2c->sr2;
    return (sr1 | (sr2 << 16U)) & I2C_EVENT_MASK;
}

bool i2c_it_flag_get(const i2c_reg_t *i2c, i2c_flag_mask_t flags)
{
    uint16_t enabled;
    uint32_t pending;

    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT((flags != 0UL) && ((flags & ~I2C_FLAG_SR1_ALL_MASK) == 0UL));
    if ((flags & ~I2C_FLAG_SR1_ALL_MASK) != 0UL) {
        return false;
    }

    enabled = i2c->cr2;
    pending = (uint32_t)i2c->sr1 & flags;
    return (((enabled & I2C_IT_ERR) != 0U) && ((pending & I2C_SR1_CLEARABLE_MASK) != 0UL)) ||
           (((enabled & I2C_IT_EVT) != 0U) && ((pending & I2C_SR1_EVENT_MASK) != 0UL)) ||
           (((enabled & (I2C_IT_EVT | I2C_IT_BUF)) == (I2C_IT_EVT | I2C_IT_BUF)) &&
            ((pending & (I2C_FLAG_TXE | I2C_FLAG_RXNE)) != 0UL));
}

void i2c_it_flag_clear(i2c_reg_t *i2c, i2c_flag_mask_t flags)
{
    i2c_flag_clear(i2c, flags);
}

void i2c_dma_last_enable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr2 |= I2C_CR2_LAST_MASK;
}

void i2c_dma_last_disable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr2 &= (uint16_t)~I2C_CR2_LAST_MASK;
}

void i2c_dual_addr_enable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->oar2 |= I2C_OAR2_ENDUAL_MASK;
}

void i2c_dual_addr_disable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->oar2 &= (uint16_t)~I2C_OAR2_ENDUAL_MASK;
}

void i2c_general_call_enable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 |= I2C_CR1_ENGC_MASK;
}

void i2c_general_call_disable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 &= (uint16_t)~I2C_CR1_ENGC_MASK;
}

void i2c_clock_stretch_enable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 &= (uint16_t)~I2C_CR1_NOSTRETCH_MASK;
}

void i2c_clock_stretch_disable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 |= I2C_CR1_NOSTRETCH_MASK;
}

void i2c_pec_transfer_enable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 |= I2C_CR1_PEC_MASK;
}

void i2c_pec_transfer_disable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 &= (uint16_t)~I2C_CR1_PEC_MASK;
}

void i2c_pec_enable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 |= I2C_CR1_ENPEC_MASK;
}

void i2c_pec_disable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 &= (uint16_t)~I2C_CR1_ENPEC_MASK;
}

void i2c_arp_enable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 |= I2C_CR1_ENARP_MASK;
}

void i2c_arp_disable(i2c_reg_t *i2c)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    i2c->cr1 &= (uint16_t)~I2C_CR1_ENARP_MASK;
}

uint16_t i2c_reg_read(const i2c_reg_t *i2c, i2c_reg_id_t reg)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(I2C_REG_ID_VALID(reg));

    switch (reg) {
    case I2C_REG_CR1:
        return i2c->cr1;
    case I2C_REG_CR2:
        return i2c->cr2;
    case I2C_REG_OAR1:
        return i2c->oar1;
    case I2C_REG_OAR2:
        return i2c->oar2;
    case I2C_REG_DR:
        return i2c->dr;
    case I2C_REG_SR1:
        return i2c->sr1;
    case I2C_REG_SR2:
        return i2c->sr2;
    case I2C_REG_CCR:
        return i2c->ccr;
    case I2C_REG_TRISE:
        return i2c->trise;
    default:
        return 0U;
    }
}

void i2c_fast_mode_duty_set(i2c_reg_t *i2c, i2c_duty_t duty)
{
    MH_ASSERT(I2C_INSTANCE_VALID(i2c));
    MH_ASSERT(I2C_DUTY_VALID(duty));
    if (duty == I2C_DUTY_16_9) {
        i2c->ccr |= (uint16_t)I2C_DUTY_16_9;
    } else {
        i2c->ccr &= (uint16_t)(~I2C_DUTY_16_9);
    }
}
