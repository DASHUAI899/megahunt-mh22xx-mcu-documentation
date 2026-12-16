/**
 * @file    bsp_i2c_eeprom.c
 * @brief   I2C EEPROM driver implementation (AT24C02 / ZD24C1M) for MH22xx.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "bsp_i2c_eeprom.h"

#define EEPROM_SHORT_TIMEOUT    (0x1000UL)
#define EEPROM_LONG_TIMEOUT     (0x10000UL)
#define EEPROM_HOST_OWN_ADDR    (0x0AU)

static bsp_eeprom_cfg_t s_ee_cfg = {
    I2C1, 400000UL, 0xA0U, 1U, 8U
};

static uint8_t eeprom_dev_addr(uint32_t mem_addr)
{
    if (s_ee_cfg.addr_bytes >= 2U) {
        return (uint8_t)(s_ee_cfg.dev_addr | (uint8_t)(((mem_addr >> 16U) & 0x01UL) << 1U));
    }
    return s_ee_cfg.dev_addr;
}

static mh_status_t eeprom_wait_event(uint32_t event, uint32_t timeout)
{
    while (!i2c_event_check(s_ee_cfg.i2c, event)) {
        if (timeout-- == 0UL) {
            return MH_ERR_TIMEOUT;
        }
    }
    return MH_OK;
}

static mh_status_t eeprom_wait_busy(void)
{
    uint32_t timeout = EEPROM_LONG_TIMEOUT;

    while (i2c_flag_get(s_ee_cfg.i2c, I2C_FLAG_BUSY)) {
        if (timeout-- == 0UL) {
            return MH_ERR_TIMEOUT;
        }
    }
    return MH_OK;
}

static mh_status_t eeprom_send_mem_addr(uint32_t addr)
{
    mh_status_t st;

    if (s_ee_cfg.addr_bytes >= 2U) {
        i2c_data_send(s_ee_cfg.i2c, (uint8_t)((addr >> 8U) & 0xFFU));
        st = eeprom_wait_event(I2C_EVENT_MASTER_BYTE_TRANSMITTED, EEPROM_SHORT_TIMEOUT);
        if (st != MH_OK) {
            return st;
        }
    }

    i2c_data_send(s_ee_cfg.i2c, (uint8_t)(addr & 0xFFU));
    return eeprom_wait_event(I2C_EVENT_MASTER_BYTE_TRANSMITTED, EEPROM_SHORT_TIMEOUT);
}

static mh_status_t eeprom_page_write(uint32_t addr, const uint8_t *buf, uint16_t len)
{
    mh_status_t st;
    uint16_t    i;

    st = eeprom_wait_busy();
    if (st != MH_OK) {
        return st;
    }

    i2c_start_generate(s_ee_cfg.i2c);
    st = eeprom_wait_event(I2C_EVENT_MASTER_MODE_SELECT, EEPROM_SHORT_TIMEOUT);
    if (st != MH_OK) {
        return st;
    }

    i2c_7bit_addr_send(s_ee_cfg.i2c, eeprom_dev_addr(addr), I2C_DIR_TX);
    st = eeprom_wait_event(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED, EEPROM_SHORT_TIMEOUT);
    if (st != MH_OK) {
        return st;
    }

    st = eeprom_send_mem_addr(addr);
    if (st != MH_OK) {
        return st;
    }

    for (i = 0U; i < len; i++) {
        i2c_data_send(s_ee_cfg.i2c, buf[i]);
        st = eeprom_wait_event(I2C_EVENT_MASTER_BYTE_TRANSMITTED, EEPROM_SHORT_TIMEOUT);
        if (st != MH_OK) {
            i2c_stop_generate(s_ee_cfg.i2c);
            return st;
        }
    }

    i2c_stop_generate(s_ee_cfg.i2c);
    return bsp_eeprom_wait_ready(addr);
}

static mh_status_t eeprom_read_chunk(uint32_t addr, uint8_t *buf, uint32_t len)
{
    mh_status_t st;
    uint8_t     dev = eeprom_dev_addr(addr);

    st = eeprom_wait_busy();
    if (st != MH_OK) {
        return st;
    }

    i2c_start_generate(s_ee_cfg.i2c);
    st = eeprom_wait_event(I2C_EVENT_MASTER_MODE_SELECT, EEPROM_SHORT_TIMEOUT);
    if (st != MH_OK) {
        return st;
    }

    i2c_7bit_addr_send(s_ee_cfg.i2c, dev, I2C_DIR_TX);
    st = eeprom_wait_event(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED, EEPROM_SHORT_TIMEOUT);
    if (st != MH_OK) {
        return st;
    }

    st = eeprom_send_mem_addr(addr);
    if (st != MH_OK) {
        return st;
    }

    i2c_start_generate(s_ee_cfg.i2c);
    st = eeprom_wait_event(I2C_EVENT_MASTER_MODE_SELECT, EEPROM_SHORT_TIMEOUT);
    if (st != MH_OK) {
        return st;
    }

    i2c_7bit_addr_send(s_ee_cfg.i2c, dev, I2C_DIR_RX);
    st = eeprom_wait_event(I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED, EEPROM_SHORT_TIMEOUT);
    if (st != MH_OK) {
        return st;
    }

    while (len > 0UL) {
        if (len == 1UL) {
            i2c_ack_disable(s_ee_cfg.i2c);
            i2c_stop_generate(s_ee_cfg.i2c);
        }
        st = eeprom_wait_event(I2C_EVENT_MASTER_BYTE_RECEIVED, EEPROM_SHORT_TIMEOUT);
        if (st != MH_OK) {
            i2c_ack_enable(s_ee_cfg.i2c);
            return st;
        }
        *buf++ = i2c_data_recv(s_ee_cfg.i2c);
        len--;
    }

    i2c_ack_enable(s_ee_cfg.i2c);
    return MH_OK;
}

void bsp_eeprom_init(const bsp_eeprom_cfg_t *cfg)
{
    gpio_cfg_t gpio_cfg;
    i2c_cfg_t  i2c_cfg;

    if (cfg != NULL) {
        s_ee_cfg = *cfg;
    }

    /* MH22xx EVB I2C1 remapped to PB8 (SCL) / PB9 (SDA) */
    rcc_apb1_clock_enable(RCC_APB1_I2C1);
    rcc_apb2_clock_enable(RCC_APB2_GPIOB | RCC_APB2_AFIO);
    gpio_remap_enable(GPIO_REMAP_I2C1);

    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_8 | GPIO_PIN_9;
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_cfg.mode  = GPIO_MODE_AF_OD;
    gpio_init(GPIOB, &gpio_cfg);

    i2c_cfg_default(&i2c_cfg);
    i2c_cfg.mode        = I2C_MODE_I2C;
    i2c_cfg.duty_cycle  = I2C_DUTY_16_9;
    i2c_cfg.own_addr1   = EEPROM_HOST_OWN_ADDR;
    i2c_cfg.ack_enable  = true;
    i2c_cfg.addr_mode   = I2C_ADDR_7BIT;
    i2c_cfg.clock_speed = s_ee_cfg.clock_hz;
    i2c_init(s_ee_cfg.i2c, &i2c_cfg);
    i2c_enable(s_ee_cfg.i2c);
}

