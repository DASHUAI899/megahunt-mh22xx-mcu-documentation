/**
 * @file    mh22xx_tim.c
 * @brief   Timer (TIM) peripheral driver implementation for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#include "mh22xx_tim.h"
#include "mh22xx_rcc.h"

#define TIM_CR1_CEN_MASK       (0x0001U)
#define TIM_CR1_ARPE_MASK      (0x0080U)
#define TIM_CR1_COUNTER_MODE_MASK (0x0070U)
#define TIM_CR1_CKD_MASK          (0x0300U)
#define TIM_CR1_CFG_MASK          (TIM_CR1_COUNTER_MODE_MASK | TIM_CR1_CKD_MASK)
#define TIM_CR2_MMS_MASK       (0x0070U)
#define TIM_CR2_OIS_BASE_POS   (8U)
#define TIM_CR2_OIS_CH_WIDTH   (2U)
#define TIM_CR2_OIS_CH_MASK    (0x0003U)
#define TIM_CR2_OIS_MAIN_BIT   (0x0001U)
#define TIM_CR2_OIS_COMP_BIT   (0x0002U)
#define TIM_EGR_UG_MASK        (0x0001U)
#define TIM_BDTR_MOE_MASK      (0x8000U)
#define TIM_BDTR_CFG_MASK      (0x7FFFU)
#define TIM_BDTR_LOCK_POS      (8U)
#define TIM_BDTR_OSSI_MASK     ((uint16_t)MH_BIT(10U))
#define TIM_BDTR_OSSR_MASK     ((uint16_t)MH_BIT(11U))
#define TIM_BDTR_BKE_MASK      ((uint16_t)MH_BIT(12U))
#define TIM_BDTR_BKP_MASK      ((uint16_t)MH_BIT(13U))
#define TIM_BDTR_AOE_MASK      ((uint16_t)MH_BIT(14U))
#define TIM_CR1_UDIS_MASK      ((uint16_t)MH_BIT(1U))
#define TIM_CR1_URS_MASK       ((uint16_t)MH_BIT(2U))
#define TIM_CR1_OPM_MASK       ((uint16_t)MH_BIT(3U))
#define TIM_CR2_CCPC_MASK      ((uint16_t)MH_BIT(0U))
#define TIM_CR2_CCUS_MASK      ((uint16_t)MH_BIT(2U))
#define TIM_CR2_CCDS_MASK      ((uint16_t)MH_BIT(3U))
#define TIM_CR2_TI1S_MASK      ((uint16_t)MH_BIT(7U))
#define TIM_SMCR_SMS_MASK      (0x0007U)
#define TIM_SMCR_TS_POS        (4U)
#define TIM_SMCR_TS_MASK       (0x07U << TIM_SMCR_TS_POS)
#define TIM_SMCR_MSM_MASK      ((uint16_t)MH_BIT(7U))
#define TIM_SMCR_ETF_POS       (8U)
#define TIM_SMCR_ETF_MASK      (0x0FU << TIM_SMCR_ETF_POS)
#define TIM_SMCR_ETPS_POS      (12U)
#define TIM_SMCR_ETPS_MASK     (0x03U << TIM_SMCR_ETPS_POS)
#define TIM_SMCR_ECE_MASK      ((uint16_t)MH_BIT(14U))
#define TIM_SMCR_ETP_MASK      ((uint16_t)MH_BIT(15U))
#define TIM_CCMR_OC_FAST_MASK  ((uint16_t)MH_BIT(2U))
#define TIM_CCMR_OC_MODE_MASK  (0x0070U)
#define TIM_CCMR_OC_CLEAR_MASK ((uint16_t)MH_BIT(7U))
#define TIM_DCR_DBL_POS        (8U)
#define TIM_DMA_BURST_MAX_COUNT (18U)
#define TIM_OPM_INSTANCE_VALID(x)                                                       \
    (TIM_SLAVE_INSTANCE_VALID(x) || ((x) == TIM6) || ((x) == TIM7))
#define TIM_EVENTS_FULL        (TIM_EVENT_UPDATE | TIM_EVENT_CC1 | TIM_EVENT_CC2 | \
                                TIM_EVENT_CC3 | TIM_EVENT_CC4 | TIM_EVENT_TRIGGER)

#define TIM_CCER_CH_WIDTH      (4UL)
#define TIM_CCER_CH_MASK       (0x000FU)
#define TIM_CCER_CCE_BIT       (0x0001U)
#define TIM_CCER_CCP_BIT       (0x0002U)
#define TIM_CCER_CCNE_BIT      (0x0004U)
#define TIM_CCER_CCNP_BIT      (0x0008U)
#define TIM_CCER_IC_POL_MASK   (0x000AU)

#define TIM_CCMR_HIGH_SHIFT    (8U)
#define TIM_CCMR_OC_CFG_MASK   (0x0073U)
#define TIM_CCMR_IC_CFG_MASK   (0x00FFU)
#define TIM_CCMR_IC_SEL_MASK   (0x0003U)
#define TIM_CCMR_IC_PSC_MASK   (0x000CU)
#define TIM_CCMR_IC_FLT_POS    (4U)
#define TIM_CCMR_IC_FLT_MASK   (0x0FU)
#define TIM_CCMR_OC1PE_MASK    ((uint16_t)MH_BIT(3U))
#define TIM_CCMR_OC2PE_MASK    ((uint16_t)MH_BIT(11U))

static tim_event_mask_t tim_event_supported_get(const tim_reg_t *tim)
{
    if (TIM_ADV_INSTANCE_VALID(tim)) {
        return TIM_EVENTS_FULL | TIM_EVENT_COM | TIM_EVENT_BREAK;
    }
    if (TIM_FULL_INSTANCE_VALID(tim)) {
        return TIM_EVENTS_FULL;
    }
    if ((tim == TIM10) || (tim == TIM11)) {
        return TIM_EVENT_UPDATE | TIM_EVENT_CC1;
    }
    if ((tim == TIM6) || (tim == TIM7)) {
        return TIM_EVENT_UPDATE;
    }
    return 0U;
}

static bool tim_channel_supported(const tim_reg_t *tim, tim_channel_t ch)
{
    if (!TIM_CHANNEL_VALID(ch)) {
        return false;
    }
    if (TIM_FULL_INSTANCE_VALID(tim)) {
        return true;
    }
    return ((tim == TIM10) || (tim == TIM11)) &&
           (ch == TIM_CH_1);
}

/* Basic timers only generate update DMA requests. TIM10/11 have no DMA. */
static tim_dma_mask_t tim_dma_supported_get(const tim_reg_t *tim)
{
    if (TIM_ADV_INSTANCE_VALID(tim)) {
        return TIM_DMA_UPDATE | TIM_DMA_CC1 | TIM_DMA_CC2 | TIM_DMA_CC3 |
               TIM_DMA_CC4 | TIM_DMA_COM | TIM_DMA_TRIGGER;
    }
    if (TIM_FULL_INSTANCE_VALID(tim)) {
        return TIM_DMA_UPDATE | TIM_DMA_CC1 | TIM_DMA_CC2 | TIM_DMA_CC3 |
               TIM_DMA_CC4 | TIM_DMA_TRIGGER;
    }
    return ((tim == TIM6) || (tim == TIM7)) ? TIM_DMA_UPDATE : 0U;
}

