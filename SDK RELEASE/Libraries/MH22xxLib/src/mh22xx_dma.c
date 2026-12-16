/**
 * @file    mh22xx_dma.c
 * @brief   DMA peripheral driver implementation for MH22xx series MCUs.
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

#include "mh22xx_dma.h"

#define DMA2_FLAG_SEL_MASK     (0x10000000UL)
#define DMA_CCR_CFG_KEEP_MASK  (0xFFFF800FUL)
#define DMA_IT_ALL_MASK        (DMA_IT_TC | DMA_IT_HT | DMA_IT_TE)

#define DMA_IFCR_CH1_ALL_MASK  (0x0000000FUL)
#define DMA_IFCR_CH2_ALL_MASK  (0x000000F0UL)
#define DMA_IFCR_CH3_ALL_MASK  (0x00000F00UL)
#define DMA_IFCR_CH4_ALL_MASK  (0x0000F000UL)
#define DMA_IFCR_CH5_ALL_MASK  (0x000F0000UL)
#define DMA_IFCR_CH6_ALL_MASK  (0x00F00000UL)
#define DMA_IFCR_CH7_ALL_MASK  (0x0F000000UL)

void dma_deinit(dma_channel_reg_t *ch)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    if (ch == NULL) {
        return;
    }

    ch->ccr   = 0UL;
    ch->cndtr = 0UL;
    ch->cpar  = 0UL;
    ch->cmar  = 0UL;

    if (ch == DMA1_CHANNEL1) {
        DMA1->ifcr = DMA_IFCR_CH1_ALL_MASK;
    } else if (ch == DMA1_CHANNEL2) {
        DMA1->ifcr = DMA_IFCR_CH2_ALL_MASK;
    } else if (ch == DMA1_CHANNEL3) {
        DMA1->ifcr = DMA_IFCR_CH3_ALL_MASK;
    } else if (ch == DMA1_CHANNEL4) {
        DMA1->ifcr = DMA_IFCR_CH4_ALL_MASK;
    } else if (ch == DMA1_CHANNEL5) {
        DMA1->ifcr = DMA_IFCR_CH5_ALL_MASK;
    } else if (ch == DMA1_CHANNEL6) {
        DMA1->ifcr = DMA_IFCR_CH6_ALL_MASK;
    } else if (ch == DMA1_CHANNEL7) {
        DMA1->ifcr = DMA_IFCR_CH7_ALL_MASK;
    } else if (ch == DMA2_CHANNEL1) {
        DMA2->ifcr = DMA_IFCR_CH1_ALL_MASK;
    } else if (ch == DMA2_CHANNEL2) {
        DMA2->ifcr = DMA_IFCR_CH2_ALL_MASK;
    } else if (ch == DMA2_CHANNEL3) {
        DMA2->ifcr = DMA_IFCR_CH3_ALL_MASK;
    } else if (ch == DMA2_CHANNEL4) {
        DMA2->ifcr = DMA_IFCR_CH4_ALL_MASK;
    } else if (ch == DMA2_CHANNEL5) {
        DMA2->ifcr = DMA_IFCR_CH5_ALL_MASK;
    }
}

void dma_cfg_default(dma_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->periph_addr = 0UL;
    cfg->mem_addr    = 0UL;
    cfg->dir         = DMA_DIR_PERIPH_TO_MEM;
    cfg->buffer_size = 0UL;
    cfg->periph_inc  = false;
    cfg->mem_inc     = false;
    cfg->periph_size = DMA_DATA_SIZE_BYTE;
    cfg->mem_size    = DMA_DATA_SIZE_BYTE;
    cfg->mode        = DMA_MODE_NORMAL;
    cfg->priority    = DMA_PRIO_LOW;
    cfg->mem_to_mem  = false;
}

void dma_init(dma_channel_reg_t *ch, const dma_cfg_t *cfg)
{
    uint32_t ccr;

    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    MH_ASSERT(cfg != NULL);
    if ((ch == NULL) || (cfg == NULL)) {
        return;
    }
    MH_ASSERT(DMA_DIR_VALID(cfg->dir));
    MH_ASSERT(DMA_DATA_SIZE_VALID(cfg->periph_size));
    MH_ASSERT(DMA_DATA_SIZE_VALID(cfg->mem_size));
    MH_ASSERT(DMA_MODE_VALID(cfg->mode));
    MH_ASSERT(DMA_PRIO_VALID(cfg->priority));

    ccr = ch->ccr & DMA_CCR_CFG_KEEP_MASK;

    if (cfg->dir == DMA_DIR_MEM_TO_PERIPH) {
        ccr |= DMA_CCR_DIR_MASK;
    }
    if (cfg->mode == DMA_MODE_CIRCULAR) {
        ccr |= DMA_CCR_CIRC_MASK;
    }
    if (cfg->periph_inc) {
        ccr |= DMA_CCR_PINC_MASK;
    }
    if (cfg->mem_inc) {
        ccr |= DMA_CCR_MINC_MASK;
    }
    if (cfg->mem_to_mem) {
        ccr |= DMA_CCR_MEM2MEM_MASK;
    }

    ccr |= ((uint32_t)cfg->periph_size << DMA_CCR_PSIZE_POS);
    ccr |= ((uint32_t)cfg->mem_size << DMA_CCR_MSIZE_POS);
    ccr |= ((uint32_t)cfg->priority << DMA_CCR_PL_POS);

    ch->ccr   = ccr;
    ch->cndtr = cfg->buffer_size;
    ch->cpar  = cfg->periph_addr;
    ch->cmar  = cfg->mem_addr;
}

void dma_enable(dma_channel_reg_t *ch)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    ch->ccr |= DMA_CCR_EN_MASK;
}

void dma_disable(dma_channel_reg_t *ch)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    ch->ccr &= ~DMA_CCR_EN_MASK;
}

void dma_data_counter_set(dma_channel_reg_t *ch, uint16_t count)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    ch->cndtr = (uint32_t)count;
}

uint16_t dma_data_counter_get(const dma_channel_reg_t *ch)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    return (uint16_t)ch->cndtr;
}

void dma_it_enable(dma_channel_reg_t *ch, dma_it_mask_t it_mask)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    MH_ASSERT(DMA_IT_VALID(it_mask));
    ch->ccr |= (it_mask & DMA_IT_ALL_MASK);
}

void dma_it_disable(dma_channel_reg_t *ch, dma_it_mask_t it_mask)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    MH_ASSERT(DMA_IT_VALID(it_mask));
    ch->ccr &= ~(it_mask & DMA_IT_ALL_MASK);
}

bool dma_flag_get(dma_flag_mask_t flag)
{
    uint32_t isr = ((flag & DMA2_FLAG_SEL_MASK) != 0UL) ? DMA2->isr : DMA1->isr;
    return (isr & (flag & ~DMA2_FLAG_SEL_MASK)) != 0UL;
}

void dma_flag_clear(dma_flag_mask_t flags)
{
    if ((flags & DMA2_FLAG_SEL_MASK) != 0UL) {
        DMA2->ifcr = flags & ~DMA2_FLAG_SEL_MASK;
    } else {
        DMA1->ifcr = flags;
    }
}

bool dma_it_flag_get(dma_flag_mask_t flag)
{
    return dma_flag_get(flag);
}

void dma_it_flag_clear(dma_flag_mask_t flags)
{
    dma_flag_clear(flags);
}
