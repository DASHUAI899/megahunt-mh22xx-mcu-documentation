/**
 * @file    mh22xx_tim.h
 * @brief   Timer (TIM) peripheral driver interface for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#ifndef MH22XX_TIM_H
#define MH22XX_TIM_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* Valid TIM peripheral instances */
/* All instances use 16-bit counters and a prescaler divisor of PSC + 1.
 * TIM1/8: four channels, CH1..3 complementary outputs, DMA, up/down/center.
 * TIM2..5: four channels, DMA, up/down/center.
 * TIM6/7: up only, no channels, update DMA only.
 * TIM10/11: up only, one channel, no DMA.
 */
#define TIM_INSTANCE_VALID(x)                                                              \
    (((x) == TIM1) || ((x) == TIM2) || ((x) == TIM3) || ((x) == TIM4) || ((x) == TIM5) ||  \
     ((x) == TIM6) || ((x) == TIM7) || ((x) == TIM8) || ((x) == TIM10) ||               \
     ((x) == TIM11))

#define TIM_ADV_INSTANCE_VALID(x) (((x) == TIM1) || ((x) == TIM8))

/* TIM status flags (in TIM->sr, combinable with bitwise OR) */
#define TIM_FLAG_UPDATE  MH_BIT(0U)
#define TIM_FLAG_CC1     MH_BIT(1U)
#define TIM_FLAG_CC2     MH_BIT(2U)
#define TIM_FLAG_CC3     MH_BIT(3U)
#define TIM_FLAG_CC4     MH_BIT(4U)
#define TIM_FLAG_COM     MH_BIT(5U)
#define TIM_FLAG_TRIGGER MH_BIT(6U)
#define TIM_FLAG_BREAK   MH_BIT(7U)
#define TIM_FLAG_CC1OF   MH_BIT(9U)
#define TIM_FLAG_CC2OF   MH_BIT(10U)
#define TIM_FLAG_CC3OF   MH_BIT(11U)
#define TIM_FLAG_CC4OF   MH_BIT(12U)
typedef uint32_t tim_flag_mask_t;

/* TIM interrupt masks (in TIM->dier, combinable with bitwise OR) */
#define TIM_IT_UPDATE    MH_BIT(0U)
#define TIM_IT_CC1       MH_BIT(1U)
#define TIM_IT_CC2       MH_BIT(2U)
#define TIM_IT_CC3       MH_BIT(3U)
#define TIM_IT_CC4       MH_BIT(4U)
#define TIM_IT_COM       MH_BIT(5U)
#define TIM_IT_TRIGGER   MH_BIT(6U)
#define TIM_IT_BREAK     MH_BIT(7U)
typedef uint32_t tim_it_mask_t;

/* TIM DMA request masks (in TIM->dier, combinable with bitwise OR) */
#define TIM_DMA_UPDATE   MH_BIT(8U)
#define TIM_DMA_CC1      MH_BIT(9U)
#define TIM_DMA_CC2      MH_BIT(10U)
#define TIM_DMA_CC3      MH_BIT(11U)
#define TIM_DMA_CC4      MH_BIT(12U)
#define TIM_DMA_COM      MH_BIT(13U)
#define TIM_DMA_TRIGGER  MH_BIT(14U)
typedef uint32_t tim_dma_mask_t;

#define TIM_FLAG_VALID(x)                                                               \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(TIM_FLAG_UPDATE | TIM_FLAG_CC1 | TIM_FLAG_CC2 | TIM_FLAG_CC3 |           \
               TIM_FLAG_CC4 | TIM_FLAG_COM | TIM_FLAG_TRIGGER | TIM_FLAG_BREAK |        \
               TIM_FLAG_CC1OF | TIM_FLAG_CC2OF | TIM_FLAG_CC3OF | TIM_FLAG_CC4OF)) ==   \
      0UL))