static tim_flag_mask_t tim_flags_supported_get(const tim_reg_t *tim)
{
    tim_flag_mask_t events = tim_event_supported_get(tim);
    /* CCxOF is eight bits above the corresponding CCxIF. */
    return events | ((events & (TIM_FLAG_CC1 | TIM_FLAG_CC2 | TIM_FLAG_CC3 | TIM_FLAG_CC4)) << 8U);
}

void tim_deinit(tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));

    if (tim == TIM1) {
        rcc_apb2_reset_enable(RCC_APB2_TIM1);
        rcc_apb2_reset_disable(RCC_APB2_TIM1);
    } else if (tim == TIM8) {
        rcc_apb2_reset_enable(RCC_APB2_TIM8);
        rcc_apb2_reset_disable(RCC_APB2_TIM8);
    } else if (tim == TIM10) {
        rcc_apb2_reset_enable(RCC_APB2_TIM10);
        rcc_apb2_reset_disable(RCC_APB2_TIM10);
    } else if (tim == TIM11) {
        rcc_apb2_reset_enable(RCC_APB2_TIM11);
        rcc_apb2_reset_disable(RCC_APB2_TIM11);
    } else if (tim == TIM2) {
        rcc_apb1_reset_enable(RCC_APB1_TIM2);
        rcc_apb1_reset_disable(RCC_APB1_TIM2);
    } else if (tim == TIM3) {
        rcc_apb1_reset_enable(RCC_APB1_TIM3);
        rcc_apb1_reset_disable(RCC_APB1_TIM3);
    } else if (tim == TIM4) {
        rcc_apb1_reset_enable(RCC_APB1_TIM4);
        rcc_apb1_reset_disable(RCC_APB1_TIM4);
    } else if (tim == TIM5) {
        rcc_apb1_reset_enable(RCC_APB1_TIM5);
        rcc_apb1_reset_disable(RCC_APB1_TIM5);
    } else if (tim == TIM6) {
        rcc_apb1_reset_enable(RCC_APB1_TIM6);
        rcc_apb1_reset_disable(RCC_APB1_TIM6);
    } else if (tim == TIM7) {
        rcc_apb1_reset_enable(RCC_APB1_TIM7);
        rcc_apb1_reset_disable(RCC_APB1_TIM7);
    }
}

void tim_base_cfg_default(tim_base_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->prescaler          = 0U;
    cfg->counter_mode       = TIM_CNT_UP;
    cfg->period             = 0xFFFFU;
    cfg->clock_div          = TIM_CKD_DIV1;
    cfg->repetition_counter = 0U;
}

