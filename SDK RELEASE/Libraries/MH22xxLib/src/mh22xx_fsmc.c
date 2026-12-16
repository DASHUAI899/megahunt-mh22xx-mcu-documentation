/**
 * @file    mh22xx_fsmc.c
 * @brief   FSMC (NOR/SRAM) peripheral driver implementation for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#include "mh22xx_fsmc.h"

#define FSMC_BCR_MBKEN_MASK   MH_BIT(0U)
#define FSMC_BCR_MUXEN_MASK   MH_BIT(1U)
#define FSMC_BCR_FACCEN_MASK  MH_BIT(6U)
#define FSMC_BCR_BURSTEN      MH_BIT(8U)
#define FSMC_BCR_WAITPOL      MH_BIT(9U)
#define FSMC_BCR_WRAPMOD      MH_BIT(10U)
#define FSMC_BCR_WAITCFG      MH_BIT(11U)
#define FSMC_BCR_WREN         MH_BIT(12U)
#define FSMC_BCR_WAITEN       MH_BIT(13U)
#define FSMC_BCR_EXTMOD       MH_BIT(14U)
#define FSMC_BCR_CBURSTRW     MH_BIT(19U)

#define FSMC_BTR_ADDSET_POS   (0U)
#define FSMC_BTR_ADDSET_MASK  (0x0FUL << FSMC_BTR_ADDSET_POS)
#define FSMC_BTR_ADDHLD_POS   (4U)
#define FSMC_BTR_ADDHLD_MASK  (0x0FUL << FSMC_BTR_ADDHLD_POS)
#define FSMC_BTR_DATAST_POS   (8U)
#define FSMC_BTR_DATAST_MASK  (0xFFUL << FSMC_BTR_DATAST_POS)
#define FSMC_BTR_BUSTURN_POS  (16U)
#define FSMC_BTR_BUSTURN_MASK (0x0FUL << FSMC_BTR_BUSTURN_POS)
#define FSMC_BTR_CLKDIV_POS   (20U)
#define FSMC_BTR_CLKDIV_MASK  (0x0FUL << FSMC_BTR_CLKDIV_POS)
#define FSMC_BTR_DATLAT_POS   (24U)
#define FSMC_BTR_DATLAT_MASK  (0x0FUL << FSMC_BTR_DATLAT_POS)

#define FSMC_BCR1_RESET_VAL   (0x000030DBUL)
#define FSMC_BCRX_RESET_VAL   (0x000030D2UL)
#define FSMC_BTR_RESET_VAL    (0x0FFFFFFFUL)

#define FSMC_PCR_PWAITEN_MASK MH_BIT(1U)
#define FSMC_PCR_PBKEN_MASK   MH_BIT(2U)
#define FSMC_PCR_PTYP_NAND    MH_BIT(3U)
#define FSMC_PCR_ECCEN_MASK   MH_BIT(6U)
#define FSMC_PCR_TCLR_POS     (9U)
#define FSMC_PCR_TCLR_MASK    (0x0FUL << FSMC_PCR_TCLR_POS)
#define FSMC_PCR_TAR_POS      (13U)
#define FSMC_PCR_TAR_MASK     (0x0FUL << FSMC_PCR_TAR_POS)

#define FSMC_NAND_SETUP_POS   (0U)
#define FSMC_NAND_SETUP_MASK  (0xFFUL << FSMC_NAND_SETUP_POS)
#define FSMC_NAND_WAIT_POS    (8U)
#define FSMC_NAND_WAIT_MASK   (0xFFUL << FSMC_NAND_WAIT_POS)
#define FSMC_NAND_HOLD_POS    (16U)
#define FSMC_NAND_HOLD_MASK   (0xFFUL << FSMC_NAND_HOLD_POS)
#define FSMC_NAND_HIZ_POS     (24U)
#define FSMC_NAND_HIZ_MASK    (0xFFUL << FSMC_NAND_HIZ_POS)

#define FSMC_PCR_RESET_VAL    (0x00000018UL)
#define FSMC_NAND_SR_RESET    (0x00000040UL)
#define FSMC_PCCARD_SR_RESET  (0x00000000UL)
#define FSMC_PMEM_RESET_VAL   (0xFCFCFCFCUL)
#define FSMC_NAND_TIME_DEF    (0xFCUL)
#define FSMC_IT_TO_FLAG_SHIFT (3U)

static uint32_t fsmc_timing_pack(const fsmc_norsram_timing_cfg_t *t)
{
    MH_ASSERT(FSMC_TIMING_4BIT_VALID(t->address_setup_time));
    MH_ASSERT(FSMC_TIMING_4BIT_VALID(t->address_hold_time));
    MH_ASSERT(FSMC_DATA_SETUP_VALID(t->data_setup_time));
    MH_ASSERT(FSMC_TIMING_4BIT_VALID(t->bus_turn_around));
    MH_ASSERT(FSMC_TIMING_4BIT_VALID(t->clk_division));
    MH_ASSERT(FSMC_TIMING_4BIT_VALID(t->data_latency));
    MH_ASSERT(FSMC_ACCESS_MODE_VALID(t->access_mode));

    return MH_FIELD_PREP(FSMC_BTR_ADDSET_MASK, FSMC_BTR_ADDSET_POS, t->address_setup_time) |
           MH_FIELD_PREP(FSMC_BTR_ADDHLD_MASK, FSMC_BTR_ADDHLD_POS, t->address_hold_time) |
           MH_FIELD_PREP(FSMC_BTR_DATAST_MASK, FSMC_BTR_DATAST_POS, t->data_setup_time) |
           MH_FIELD_PREP(FSMC_BTR_BUSTURN_MASK, FSMC_BTR_BUSTURN_POS, t->bus_turn_around) |
           MH_FIELD_PREP(FSMC_BTR_CLKDIV_MASK, FSMC_BTR_CLKDIV_POS, t->clk_division) |
           MH_FIELD_PREP(FSMC_BTR_DATLAT_MASK, FSMC_BTR_DATLAT_POS, t->data_latency) |
           (uint32_t)t->access_mode;
}

void fsmc_norsram_deinit(fsmc_norsram_bank_t bank)
{
    MH_ASSERT(FSMC_BANK_VALID(bank));
    if (bank == FSMC_BANK1_NORSRAM1) {
        FSMC_BANK1->btcr[bank] = FSMC_BCR1_RESET_VAL;
    } else {
        FSMC_BANK1->btcr[bank] = FSMC_BCRX_RESET_VAL;
    }
    FSMC_BANK1->btcr[bank + 1U] = FSMC_BTR_RESET_VAL;
    FSMC_BANK1E->bwtr[bank]     = FSMC_BTR_RESET_VAL;
}

void fsmc_norsram_cfg_default(fsmc_norsram_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->bank                      = FSMC_BANK1_NORSRAM1;
    cfg->data_addr_mux             = true;
    cfg->mem_type                  = FSMC_MEM_TYPE_SRAM;
    cfg->mem_width                 = FSMC_MEM_WIDTH_8B;
    cfg->burst_access              = false;
    cfg->wait_polarity_high        = false;
    cfg->wrap_mode                 = false;
    cfg->wait_signal_active_during = false;
    cfg->write_enable              = true;
    cfg->wait_signal_enable        = true;
    cfg->extended_mode             = false;
    cfg->write_burst               = false;
    cfg->read_write_timing         = NULL;
    cfg->write_timing              = NULL;
}

void fsmc_norsram_init(const fsmc_norsram_cfg_t *cfg)
{
    uint32_t bcr;

    MH_ASSERT((cfg != NULL) && (cfg->read_write_timing != NULL));
    if ((cfg == NULL) || (cfg->read_write_timing == NULL)) {
        return;
    }

    MH_ASSERT(FSMC_BANK_VALID(cfg->bank));
    MH_ASSERT(FSMC_MEM_TYPE_VALID(cfg->mem_type));
    MH_ASSERT(FSMC_MEM_WIDTH_VALID(cfg->mem_width));

    bcr = (cfg->data_addr_mux ? FSMC_BCR_MUXEN_MASK : 0UL) |
          (uint32_t)cfg->mem_type |
          (uint32_t)cfg->mem_width |
          (cfg->burst_access ? FSMC_BCR_BURSTEN : 0UL) |
          (cfg->wait_polarity_high ? FSMC_BCR_WAITPOL : 0UL) |
          (cfg->wrap_mode ? FSMC_BCR_WRAPMOD : 0UL) |
          (cfg->wait_signal_active_during ? FSMC_BCR_WAITCFG : 0UL) |
          (cfg->write_enable ? FSMC_BCR_WREN : 0UL) |
          (cfg->wait_signal_enable ? FSMC_BCR_WAITEN : 0UL) |
          (cfg->extended_mode ? FSMC_BCR_EXTMOD : 0UL) |
          (cfg->write_burst ? FSMC_BCR_CBURSTRW : 0UL);

    if (cfg->mem_type == FSMC_MEM_TYPE_NOR) {
        bcr |= FSMC_BCR_FACCEN_MASK;
    }

    FSMC_BANK1->btcr[cfg->bank]      = bcr;
    FSMC_BANK1->btcr[cfg->bank + 1U] = fsmc_timing_pack(cfg->read_write_timing);

    if (cfg->extended_mode && (cfg->write_timing != NULL)) {
        FSMC_BANK1E->bwtr[cfg->bank] = fsmc_timing_pack(cfg->write_timing);
    } else {
        FSMC_BANK1E->bwtr[cfg->bank] = FSMC_BTR_RESET_VAL;
    }
}

void fsmc_norsram_enable(fsmc_norsram_bank_t bank)
{
    MH_ASSERT(FSMC_BANK_VALID(bank));
    FSMC_BANK1->btcr[bank] |= FSMC_BCR_MBKEN_MASK;
}

void fsmc_norsram_disable(fsmc_norsram_bank_t bank)
{
    MH_ASSERT(FSMC_BANK_VALID(bank));
    FSMC_BANK1->btcr[bank] &= ~FSMC_BCR_MBKEN_MASK;
}

static uint32_t fsmc_nand_timing_pack(const fsmc_nand_pccard_timing_cfg_t *t)
{
    MH_ASSERT(FSMC_NAND_TIMING_VALID(t->setup_time));
    MH_ASSERT(FSMC_NAND_TIMING_VALID(t->wait_setup_time));
    MH_ASSERT(FSMC_NAND_TIMING_VALID(t->hold_setup_time));
    MH_ASSERT(FSMC_NAND_TIMING_VALID(t->hiz_setup_time));

    return MH_FIELD_PREP(FSMC_NAND_SETUP_MASK, FSMC_NAND_SETUP_POS, t->setup_time) |
           MH_FIELD_PREP(FSMC_NAND_WAIT_MASK, FSMC_NAND_WAIT_POS, t->wait_setup_time) |
           MH_FIELD_PREP(FSMC_NAND_HOLD_MASK, FSMC_NAND_HOLD_POS, t->hold_setup_time) |
           MH_FIELD_PREP(FSMC_NAND_HIZ_MASK, FSMC_NAND_HIZ_POS, t->hiz_setup_time);
}

static __IO uint32_t *fsmc_bank_sr_get(fsmc_it_bank_t bank)
{
    if (bank == FSMC_IT_BANK2_NAND) {
        return &FSMC_BANK2->sr2;
    }
    if (bank == FSMC_IT_BANK3_NAND) {
        return &FSMC_BANK3->sr3;
    }
    return &FSMC_BANK4->sr4;
}

void fsmc_nand_pccard_timing_cfg_default(fsmc_nand_pccard_timing_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->setup_time      = FSMC_NAND_TIME_DEF;
    cfg->wait_setup_time = FSMC_NAND_TIME_DEF;
    cfg->hold_setup_time = FSMC_NAND_TIME_DEF;
    cfg->hiz_setup_time  = FSMC_NAND_TIME_DEF;
}

void fsmc_nand_deinit(fsmc_nand_bank_t bank)
{
    MH_ASSERT(FSMC_NAND_BANK_VALID(bank));

    if (bank == FSMC_BANK2_NAND) {
        FSMC_BANK2->pcr2  = FSMC_PCR_RESET_VAL;
        FSMC_BANK2->sr2   = FSMC_NAND_SR_RESET;
        FSMC_BANK2->pmem2 = FSMC_PMEM_RESET_VAL;
        FSMC_BANK2->patt2 = FSMC_PMEM_RESET_VAL;
    } else {
        FSMC_BANK3->pcr3  = FSMC_PCR_RESET_VAL;
        FSMC_BANK3->sr3   = FSMC_NAND_SR_RESET;
        FSMC_BANK3->pmem3 = FSMC_PMEM_RESET_VAL;
        FSMC_BANK3->patt3 = FSMC_PMEM_RESET_VAL;
    }
}

void fsmc_nand_cfg_default(fsmc_nand_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->bank             = FSMC_BANK2_NAND;
    cfg->wait_feature     = false;
    cfg->mem_width        = FSMC_MEM_WIDTH_8B;
    cfg->ecc_enable       = false;
    cfg->ecc_page_size    = FSMC_ECC_PAGE_256B;
    cfg->tclr_setup_time  = 0UL;
    cfg->tar_setup_time   = 0UL;
    cfg->common_timing    = NULL;
    cfg->attribute_timing = NULL;
}

void fsmc_nand_init(const fsmc_nand_cfg_t *cfg)
{
    uint32_t pcr;
    uint32_t pmem;
    uint32_t patt;

    MH_ASSERT((cfg != NULL) && (cfg->common_timing != NULL) && (cfg->attribute_timing != NULL));
    if ((cfg == NULL) || (cfg->common_timing == NULL) || (cfg->attribute_timing == NULL)) {
        return;
    }

    MH_ASSERT(FSMC_NAND_BANK_VALID(cfg->bank));
    MH_ASSERT(FSMC_MEM_WIDTH_VALID(cfg->mem_width));
    MH_ASSERT(FSMC_ECC_PAGE_SIZE_VALID(cfg->ecc_page_size));
    MH_ASSERT(FSMC_TIMING_4BIT_VALID(cfg->tclr_setup_time));
    MH_ASSERT(FSMC_TIMING_4BIT_VALID(cfg->tar_setup_time));

    pcr = (cfg->wait_feature ? FSMC_PCR_PWAITEN_MASK : 0UL) |
          FSMC_PCR_PTYP_NAND |
          (uint32_t)cfg->mem_width |
          (cfg->ecc_enable ? FSMC_PCR_ECCEN_MASK : 0UL) |
          (uint32_t)cfg->ecc_page_size |
          MH_FIELD_PREP(FSMC_PCR_TCLR_MASK, FSMC_PCR_TCLR_POS, cfg->tclr_setup_time) |
          MH_FIELD_PREP(FSMC_PCR_TAR_MASK, FSMC_PCR_TAR_POS, cfg->tar_setup_time);

    pmem = fsmc_nand_timing_pack(cfg->common_timing);
    patt = fsmc_nand_timing_pack(cfg->attribute_timing);

    if (cfg->bank == FSMC_BANK2_NAND) {
        FSMC_BANK2->pcr2  = pcr;
        FSMC_BANK2->pmem2 = pmem;
        FSMC_BANK2->patt2 = patt;
    } else {
        FSMC_BANK3->pcr3  = pcr;
        FSMC_BANK3->pmem3 = pmem;
        FSMC_BANK3->patt3 = patt;
    }
}

void fsmc_nand_enable(fsmc_nand_bank_t bank)
{
    MH_ASSERT(FSMC_NAND_BANK_VALID(bank));

    if (bank == FSMC_BANK2_NAND) {
        FSMC_BANK2->pcr2 |= FSMC_PCR_PBKEN_MASK;
    } else {
        FSMC_BANK3->pcr3 |= FSMC_PCR_PBKEN_MASK;
    }
}

void fsmc_nand_disable(fsmc_nand_bank_t bank)
{
    MH_ASSERT(FSMC_NAND_BANK_VALID(bank));

    if (bank == FSMC_BANK2_NAND) {
        FSMC_BANK2->pcr2 &= ~FSMC_PCR_PBKEN_MASK;
    } else {
        FSMC_BANK3->pcr3 &= ~FSMC_PCR_PBKEN_MASK;
    }
}

void fsmc_nand_ecc_enable(fsmc_nand_bank_t bank)
{
    MH_ASSERT(FSMC_NAND_BANK_VALID(bank));

    if (bank == FSMC_BANK2_NAND) {
        FSMC_BANK2->pcr2 |= FSMC_PCR_ECCEN_MASK;
    } else {
        FSMC_BANK3->pcr3 |= FSMC_PCR_ECCEN_MASK;
    }
}

void fsmc_nand_ecc_disable(fsmc_nand_bank_t bank)
{
    MH_ASSERT(FSMC_NAND_BANK_VALID(bank));

    if (bank == FSMC_BANK2_NAND) {
        FSMC_BANK2->pcr2 &= ~FSMC_PCR_ECCEN_MASK;
    } else {
        FSMC_BANK3->pcr3 &= ~FSMC_PCR_ECCEN_MASK;
    }
}

uint32_t fsmc_nand_ecc_get(fsmc_nand_bank_t bank)
{
    MH_ASSERT(FSMC_NAND_BANK_VALID(bank));

    if (bank == FSMC_BANK2_NAND) {
        return FSMC_BANK2->eccr2;
    }
    return FSMC_BANK3->eccr3;
}

void fsmc_pccard_deinit(void)
{
    FSMC_BANK4->pcr4  = FSMC_PCR_RESET_VAL;
    FSMC_BANK4->sr4   = FSMC_PCCARD_SR_RESET;
    FSMC_BANK4->pmem4 = FSMC_PMEM_RESET_VAL;
    FSMC_BANK4->patt4 = FSMC_PMEM_RESET_VAL;
    FSMC_BANK4->pio4  = FSMC_PMEM_RESET_VAL;
}

void fsmc_pccard_cfg_default(fsmc_pccard_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->wait_feature     = false;
    cfg->tclr_setup_time  = 0UL;
    cfg->tar_setup_time   = 0UL;
    cfg->common_timing    = NULL;
    cfg->attribute_timing = NULL;
    cfg->io_timing        = NULL;
}

void fsmc_pccard_init(const fsmc_pccard_cfg_t *cfg)
{
    MH_ASSERT((cfg != NULL) && (cfg->common_timing != NULL) &&
              (cfg->attribute_timing != NULL) && (cfg->io_timing != NULL));
    if ((cfg == NULL) || (cfg->common_timing == NULL) ||
        (cfg->attribute_timing == NULL) || (cfg->io_timing == NULL)) {
        return;
    }

    MH_ASSERT(FSMC_TIMING_4BIT_VALID(cfg->tclr_setup_time));
    MH_ASSERT(FSMC_TIMING_4BIT_VALID(cfg->tar_setup_time));

    FSMC_BANK4->pcr4 = (cfg->wait_feature ? FSMC_PCR_PWAITEN_MASK : 0UL) |
                       (uint32_t)FSMC_MEM_WIDTH_16B |
                       MH_FIELD_PREP(FSMC_PCR_TCLR_MASK, FSMC_PCR_TCLR_POS, cfg->tclr_setup_time) |
                       MH_FIELD_PREP(FSMC_PCR_TAR_MASK, FSMC_PCR_TAR_POS, cfg->tar_setup_time);

    FSMC_BANK4->pmem4 = fsmc_nand_timing_pack(cfg->common_timing);
    FSMC_BANK4->patt4 = fsmc_nand_timing_pack(cfg->attribute_timing);
    FSMC_BANK4->pio4  = fsmc_nand_timing_pack(cfg->io_timing);
}

void fsmc_pccard_enable(void)
{
    FSMC_BANK4->pcr4 |= FSMC_PCR_PBKEN_MASK;
}

void fsmc_pccard_disable(void)
{
    FSMC_BANK4->pcr4 &= ~FSMC_PCR_PBKEN_MASK;
}

void fsmc_it_enable(fsmc_it_bank_t bank, fsmc_it_mask_t it_mask)
{
    MH_ASSERT(FSMC_IT_BANK_VALID(bank));
    MH_ASSERT(FSMC_IT_VALID(it_mask));
    *fsmc_bank_sr_get(bank) |= it_mask;
}

void fsmc_it_disable(fsmc_it_bank_t bank, fsmc_it_mask_t it_mask)
{
    MH_ASSERT(FSMC_IT_BANK_VALID(bank));
    MH_ASSERT(FSMC_IT_VALID(it_mask));
    *fsmc_bank_sr_get(bank) &= ~it_mask;
}

bool fsmc_flag_get(fsmc_it_bank_t bank, fsmc_flag_mask_t flag)
{
    MH_ASSERT(FSMC_IT_BANK_VALID(bank));
    MH_ASSERT(FSMC_FLAG_VALID(flag));
    return (*fsmc_bank_sr_get(bank) & flag) != 0UL;
}

void fsmc_flag_clear(fsmc_it_bank_t bank, fsmc_flag_mask_t flags)
{
    MH_ASSERT(FSMC_IT_BANK_VALID(bank));
    MH_ASSERT(FSMC_FLAG_CLEAR_VALID(flags));
    *fsmc_bank_sr_get(bank) &= ~flags;
}

bool fsmc_it_flag_get(fsmc_it_bank_t bank, fsmc_it_mask_t it_flag)
{
    uint32_t sr;

    MH_ASSERT(FSMC_IT_BANK_VALID(bank));
    MH_ASSERT(FSMC_IT_VALID(it_flag));
    sr = *fsmc_bank_sr_get(bank);
    return ((sr & it_flag) != 0UL) && ((sr & (it_flag >> FSMC_IT_TO_FLAG_SHIFT)) != 0UL);
}

void fsmc_it_flag_clear(fsmc_it_bank_t bank, fsmc_it_mask_t it_mask)
{
    MH_ASSERT(FSMC_IT_BANK_VALID(bank));
    MH_ASSERT(FSMC_IT_VALID(it_mask));
    *fsmc_bank_sr_get(bank) &= ~(it_mask >> FSMC_IT_TO_FLAG_SHIFT);
}
