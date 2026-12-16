/**
 * @file    mh22xx_adc.c
 * @brief   ADC peripheral driver implementation for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#include "mh22xx_adc.h"
#include "mh22xx_rcc.h"

#define ADC_CHANNEL_MAX          (17U)
#define ADC_SAMPLE_TIME_MAX      (7U)
#define ADC_REGULAR_RANK_MIN     (1U)
#define ADC_REGULAR_RANK_MAX     (16U)

#define ADC_CR1_AWDCH_MASK       (0x1FUL)
#define ADC_CR1_SCAN_MASK        MH_BIT(8U)
#define ADC_CR1_AWDSGL_MASK      MH_BIT(9U)
#define ADC_CR1_JAUTO_MASK       MH_BIT(10U)
#define ADC_CR1_DISCEN_MASK      MH_BIT(11U)
#define ADC_CR1_JDISCEN_MASK     MH_BIT(12U)
#define ADC_CR1_DISCNUM_POS      (13U)
#define ADC_CR1_DISCNUM_MASK     (0x07UL << ADC_CR1_DISCNUM_POS)
#define ADC_CR1_DUALMOD_MASK     (0x000F0000UL)
#define ADC_CR1_JAWDEN_MASK      MH_BIT(22U)
#define ADC_CR1_AWDEN_MASK       MH_BIT(23U)

#define ADC_CR2_ADON_MASK        MH_BIT(0U)
#define ADC_CR2_CONT_MASK        MH_BIT(1U)
#define ADC_CR2_CAL_MASK         MH_BIT(2U)
#define ADC_CR2_RSTCAL_MASK      MH_BIT(3U)
#define ADC_CR2_DMA_MASK         MH_BIT(8U)
#define ADC_CR2_ALIGN_MASK       MH_BIT(11U)
#define ADC_CR2_JEXTSEL_POS      (12U)
#define ADC_CR2_JEXTSEL_MASK     (0x07UL << ADC_CR2_JEXTSEL_POS)
#define ADC_CR2_JEXTTRIG_MASK    MH_BIT(15U)
#define ADC_CR2_JSWSTART_MASK    MH_BIT(21U)
#define ADC_CR2_EXTSEL_MASK      (0x000E0000UL)
#define ADC_CR2_EXTTRIG_MASK     MH_BIT(20U)
#define ADC_CR2_SWSTART_MASK     MH_BIT(22U)
#define ADC_CR2_TSVREFE_MASK     MH_BIT(23U)

#define ADC_SMPR_SMP_WIDTH       (3U)
#define ADC_SMPR_SMP_MASK        (0x07UL)
#define ADC_SMPR1_CH_BASE        (10U)

#define ADC_SQR_SQ_WIDTH         (5U)
#define ADC_SQR_SQ_MASK          (0x1FUL)
#define ADC_SQR3_RANK_MAX        (6U)
#define ADC_SQR2_RANK_MAX        (12U)
#define ADC_SQR1_L_POS           (20U)
#define ADC_SQR1_L_MASK          (0x0FUL << ADC_SQR1_L_POS)
#define ADC_JSQR_JL_POS          (20U)
#define ADC_JSQR_JL_MASK         (0x03UL << ADC_JSQR_JL_POS)

#define ADC_IT_ALL_MASK          (ADC_IT_EOC | ADC_IT_AWD | ADC_IT_JEOC)

#define SYSCFG_CR3_UNLOCK_KEY    (0xA55A0000UL)
#define SYSCFG_CR3_ADC1_VREF_BIT MH_BIT(15U)
#define SYSCFG_CR3_ADC2_VREF_BIT MH_BIT(14U)
#define SYSCFG_CR3_ADC3_VREF_BIT MH_BIT(13U)

void adc_deinit(adc_reg_t *adc)
{
    uint32_t mask = 0UL;

    MH_ASSERT(ADC_INSTANCE_VALID(adc));

    if (adc == ADC1) {
        mask = RCC_APB2_ADC1;
    } else if (adc == ADC2) {
        mask = RCC_APB2_ADC2;
    } else if (adc == ADC3) {
        mask = RCC_APB2_ADC3;
    }

    if (mask != 0UL) {
        rcc_apb2_reset_enable(mask);
        rcc_apb2_reset_disable(mask);
    }
}

void adc_cfg_default(adc_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->mode            = ADC_MODE_INDEPENDENT;
    cfg->scan_mode       = false;
    cfg->continuous_mode = false;
    cfg->ext_trig        = ADC_EXT_TRIG_NONE;
    cfg->data_align      = ADC_ALIGN_RIGHT;
    cfg->nbr_of_channel  = 1U;
}

void adc_init(adc_reg_t *adc, const adc_cfg_t *cfg)
{
    uint32_t cr1_set;
    uint32_t cr2_set;
    uint32_t len;

    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(cfg != NULL);
    if ((adc == NULL) || (cfg == NULL)) {
        return;
    }
    MH_ASSERT(ADC_NBR_CHANNEL_VALID(cfg->nbr_of_channel));

    cr1_set = (uint32_t)cfg->mode | (cfg->scan_mode ? ADC_CR1_SCAN_MASK : 0UL);
    cr2_set = (uint32_t)cfg->ext_trig |
              ((cfg->data_align == ADC_ALIGN_LEFT) ? ADC_CR2_ALIGN_MASK : 0UL) |
              (cfg->continuous_mode ? ADC_CR2_CONT_MASK : 0UL);
    len     = (cfg->nbr_of_channel > 0U) ? (uint32_t)(cfg->nbr_of_channel - 1U) : 0UL;

    MH_REG_MOD(adc->cr1, ADC_CR1_DUALMOD_MASK | ADC_CR1_SCAN_MASK, cr1_set);
    MH_REG_MOD(adc->cr2, ADC_CR2_EXTSEL_MASK | ADC_CR2_ALIGN_MASK | ADC_CR2_CONT_MASK, cr2_set);
    MH_REG_MOD(adc->sqr1, ADC_SQR1_L_MASK, MH_FIELD_PREP(ADC_SQR1_L_MASK, ADC_SQR1_L_POS, len));
}

void adc_enable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr2 |= ADC_CR2_ADON_MASK;
}

void adc_disable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr2 &= ~ADC_CR2_ADON_MASK;
}

void adc_dma_enable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr2 |= ADC_CR2_DMA_MASK;
}

void adc_dma_disable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr2 &= ~ADC_CR2_DMA_MASK;
}

void adc_calibration_reset(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr2 |= ADC_CR2_RSTCAL_MASK;
}

bool adc_calibration_reset_busy(const adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    return (adc->cr2 & ADC_CR2_RSTCAL_MASK) != 0UL;
}

void adc_calibration_start(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr2 |= ADC_CR2_CAL_MASK;
}

bool adc_calibration_busy(const adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    return (adc->cr2 & ADC_CR2_CAL_MASK) != 0UL;
}

void adc_sw_start(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr2 |= (ADC_CR2_EXTTRIG_MASK | ADC_CR2_SWSTART_MASK);
}

void adc_sw_start_clear(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr2 &= ~(ADC_CR2_EXTTRIG_MASK | ADC_CR2_SWSTART_MASK);
}

void adc_ext_trig_enable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr2 |= ADC_CR2_EXTTRIG_MASK;
}

void adc_ext_trig_disable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr2 &= ~ADC_CR2_EXTTRIG_MASK;
}

static void adc_sample_time_set(adc_reg_t *adc, uint32_t ch_val, uint32_t smp_val)
{
    if (ch_val >= ADC_SMPR1_CH_BASE) {
        uint32_t shift = (ch_val - ADC_SMPR1_CH_BASE) * ADC_SMPR_SMP_WIDTH;
        MH_REG_MOD(adc->smpr1, (ADC_SMPR_SMP_MASK << shift), (smp_val << shift));
    } else {
        uint32_t shift = ch_val * ADC_SMPR_SMP_WIDTH;
        MH_REG_MOD(adc->smpr2, (ADC_SMPR_SMP_MASK << shift), (smp_val << shift));
    }
}

void adc_regular_channel_config(adc_reg_t *adc, adc_channel_t ch, adc_rank_t rank, adc_sample_time_t sample_time)
{
    uint32_t ch_val   = (uint32_t)ch;
    uint32_t rank_val = (uint32_t)rank;
    uint32_t smp_val  = (uint32_t)sample_time;

    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(ADC_CHANNEL_VALID(ch));
    MH_ASSERT(ADC_RANK_VALID(rank));
    MH_ASSERT(ADC_SAMPLE_TIME_VALID(sample_time));

    if ((ch_val > ADC_CHANNEL_MAX) || (smp_val > ADC_SAMPLE_TIME_MAX) ||
        (rank_val < ADC_REGULAR_RANK_MIN) || (rank_val > ADC_REGULAR_RANK_MAX)) {
        return;
    }

    adc_sample_time_set(adc, ch_val, smp_val);

    if (rank_val <= ADC_SQR3_RANK_MAX) {
        uint32_t shift = (rank_val - ADC_REGULAR_RANK_MIN) * ADC_SQR_SQ_WIDTH;
        MH_REG_MOD(adc->sqr3, (ADC_SQR_SQ_MASK << shift), (ch_val << shift));
    } else if (rank_val <= ADC_SQR2_RANK_MAX) {
        uint32_t shift = (rank_val - (ADC_SQR3_RANK_MAX + 1U)) * ADC_SQR_SQ_WIDTH;
        MH_REG_MOD(adc->sqr2, (ADC_SQR_SQ_MASK << shift), (ch_val << shift));
    } else {
        uint32_t shift = (rank_val - (ADC_SQR2_RANK_MAX + 1U)) * ADC_SQR_SQ_WIDTH;
        MH_REG_MOD(adc->sqr1, (ADC_SQR_SQ_MASK << shift), (ch_val << shift));
    }
}

uint16_t adc_conversion_value_get(const adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    return (uint16_t)adc->dr;
}

uint32_t adc_dual_conversion_value_get(void)
{
    return ADC1->dr;
}

void adc_temp_vref_enable(void)
{
    ADC1->cr2 |= ADC_CR2_TSVREFE_MASK;
}

void adc_temp_vref_disable(void)
{
    ADC1->cr2 &= ~ADC_CR2_TSVREFE_MASK;
}

void adc_internal_vref_enable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));

    if (adc == ADC1) {
        SYSCFG->cr3 = (SYSCFG->cr3 | SYSCFG_CR3_ADC1_VREF_BIT) | SYSCFG_CR3_UNLOCK_KEY;
    } else if (adc == ADC2) {
        SYSCFG->cr3 = (SYSCFG->cr3 | SYSCFG_CR3_ADC2_VREF_BIT) | SYSCFG_CR3_UNLOCK_KEY;
    } else if (adc == ADC3) {
        SYSCFG->cr3 = (SYSCFG->cr3 | SYSCFG_CR3_ADC3_VREF_BIT) | SYSCFG_CR3_UNLOCK_KEY;
    }
}

void adc_internal_vref_disable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));

    if (adc == ADC1) {
        SYSCFG->cr3 = (SYSCFG->cr3 & ~SYSCFG_CR3_ADC1_VREF_BIT) | SYSCFG_CR3_UNLOCK_KEY;
    } else if (adc == ADC2) {
        SYSCFG->cr3 = (SYSCFG->cr3 & ~SYSCFG_CR3_ADC2_VREF_BIT) | SYSCFG_CR3_UNLOCK_KEY;
    } else if (adc == ADC3) {
        SYSCFG->cr3 = (SYSCFG->cr3 & ~SYSCFG_CR3_ADC3_VREF_BIT) | SYSCFG_CR3_UNLOCK_KEY;
    }
}

void adc_watchdog_thresholds_set(adc_reg_t *adc, uint16_t high, uint16_t low)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(ADC_THRESHOLD_VALID(high));
    MH_ASSERT(ADC_THRESHOLD_VALID(low));
    adc->htr = (uint32_t)high;
    adc->ltr = (uint32_t)low;
}

void adc_watchdog_single_channel_set(adc_reg_t *adc, adc_channel_t ch)
{
    uint32_t ch_val = (uint32_t)ch;

    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(ch_val <= ADC_CHANNEL_MAX);
    if (ch_val > ADC_CHANNEL_MAX) {
        return;
    }

    MH_REG_MOD(adc->cr1, ADC_CR1_AWDCH_MASK, (ch_val & ADC_CR1_AWDCH_MASK));
}

void adc_watchdog_enable(adc_reg_t *adc, bool single_channel, bool regular, bool injected)
{
    uint32_t set;

    MH_ASSERT(ADC_INSTANCE_VALID(adc));

    set = (single_channel ? ADC_CR1_AWDSGL_MASK : 0UL) |
          (regular ? ADC_CR1_AWDEN_MASK : 0UL) |
          (injected ? ADC_CR1_JAWDEN_MASK : 0UL);
    MH_REG_MOD(adc->cr1, ADC_CR1_AWDSGL_MASK | ADC_CR1_AWDEN_MASK | ADC_CR1_JAWDEN_MASK, set);
}

void adc_watchdog_disable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr1 &= ~(ADC_CR1_AWDSGL_MASK | ADC_CR1_AWDEN_MASK | ADC_CR1_JAWDEN_MASK);
}

void adc_it_enable(adc_reg_t *adc, adc_it_mask_t it_mask)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(ADC_IT_VALID(it_mask));
    adc->cr1 |= (it_mask & ADC_IT_ALL_MASK);
}

void adc_it_disable(adc_reg_t *adc, adc_it_mask_t it_mask)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(ADC_IT_VALID(it_mask));
    adc->cr1 &= ~(it_mask & ADC_IT_ALL_MASK);
}

bool adc_flag_get(const adc_reg_t *adc, adc_flag_mask_t flag)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(ADC_FLAG_VALID(flag));
    return (adc->sr & flag) != 0UL;
}

void adc_flag_clear(adc_reg_t *adc, adc_flag_mask_t flags)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(ADC_FLAG_VALID(flags));
    adc->sr = ~flags;
}

bool adc_it_flag_get(const adc_reg_t *adc, adc_it_mask_t it_flag)
{
    uint32_t sr_mask = 0UL;

    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(ADC_IT_VALID(it_flag));

    if ((it_flag & ADC_IT_EOC) != 0UL) {
        sr_mask |= ADC_FLAG_EOC;
    }
    if ((it_flag & ADC_IT_AWD) != 0UL) {
        sr_mask |= ADC_FLAG_AWD;
    }
    if ((it_flag & ADC_IT_JEOC) != 0UL) {
        sr_mask |= ADC_FLAG_JEOC;
    }

    return ((adc->cr1 & it_flag) != 0UL) && ((adc->sr & sr_mask) != 0UL);
}

void adc_it_flag_clear(adc_reg_t *adc, adc_it_mask_t it_mask)
{
    uint32_t sr_mask = 0UL;

    MH_ASSERT(ADC_INSTANCE_VALID(adc));

    if ((it_mask & ADC_IT_EOC) != 0UL) {
        sr_mask |= ADC_FLAG_EOC;
    }
    if ((it_mask & ADC_IT_AWD) != 0UL) {
        sr_mask |= ADC_FLAG_AWD;
    }
    if ((it_mask & ADC_IT_JEOC) != 0UL) {
        sr_mask |= ADC_FLAG_JEOC;
    }

    adc->sr = ~sr_mask;
}

bool adc_sw_start_pending(const adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    return (adc->cr2 & ADC_CR2_SWSTART_MASK) != 0UL;
}

void adc_regular_disc_count_set(adc_reg_t *adc, uint8_t count)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(ADC_DISC_COUNT_VALID(count));
    if (ADC_DISC_COUNT_VALID(count)) {
        MH_REG_MOD(adc->cr1, ADC_CR1_DISCNUM_MASK,
                   MH_FIELD_PREP(ADC_CR1_DISCNUM_MASK, ADC_CR1_DISCNUM_POS, count - 1U));
    }
}

void adc_regular_disc_enable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_REG_MOD(adc->cr1, ADC_CR1_JDISCEN_MASK, ADC_CR1_DISCEN_MASK);
}

void adc_regular_disc_disable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr1 &= ~ADC_CR1_DISCEN_MASK;
}

void adc_auto_injected_enable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    /* Automatic injection uses the regular end-of-sequence, not an external edge. */
    adc->cr2 &= ~ADC_CR2_JEXTTRIG_MASK;
    MH_REG_MOD(adc->cr1, ADC_CR1_JDISCEN_MASK, ADC_CR1_JAUTO_MASK);
}