void tim_base_init(tim_reg_t *tim, const tim_base_cfg_t *cfg)
{
    uint16_t cr1;

    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(cfg != NULL);
    if (!TIM_INSTANCE_VALID(tim) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(TIM_COUNTER_MODE_VALID(cfg->counter_mode));
    MH_ASSERT(TIM_CKD_VALID(cfg->clock_div));

    if (!TIM_COUNTER_MODE_VALID(cfg->counter_mode) || !TIM_CKD_VALID(cfg->clock_div) ||
        (!TIM_FULL_INSTANCE_VALID(tim) && (cfg->counter_mode != TIM_CNT_UP))) {
        return;
    }
    cr1 = tim->cr1;
    if ((tim == TIM10) || (tim == TIM11)) {
        cr1 = (uint16_t)((cr1 & (uint16_t)~TIM_CR1_CKD_MASK) | (uint16_t)cfg->clock_div);
    } else if (TIM_FULL_INSTANCE_VALID(tim)) {
        cr1 &= (uint16_t)(~TIM_CR1_CFG_MASK);
        cr1 |= (uint16_t)((uint16_t)cfg->counter_mode | (uint16_t)cfg->clock_div);
    }
    tim->cr1 = cr1;
    tim->arr = cfg->period;
    tim->psc = cfg->prescaler;

    if ((tim == TIM1) || (tim == TIM8)) {
        tim->rcr = (uint16_t)cfg->repetition_counter;
    }

    tim->egr = TIM_EGR_UG_MASK;
}

void tim_oc_cfg_default(tim_oc_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->mode              = TIM_OC_MODE_TIMING;
    cfg->output_enable     = false;
    cfg->output_n_enable   = false;
    cfg->pulse             = 0U;
    cfg->polarity          = TIM_POLARITY_HIGH;
    cfg->n_polarity        = TIM_POLARITY_HIGH;
    cfg->idle_state_high   = false;
    cfg->n_idle_state_high = false;
}

void tim_oc_init(tim_reg_t *tim, tim_channel_t ch, const tim_oc_cfg_t *cfg)
{
    uint32_t ccer_shift;
    uint16_t ccer_mask;
    uint16_t ccer_val = 0U;
    uint16_t ccmr_shift;
    uint16_t ccmr_mask;
    uint16_t ccmr_val;

    if (!tim_channel_supported(tim, ch)) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_CHANNEL_VALID(ch));
    MH_ASSERT(cfg != NULL);
    if (!TIM_INSTANCE_VALID(tim) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(TIM_OC_MODE_VALID(cfg->mode));
    MH_ASSERT(TIM_POLARITY_VALID(cfg->polarity));
    MH_ASSERT(TIM_POLARITY_VALID(cfg->n_polarity));

    ccer_shift = (uint32_t)ch * TIM_CCER_CH_WIDTH;
    ccer_mask  = (uint16_t)(TIM_CCER_CH_MASK << ccer_shift);
    ccmr_shift = (((uint32_t)ch & 1UL) != 0UL) ? TIM_CCMR_HIGH_SHIFT : 0U;
    ccmr_mask  = (uint16_t)(TIM_CCMR_OC_CFG_MASK << ccmr_shift);
    ccmr_val   = (uint16_t)((uint16_t)cfg->mode << ccmr_shift);

    /* Disable channel before reconfiguring */
    tim->ccer &= (uint16_t)(~(TIM_CCER_CCE_BIT << ccer_shift));

    if ((ch == TIM_CH_1) || (ch == TIM_CH_2)) {
        tim->ccmr1 = (uint16_t)((tim->ccmr1 & (uint16_t)(~ccmr_mask)) | ccmr_val);
    } else {
        tim->ccmr2 = (uint16_t)((tim->ccmr2 & (uint16_t)(~ccmr_mask)) | ccmr_val);
    }

    if (cfg->output_enable) {
        ccer_val |= (uint16_t)(TIM_CCER_CCE_BIT << ccer_shift);
    }
    if (cfg->polarity == TIM_POLARITY_LOW) {
        ccer_val |= (uint16_t)(TIM_CCER_CCP_BIT << ccer_shift);
    }

    if ((tim == TIM1) || (tim == TIM8)) {
        uint16_t ois_shift;
        if ((ch != TIM_CH_4) && cfg->output_n_enable) {
            ccer_val |= (uint16_t)(TIM_CCER_CCNE_BIT << ccer_shift);
        }
        if ((ch != TIM_CH_4) && (cfg->n_polarity == TIM_POLARITY_LOW)) {
            ccer_val |= (uint16_t)(TIM_CCER_CCNP_BIT << ccer_shift);
        }
        ois_shift = (uint16_t)(TIM_CR2_OIS_BASE_POS + ((uint16_t)ch * TIM_CR2_OIS_CH_WIDTH));
        tim->cr2 &= (uint16_t)(~(TIM_CR2_OIS_CH_MASK << ois_shift));
        if (cfg->idle_state_high) {
            tim->cr2 |= (uint16_t)(TIM_CR2_OIS_MAIN_BIT << ois_shift);
        }
        if ((ch != TIM_CH_4) && cfg->n_idle_state_high) {
            tim->cr2 |= (uint16_t)(TIM_CR2_OIS_COMP_BIT << ois_shift);
        }
    }

    tim->ccer = (uint16_t)((tim->ccer & (uint16_t)(~ccer_mask)) | ccer_val);
    tim_compare_set(tim, ch, cfg->pulse);
}

void tim_ic_cfg_default(tim_ic_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->channel   = TIM_CH_1;
    cfg->polarity  = TIM_IC_POLARITY_RISING;
    cfg->selection = TIM_IC_SEL_DIRECT;
    cfg->prescaler = TIM_IC_PSC_DIV1;
    cfg->filter    = 0U;
}

void tim_ic_init(tim_reg_t *tim, const tim_ic_cfg_t *cfg)
{
    uint32_t ccer_shift;
    uint16_t ccmr_shift;
    uint16_t ccmr_mask;
    uint16_t ccmr_val;

    if ((cfg == NULL) || !tim_channel_supported(tim, cfg->channel)) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(cfg != NULL);
    if (!TIM_INSTANCE_VALID(tim) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(TIM_CHANNEL_VALID(cfg->channel));
    MH_ASSERT(TIM_IC_POLARITY_VALID(cfg->polarity));
    MH_ASSERT(TIM_IC_SEL_VALID(cfg->selection));
    MH_ASSERT(TIM_IC_PSC_VALID(cfg->prescaler));
    MH_ASSERT(TIM_IC_FILTER_VALID(cfg->filter));

    ccer_shift = (uint32_t)cfg->channel * TIM_CCER_CH_WIDTH;
    ccmr_shift = (((uint32_t)cfg->channel & 1UL) != 0UL) ? TIM_CCMR_HIGH_SHIFT : 0U;
    ccmr_mask  = (uint16_t)(TIM_CCMR_IC_CFG_MASK << ccmr_shift);
    ccmr_val   = (uint16_t)((((uint16_t)cfg->selection & TIM_CCMR_IC_SEL_MASK) |
                             ((uint16_t)cfg->prescaler & TIM_CCMR_IC_PSC_MASK) |
                             ((uint16_t)(cfg->filter & TIM_CCMR_IC_FLT_MASK) << TIM_CCMR_IC_FLT_POS))
                            << ccmr_shift);

    tim->ccer &= (uint16_t)(~(TIM_CCER_CCE_BIT << ccer_shift));

    if ((cfg->channel == TIM_CH_1) || (cfg->channel == TIM_CH_2)) {
        tim->ccmr1 = (uint16_t)((tim->ccmr1 & (uint16_t)(~ccmr_mask)) | ccmr_val);
    } else {
        tim->ccmr2 = (uint16_t)((tim->ccmr2 & (uint16_t)(~ccmr_mask)) | ccmr_val);
    }

    tim->ccer &= (uint16_t)(~(TIM_CCER_IC_POL_MASK << ccer_shift));
    tim->ccer |= (uint16_t)((((uint16_t)cfg->polarity) | TIM_CCER_CCE_BIT) << ccer_shift);
}

void tim_enable(tim_reg_t *tim)
{
    if (!TIM_INSTANCE_VALID(tim)) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->cr1 |= TIM_CR1_CEN_MASK;
}

void tim_disable(tim_reg_t *tim)
{
    if (!TIM_INSTANCE_VALID(tim)) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->cr1 &= (uint16_t)(~TIM_CR1_CEN_MASK);
}

void tim_moe_enable(tim_reg_t *tim)
{
    if (!TIM_ADV_INSTANCE_VALID(tim)) {
        return;
    }
    MH_ASSERT(TIM_ADV_INSTANCE_VALID(tim));
    tim->bdtr |= TIM_BDTR_MOE_MASK;
}

void tim_moe_disable(tim_reg_t *tim)
{
    if (!TIM_ADV_INSTANCE_VALID(tim)) {
        return;
    }
    MH_ASSERT(TIM_ADV_INSTANCE_VALID(tim));
    tim->bdtr &= (uint16_t)(~TIM_BDTR_MOE_MASK);
}

void tim_arr_preload_enable(tim_reg_t *tim)
{
    if (!TIM_INSTANCE_VALID(tim)) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->cr1 |= TIM_CR1_ARPE_MASK;
}

void tim_arr_preload_disable(tim_reg_t *tim)
{
    if (!TIM_INSTANCE_VALID(tim)) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->cr1 &= (uint16_t)(~TIM_CR1_ARPE_MASK);
}

void tim_oc_preload_enable(tim_reg_t *tim, tim_channel_t ch)
{
    uint16_t bit;

    if (!tim_channel_supported(tim, ch)) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_CHANNEL_VALID(ch));
    bit = (((uint32_t)ch & 1UL) != 0UL) ? TIM_CCMR_OC2PE_MASK : TIM_CCMR_OC1PE_MASK;
    if ((ch == TIM_CH_1) || (ch == TIM_CH_2)) {
        tim->ccmr1 |= bit;
    } else {
        tim->ccmr2 |= bit;
    }
}

void tim_oc_preload_disable(tim_reg_t *tim, tim_channel_t ch)
{
    uint16_t bit;

    if (!tim_channel_supported(tim, ch)) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_CHANNEL_VALID(ch));
    bit = (((uint32_t)ch & 1UL) != 0UL) ? TIM_CCMR_OC2PE_MASK : TIM_CCMR_OC1PE_MASK;
    if ((ch == TIM_CH_1) || (ch == TIM_CH_2)) {
        tim->ccmr1 &= (uint16_t)(~bit);
    } else {
        tim->ccmr2 &= (uint16_t)(~bit);
    }
}