#define TIM_IT_VALID(x)                                                                 \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(TIM_IT_UPDATE | TIM_IT_CC1 | TIM_IT_CC2 | TIM_IT_CC3 | TIM_IT_CC4 |      \
               TIM_IT_COM | TIM_IT_TRIGGER | TIM_IT_BREAK)) == 0UL))

#define TIM_DMA_VALID(x)                                                                \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(TIM_DMA_UPDATE | TIM_DMA_CC1 | TIM_DMA_CC2 | TIM_DMA_CC3 |               \
               TIM_DMA_CC4 | TIM_DMA_COM | TIM_DMA_TRIGGER)) == 0UL))

/**
 * @brief Timer capture/compare channel index.
 */
typedef enum {
    TIM_CH_1 = 0U,
    TIM_CH_2 = 1U,
    TIM_CH_3 = 2U,
    TIM_CH_4 = 3U
} tim_channel_t;

/**
 * @brief Timer counter counting direction and center-aligned mode.
 */
typedef enum {
    TIM_CNT_UP       = 0x0000U,
    TIM_CNT_DOWN     = 0x0010U,
    TIM_CNT_CENTER_1 = 0x0020U,
    TIM_CNT_CENTER_2 = 0x0040U,
    TIM_CNT_CENTER_3 = 0x0060U
} tim_counter_mode_t;

/**
 * @brief Timer input filter clock division.
 */
typedef enum {
    TIM_CKD_DIV1 = 0x0000U,
    TIM_CKD_DIV2 = 0x0100U,
    TIM_CKD_DIV4 = 0x0200U
} tim_ckd_t;

/**
 * @brief Timer output compare operating mode.
 */
typedef enum {
    TIM_OC_MODE_TIMING   = 0x0000U,
    TIM_OC_MODE_ACTIVE   = 0x0010U,
    TIM_OC_MODE_INACTIVE = 0x0020U,
    TIM_OC_MODE_TOGGLE   = 0x0030U,
    TIM_OC_MODE_FORCE_LOW = 0x0040U,
    TIM_OC_MODE_FORCE_HIGH = 0x0050U,
    TIM_OC_MODE_PWM1     = 0x0060U,
    TIM_OC_MODE_PWM2     = 0x0070U
} tim_oc_mode_t;

/**
 * @brief Timer output compare active polarity.
 */
typedef enum {
    TIM_POLARITY_HIGH = 0U,
    TIM_POLARITY_LOW  = 1U
} tim_polarity_t;

/**
 * @brief Timer input capture edge polarity.
 */
typedef enum {
    TIM_IC_POLARITY_RISING   = 0x0000U,
    TIM_IC_POLARITY_FALLING  = 0x0002U,
    TIM_IC_POLARITY_BOTHEDGE = 0x000AU
} tim_ic_polarity_t;

/**
 * @brief Timer input capture input mapping selection.
 */
typedef enum {
    TIM_IC_SEL_DIRECT   = 0x0001U,
    TIM_IC_SEL_INDIRECT = 0x0002U,
    TIM_IC_SEL_TRC      = 0x0003U
} tim_ic_sel_t;

/**
 * @brief Timer input capture prescaler.
 */
typedef enum {
    TIM_IC_PSC_DIV1 = 0x0000U,
    TIM_IC_PSC_DIV2 = 0x0004U,
    TIM_IC_PSC_DIV4 = 0x0008U,
    TIM_IC_PSC_DIV8 = 0x000CU
} tim_ic_psc_t;

/**
 * @brief Timer master mode trigger output (TRGO) source.
 */
typedef enum {
    TIM_TRGO_RESET  = 0x0000U,
    TIM_TRGO_ENABLE = 0x0010U,
    TIM_TRGO_UPDATE = 0x0020U,
    TIM_TRGO_OC1    = 0x0030U,
    TIM_TRGO_OC1REF = 0x0040U,
    TIM_TRGO_OC2REF = 0x0050U,
    TIM_TRGO_OC3REF = 0x0060U,
    TIM_TRGO_OC4REF = 0x0070U
} tim_trgo_t;