void adc_auto_injected_disable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr1 &= ~ADC_CR1_JAUTO_MASK;
}

void adc_injected_disc_enable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_REG_MOD(adc->cr1, ADC_CR1_JAUTO_MASK | ADC_CR1_DISCEN_MASK, ADC_CR1_JDISCEN_MASK);
}

void adc_injected_disc_disable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr1 &= ~ADC_CR1_JDISCEN_MASK;
}

void adc_injected_trig_set(adc_reg_t *adc, adc_injected_trig_t trigger)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT((uint32_t)trigger <= (uint32_t)ADC_INJECTED_TRIG_SOFTWARE);
    if ((uint32_t)trigger <= (uint32_t)ADC_INJECTED_TRIG_SOFTWARE) {
        MH_REG_MOD(adc->cr2, ADC_CR2_JEXTSEL_MASK,
                   MH_FIELD_PREP(ADC_CR2_JEXTSEL_MASK, ADC_CR2_JEXTSEL_POS, trigger));
    }
}

void adc_injected_trig_enable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr2 |= ADC_CR2_JEXTTRIG_MASK;
}

void adc_injected_trig_disable(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr2 &= ~ADC_CR2_JEXTTRIG_MASK;
}

void adc_injected_sw_start(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr2 |= ADC_CR2_JEXTTRIG_MASK | ADC_CR2_JSWSTART_MASK;
}