void tim_counter_set(tim_reg_t *tim, uint16_t value)
{
    if (!TIM_INSTANCE_VALID(tim)) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->cnt = value;
}

uint16_t tim_counter_get(const tim_reg_t *tim)
{
    if (!TIM_INSTANCE_VALID(tim)) {
        return 0U;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    return tim->cnt;
}

void tim_prescaler_set(tim_reg_t *tim, uint16_t prescaler, bool immediate)
{
    if (!TIM_INSTANCE_VALID(tim)) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->psc = prescaler;
    if (immediate) {
        tim->egr = TIM_EGR_UG_MASK;
    }
}

uint16_t tim_prescaler_get(const tim_reg_t *tim)
{
    if (!TIM_INSTANCE_VALID(tim)) {
        return 0U;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    return tim->psc;
}

void tim_autoreload_set(tim_reg_t *tim, uint16_t period)
{
    if (!TIM_INSTANCE_VALID(tim)) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->arr = period;
}

void tim_compare_set(tim_reg_t *tim, tim_channel_t ch, uint16_t value)
{
    if (!tim_channel_supported(tim, ch)) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_CHANNEL_VALID(ch));
    if (ch == TIM_CH_1) {
        tim->ccr1 = value;
    } else if (ch == TIM_CH_2) {
        tim->ccr2 = value;
    } else if (ch == TIM_CH_3) {
        tim->ccr3 = value;
    } else {
        tim->ccr4 = value;
    }
}

uint16_t tim_capture_get(const tim_reg_t *tim, tim_channel_t ch)
{
    if (!tim_channel_supported(tim, ch)) {
        return 0U;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_CHANNEL_VALID(ch));
    if (ch == TIM_CH_1) {
        return tim->ccr1;
    }
    if (ch == TIM_CH_2) {
        return tim->ccr2;
    }
    if (ch == TIM_CH_3) {
        return tim->ccr3;
    }
    return tim->ccr4;
}

void tim_ic_polarity_set(tim_reg_t *tim, tim_channel_t ch, tim_ic_polarity_t polarity)
{
    uint32_t shift;

    if (!tim_channel_supported(tim, ch)) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_CHANNEL_VALID(ch));
    MH_ASSERT(TIM_IC_POLARITY_VALID(polarity));
    shift = (uint32_t)ch * TIM_CCER_CH_WIDTH;
    tim->ccer &= (uint16_t)(~(TIM_CCER_IC_POL_MASK << shift));
    tim->ccer |= (uint16_t)((uint16_t)polarity << shift);
}

void tim_trgo_set(tim_reg_t *tim, tim_trgo_t trgo)
{
    if (!TIM_OPM_INSTANCE_VALID(tim)) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_TRGO_VALID(trgo));
    tim->cr2 = (uint16_t)((tim->cr2 & (uint16_t)(~TIM_CR2_MMS_MASK)) | (uint16_t)trgo);
}

void tim_update_event_generate(tim_reg_t *tim)
{
    if (!TIM_INSTANCE_VALID(tim)) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->egr = TIM_EGR_UG_MASK;
}

void tim_dma_enable(tim_reg_t *tim, tim_dma_mask_t dma_mask)
{
    if (!TIM_DMA_VALID(dma_mask) || ((dma_mask & ~tim_dma_supported_get(tim)) != 0U)) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_DMA_VALID(dma_mask));
    tim->dier |= (uint16_t)dma_mask;
}

void tim_dma_disable(tim_reg_t *tim, tim_dma_mask_t dma_mask)
{
    if (!TIM_DMA_VALID(dma_mask) || ((dma_mask & ~tim_dma_supported_get(tim)) != 0U)) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_DMA_VALID(dma_mask));
    tim->dier &= (uint16_t)(~dma_mask);
}

void tim_it_enable(tim_reg_t *tim, tim_it_mask_t it_mask)
{
    if ((it_mask & ~tim_event_supported_get(tim)) != 0U) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_IT_VALID(it_mask));
    tim->dier |= (uint16_t)it_mask;
}

void tim_it_disable(tim_reg_t *tim, tim_it_mask_t it_mask)
{
    if ((it_mask & ~tim_event_supported_get(tim)) != 0U) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_IT_VALID(it_mask));
    tim->dier &= (uint16_t)(~it_mask);
}