#define TIM_CHANNEL_VALID(x)                                                            \
    (((x) == TIM_CH_1) || ((x) == TIM_CH_2) || ((x) == TIM_CH_3) || ((x) == TIM_CH_4))

#define TIM_COUNTER_MODE_VALID(x)                                                       \
    (((x) == TIM_CNT_UP) || ((x) == TIM_CNT_DOWN) || ((x) == TIM_CNT_CENTER_1) ||       \
     ((x) == TIM_CNT_CENTER_2) || ((x) == TIM_CNT_CENTER_3))

#define TIM_CKD_VALID(x)                                                                \
    (((x) == TIM_CKD_DIV1) || ((x) == TIM_CKD_DIV2) || ((x) == TIM_CKD_DIV4))

#define TIM_OC_MODE_VALID(x)                                                            \
    (((x) == TIM_OC_MODE_TIMING) || ((x) == TIM_OC_MODE_ACTIVE) ||                      \
     ((x) == TIM_OC_MODE_INACTIVE) || ((x) == TIM_OC_MODE_TOGGLE) ||                    \
     ((x) == TIM_OC_MODE_FORCE_LOW) || ((x) == TIM_OC_MODE_FORCE_HIGH) || \
     ((x) == TIM_OC_MODE_PWM1) || ((x) == TIM_OC_MODE_PWM2))

#define TIM_POLARITY_VALID(x)                                                           \
    (((x) == TIM_POLARITY_HIGH) || ((x) == TIM_POLARITY_LOW))

#define TIM_IC_POLARITY_VALID(x)                                                        \
    (((x) == TIM_IC_POLARITY_RISING) || ((x) == TIM_IC_POLARITY_FALLING) ||             \
     ((x) == TIM_IC_POLARITY_BOTHEDGE))

#define TIM_IC_SEL_VALID(x)                                                             \
    (((x) == TIM_IC_SEL_DIRECT) || ((x) == TIM_IC_SEL_INDIRECT) ||                      \
     ((x) == TIM_IC_SEL_TRC))

#define TIM_IC_PSC_VALID(x)                                                             \
    (((x) == TIM_IC_PSC_DIV1) || ((x) == TIM_IC_PSC_DIV2) ||                            \
     ((x) == TIM_IC_PSC_DIV4) || ((x) == TIM_IC_PSC_DIV8))

#define TIM_IC_FILTER_VALID(x) ((x) <= 0x0FU)

#define TIM_TRGO_VALID(x)                                                               \
    (((x) == TIM_TRGO_RESET) || ((x) == TIM_TRGO_ENABLE) || ((x) == TIM_TRGO_UPDATE) || \
     ((x) == TIM_TRGO_OC1) || ((x) == TIM_TRGO_OC1REF) || ((x) == TIM_TRGO_OC2REF) ||   \
     ((x) == TIM_TRGO_OC3REF) || ((x) == TIM_TRGO_OC4REF))

/**
 * @brief Timer time-base initialization configuration structure.
 */
typedef struct {
    uint16_t           prescaler;          /*!< Clock prescaler value (PSC) */
    tim_counter_mode_t counter_mode;       /*!< Up, down, or center-aligned mode */
    uint16_t           period;             /*!< Auto-reload register value (ARR) */
    tim_ckd_t          clock_div;          /*!< Filter/dead-time clock division */
    uint8_t            repetition_counter; /*!< Repetition counter (TIM1/TIM8 only) */
} tim_base_cfg_t;

/**
 * @brief Timer output compare initialization configuration structure.
 */
typedef struct {
    tim_oc_mode_t  mode;              /*!< Output compare / PWM mode */
    bool           output_enable;     /*!< Enable main channel output (CCxE) */
    bool           output_n_enable;   /*!< Enable complementary output (CCxNE, TIM1/8) */
    uint16_t       pulse;             /*!< Initial compare value (CCRx) */
    tim_polarity_t polarity;          /*!< Main output polarity */
    tim_polarity_t n_polarity;        /*!< Complementary output polarity */
    bool           idle_state_high;   /*!< Main output idle state high (TIM1/8) */
    bool           n_idle_state_high; /*!< Complementary output idle state high (TIM1/8) */
} tim_oc_cfg_t;