void adc_injected_sw_start_clear(adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    adc->cr2 &= ~(ADC_CR2_JEXTTRIG_MASK | ADC_CR2_JSWSTART_MASK);
}

bool adc_injected_sw_start_pending(const adc_reg_t *adc)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    return (adc->cr2 & ADC_CR2_JSWSTART_MASK) != 0UL;
}

void adc_injected_sequence_length_set(adc_reg_t *adc, uint8_t length)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(ADC_INJECTED_LENGTH_VALID(length));
    if (ADC_INJECTED_LENGTH_VALID(length)) {
        MH_REG_MOD(adc->jsqr, ADC_JSQR_JL_MASK,
                   MH_FIELD_PREP(ADC_JSQR_JL_MASK, ADC_JSQR_JL_POS, length - 1U));
    }
}

void adc_injected_channel_config(adc_reg_t *adc, adc_channel_t ch, adc_rank_t rank,
                                 adc_sample_time_t sample_time)
{
    uint32_t length;
    uint32_t shift;

    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(ADC_CHANNEL_VALID(ch));
    MH_ASSERT(ADC_SAMPLE_TIME_VALID(sample_time));
    length = MH_FIELD_GET(ADC_JSQR_JL_MASK, ADC_JSQR_JL_POS, adc->jsqr) + 1UL;
    MH_ASSERT(((uint32_t)rank >= 1UL) && ((uint32_t)rank <= length));
    if (!ADC_CHANNEL_VALID(ch) || !ADC_SAMPLE_TIME_VALID(sample_time) ||
        ((uint32_t)rank < 1UL) || ((uint32_t)rank > length)) {
        return;
    }

    adc_sample_time_set(adc, (uint32_t)ch, (uint32_t)sample_time);
    /* Hardware right-aligns shorter injected sequences in JSQ1 through JSQ4. */
    shift = (3UL + (uint32_t)rank - length) * ADC_SQR_SQ_WIDTH;
    MH_REG_MOD(adc->jsqr, ADC_SQR_SQ_MASK << shift, (uint32_t)ch << shift);
}