bool tim_flag_get(const tim_reg_t *tim, tim_flag_mask_t flag)
{
    if ((flag & ~tim_flags_supported_get(tim)) != 0U) {
        return false;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_FLAG_VALID(flag));
    return (tim->sr & (uint16_t)flag) != 0U;
}

void tim_flag_clear(tim_reg_t *tim, tim_flag_mask_t flags)
{
    if ((flags & ~tim_flags_supported_get(tim)) != 0U) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_FLAG_VALID(flags));
    tim->sr = (uint16_t)(~flags);
}

bool tim_it_flag_get(const tim_reg_t *tim, tim_it_mask_t it_flag)
{
    if ((it_flag & ~tim_event_supported_get(tim)) != 0U) {
        return false;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_IT_VALID(it_flag));
    return ((tim->sr & (uint16_t)it_flag) != 0U) && ((tim->dier & (uint16_t)it_flag) != 0U);
}

void tim_it_flag_clear(tim_reg_t *tim, tim_it_mask_t it_mask)
{
    if ((it_mask & ~tim_event_supported_get(tim)) != 0U) {
        return;
    }
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_IT_VALID(it_mask));
    tim->sr = (uint16_t)(~it_mask);
}

void tim_bdtr_cfg_default(tim_bdtr_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg != NULL) {
        *cfg = (tim_bdtr_cfg_t){.break_polarity = TIM_POLARITY_LOW};
    }
}

void tim_bdtr_config(tim_reg_t *tim, const tim_bdtr_cfg_t *cfg)
{
    uint16_t bits;

    MH_ASSERT(TIM_ADV_INSTANCE_VALID(tim));
    MH_ASSERT(cfg != NULL);
    if (!TIM_ADV_INSTANCE_VALID(tim) || (cfg == NULL)) {
        return;
    }
    MH_ASSERT((uint32_t)cfg->lock <= (uint32_t)TIM_LOCK_LEVEL_3);
    MH_ASSERT(TIM_POLARITY_VALID(cfg->break_polarity));
    if (((uint32_t)cfg->lock > (uint32_t)TIM_LOCK_LEVEL_3) ||
        !TIM_POLARITY_VALID(cfg->break_polarity)) {
        return;
    }

    bits = (uint16_t)cfg->dead_time | ((uint16_t)cfg->lock << TIM_BDTR_LOCK_POS) |
           (cfg->off_state_idle ? TIM_BDTR_OSSI_MASK : 0U) |
           (cfg->off_state_run ? TIM_BDTR_OSSR_MASK : 0U) |
           (cfg->break_enable ? TIM_BDTR_BKE_MASK : 0U) |
           ((cfg->break_polarity == TIM_POLARITY_HIGH) ? TIM_BDTR_BKP_MASK : 0U) |
           (cfg->automatic_output ? TIM_BDTR_AOE_MASK : 0U);
    MH_REG_MOD(tim->bdtr, TIM_BDTR_CFG_MASK, bits);
}

void tim_pwm_input_config(tim_reg_t *tim, const tim_ic_cfg_t *cfg)
{
    tim_ic_cfg_t paired;

    MH_ASSERT(TIM_SLAVE_INSTANCE_VALID(tim));
    MH_ASSERT(cfg != NULL);
    if (!TIM_SLAVE_INSTANCE_VALID(tim) || (cfg == NULL)) {
        return;
    }
    MH_ASSERT((cfg->channel == TIM_CH_1) || (cfg->channel == TIM_CH_2));
    MH_ASSERT((cfg->selection == TIM_IC_SEL_DIRECT) || (cfg->selection == TIM_IC_SEL_INDIRECT));
    MH_ASSERT((cfg->polarity == TIM_IC_POLARITY_RISING) ||
              (cfg->polarity == TIM_IC_POLARITY_FALLING));
    if (((cfg->channel != TIM_CH_1) && (cfg->channel != TIM_CH_2)) ||
        ((cfg->selection != TIM_IC_SEL_DIRECT) && (cfg->selection != TIM_IC_SEL_INDIRECT)) ||
        ((cfg->polarity != TIM_IC_POLARITY_RISING) &&
         (cfg->polarity != TIM_IC_POLARITY_FALLING)) ||
        !TIM_IC_PSC_VALID(cfg->prescaler) || !TIM_IC_FILTER_VALID(cfg->filter)) {
        return;
    }

    paired = *cfg;
    paired.channel = (cfg->channel == TIM_CH_1) ? TIM_CH_2 : TIM_CH_1;
    paired.selection = (cfg->selection == TIM_IC_SEL_DIRECT) ? TIM_IC_SEL_INDIRECT :
                                                               TIM_IC_SEL_DIRECT;
    paired.polarity = (cfg->polarity == TIM_IC_POLARITY_RISING) ? TIM_IC_POLARITY_FALLING :
                                                                TIM_IC_POLARITY_RISING;
    tim_ic_init(tim, cfg);
    tim_ic_init(tim, &paired);
}

void tim_encoder_config(tim_reg_t *tim, tim_encoder_mode_t mode,
                        tim_ic_polarity_t ti1_polarity, tim_ic_polarity_t ti2_polarity)
{
    tim_ic_cfg_t input;

    MH_ASSERT(TIM_FULL_INSTANCE_VALID(tim));
    MH_ASSERT(((uint32_t)mode >= (uint32_t)TIM_ENCODER_TI1) &&
              ((uint32_t)mode <= (uint32_t)TIM_ENCODER_TI12));
    MH_ASSERT((ti1_polarity == TIM_IC_POLARITY_RISING) ||
              (ti1_polarity == TIM_IC_POLARITY_FALLING));
    MH_ASSERT((ti2_polarity == TIM_IC_POLARITY_RISING) ||
              (ti2_polarity == TIM_IC_POLARITY_FALLING));
    if (!TIM_FULL_INSTANCE_VALID(tim) || ((uint32_t)mode < (uint32_t)TIM_ENCODER_TI1) ||
        ((uint32_t)mode > (uint32_t)TIM_ENCODER_TI12) ||
        ((ti1_polarity != TIM_IC_POLARITY_RISING) && (ti1_polarity != TIM_IC_POLARITY_FALLING)) ||
        ((ti2_polarity != TIM_IC_POLARITY_RISING) && (ti2_polarity != TIM_IC_POLARITY_FALLING))) {
        return;
    }

    tim_ic_cfg_default(&input);
    input.polarity = ti1_polarity;
    tim_ic_init(tim, &input);
    input.channel = TIM_CH_2;
    input.polarity = ti2_polarity;
    tim_ic_init(tim, &input);
    MH_REG_MOD(tim->smcr, TIM_SMCR_SMS_MASK | TIM_SMCR_ECE_MASK, (uint16_t)mode);
}