/**
 * @brief Timer input capture initialization configuration structure.
 */
typedef struct {
    tim_channel_t     channel;   /*!< Target capture channel */
    tim_ic_polarity_t polarity;  /*!< Active edge polarity */
    tim_ic_sel_t      selection; /*!< Direct, indirect, or TRC input mapping */
    tim_ic_psc_t      prescaler; /*!< Capture event prescaler */
    uint8_t           filter;    /*!< Input digital filter (0x0..0xF) */
} tim_ic_cfg_t;

/**
 * @brief  Reset the specified timer peripheral to its default state.
 * @param  tim  Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 */
void tim_deinit(tim_reg_t *tim);

/**
 * @brief  Fill a tim_base_cfg_t structure with default configuration values.
 * @param  cfg  Pointer to the time-base configuration structure.
 */
void tim_base_cfg_default(tim_base_cfg_t *cfg);

/**
 * @brief  Initialize the time-base unit of the specified timer.
 * @param  tim  Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  cfg  Pointer to an initialized tim_base_cfg_t structure.
 */
void tim_base_init(tim_reg_t *tim, const tim_base_cfg_t *cfg);

/**
 * @brief  Fill a tim_oc_cfg_t structure with default configuration values.
 * @param  cfg  Pointer to the output compare configuration structure.
 */
void tim_oc_cfg_default(tim_oc_cfg_t *cfg);

/**
 * @brief  Initialize an output compare / PWM channel on the specified timer.
 * @param  tim  Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  ch   Target channel (TIM_CH_1..TIM_CH_4).
 * @param  cfg  Pointer to an initialized tim_oc_cfg_t structure.
 */
void tim_oc_init(tim_reg_t *tim, tim_channel_t ch, const tim_oc_cfg_t *cfg);

/**
 * @brief  Fill a tim_ic_cfg_t structure with default configuration values.
 * @param  cfg  Pointer to the input capture configuration structure.
 */
void tim_ic_cfg_default(tim_ic_cfg_t *cfg);

/**
 * @brief  Initialize an input capture channel on the specified timer.
 * @param  tim  Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  cfg  Pointer to an initialized tim_ic_cfg_t structure.
 */
void tim_ic_init(tim_reg_t *tim, const tim_ic_cfg_t *cfg);

/**
 * @brief  Enable (start) the timer counter.
 * @param  tim  Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 */
void tim_enable(tim_reg_t *tim);

/**
 * @brief  Disable (stop) the timer counter.
 * @param  tim  Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 */
void tim_disable(tim_reg_t *tim);

/**
 * @brief  Enable the main output (BDTR.MOE) on advanced timers (TIM1/TIM8).
 * @param  tim  Pointer to TIM instance (TIM1 or TIM8).
 */
void tim_moe_enable(tim_reg_t *tim);

/**
 * @brief  Disable the main output (BDTR.MOE) on advanced timers (TIM1/TIM8).
 * @param  tim  Pointer to TIM instance (TIM1 or TIM8).
 */
void tim_moe_disable(tim_reg_t *tim);

/**
 * @brief  Enable auto-reload register (ARR) preload buffering.
 * @param  tim  Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 */
void tim_arr_preload_enable(tim_reg_t *tim);

/**
 * @brief  Disable auto-reload register (ARR) preload buffering.
 * @param  tim  Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 */
void tim_arr_preload_disable(tim_reg_t *tim);

/**
 * @brief  Enable output compare preload buffering on the specified channel.
 * @param  tim  Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  ch   Target channel (TIM_CH_1..TIM_CH_4).
 */
void tim_oc_preload_enable(tim_reg_t *tim, tim_channel_t ch);

