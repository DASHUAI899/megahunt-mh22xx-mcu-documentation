/**
 * @file    mh22xx_spi.c
 * @brief   SPI and I2S peripheral driver implementation for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#include "mh22xx_spi.h"
#include "mh22xx_rcc.h"

#define SPI_CR1_CFG_KEEP_MASK (0x3040U)
#define SPI_CR1_SPE_MASK      (0x0040U)
#define SPI_CR1_SSI_MASK      (0x0100U)
#define SPI_CR1_DFF_MASK      (0x0800U)
#define SPI_CR1_CRCNEXT_MASK  ((uint16_t)MH_BIT(12U))
#define SPI_CR1_CRCEN_MASK    ((uint16_t)MH_BIT(13U))
#define SPI_CR1_BIDIOE_MASK   ((uint16_t)MH_BIT(14U))
#define SPI_CR2_SSOE_MASK     (0x0004U)

#define SPI_DMA_ALL_MASK      (SPI_DMA_RX | SPI_DMA_TX)
#define SPI_IT_ALL_MASK       (SPI_IT_ERR | SPI_IT_RXNE | SPI_IT_TXE)

#define SPI_I2SCFGR_KEEP_MASK (0xF040U)
#define SPI_I2SCFGR_I2SE_MASK (0x0400U)
#define SPI_I2SCFGR_I2SMOD    (0x0800U)
#define SPI_I2SPR_DEFAULT     (0x0002U)
#define SPI_I2SPR_ODD_POS     (8U)
#define SPI_I2SPR_MCKOE_MASK  (0x0200U)
#define SPI_I2SPR_DIV_MIN     (2U)
#define SPI_I2SPR_DIV_MAX     (0xFFU)

void spi_deinit(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));

    if (spi == SPI1) {
        rcc_apb2_reset_enable(RCC_APB2_SPI1);
        rcc_apb2_reset_disable(RCC_APB2_SPI1);
    } else if (spi == SPI2) {
        rcc_apb1_reset_enable(RCC_APB1_SPI2);
        rcc_apb1_reset_disable(RCC_APB1_SPI2);
    } else if (spi == SPI3) {
        rcc_apb1_reset_enable(RCC_APB1_SPI3);
        rcc_apb1_reset_disable(RCC_APB1_SPI3);
    }
}

void spi_cfg_default(spi_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->dir       = SPI_DIR_2LINES_FULL_DUPLEX;
    cfg->mode      = SPI_MODE_SLAVE;
    cfg->data_size = SPI_DATA_SIZE_8B;
    cfg->cpol      = SPI_CPOL_LOW;
    cfg->cpha      = SPI_CPHA_1EDGE;
    cfg->nss       = SPI_NSS_HARD;
    cfg->baud_div  = SPI_BAUD_DIV2;
    cfg->first_bit = SPI_FIRST_BIT_MSB;
    cfg->crc_poly  = 7U;
}

void spi_init(spi_reg_t *spi, const spi_cfg_t *cfg)
{
    uint16_t cr1;

    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(cfg != NULL);
    if ((spi == NULL) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(SPI_DIR_VALID(cfg->dir));
    MH_ASSERT(SPI_MODE_VALID(cfg->mode));
    MH_ASSERT(SPI_DATA_SIZE_VALID(cfg->data_size));
    MH_ASSERT(SPI_CPOL_VALID(cfg->cpol));
    MH_ASSERT(SPI_CPHA_VALID(cfg->cpha));
    MH_ASSERT(SPI_NSS_VALID(cfg->nss));
    MH_ASSERT(SPI_BAUD_DIV_VALID(cfg->baud_div));
    MH_ASSERT(SPI_FIRST_BIT_VALID(cfg->first_bit));

    cr1 = (uint16_t)(spi->cr1 & SPI_CR1_CFG_KEEP_MASK);
    cr1 |= (uint16_t)((uint16_t)cfg->dir | (uint16_t)cfg->mode | (uint16_t)cfg->data_size |
                      (uint16_t)cfg->cpol | (uint16_t)cfg->cpha | (uint16_t)cfg->nss |
                      (uint16_t)cfg->baud_div | (uint16_t)cfg->first_bit);
    spi->cr1      = cr1;
    spi->i2scfgr &= (uint16_t)(~SPI_I2SCFGR_I2SMOD);
    spi->crcpr    = cfg->crc_poly;
}

void spi_enable(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    spi->cr1 |= SPI_CR1_SPE_MASK;
}

void spi_disable(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    spi->cr1 &= (uint16_t)(~SPI_CR1_SPE_MASK);
}

void spi_data_send(spi_reg_t *spi, uint16_t data)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    spi->dr = data;
}

uint16_t spi_data_recv(const spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    return spi->dr;
}

void spi_data_size_set(spi_reg_t *spi, spi_data_size_t size)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(SPI_DATA_SIZE_VALID(size));
    spi->cr1 = (uint16_t)((spi->cr1 & (uint16_t)(~SPI_CR1_DFF_MASK)) | (uint16_t)size);
}

void spi_nss_internal_set(spi_reg_t *spi, bool high)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    if (high) {
        spi->cr1 |= SPI_CR1_SSI_MASK;
    } else {
        spi->cr1 &= (uint16_t)(~SPI_CR1_SSI_MASK);
    }
}

void spi_ssoe_enable(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    spi->cr2 |= SPI_CR2_SSOE_MASK;
}

void spi_ssoe_disable(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    spi->cr2 &= (uint16_t)(~SPI_CR2_SSOE_MASK);
}

void spi_dma_enable(spi_reg_t *spi, spi_dma_mask_t dma_mask)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(SPI_DMA_VALID(dma_mask));
    spi->cr2 |= (uint16_t)(dma_mask & SPI_DMA_ALL_MASK);
}

void spi_dma_disable(spi_reg_t *spi, spi_dma_mask_t dma_mask)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(SPI_DMA_VALID(dma_mask));
    spi->cr2 &= (uint16_t)(~(dma_mask & SPI_DMA_ALL_MASK));
}

void spi_it_enable(spi_reg_t *spi, spi_it_mask_t it_mask)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(SPI_IT_VALID(it_mask));
    spi->cr2 |= (uint16_t)(it_mask & SPI_IT_ALL_MASK);
}

void spi_it_disable(spi_reg_t *spi, spi_it_mask_t it_mask)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(SPI_IT_VALID(it_mask));
    spi->cr2 &= (uint16_t)(~(it_mask & SPI_IT_ALL_MASK));
}

bool spi_flag_get(const spi_reg_t *spi, spi_flag_mask_t flag)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(SPI_FLAG_VALID(flag));
    return (spi->sr & (uint16_t)flag) != 0U;
}

void spi_flag_clear(spi_reg_t *spi, spi_flag_mask_t flags)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(SPI_FLAG_VALID(flags));
    spi->sr = (uint16_t)(~flags);
}

void i2s_cfg_default(i2s_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->mode        = I2S_MODE_SLAVE_TX;
    cfg->standard    = I2S_STD_PHILIPS;
    cfg->data_format = I2S_DATA_16B;
    cfg->mclk_output = false;
    cfg->audio_freq  = 44100UL;
    cfg->cpol        = I2S_CPOL_LOW;
}

void i2s_init(spi_reg_t *spi, const i2s_cfg_t *cfg)
{
    rcc_clocks_t clocks;
    uint32_t     source_clk;
    uint32_t     packet_len;
    uint32_t     tmp;
    uint16_t     i2sdiv = SPI_I2SPR_DIV_MIN;
    uint16_t     i2sodd = 0U;
    uint16_t     mckoe;

    MH_ASSERT(I2S_INSTANCE_VALID(spi));
    MH_ASSERT(cfg != NULL);
    if ((spi == NULL) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(I2S_MODE_VALID(cfg->mode));
    MH_ASSERT(I2S_STD_VALID(cfg->standard));
    MH_ASSERT(I2S_DATA_FMT_VALID(cfg->data_format));
    MH_ASSERT(I2S_CPOL_VALID(cfg->cpol));

    mckoe         = cfg->mclk_output ? SPI_I2SPR_MCKOE_MASK : 0U;
    spi->i2scfgr &= SPI_I2SCFGR_KEEP_MASK;
    spi->i2spr    = SPI_I2SPR_DEFAULT;

    rcc_clocks_get(&clocks);
    source_clk = clocks.sysclk;
    packet_len = (cfg->data_format == I2S_DATA_16B) ? 1UL : 2UL;

    if (cfg->audio_freq > 0UL) {
        if (cfg->mclk_output) {
            tmp = (((source_clk / 256UL) * 10UL) / cfg->audio_freq) + 5UL;
        } else {
            tmp = (((source_clk / (32UL * packet_len)) * 10UL) / cfg->audio_freq) + 5UL;
        }
        tmp    = tmp / 10UL;
        i2sodd = (uint16_t)((tmp & 1UL) << SPI_I2SPR_ODD_POS);
        i2sdiv = (uint16_t)((tmp - (tmp & 1UL)) / 2UL);
        if ((i2sdiv < SPI_I2SPR_DIV_MIN) || (i2sdiv > SPI_I2SPR_DIV_MAX)) {
            i2sdiv = SPI_I2SPR_DIV_MIN;
            i2sodd = 0U;
        }
    }

    spi->i2spr   = (uint16_t)(i2sdiv | i2sodd | mckoe);
    spi->i2scfgr = (uint16_t)(SPI_I2SCFGR_I2SMOD | (uint16_t)cfg->mode |
                              (uint16_t)cfg->standard | (uint16_t)cfg->data_format |
                              (uint16_t)cfg->cpol);
}

void i2s_enable(spi_reg_t *spi)
{
    MH_ASSERT(I2S_INSTANCE_VALID(spi));
    spi->i2scfgr |= SPI_I2SCFGR_I2SE_MASK;
}

void i2s_disable(spi_reg_t *spi)
{
    MH_ASSERT(I2S_INSTANCE_VALID(spi));
    spi->i2scfgr &= (uint16_t)(~SPI_I2SCFGR_I2SE_MASK);
}

void spi_bidirectional_dir_set(spi_reg_t *spi, spi_dir_t direction)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT((direction == SPI_DIR_1LINE_RX) || (direction == SPI_DIR_1LINE_TX));
    if ((direction == SPI_DIR_1LINE_RX) || (direction == SPI_DIR_1LINE_TX)) {
        MH_REG_MOD(spi->cr1, SPI_CR1_BIDIOE_MASK, (uint16_t)direction & SPI_CR1_BIDIOE_MASK);
    }
}

void spi_crc_enable(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT((spi->cr1 & SPI_CR1_SPE_MASK) == 0U);
    if ((spi->cr1 & SPI_CR1_SPE_MASK) == 0U) {
        spi->cr1 |= SPI_CR1_CRCEN_MASK;
    }
}

void spi_crc_disable(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT((spi->cr1 & SPI_CR1_SPE_MASK) == 0U);
    if ((spi->cr1 & SPI_CR1_SPE_MASK) == 0U) {
        spi->cr1 &= (uint16_t)~SPI_CR1_CRCEN_MASK;
    }
}

void spi_crc_transmit(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    spi->cr1 |= SPI_CR1_CRCNEXT_MASK;
}

uint16_t spi_crc_get(const spi_reg_t *spi, bool transmit)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    return transmit ? spi->txcrcr : spi->rxcrcr;
}

uint16_t spi_crc_polynomial_get(const spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    return spi->crcpr;
}

bool spi_it_flag_get(const spi_reg_t *spi, spi_it_mask_t it_mask)
{
    uint16_t status;
    uint16_t enabled;
    spi_flag_mask_t error_flags;

    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(SPI_IT_VALID(it_mask));
    status = spi->sr;
    enabled = (uint16_t)(spi->cr2 & it_mask & SPI_IT_ALL_MASK);
    error_flags = ((spi->i2scfgr & SPI_I2SCFGR_I2SMOD) != 0U) ?
                  (I2S_FLAG_UDR | SPI_FLAG_OVR) :
                  (SPI_FLAG_CRCERR | SPI_FLAG_MODF | SPI_FLAG_OVR);

    return (((enabled & SPI_IT_RXNE) != 0U) && ((status & SPI_FLAG_RXNE) != 0U)) ||
           (((enabled & SPI_IT_TXE) != 0U) && ((status & SPI_FLAG_TXE) != 0U)) ||
           (((enabled & SPI_IT_ERR) != 0U) && ((status & error_flags) != 0U));
}

void spi_it_flag_clear(spi_reg_t *spi, spi_flag_mask_t flags)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT((flags != 0UL) && ((flags & ~SPI_FLAG_CRCERR) == 0UL));
    if ((flags & SPI_FLAG_CRCERR) != 0UL) {
        spi->sr = (uint16_t)(~(flags & SPI_FLAG_CRCERR));
    }
}