void tim_etr_config(tim_reg_t *tim, tim_etr_prescaler_t prescaler,
                    tim_polarity_t polarity, uint8_t filter)
{
    MH_ASSERT(TIM_FULL_INSTANCE_VALID(tim));
    MH_ASSERT((uint32_t)prescaler <= (uint32_t)TIM_ETR_DIV8);
    MH_ASSERT(TIM_POLARITY_VALID(polarity));
    MH_ASSERT(TIM_IC_FILTER_VALID(filter));
    if (!TIM_FULL_INSTANCE_VALID(tim) || ((uint32_t)prescaler > (uint32_t)TIM_ETR_DIV8) ||
        !TIM_POLARITY_VALID(polarity) || !TIM_IC_FILTER_VALID(filter)) {
        return;
    }

    MH_REG_MOD(tim->smcr, TIM_SMCR_ETF_MASK | TIM_SMCR_ETPS_MASK | TIM_SMCR_ETP_MASK,
               ((uint16_t)filter << TIM_SMCR_ETF_POS) |
               ((uint16_t)prescaler << TIM_SMCR_ETPS_POS) |
               ((polarity == TIM_POLARITY_LOW) ? TIM_SMCR_ETP_MASK : 0U));
}

void tim_trigger_set(tim_reg_t *tim, tim_trigger_t trigger)
{
    MH_ASSERT(TIM_SLAVE_INSTANCE_VALID(tim));
    MH_ASSERT((uint32_t)trigger <= (uint32_t)TIM_TRIGGER_ETR);
    if (TIM_SLAVE_INSTANCE_VALID(tim) && ((uint32_t)trigger <= (uint32_t)TIM_TRIGGER_ETR) &&
        ((trigger != TIM_TRIGGER_ETR) || TIM_FULL_INSTANCE_VALID(tim))) {
        MH_REG_MOD(tim->smcr, TIM_SMCR_TS_MASK, (uint16_t)trigger << TIM_SMCR_TS_POS);
    }
}

void tim_slave_mode_set(tim_reg_t *tim, tim_slave_mode_t mode)
{
    bool valid_mode = (mode == TIM_SLAVE_DISABLED) ||
                      (((uint32_t)mode >= (uint32_t)TIM_SLAVE_RESET) &&
                       ((uint32_t)mode <= (uint32_t)TIM_SLAVE_EXTERNAL_CLOCK1));

    MH_ASSERT(TIM_SLAVE_INSTANCE_VALID(tim));
    MH_ASSERT(valid_mode);
    if (TIM_SLAVE_INSTANCE_VALID(tim) && valid_mode) {
        MH_REG_MOD(tim->smcr, TIM_SMCR_SMS_MASK, (uint16_t)mode);
    }
}

void tim_internal_clock_select(tim_reg_t *tim)
{
    tim_slave_mode_set(tim, TIM_SLAVE_DISABLED);
    if (TIM_FULL_INSTANCE_VALID(tim)) {
        tim_external_clock2_disable(tim);
    }
}

void tim_external_clock1_config(tim_reg_t *tim, tim_trigger_t trigger)
{
    uint16_t clear = TIM_SMCR_TS_MASK | TIM_SMCR_SMS_MASK;

    MH_ASSERT(TIM_SLAVE_INSTANCE_VALID(tim));
    MH_ASSERT((uint32_t)trigger <= (uint32_t)TIM_TRIGGER_ETR);
    if (!TIM_SLAVE_INSTANCE_VALID(tim) || ((uint32_t)trigger > (uint32_t)TIM_TRIGGER_ETR) ||
        ((trigger == TIM_TRIGGER_ETR) && !TIM_FULL_INSTANCE_VALID(tim))) {
        return;
    }
    if (TIM_FULL_INSTANCE_VALID(tim)) {
        clear |= TIM_SMCR_ECE_MASK;
    }

    MH_REG_MOD(tim->smcr, clear, ((uint16_t)trigger << TIM_SMCR_TS_POS) |
                               TIM_SLAVE_EXTERNAL_CLOCK1);
}

void tim_ti_external_clock_config(tim_reg_t *tim, tim_trigger_t trigger,
                                  tim_ic_polarity_t polarity, uint8_t filter)
{
    tim_ic_cfg_t cfg;
    bool valid_trigger = (trigger == TIM_TRIGGER_TI1) || (trigger == TIM_TRIGGER_TI2) ||
                         (trigger == TIM_TRIGGER_TI1_EDGE);

    MH_ASSERT(TIM_SLAVE_INSTANCE_VALID(tim));
    MH_ASSERT(valid_trigger);
    MH_ASSERT(TIM_IC_POLARITY_VALID(polarity));
    MH_ASSERT(TIM_IC_FILTER_VALID(filter));
    if (!TIM_SLAVE_INSTANCE_VALID(tim) || !valid_trigger ||
        !TIM_IC_POLARITY_VALID(polarity) || !TIM_IC_FILTER_VALID(filter)) {
        return;
    }

    tim_ic_cfg_default(&cfg);
    cfg.channel = (trigger == TIM_TRIGGER_TI2) ? TIM_CH_2 : TIM_CH_1;
    cfg.polarity = polarity;
    cfg.filter = filter;
    tim_ic_init(tim, &cfg);
    tim_external_clock1_config(tim, trigger);
}

void tim_external_clock2_enable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_FULL_INSTANCE_VALID(tim));
    if (TIM_FULL_INSTANCE_VALID(tim)) {
        if ((tim->smcr & TIM_SMCR_SMS_MASK) == (uint16_t)TIM_SLAVE_EXTERNAL_CLOCK1) {
            tim_slave_mode_set(tim, TIM_SLAVE_DISABLED);
        }
        tim->smcr |= TIM_SMCR_ECE_MASK;
    }
}