/**
 * @brief  Disable output compare preload buffering on the specified channel.
 * @param  tim  Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  ch   Target channel (TIM_CH_1..TIM_CH_4).
 */
void tim_oc_preload_disable(tim_reg_t *tim, tim_channel_t ch);

/**
 * @brief  Write the timer counter register (CNT).
 * @param  tim    Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  value  New 16-bit counter value.
 */
void tim_counter_set(tim_reg_t *tim, uint16_t value);

/**
 * @brief  Read the current timer counter value (CNT).
 * @param  tim  Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @return Current 16-bit counter value.
 */
uint16_t tim_counter_get(const tim_reg_t *tim);

/**
 * @brief  Update the timer prescaler register (PSC).
 * @param  tim        Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  prescaler  New prescaler value.
 * @param  immediate  true to generate an immediate update event (EGR.UG).
 */
void tim_prescaler_set(tim_reg_t *tim, uint16_t prescaler, bool immediate);

/**
 * @brief  Read the current timer prescaler register value (PSC).
 * @param  tim  Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @return Current 16-bit prescaler value.
 */
uint16_t tim_prescaler_get(const tim_reg_t *tim);

/**
 * @brief  Update the timer auto-reload register (ARR).
 * @param  tim     Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  period  New 16-bit auto-reload period.
 */
void tim_autoreload_set(tim_reg_t *tim, uint16_t period);

/**
 * @brief  Write the capture/compare register (CCRx) of the specified channel.
 * @param  tim    Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  ch     Target channel (TIM_CH_1..TIM_CH_4).
 * @param  value  New 16-bit compare value.
 */
void tim_compare_set(tim_reg_t *tim, tim_channel_t ch, uint16_t value);

/**
 * @brief  Read the captured counter value (CCRx) of the specified channel.
 * @param  tim  Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  ch   Target channel (TIM_CH_1..TIM_CH_4).
 * @return 16-bit captured value.
 */
uint16_t tim_capture_get(const tim_reg_t *tim, tim_channel_t ch);

/**
 * @brief  Update the active edge polarity of an input capture channel.
 * @param  tim       Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  ch        Target channel (TIM_CH_1..TIM_CH_4).
 * @param  polarity  TIM_IC_POLARITY_RISING, FALLING, or BOTHEDGE.
 */
void tim_ic_polarity_set(tim_reg_t *tim, tim_channel_t ch, tim_ic_polarity_t polarity);

/**
 * @brief  Select the master mode trigger output (TRGO) source in CR2.MMS.
 * @param  tim   Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  trgo  Trigger output selection (TIM_TRGO_*).
 */
void tim_trgo_set(tim_reg_t *tim, tim_trgo_t trgo);

/**
 * @brief  Generate a software update event (EGR.UG).
 * @param  tim  Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 */
void tim_update_event_generate(tim_reg_t *tim);

/**
 * @brief  Enable one or more timer DMA request sources.
 * @param  tim       Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  dma_mask  Bitwise OR of TIM_DMA_* masks.
 */
void tim_dma_enable(tim_reg_t *tim, tim_dma_mask_t dma_mask);

/**
 * @brief  Disable one or more timer DMA request sources.
 * @param  tim       Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  dma_mask  Bitwise OR of TIM_DMA_* masks.
 */
void tim_dma_disable(tim_reg_t *tim, tim_dma_mask_t dma_mask);

/**
 * @brief  Enable one or more timer interrupt sources.
 * @param  tim      Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  it_mask  Bitwise OR of TIM_IT_* masks.
 */
void tim_it_enable(tim_reg_t *tim, tim_it_mask_t it_mask);

/**
 * @brief  Disable one or more timer interrupt sources.
 * @param  tim      Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  it_mask  Bitwise OR of TIM_IT_* masks.
 */
void tim_it_disable(tim_reg_t *tim, tim_it_mask_t it_mask);

/**
 * @brief  Check whether the specified timer status flag is set.
 * @param  tim   Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  flag  TIM_FLAG_* mask.
 * @return true if the flag is set, false otherwise.
 */
