/**
 * @file    mh22xx_qspi.c
 * @brief   Quad-SPI (QSPI) peripheral driver implementation for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#include "mh22xx_qspi.h"

#define QSPI_IT_ENABLE_POS      (16U)
#define QSPI_IT_ALL_MASK        (QSPI_IT_TE | QSPI_IT_TC | QSPI_IT_FT | QSPI_IT_SM | QSPI_IT_TO)
#define QSPI_FCR_CLEARABLE_MASK (QSPI_FLAG_TE | QSPI_FLAG_TC | QSPI_FLAG_SM | QSPI_FLAG_TO)
#include "mh22xx_rcc.h"

#define QSPI_CR_EN_MASK         MH_BIT(0U)
#define QSPI_CR_ABORT_MASK      MH_BIT(1U)
#define QSPI_CR_DMAEN_MASK      MH_BIT(2U)
#define QSPI_CR_TCEN_MASK       MH_BIT(3U)
#define QSPI_CR_DFM_MASK        MH_BIT(6U)
#define QSPI_CR_FTHRES_POS      (8U)
#define QSPI_CR_FTHRES_MASK     (0x1FUL << QSPI_CR_FTHRES_POS)
#define QSPI_CR_APMS_MASK       MH_BIT(22U)
#define QSPI_CR_PMM_MASK        MH_BIT(23U)
#define QSPI_CR_PRESCALER_POS   (24U)
#define QSPI_CR_PRESCALER_MASK  (0xFFUL << QSPI_CR_PRESCALER_POS)
#define QSPI_CFG_INIT_MASK     MH_BIT(29U) /* Original MH22xx initialization sequence. */
#define QSPI_CR_INIT_KEEP_MASK  (0x00FFFF2FUL)

#define QSPI_DCR_CSHT_POS       (8U)
#define QSPI_DCR_CSHT_MASK      (0x07UL << QSPI_DCR_CSHT_POS)
#define QSPI_DCR_FSIZE_POS      (16U)
#define QSPI_DCR_FSIZE_MASK     (0x1FUL << QSPI_DCR_FSIZE_POS)
#define QSPI_DCR_INIT_KEEP_MASK (0xFFE0F8FEUL)

#define QSPI_CCR_IMODE_POS      (8U)
#define QSPI_CCR_IMODE_MASK     (0x03UL << QSPI_CCR_IMODE_POS)
#define QSPI_CCR_ADMODE_POS     (10U)
#define QSPI_CCR_ADMODE_MASK    (0x03UL << QSPI_CCR_ADMODE_POS)
#define QSPI_CCR_ADSIZE_POS     (12U)
#define QSPI_CCR_ADSIZE_MASK    (0x03UL << QSPI_CCR_ADSIZE_POS)
#define QSPI_CCR_ABMODE_POS     (14U)
#define QSPI_CCR_ABMODE_MASK    (0x03UL << QSPI_CCR_ABMODE_POS)
#define QSPI_CCR_ABSIZE_POS     (16U)
#define QSPI_CCR_ABSIZE_MASK    (0x03UL << QSPI_CCR_ABSIZE_POS)
#define QSPI_CCR_DCYC_POS       (18U)
#define QSPI_CCR_DCYC_MASK      (0x1FUL << QSPI_CCR_DCYC_POS)
#define QSPI_CCR_DMODE_POS      (24U)
#define QSPI_CCR_DMODE_MASK     (0x03UL << QSPI_CCR_DMODE_POS)
#define QSPI_CCR_FMODE_MASK     (0x0C000000UL)
#define QSPI_CCR_SIOO_MASK      MH_BIT(28U)
#define QSPI_CCR_DHHC_MASK      MH_BIT(30U)
#define QSPI_CCR_DDRM_MASK      MH_BIT(31U)

#define QSPI_SR_FLEVEL_POS      (8U)
#define QSPI_SR_FLEVEL_MASK     (0x3FUL << QSPI_SR_FLEVEL_POS)