void tim_external_clock2_disable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_FULL_INSTANCE_VALID(tim));
    if (TIM_FULL_INSTANCE_VALID(tim)) {
        tim->smcr &= (uint16_t)~TIM_SMCR_ECE_MASK;
    }
}

void tim_event_generate(tim_reg_t *tim, tim_event_mask_t events)
{
    tim_event_mask_t supported = tim_event_supported_get(tim);

    MH_ASSERT((events != 0U) && ((events & (uint16_t)~supported) == 0U));
    if ((events != 0U) && ((events & (uint16_t)~supported) == 0U)) {
        tim->egr = events;
    }
}

void tim_dma_burst_config(tim_reg_t *tim, tim_dma_base_t base, uint8_t count)
{
    MH_ASSERT(TIM_FULL_INSTANCE_VALID(tim));
    MH_ASSERT((count >= 1U) && (count <= TIM_DMA_BURST_MAX_COUNT));
    MH_ASSERT((uint32_t)base <= (uint32_t)TIM_DMA_BASE_DCR);
    if (!TIM_FULL_INSTANCE_VALID(tim) || (count == 0U) || (count > TIM_DMA_BURST_MAX_COUNT) ||
        ((uint32_t)base > (uint32_t)TIM_DMA_BASE_DCR) ||
        (((uint32_t)base + count - 1U) > (uint32_t)TIM_DMA_BASE_DCR)) {
        return;
    }

    tim->dcr = (uint16_t)base | ((uint16_t)(count - 1U) << TIM_DCR_DBL_POS);
}

static bool tim_n_channel_supported(const tim_reg_t *tim, tim_channel_t ch)
{
    return TIM_ADV_INSTANCE_VALID(tim) && TIM_CHANNEL_VALID(ch) && (ch != TIM_CH_4);
}

static void tim_ccmr_field_set(tim_reg_t *tim, tim_channel_t ch, uint16_t mask, uint16_t value)
{
    uint32_t shift = (((uint32_t)ch & 1UL) != 0UL) ? TIM_CCMR_HIGH_SHIFT : 0UL;
    __IO uint16_t *ccmr = (ch <= TIM_CH_2) ? &tim->ccmr1 : &tim->ccmr2;

    MH_REG_MOD(*ccmr, mask << shift, value << shift);
}

static void tim_ccer_field_set(tim_reg_t *tim, tim_channel_t ch, uint16_t field, bool set)
{
    uint16_t bit = (uint16_t)(field << ((uint32_t)ch * TIM_CCER_CH_WIDTH));
    MH_REG_MOD(tim->ccer, bit, set ? bit : 0U);
}

void tim_oc_mode_set(tim_reg_t *tim, tim_channel_t ch, tim_oc_mode_t mode)
{
    MH_ASSERT(tim_channel_supported(tim, ch));
    MH_ASSERT(TIM_OC_MODE_VALID(mode));
    if (tim_channel_supported(tim, ch) && TIM_OC_MODE_VALID(mode)) {
        tim_ccmr_field_set(tim, ch, TIM_CCMR_OC_MODE_MASK, (uint16_t)mode);
    }
}

void tim_oc_polarity_set(tim_reg_t *tim, tim_channel_t ch, tim_polarity_t polarity)
{
    MH_ASSERT(tim_channel_supported(tim, ch));
    MH_ASSERT(TIM_POLARITY_VALID(polarity));
    if (tim_channel_supported(tim, ch) && TIM_POLARITY_VALID(polarity)) {
        tim_ccer_field_set(tim, ch, TIM_CCER_CCP_BIT, polarity == TIM_POLARITY_LOW);
    }
}

void tim_oc_n_polarity_set(tim_reg_t *tim, tim_channel_t ch, tim_polarity_t polarity)
{
    MH_ASSERT(tim_n_channel_supported(tim, ch));
    MH_ASSERT(TIM_POLARITY_VALID(polarity));
    if (tim_n_channel_supported(tim, ch) && TIM_POLARITY_VALID(polarity)) {
        tim_ccer_field_set(tim, ch, TIM_CCER_CCNP_BIT, polarity == TIM_POLARITY_LOW);
    }
}

void tim_ic_prescaler_set(tim_reg_t *tim, tim_channel_t ch, tim_ic_psc_t prescaler)
{
    MH_ASSERT(tim_channel_supported(tim, ch));
    MH_ASSERT(TIM_IC_PSC_VALID(prescaler));
    if (tim_channel_supported(tim, ch) && TIM_IC_PSC_VALID(prescaler)) {
        tim_ccmr_field_set(tim, ch, TIM_CCMR_IC_PSC_MASK, (uint16_t)prescaler);
    }
}

void tim_cc_dma_on_update_enable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_FULL_INSTANCE_VALID(tim));
    if (TIM_FULL_INSTANCE_VALID(tim)) {
        tim->cr2 |= TIM_CR2_CCDS_MASK;
    }
}

void tim_cc_dma_on_update_disable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_FULL_INSTANCE_VALID(tim));
    if (TIM_FULL_INSTANCE_VALID(tim)) {
        tim->cr2 &= (uint16_t)~TIM_CR2_CCDS_MASK;
    }
}

void tim_master_slave_enable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_SLAVE_INSTANCE_VALID(tim));
    if (TIM_SLAVE_INSTANCE_VALID(tim)) {
        tim->smcr |= TIM_SMCR_MSM_MASK;
    }
}

void tim_master_slave_disable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_SLAVE_INSTANCE_VALID(tim));
    if (TIM_SLAVE_INSTANCE_VALID(tim)) {
        tim->smcr &= (uint16_t)~TIM_SMCR_MSM_MASK;
    }
}

void tim_hall_sensor_enable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_FULL_INSTANCE_VALID(tim));
    if (TIM_FULL_INSTANCE_VALID(tim)) {
        tim->cr2 |= TIM_CR2_TI1S_MASK;
    }
}

void tim_hall_sensor_disable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_FULL_INSTANCE_VALID(tim));
    if (TIM_FULL_INSTANCE_VALID(tim)) {
        tim->cr2 &= (uint16_t)~TIM_CR2_TI1S_MASK;
    }
}