bool tim_flag_get(const tim_reg_t *tim, tim_flag_mask_t flag);

/**
 * @brief  Clear one or more timer status flags.
 * @param  tim    Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  flags  Bitwise OR of TIM_FLAG_* masks to clear.
 */
void tim_flag_clear(tim_reg_t *tim, tim_flag_mask_t flags);

/**
 * @brief  Check whether the specified timer interrupt is enabled and pending.
 * @param  tim      Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  it_flag  TIM_IT_* mask.
 * @return true if enabled and pending, false otherwise.
 */
bool tim_it_flag_get(const tim_reg_t *tim, tim_it_mask_t it_flag);

/**
 * @brief  Clear pending status flags corresponding to the specified timer interrupts.
 * @param  tim      Pointer to TIM instance (TIM1..TIM8, TIM10, TIM11).
 * @param  it_mask  Bitwise OR of TIM_IT_* masks to clear.
 */
void tim_it_flag_clear(tim_reg_t *tim, tim_it_mask_t it_mask);

#define TIM_FULL_INSTANCE_VALID(x)                                                      \
    (TIM_ADV_INSTANCE_VALID(x) || ((x) == TIM2) || ((x) == TIM3) || ((x) == TIM4) ||      \
     ((x) == TIM5))
#define TIM_SLAVE_INSTANCE_VALID(x) TIM_FULL_INSTANCE_VALID(x)

/** @brief Break/dead-time register lock level. The lock can require a peripheral reset. */
typedef enum {
    TIM_LOCK_OFF = 0U,
    TIM_LOCK_LEVEL_1,
    TIM_LOCK_LEVEL_2,
    TIM_LOCK_LEVEL_3
} tim_lock_t;

/** @brief Advanced timer break and dead-time configuration. */
typedef struct {
    uint8_t        dead_time;         /*!< Hardware DTG encoding */
    tim_lock_t     lock;              /*!< Applied on the first write to BDTR */
    bool           off_state_run;     /*!< Select the off-state in run mode */
    bool           off_state_idle;    /*!< Select the off-state in idle mode */
    bool           break_enable;      /*!< Enable the break input */
    tim_polarity_t break_polarity;    /*!< Active level of the break input */
    bool           automatic_output;  /*!< Restore MOE automatically on update */
} tim_bdtr_cfg_t;

/** @brief Slave-mode control selection. */
typedef enum {
    TIM_SLAVE_DISABLED = 0U,
    TIM_SLAVE_RESET = 4U,
    TIM_SLAVE_GATED,
    TIM_SLAVE_TRIGGER,
    TIM_SLAVE_EXTERNAL_CLOCK1
} tim_slave_mode_t;

/** @brief Slave-mode trigger source. Internal trigger routing depends on the timer. */
typedef enum {
    TIM_TRIGGER_ITR0 = 0U,
    TIM_TRIGGER_ITR1,
    TIM_TRIGGER_ITR2,
    TIM_TRIGGER_ITR3,
    TIM_TRIGGER_TI1_EDGE,
    TIM_TRIGGER_TI1,
    TIM_TRIGGER_TI2,
    TIM_TRIGGER_ETR
} tim_trigger_t;

/** @brief Quadrature encoder counting mode. */
typedef enum {
    TIM_ENCODER_TI1 = 1U,
    TIM_ENCODER_TI2,
    TIM_ENCODER_TI12
} tim_encoder_mode_t;

/** @brief External trigger (ETR) prescaler. */
typedef enum {
    TIM_ETR_DIV1 = 0U,
    TIM_ETR_DIV2,
    TIM_ETR_DIV4,
    TIM_ETR_DIV8
} tim_etr_prescaler_t;