#define QSPI_CR1_CRYPT_EN_MASK  MH_BIT(25U)
#define QSPI_CR1_REMAP_WR_MASK  MH_BIT(28U)

static uint32_t qspi_ccr_pack(const qspi_cmd_cfg_t *cfg)
{
    MH_ASSERT(QSPI_FMODE_VALID(cfg->fmode));
    MH_ASSERT(QSPI_LINE_MODE_VALID(cfg->data_mode));
    MH_ASSERT(QSPI_DUMMY_CYCLES_VALID(cfg->dummy_cycles));
    MH_ASSERT(QSPI_SIZE_VALID(cfg->ab_size));
    MH_ASSERT(QSPI_LINE_MODE_VALID(cfg->ab_mode));
    MH_ASSERT(QSPI_SIZE_VALID(cfg->addr_size));
    MH_ASSERT(QSPI_LINE_MODE_VALID(cfg->addr_mode));
    MH_ASSERT(QSPI_LINE_MODE_VALID(cfg->instr_mode));

    return (uint32_t)cfg->instruction |
           MH_FIELD_PREP(QSPI_CCR_IMODE_MASK, QSPI_CCR_IMODE_POS, cfg->instr_mode) |
           MH_FIELD_PREP(QSPI_CCR_ADMODE_MASK, QSPI_CCR_ADMODE_POS, cfg->addr_mode) |
           MH_FIELD_PREP(QSPI_CCR_ADSIZE_MASK, QSPI_CCR_ADSIZE_POS, cfg->addr_size) |
           MH_FIELD_PREP(QSPI_CCR_ABMODE_MASK, QSPI_CCR_ABMODE_POS, cfg->ab_mode) |
           MH_FIELD_PREP(QSPI_CCR_ABSIZE_MASK, QSPI_CCR_ABSIZE_POS, cfg->ab_size) |
           MH_FIELD_PREP(QSPI_CCR_DCYC_MASK, QSPI_CCR_DCYC_POS, cfg->dummy_cycles) |
           MH_FIELD_PREP(QSPI_CCR_DMODE_MASK, QSPI_CCR_DMODE_POS, cfg->data_mode) |
           (uint32_t)cfg->fmode |
           (cfg->sioo_only_first ? QSPI_CCR_SIOO_MASK : 0UL) |
           (cfg->ddr_hold_half ? QSPI_CCR_DHHC_MASK : 0UL) |
           (cfg->ddr_mode ? QSPI_CCR_DDRM_MASK : 0UL);
}

void qspi_deinit(void)
{
    rcc_ahb_reset_enable(RCC_AHB_RST_QSPI);
    rcc_ahb_reset_disable(RCC_AHB_RST_QSPI);
}

void qspi_cfg_default(qspi_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->sample_shift = QSPI_SSHIFT_NONE;
    cfg->prescaler    = 0U;
    cfg->clock_mode   = QSPI_CKMODE_0;
    cfg->cs_high_time = 0U;
    cfg->flash_size   = 0U;
    cfg->flash_sel    = QSPI_FLASH_SEL_1;
    cfg->dual_flash   = false;
}

void qspi_init(const qspi_cfg_t *cfg)
{
    uint32_t cr;
    uint32_t dcr;

    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    MH_ASSERT(QSPI_SSHIFT_VALID(cfg->sample_shift));
    MH_ASSERT(QSPI_CKMODE_VALID(cfg->clock_mode));
    MH_ASSERT(QSPI_CS_HIGH_TIME_VALID(cfg->cs_high_time));
    MH_ASSERT(QSPI_FLASH_SIZE_VALID(cfg->flash_size));
    MH_ASSERT(QSPI_FLASH_SEL_VALID(cfg->flash_sel));

    cr = (QUADSPI->cr & QSPI_CR_INIT_KEEP_MASK) |
         MH_FIELD_PREP(QSPI_CR_PRESCALER_MASK, QSPI_CR_PRESCALER_POS, cfg->prescaler) |
         (uint32_t)cfg->sample_shift |
         (uint32_t)cfg->flash_sel |
         (cfg->dual_flash ? QSPI_CR_DFM_MASK : 0UL);
    QUADSPI->cr = cr;

    dcr = (QUADSPI->dcr & QSPI_DCR_INIT_KEEP_MASK) |
          MH_FIELD_PREP(QSPI_DCR_FSIZE_MASK, QSPI_DCR_FSIZE_POS, cfg->flash_size) |
          MH_FIELD_PREP(QSPI_DCR_CSHT_MASK, QSPI_DCR_CSHT_POS, cfg->cs_high_time) |
          (uint32_t)cfg->clock_mode;
    QUADSPI->cfg |= QSPI_CFG_INIT_MASK;
    QUADSPI->dcr = dcr;
}