mh_status_t bsp_eeprom_wait_ready(uint32_t addr)
{
    uint32_t timeout = EEPROM_LONG_TIMEOUT;
    uint8_t  dev     = eeprom_dev_addr(addr);

    while (timeout-- > 0UL) {
        i2c_start_generate(s_ee_cfg.i2c);
        if (eeprom_wait_event(I2C_EVENT_MASTER_MODE_SELECT, EEPROM_SHORT_TIMEOUT) != MH_OK) {
            continue;
        }
        i2c_7bit_addr_send(s_ee_cfg.i2c, dev, I2C_DIR_TX);

        while (timeout > 0UL) {
            if (i2c_flag_get(s_ee_cfg.i2c, I2C_FLAG_ADDR)) {
                (void)s_ee_cfg.i2c->sr1;
                (void)s_ee_cfg.i2c->sr2;
                i2c_stop_generate(s_ee_cfg.i2c);
                return MH_OK;
            }
            if (i2c_flag_get(s_ee_cfg.i2c, I2C_FLAG_AF)) {
                i2c_flag_clear(s_ee_cfg.i2c, I2C_FLAG_AF);
                i2c_stop_generate(s_ee_cfg.i2c);
                break;
            }
            timeout--;
        }
    }

    return MH_ERR_TIMEOUT;
}

mh_status_t bsp_eeprom_write(uint32_t addr, const uint8_t *buf, uint32_t len)
{
    uint16_t page = (s_ee_cfg.page_size > 0U) ? s_ee_cfg.page_size : 8U;

    if ((buf == NULL) || (len == 0UL)) {
        return MH_ERR_PARAM;
    }

    while (len > 0UL) {
        uint16_t page_rem = (uint16_t)(page - (addr % page));
        uint16_t chunk    = (len < page_rem) ? (uint16_t)len : page_rem;
        mh_status_t st    = eeprom_page_write(addr, buf, chunk);
        if (st != MH_OK) {
            return st;
        }
        addr += chunk;
        buf  += chunk;
        len  -= chunk;
    }

    return MH_OK;
}

mh_status_t bsp_eeprom_read(uint32_t addr, uint8_t *buf, uint32_t len)
{
    if ((buf == NULL) || (len == 0UL)) {
        return MH_ERR_PARAM;
    }

    /* Split at 64 KB block boundaries for >64 KB EEPROMs (e.g. ZD24C1M) */
    while (len > 0UL) {
        uint32_t blk_rem = 0x10000UL - (addr & 0xFFFFUL);
        uint32_t chunk   = (len < blk_rem) ? len : blk_rem;
        mh_status_t st   = eeprom_read_chunk(addr, buf, chunk);
        if (st != MH_OK) {
            return st;
        }
        addr += chunk;
        buf  += chunk;
        len  -= chunk;
    }

    return MH_OK;
}