/** @brief DMA burst base register index, in words from CR1. */
typedef enum {
    TIM_DMA_BASE_CR1 = 0U,
    TIM_DMA_BASE_CR2,
    TIM_DMA_BASE_SMCR,
    TIM_DMA_BASE_DIER,
    TIM_DMA_BASE_SR,
    TIM_DMA_BASE_EGR,
    TIM_DMA_BASE_CCMR1,
    TIM_DMA_BASE_CCMR2,
    TIM_DMA_BASE_CCER,
    TIM_DMA_BASE_CNT,
    TIM_DMA_BASE_PSC,
    TIM_DMA_BASE_ARR,
    TIM_DMA_BASE_RCR,
    TIM_DMA_BASE_CCR1,
    TIM_DMA_BASE_CCR2,
    TIM_DMA_BASE_CCR3,
    TIM_DMA_BASE_CCR4,
    TIM_DMA_BASE_BDTR,
    TIM_DMA_BASE_DCR
} tim_dma_base_t;

/* Software-generated events in EGR. Available sources depend on the timer. */
#define TIM_EVENT_UPDATE  MH_BIT(0U)
#define TIM_EVENT_CC1     MH_BIT(1U)
#define TIM_EVENT_CC2     MH_BIT(2U)
#define TIM_EVENT_CC3     MH_BIT(3U)
#define TIM_EVENT_CC4     MH_BIT(4U)
#define TIM_EVENT_COM     MH_BIT(5U)
#define TIM_EVENT_TRIGGER MH_BIT(6U)
#define TIM_EVENT_BREAK   MH_BIT(7U)
typedef uint16_t tim_event_mask_t;

/** @brief Fill the default break/dead-time configuration. */
void tim_bdtr_cfg_default(tim_bdtr_cfg_t *cfg);
/** @brief Configure break/dead-time on TIM1 or TIM8 without changing MOE. */
void tim_bdtr_config(tim_reg_t *tim, const tim_bdtr_cfg_t *cfg);
/** @brief Configure paired TI1/TI2 channels for PWM input measurement. */
void tim_pwm_input_config(tim_reg_t *tim, const tim_ic_cfg_t *cfg);
/** @brief Configure direct TI1/TI2 inputs and select the quadrature encoder mode. */
void tim_encoder_config(tim_reg_t *tim, tim_encoder_mode_t mode,
                        tim_ic_polarity_t ti1_polarity, tim_ic_polarity_t ti2_polarity);
/** @brief Configure the external trigger polarity, prescaler, and digital filter. */
void tim_etr_config(tim_reg_t *tim, tim_etr_prescaler_t prescaler,
                    tim_polarity_t polarity, uint8_t filter);
/** @brief Select the slave-mode input trigger source. */
void tim_trigger_set(tim_reg_t *tim, tim_trigger_t trigger);
/** @brief Select the slave-mode action. */
void tim_slave_mode_set(tim_reg_t *tim, tim_slave_mode_t mode);
/** @brief Select the internal clock and leave external clock modes. */
void tim_internal_clock_select(tim_reg_t *tim);
/** @brief Enable external clock mode 1 on the supplied trigger. */
void tim_external_clock1_config(tim_reg_t *tim, tim_trigger_t trigger);
/** @brief Configure a TI input and use it as the external clock mode 1 trigger. */
void tim_ti_external_clock_config(tim_reg_t *tim, tim_trigger_t trigger,
                                  tim_ic_polarity_t polarity, uint8_t filter);