void qspi_cmd_cfg_default(qspi_cmd_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->fmode           = QSPI_FMODE_INDIRECT_WRITE;
    cfg->sioo_only_first = false;
    cfg->ddr_mode        = false;
    cfg->ddr_hold_half   = false;
    cfg->data_mode       = QSPI_LINE_NONE;
    cfg->dummy_cycles    = 0U;
    cfg->ab_size         = QSPI_SIZE_8B;
    cfg->ab_mode         = QSPI_LINE_NONE;
    cfg->addr_size       = QSPI_SIZE_8B;
    cfg->addr_mode       = QSPI_LINE_NONE;
    cfg->instr_mode      = QSPI_LINE_NONE;
    cfg->instruction     = 0U;
}

void qspi_cmd_config(const qspi_cmd_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    QUADSPI->ccr = qspi_ccr_pack(cfg);
}

void qspi_write_cmd_config(const qspi_cmd_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    /* WR_CCR requires FMODE[27:26] = 00 (Indirect Write) for memory-mapped writes */
    QUADSPI->wr_ccr = qspi_ccr_pack(cfg) & ~QSPI_CCR_FMODE_MASK;
}

void qspi_enable(void)
{
    QUADSPI->cr |= QSPI_CR_EN_MASK;
}

void qspi_disable(void)
{
    QUADSPI->cr &= ~QSPI_CR_EN_MASK;
}

void qspi_abort(void)
{
    QUADSPI->cr |= QSPI_CR_ABORT_MASK;
}

void qspi_dma_enable(void)
{
    QUADSPI->cr |= QSPI_CR_DMAEN_MASK;
}

void qspi_dma_disable(void)
{
    QUADSPI->cr &= ~QSPI_CR_DMAEN_MASK;
}

void qspi_mmw_enable(void)
{
    QUADSPI->cr1 |= QSPI_CR1_REMAP_WR_MASK;
}

void qspi_mmw_disable(void)
{
    QUADSPI->cr1 &= ~QSPI_CR1_REMAP_WR_MASK;
}

void qspi_crypt_enable(void)
{
    QUADSPI->cr1 |= QSPI_CR1_CRYPT_EN_MASK;
}

void qspi_crypt_disable(void)
{
    QUADSPI->cr1 &= ~QSPI_CR1_CRYPT_EN_MASK;
}

void qspi_address_set(uint32_t addr)
{
    QUADSPI->ar = addr;
}

void qspi_alt_bytes_set(uint32_t alt_bytes)
{
    QUADSPI->abr = alt_bytes;
}

void qspi_data_length_set(uint32_t len)
{
    QUADSPI->dlr = len;
}

void qspi_fifo_threshold_set(uint8_t threshold)
{
    MH_ASSERT(QSPI_FIFO_THRESHOLD_VALID(threshold));
    MH_REG_MOD(QUADSPI->cr,
               QSPI_CR_FTHRES_MASK,
               MH_FIELD_PREP(QSPI_CR_FTHRES_MASK, QSPI_CR_FTHRES_POS, threshold));
}

