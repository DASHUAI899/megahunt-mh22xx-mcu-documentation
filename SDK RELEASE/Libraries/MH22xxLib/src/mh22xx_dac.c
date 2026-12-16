/**
 * @file    mh22xx_dac.c
 * @brief   DAC peripheral driver implementation for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#include "mh22xx_dac.h"
#include "mh22xx_rcc.h"

#define DAC_CR_CLEAR_MASK    (0x00000FFEUL)
#define DAC_CR_MAMP_MASK     (0x00000F00UL)
#define DAC_CR_EN_BIT        MH_BIT(0U)
#define DAC_CR_BOFF_BIT      MH_BIT(1U)
#define DAC_CR_DMAEN_BIT     MH_BIT(12U)
#define DAC_SWTRIGR_DUAL_MSK (0x00000003UL)

void dac_deinit(void)
{
    rcc_apb1_reset_enable(RCC_APB1_DAC);
    rcc_apb1_reset_disable(RCC_APB1_DAC);
}

void dac_cfg_default(dac_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->trigger                  = DAC_TRIG_NONE;
    cfg->wave                     = DAC_WAVE_NONE;
    cfg->lfsr_unmask_triangle_amp = DAC_LFSR_UNMASK_BIT0;
    cfg->output_buffer_enable     = true;
}

void dac_init(dac_channel_t ch, const dac_cfg_t *cfg)
{
    uint32_t bits;

    MH_ASSERT(DAC_CHANNEL_VALID(ch));
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    MH_ASSERT(DAC_TRIG_VALID(cfg->trigger));
    MH_ASSERT(DAC_WAVE_VALID(cfg->wave));
    MH_ASSERT(DAC_MAMP_VALID(cfg->lfsr_unmask_triangle_amp));

    bits = (uint32_t)cfg->trigger | (uint32_t)cfg->wave |
           (cfg->lfsr_unmask_triangle_amp & DAC_CR_MAMP_MASK) |
           (cfg->output_buffer_enable ? 0UL : DAC_CR_BOFF_BIT);

    MH_REG_MOD(DAC->cr, (DAC_CR_CLEAR_MASK << (uint32_t)ch), (bits << (uint32_t)ch));
}

void dac_enable(dac_channel_t ch)
{
    MH_ASSERT(DAC_CHANNEL_VALID(ch));
    DAC->cr |= (DAC_CR_EN_BIT << (uint32_t)ch);
}

void dac_disable(dac_channel_t ch)
{
    MH_ASSERT(DAC_CHANNEL_VALID(ch));
    DAC->cr &= ~(DAC_CR_EN_BIT << (uint32_t)ch);
}

void dac_dma_enable(dac_channel_t ch)
{
    MH_ASSERT(DAC_CHANNEL_VALID(ch));
    DAC->cr |= (DAC_CR_DMAEN_BIT << (uint32_t)ch);
}

void dac_dma_disable(dac_channel_t ch)
{
    MH_ASSERT(DAC_CHANNEL_VALID(ch));
    DAC->cr &= ~(DAC_CR_DMAEN_BIT << (uint32_t)ch);
}

void dac_sw_trigger(dac_channel_t ch)
{
    MH_ASSERT(DAC_CHANNEL_VALID(ch));
    DAC->swtrigr |= (1UL << ((uint32_t)ch >> 4U));
}

void dac_sw_trigger_clear(dac_channel_t ch)
{
    MH_ASSERT(DAC_CHANNEL_VALID(ch));
    DAC->swtrigr &= ~(1UL << ((uint32_t)ch >> 4U));
}

void dac_dual_sw_trigger(void)
{
    DAC->swtrigr |= DAC_SWTRIGR_DUAL_MSK;
}

void dac_dual_sw_trigger_clear(void)
{
    DAC->swtrigr &= ~DAC_SWTRIGR_DUAL_MSK;
}

void dac_wave_enable(dac_channel_t ch, dac_wave_t wave)
{
    MH_ASSERT(DAC_CHANNEL_VALID(ch));
    MH_ASSERT(DAC_WAVE_VALID(wave));
    DAC->cr |= ((uint32_t)wave << (uint32_t)ch);
}

void dac_wave_disable(dac_channel_t ch, dac_wave_t wave)
{
    MH_ASSERT(DAC_CHANNEL_VALID(ch));
    MH_ASSERT(DAC_WAVE_VALID(wave));
    DAC->cr &= ~((uint32_t)wave << (uint32_t)ch);
}

void dac_ch1_data_set(dac_align_t align, uint16_t data)
{
    MH_ASSERT(DAC_ALIGN_VALID(align));
    if (align == DAC_ALIGN_12B_R) {
        DAC->dhr12r1 = (uint32_t)data;
    } else if (align == DAC_ALIGN_12B_L) {
        DAC->dhr12l1 = (uint32_t)data;
    } else {
        DAC->dhr8r1 = (uint32_t)data;
    }
}

void dac_ch2_data_set(dac_align_t align, uint16_t data)
{
    MH_ASSERT(DAC_ALIGN_VALID(align));
    if (align == DAC_ALIGN_12B_R) {
        DAC->dhr12r2 = (uint32_t)data;
    } else if (align == DAC_ALIGN_12B_L) {
        DAC->dhr12l2 = (uint32_t)data;
    } else {
        DAC->dhr8r2 = (uint32_t)data;
    }
}

void dac_dual_data_set(dac_align_t align, uint16_t data2, uint16_t data1)
{
    MH_ASSERT(DAC_ALIGN_VALID(align));
    if (align == DAC_ALIGN_8B_R) {
        DAC->dhr8rd = ((uint32_t)data2 << 8U) | (uint32_t)data1;
    } else if (align == DAC_ALIGN_12B_L) {
        DAC->dhr12ld = ((uint32_t)data2 << 16U) | (uint32_t)data1;
    } else {
        DAC->dhr12rd = ((uint32_t)data2 << 16U) | (uint32_t)data1;
    }
}

uint16_t dac_data_output_get(dac_channel_t ch)
{
    MH_ASSERT(DAC_CHANNEL_VALID(ch));
    return (ch == DAC_CH_1) ? (uint16_t)DAC->dor1 : (uint16_t)DAC->dor2;
}