/** @brief Enable external clock mode 2 after configuring ETR. */
void tim_external_clock2_enable(tim_reg_t *tim);
/** @brief Disable external clock mode 2. */
void tim_external_clock2_disable(tim_reg_t *tim);
/** @brief Generate one or more software events supported by the timer. */
void tim_event_generate(tim_reg_t *tim, tim_event_mask_t events);
/** @brief Configure DMA burst base and transfer count; use registers present on this timer. */
void tim_dma_burst_config(tim_reg_t *tim, tim_dma_base_t base, uint8_t count);
/** @brief Request capture/compare DMA on update events. */
void tim_cc_dma_on_update_enable(tim_reg_t *tim);
/** @brief Request capture/compare DMA on capture/compare events. */
void tim_cc_dma_on_update_disable(tim_reg_t *tim);
/** @brief Set the output compare mode on a channel already configured as an output. */
void tim_oc_mode_set(tim_reg_t *tim, tim_channel_t ch, tim_oc_mode_t mode);
/** @brief Set the active polarity of the output channel. */
void tim_oc_polarity_set(tim_reg_t *tim, tim_channel_t ch, tim_polarity_t polarity);
/** @brief Set the active polarity of a TIM1/TIM8 complementary output (CH1..CH3). */
void tim_oc_n_polarity_set(tim_reg_t *tim, tim_channel_t ch, tim_polarity_t polarity);
/** @brief Set the capture prescaler on a channel already configured as an input. */
void tim_ic_prescaler_set(tim_reg_t *tim, tim_channel_t ch, tim_ic_psc_t prescaler);
/** @brief Enable master slave on a supported timer. */
void tim_master_slave_enable(tim_reg_t *tim);
/** @brief Disable master slave on a supported timer. */
void tim_master_slave_disable(tim_reg_t *tim);
/** @brief Enable hall sensor on a supported timer. */
void tim_hall_sensor_enable(tim_reg_t *tim);
/** @brief Disable hall sensor on a supported timer. */
void tim_hall_sensor_disable(tim_reg_t *tim);
/** @brief Enable one pulse on a supported timer. */
void tim_one_pulse_enable(tim_reg_t *tim);
/** @brief Disable one pulse on a supported timer. */
void tim_one_pulse_disable(tim_reg_t *tim);
/** @brief Enable com trigger on a supported timer. */
void tim_com_trigger_enable(tim_reg_t *tim);
/** @brief Disable com trigger on a supported timer. */
void tim_com_trigger_disable(tim_reg_t *tim);
/** @brief Enable cc preload on a supported timer. */
void tim_cc_preload_enable(tim_reg_t *tim);
/** @brief Disable cc preload on a supported timer. */
void tim_cc_preload_disable(tim_reg_t *tim);
/** @brief Enable update on a supported timer. */
void tim_update_enable(tim_reg_t *tim);
/** @brief Disable update on a supported timer. */
void tim_update_disable(tim_reg_t *tim);
/** @brief Enable overflow update request on a supported timer. */
void tim_overflow_update_request_enable(tim_reg_t *tim);
/** @brief Disable overflow update request on a supported timer. */
void tim_overflow_update_request_disable(tim_reg_t *tim);
/** @brief Enable channel on a supported channel. */
void tim_channel_enable(tim_reg_t *tim, tim_channel_t ch);
/** @brief Disable channel on a supported channel. */
void tim_channel_disable(tim_reg_t *tim, tim_channel_t ch);
/** @brief Enable oc n on a supported channel. */
void tim_oc_n_enable(tim_reg_t *tim, tim_channel_t ch);
/** @brief Disable oc n on a supported channel. */
void tim_oc_n_disable(tim_reg_t *tim, tim_channel_t ch);
/** @brief Enable oc fast on a supported channel. */
void tim_oc_fast_enable(tim_reg_t *tim, tim_channel_t ch);
/** @brief Disable oc fast on a supported channel. */
void tim_oc_fast_disable(tim_reg_t *tim, tim_channel_t ch);
/** @brief Enable oc clear on a supported channel. */
void tim_oc_clear_enable(tim_reg_t *tim, tim_channel_t ch);
/** @brief Disable oc clear on a supported channel. */
void tim_oc_clear_disable(tim_reg_t *tim, tim_channel_t ch);

/** @brief Set up/down/center-aligned counting on a stopped TIM1..5 or TIM8. */
void tim_counter_mode_set(tim_reg_t *tim, tim_counter_mode_t mode);
/** @brief Set the input filter/dead-time clock division of a capture/compare timer. */
void tim_clock_div_set(tim_reg_t *tim, tim_ckd_t clock_div);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_TIM_H */