void adc_injected_offset_set(adc_reg_t *adc, adc_rank_t rank, uint16_t offset)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(ADC_INJECTED_LENGTH_VALID((uint32_t)rank));
    MH_ASSERT(ADC_THRESHOLD_VALID(offset));
    if (!ADC_THRESHOLD_VALID(offset)) {
        return;
    }

    switch (rank) {
    case ADC_RANK_1:
        adc->jofr1 = offset;
        break;
    case ADC_RANK_2:
        adc->jofr2 = offset;
        break;
    case ADC_RANK_3:
        adc->jofr3 = offset;
        break;
    case ADC_RANK_4:
        adc->jofr4 = offset;
        break;
    default:
        break;
    }
}

uint16_t adc_injected_value_get(const adc_reg_t *adc, adc_rank_t rank)
{
    MH_ASSERT(ADC_INSTANCE_VALID(adc));
    MH_ASSERT(ADC_INJECTED_LENGTH_VALID((uint32_t)rank));

    switch (rank) {
    case ADC_RANK_1:
        return (uint16_t)adc->jdr1;
    case ADC_RANK_2:
        return (uint16_t)adc->jdr2;
    case ADC_RANK_3:
        return (uint16_t)adc->jdr3;
    case ADC_RANK_4:
        return (uint16_t)adc->jdr4;
    default:
        return 0U;
    }
}