void tim_one_pulse_enable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_OPM_INSTANCE_VALID(tim));
    if (TIM_OPM_INSTANCE_VALID(tim)) {
        tim->cr1 |= TIM_CR1_OPM_MASK;
    }
}

void tim_one_pulse_disable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_OPM_INSTANCE_VALID(tim));
    if (TIM_OPM_INSTANCE_VALID(tim)) {
        tim->cr1 &= (uint16_t)~TIM_CR1_OPM_MASK;
    }
}

void tim_com_trigger_enable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_ADV_INSTANCE_VALID(tim));
    if (TIM_ADV_INSTANCE_VALID(tim)) {
        tim->cr2 |= TIM_CR2_CCUS_MASK;
    }
}

void tim_com_trigger_disable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_ADV_INSTANCE_VALID(tim));
    if (TIM_ADV_INSTANCE_VALID(tim)) {
        tim->cr2 &= (uint16_t)~TIM_CR2_CCUS_MASK;
    }
}

void tim_cc_preload_enable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_ADV_INSTANCE_VALID(tim));
    if (TIM_ADV_INSTANCE_VALID(tim)) {
        tim->cr2 |= TIM_CR2_CCPC_MASK;
    }
}

void tim_cc_preload_disable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_ADV_INSTANCE_VALID(tim));
    if (TIM_ADV_INSTANCE_VALID(tim)) {
        tim->cr2 &= (uint16_t)~TIM_CR2_CCPC_MASK;
    }
}

void tim_update_enable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    if (TIM_INSTANCE_VALID(tim)) {
        tim->cr1 &= (uint16_t)~TIM_CR1_UDIS_MASK;
    }
}

void tim_update_disable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    if (TIM_INSTANCE_VALID(tim)) {
        tim->cr1 |= TIM_CR1_UDIS_MASK;
    }
}

void tim_overflow_update_request_enable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    if (TIM_INSTANCE_VALID(tim)) {
        tim->cr1 |= TIM_CR1_URS_MASK;
    }
}

void tim_overflow_update_request_disable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    if (TIM_INSTANCE_VALID(tim)) {
        tim->cr1 &= (uint16_t)~TIM_CR1_URS_MASK;
    }
}

void tim_channel_enable(tim_reg_t *tim, tim_channel_t ch)
{
    MH_ASSERT(tim_channel_supported(tim, ch));
    if (tim_channel_supported(tim, ch)) {
        tim_ccer_field_set(tim, ch, TIM_CCER_CCE_BIT, true);
    }
}

void tim_channel_disable(tim_reg_t *tim, tim_channel_t ch)
{
    MH_ASSERT(tim_channel_supported(tim, ch));
    if (tim_channel_supported(tim, ch)) {
        tim_ccer_field_set(tim, ch, TIM_CCER_CCE_BIT, false);
    }
}

void tim_oc_n_enable(tim_reg_t *tim, tim_channel_t ch)
{
    MH_ASSERT(tim_n_channel_supported(tim, ch));
    if (tim_n_channel_supported(tim, ch)) {
        tim_ccer_field_set(tim, ch, TIM_CCER_CCNE_BIT, true);
    }
}

void tim_oc_n_disable(tim_reg_t *tim, tim_channel_t ch)
{
    MH_ASSERT(tim_n_channel_supported(tim, ch));
    if (tim_n_channel_supported(tim, ch)) {
        tim_ccer_field_set(tim, ch, TIM_CCER_CCNE_BIT, false);
    }
}

void tim_oc_fast_enable(tim_reg_t *tim, tim_channel_t ch)
{
    MH_ASSERT(tim_channel_supported(tim, ch));
    if (tim_channel_supported(tim, ch)) {
        tim_ccmr_field_set(tim, ch, TIM_CCMR_OC_FAST_MASK, TIM_CCMR_OC_FAST_MASK);
    }
}

void tim_oc_fast_disable(tim_reg_t *tim, tim_channel_t ch)
{
    MH_ASSERT(tim_channel_supported(tim, ch));
    if (tim_channel_supported(tim, ch)) {
        tim_ccmr_field_set(tim, ch, TIM_CCMR_OC_FAST_MASK, 0U);
    }
}

void tim_oc_clear_enable(tim_reg_t *tim, tim_channel_t ch)
{
    MH_ASSERT(TIM_FULL_INSTANCE_VALID(tim) && TIM_CHANNEL_VALID(ch));
    if (TIM_FULL_INSTANCE_VALID(tim) && TIM_CHANNEL_VALID(ch)) {
        tim_ccmr_field_set(tim, ch, TIM_CCMR_OC_CLEAR_MASK, TIM_CCMR_OC_CLEAR_MASK);
    }
}

void tim_oc_clear_disable(tim_reg_t *tim, tim_channel_t ch)
{
    MH_ASSERT(TIM_FULL_INSTANCE_VALID(tim) && TIM_CHANNEL_VALID(ch));
    if (TIM_FULL_INSTANCE_VALID(tim) && TIM_CHANNEL_VALID(ch)) {
        tim_ccmr_field_set(tim, ch, TIM_CCMR_OC_CLEAR_MASK, 0U);
    }
}

void tim_counter_mode_set(tim_reg_t *tim, tim_counter_mode_t mode)
{
    MH_ASSERT(TIM_FULL_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_COUNTER_MODE_VALID(mode));
    if (TIM_FULL_INSTANCE_VALID(tim) && TIM_COUNTER_MODE_VALID(mode)) {
        MH_ASSERT((tim->cr1 & TIM_CR1_CEN_MASK) == 0U);
        if ((tim->cr1 & TIM_CR1_CEN_MASK) == 0U) {
            MH_REG_MOD(tim->cr1, TIM_CR1_COUNTER_MODE_MASK, (uint16_t)mode);
        }
    }
}

void tim_clock_div_set(tim_reg_t *tim, tim_ckd_t clock_div)
{
    MH_ASSERT(tim_channel_supported(tim, TIM_CH_1));
    MH_ASSERT(TIM_CKD_VALID(clock_div));
    if (tim_channel_supported(tim, TIM_CH_1) && TIM_CKD_VALID(clock_div)) {
        MH_REG_MOD(tim->cr1, TIM_CR1_CKD_MASK, (uint16_t)clock_div);
    }
}