void qspi_auto_polling_config(uint32_t match, uint32_t mask, qspi_pmm_t mode)
{
    MH_ASSERT(QSPI_PMM_VALID(mode));
    QUADSPI->psmar = match;
    QUADSPI->psmkr = mask;
    MH_REG_MOD(QUADSPI->cr, QSPI_CR_PMM_MASK, (uint32_t)mode);
}

void qspi_auto_polling_interval_set(uint16_t interval)
{
    QUADSPI->pir = (uint32_t)interval;
}

void qspi_auto_polling_stop_enable(void)
{
    QUADSPI->cr |= QSPI_CR_APMS_MASK;
}

void qspi_auto_polling_stop_disable(void)
{
    QUADSPI->cr &= ~QSPI_CR_APMS_MASK;
}

void qspi_timeout_set(uint16_t timeout)
{
    QUADSPI->lptr = (uint32_t)timeout;
}

void qspi_timeout_enable(void)
{
    QUADSPI->cr |= QSPI_CR_TCEN_MASK;
}

void qspi_timeout_disable(void)
{
    QUADSPI->cr &= ~QSPI_CR_TCEN_MASK;
}

void qspi_data8_send(uint8_t data)
{
    *(__IO uint8_t *)(&QUADSPI->dr) = data;
}

void qspi_data16_send(uint16_t data)
{
    *(__IO uint16_t *)(&QUADSPI->dr) = data;
}

void qspi_data32_send(uint32_t data)
{
    QUADSPI->dr = data;
}

uint8_t qspi_data8_recv(void)
{
    return *(__IO uint8_t *)(&QUADSPI->dr);
}

uint16_t qspi_data16_recv(void)
{
    return *(__IO uint16_t *)(&QUADSPI->dr);
}

uint32_t qspi_data32_recv(void)
{
    return QUADSPI->dr;
}

uint32_t qspi_fifo_level_get(void)
{
    return MH_FIELD_GET(QSPI_SR_FLEVEL_MASK, QSPI_SR_FLEVEL_POS, QUADSPI->sr);
}

void qspi_it_enable(qspi_it_mask_t it_mask)
{
    MH_ASSERT(QSPI_IT_VALID(it_mask));
    QUADSPI->cr |= it_mask;
}

void qspi_it_disable(qspi_it_mask_t it_mask)
{
    MH_ASSERT(QSPI_IT_VALID(it_mask));
    QUADSPI->cr &= ~it_mask;
}

bool qspi_flag_get(qspi_flag_mask_t flag)
{
    MH_ASSERT(QSPI_FLAG_VALID(flag));
    return (QUADSPI->sr & flag) != 0UL;
}

void qspi_flag_clear(qspi_flag_mask_t flags)
{
    uint32_t clear = flags & QSPI_FCR_CLEARABLE_MASK;

    MH_ASSERT(QSPI_FLAG_VALID(flags));
    MH_ASSERT((flags & ~QSPI_FCR_CLEARABLE_MASK) == 0UL);
    if (clear != 0UL) {
        QUADSPI->fcr = clear;
    }
}

qspi_fmode_t qspi_fmode_get(void)
{
    return (qspi_fmode_t)(QUADSPI->ccr & QSPI_CCR_FMODE_MASK);
}

bool qspi_it_flag_get(qspi_it_mask_t it_mask)
{
    uint32_t enabled;

    MH_ASSERT(QSPI_IT_VALID(it_mask));
    enabled = QUADSPI->cr & it_mask & QSPI_IT_ALL_MASK;
    return (QUADSPI->sr & (enabled >> QSPI_IT_ENABLE_POS)) != 0UL;
}

void qspi_it_flag_clear(qspi_it_mask_t it_mask)
{
    qspi_flag_mask_t flags = (it_mask >> QSPI_IT_ENABLE_POS) & QSPI_FCR_CLEARABLE_MASK;

    MH_ASSERT(QSPI_IT_VALID(it_mask));
    if (flags != 0UL) {
        qspi_flag_clear(flags);
    }
}
