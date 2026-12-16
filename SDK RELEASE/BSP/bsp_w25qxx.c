/**
 * @file    bsp_w25qxx.c
 * @brief   W25Qxx SPI NOR Flash driver implementation for MH22xx.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "bsp_w25qxx.h"
#include "bsp_delay.h"

#define W25QXX_CS_PORT      GPIOA
#define W25QXX_CS_PIN       GPIO_PIN_4
#define W25QXX_SPI_TIMEOUT  (200U)

static uint8_t s_sector_buf[W25QXX_SECTOR_SIZE];

static inline void w25qxx_cs_low(void)
{
    gpio_pin_reset(W25QXX_CS_PORT, W25QXX_CS_PIN);
}

static inline void w25qxx_cs_high(void)
{
    gpio_pin_set(W25QXX_CS_PORT, W25QXX_CS_PIN);
}

static uint8_t spi1_xfer_byte(uint8_t tx_data)
{
    uint16_t retry = 0U;

    while (!spi_flag_get(SPI1, SPI_FLAG_TXE)) {
        if (++retry > W25QXX_SPI_TIMEOUT) {
            return 0U;
        }
    }
    spi_data_send(SPI1, tx_data);

    retry = 0U;
    while (!spi_flag_get(SPI1, SPI_FLAG_RXNE)) {
        if (++retry > W25QXX_SPI_TIMEOUT) {
            return 0U;
        }
    }
    return (uint8_t)spi_data_recv(SPI1);
}

static void spi1_bus_init(void)
{
    gpio_cfg_t gpio_cfg;
    spi_cfg_t  spi_cfg;

    rcc_apb2_clock_enable(RCC_APB2_GPIOA | RCC_APB2_SPI1);

    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7;
    gpio_cfg.mode  = GPIO_MODE_AF_PP;
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_init(GPIOA, &gpio_cfg);

    spi_cfg_default(&spi_cfg);
    spi_cfg.dir       = SPI_DIR_2LINES_FULL_DUPLEX;
    spi_cfg.mode      = SPI_MODE_MASTER;
    spi_cfg.data_size = SPI_DATA_SIZE_8B;
    spi_cfg.cpol      = SPI_CPOL_HIGH;
    spi_cfg.cpha      = SPI_CPHA_2EDGE;
    spi_cfg.nss       = SPI_NSS_SOFT;
    spi_cfg.baud_div  = SPI_BAUD_DIV8;
    spi_cfg.first_bit = SPI_FIRST_BIT_MSB;
    spi_cfg.crc_poly  = 7U;
    spi_init(SPI1, &spi_cfg);
    spi_enable(SPI1);

    (void)spi1_xfer_byte(0xFFU);
}

static void w25qxx_write_page(const uint8_t *buf, uint32_t addr, uint16_t len)
{
    uint16_t i;

    w25qxx_write_enable();
    w25qxx_cs_low();
    (void)spi1_xfer_byte(W25QXX_CMD_PAGE_PROGRAM);
    (void)spi1_xfer_byte((uint8_t)(addr >> 16U));
    (void)spi1_xfer_byte((uint8_t)(addr >> 8U));
    (void)spi1_xfer_byte((uint8_t)addr);
    for (i = 0U; i < len; i++) {
        (void)spi1_xfer_byte(buf[i]);
    }
    w25qxx_cs_high();
    w25qxx_wait_busy();
}

void w25qxx_init(void)
{
    gpio_cfg_t gpio_cfg;

    rcc_apb2_clock_enable(RCC_APB2_GPIOA);

    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = W25QXX_CS_PIN;
    gpio_cfg.mode  = GPIO_MODE_OUT_PP;
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_init(W25QXX_CS_PORT, &gpio_cfg);
    w25qxx_cs_high();

    spi1_bus_init();
}

uint8_t w25qxx_read_sr(void)
{
    uint8_t sr;

    w25qxx_cs_low();
    (void)spi1_xfer_byte(W25QXX_CMD_READ_STATUS_REG);
    sr = spi1_xfer_byte(0xFFU);
    w25qxx_cs_high();
    return sr;
}

void w25qxx_write_sr(uint8_t sr)
{
    w25qxx_cs_low();
    (void)spi1_xfer_byte(W25QXX_CMD_WRITE_STATUS_REG);
    (void)spi1_xfer_byte(sr);
    w25qxx_cs_high();
}

void w25qxx_write_enable(void)
{
    w25qxx_cs_low();
    (void)spi1_xfer_byte(W25QXX_CMD_WRITE_ENABLE);
    w25qxx_cs_high();
}

void w25qxx_write_disable(void)
{
    w25qxx_cs_low();
    (void)spi1_xfer_byte(W25QXX_CMD_WRITE_DISABLE);
    w25qxx_cs_high();
}

void w25qxx_wait_busy(void)
{
    while ((w25qxx_read_sr() & 0x01U) != 0U) {
    }
}

uint16_t w25qxx_read_id(void)
{
    uint16_t id;

    w25qxx_cs_low();
    (void)spi1_xfer_byte(W25QXX_CMD_MANUFACT_DEVICE_ID);
    (void)spi1_xfer_byte(0x00U);
    (void)spi1_xfer_byte(0x00U);
    (void)spi1_xfer_byte(0x00U);
    id  = (uint16_t)((uint16_t)spi1_xfer_byte(0xFFU) << 8U);
    id |= (uint16_t)spi1_xfer_byte(0xFFU);
    w25qxx_cs_high();
    return id;
}

void w25qxx_read(uint8_t *buf, uint32_t addr, uint16_t len)
{
    uint16_t i;

    w25qxx_cs_low();
    (void)spi1_xfer_byte(W25QXX_CMD_READ_DATA);
    (void)spi1_xfer_byte((uint8_t)(addr >> 16U));
    (void)spi1_xfer_byte((uint8_t)(addr >> 8U));
    (void)spi1_xfer_byte((uint8_t)addr);
    for (i = 0U; i < len; i++) {
        buf[i] = spi1_xfer_byte(0xFFU);
    }
    w25qxx_cs_high();
}

void w25qxx_write_no_check(const uint8_t *buf, uint32_t addr, uint16_t len)
{
    uint16_t page_rem = (uint16_t)(W25QXX_PAGE_SIZE - (addr % W25QXX_PAGE_SIZE));

    if (len < page_rem) {
        page_rem = len;
    }

    while (len > 0U) {
        w25qxx_write_page(buf, addr, page_rem);
        if (len == page_rem) {
            break;
        }
        buf  += page_rem;
        addr += page_rem;
        len  -= page_rem;
        page_rem = (len > W25QXX_PAGE_SIZE) ? W25QXX_PAGE_SIZE : len;
    }
}

void w25qxx_write(const uint8_t *buf, uint32_t addr, uint16_t len)
{
    uint32_t sec_idx = addr / W25QXX_SECTOR_SIZE;
    uint16_t sec_off = (uint16_t)(addr % W25QXX_SECTOR_SIZE);
    uint16_t sec_rem = (uint16_t)(W25QXX_SECTOR_SIZE - sec_off);
    uint16_t i;

    if (len < sec_rem) {
        sec_rem = len;
    }

    while (len > 0U) {
        w25qxx_read(s_sector_buf, sec_idx * W25QXX_SECTOR_SIZE, W25QXX_SECTOR_SIZE);
        for (i = 0U; i < sec_rem; i++) {
            if (s_sector_buf[sec_off + i] != 0xFFU) {
                break;
            }
        }

        if (i < sec_rem) {
            w25qxx_erase_sector(sec_idx);
            for (i = 0U; i < sec_rem; i++) {
                s_sector_buf[sec_off + i] = buf[i];
            }
            w25qxx_write_no_check(s_sector_buf, sec_idx * W25QXX_SECTOR_SIZE, W25QXX_SECTOR_SIZE);
        } else {
            w25qxx_write_no_check(buf, addr, sec_rem);
        }

        if (len == sec_rem) {
            break;
        }
        sec_idx++;
        sec_off = 0U;
        buf  += sec_rem;
        addr += sec_rem;
        len  -= sec_rem;
        sec_rem = (len > W25QXX_SECTOR_SIZE) ? W25QXX_SECTOR_SIZE : len;
    }
}

void w25qxx_erase_chip(void)
{
    w25qxx_write_enable();
    w25qxx_wait_busy();
    w25qxx_cs_low();
    (void)spi1_xfer_byte(W25QXX_CMD_CHIP_ERASE);
    w25qxx_cs_high();
    w25qxx_wait_busy();
}

void w25qxx_erase_sector(uint32_t sector_idx)
{
    uint32_t addr = sector_idx * W25QXX_SECTOR_SIZE;

    w25qxx_write_enable();
    w25qxx_wait_busy();
    w25qxx_cs_low();
    (void)spi1_xfer_byte(W25QXX_CMD_SECTOR_ERASE);
    (void)spi1_xfer_byte((uint8_t)(addr >> 16U));
    (void)spi1_xfer_byte((uint8_t)(addr >> 8U));
    (void)spi1_xfer_byte((uint8_t)addr);
    w25qxx_cs_high();
    w25qxx_wait_busy();
}

void w25qxx_power_down(void)
{
    w25qxx_cs_low();
    (void)spi1_xfer_byte(W25QXX_CMD_POWER_DOWN);
    w25qxx_cs_high();
    delay_us(3U);
}

void w25qxx_wakeup(void)
{
    w25qxx_cs_low();
    (void)spi1_xfer_byte(W25QXX_CMD_RELEASE_POWER_DOWN);
    w25qxx_cs_high();
    delay_us(3U);
}
