/**
 * @file    mh22xx_adc.h
 * @brief   ADC peripheral driver interface for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#ifndef MH22XX_ADC_H
#define MH22XX_ADC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* Valid ADC peripheral instances */
#define ADC_INSTANCE_VALID(x) (((x) == ADC1) || ((x) == ADC2) || ((x) == ADC3))

/* ADC status flags (in ADC->sr, combinable with bitwise OR) */
#define ADC_FLAG_AWD          MH_BIT(0U)
#define ADC_FLAG_EOC          MH_BIT(1U)
#define ADC_FLAG_JEOC         MH_BIT(2U)
#define ADC_FLAG_JSTRT        MH_BIT(3U)
#define ADC_FLAG_STRT         MH_BIT(4U)
typedef uint32_t adc_flag_mask_t;
#define ADC_FLAG_VALID(x)                                                               \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(ADC_FLAG_AWD | ADC_FLAG_EOC | ADC_FLAG_JEOC | ADC_FLAG_JSTRT | ADC_FLAG_STRT)) == 0UL))

/* ADC interrupt masks (in ADC->cr1, combinable with bitwise OR) */
#define ADC_IT_EOC            MH_BIT(5U)
#define ADC_IT_AWD            MH_BIT(6U)
#define ADC_IT_JEOC           MH_BIT(7U)
typedef uint32_t adc_it_mask_t;
#define ADC_IT_VALID(x)                                                                 \
    (((x) != 0UL) && (((x) & ~(ADC_IT_EOC | ADC_IT_AWD | ADC_IT_JEOC)) == 0UL))

#define ADC_CHANNEL_VALID(x)     ((uint32_t)(x) <= (uint32_t)ADC_CH_17)
#define ADC_RANK_VALID(x)        (((uint32_t)(x) >= (uint32_t)ADC_RANK_1) && ((uint32_t)(x) <= (uint32_t)ADC_RANK_16))
#define ADC_SAMPLE_TIME_VALID(x) ((uint32_t)(x) <= (uint32_t)ADC_SAMPLETIME_239_5)
#define ADC_NBR_CHANNEL_VALID(x) (((x) >= 1U) && ((x) <= 16U))
#define ADC_THRESHOLD_VALID(x)   ((x) <= 0x0FFFU)

/**
 * @brief ADC input channel selection (0..17).
 */
typedef enum {
    ADC_CH_0       = 0U,
    ADC_CH_1       = 1U,
    ADC_CH_2       = 2U,
    ADC_CH_3       = 3U,
    ADC_CH_4       = 4U,
    ADC_CH_5       = 5U,
    ADC_CH_6       = 6U,
    ADC_CH_7       = 7U,
    ADC_CH_8       = 8U,
    ADC_CH_9       = 9U,
    ADC_CH_10      = 10U,
    ADC_CH_11      = 11U,
    ADC_CH_12      = 12U,
    ADC_CH_13      = 13U,
    ADC_CH_14      = 14U,
    ADC_CH_15      = 15U,
    ADC_CH_16      = 16U,
    ADC_CH_17      = 17U,
    ADC_CH_TEMP    = 16U,
    ADC_CH_VREFINT = 17U
} adc_channel_t;

/**
 * @brief ADC regular conversion sequence rank (1-based: 1..16).
 */
typedef enum {
    ADC_RANK_1  = 1U,
    ADC_RANK_2  = 2U,
    ADC_RANK_3  = 3U,
    ADC_RANK_4  = 4U,
    ADC_RANK_5  = 5U,
    ADC_RANK_6  = 6U,
    ADC_RANK_7  = 7U,
    ADC_RANK_8  = 8U,
    ADC_RANK_9  = 9U,
    ADC_RANK_10 = 10U,
    ADC_RANK_11 = 11U,
    ADC_RANK_12 = 12U,
    ADC_RANK_13 = 13U,
    ADC_RANK_14 = 14U,
    ADC_RANK_15 = 15U,
    ADC_RANK_16 = 16U
} adc_rank_t;

/**
 * @brief ADC dual/multi-mode selection.
 */
typedef enum {
    ADC_MODE_INDEPENDENT            = 0x00000000UL,
    ADC_MODE_REG_INJEC_SIMULT       = 0x00010000UL,
    ADC_MODE_REG_SIMULT_ALTER_TRIG  = 0x00020000UL,
    ADC_MODE_INJEC_SIMULT_FAST_INTL = 0x00030000UL,
    ADC_MODE_INJEC_SIMULT_SLOW_INTL = 0x00040000UL,
    ADC_MODE_INJEC_SIMULT           = 0x00050000UL,
    ADC_MODE_REG_SIMULT             = 0x00060000UL,
    ADC_MODE_FAST_INTERL            = 0x00070000UL,
    ADC_MODE_SLOW_INTERL            = 0x00080000UL,
    ADC_MODE_ALTER_TRIG             = 0x00090000UL
} adc_mode_t;

/**
 * @brief ADC external trigger source for regular channels.
 */
typedef enum {
    ADC_EXT_TRIG_T1_CC1  = 0x00000000UL,
    ADC_EXT_TRIG_T1_CC2  = 0x00020000UL,
    ADC_EXT_TRIG_T1_CC3  = 0x00040000UL,
    ADC_EXT_TRIG_T2_CC2  = 0x00060000UL,
    ADC_EXT_TRIG_T3_TRGO = 0x00080000UL,
    ADC_EXT_TRIG_T4_CC4  = 0x000A0000UL,
    ADC_EXT_TRIG_EXTI11  = 0x000C0000UL,
    ADC_EXT_TRIG_NONE    = 0x000E0000UL
} adc_ext_trig_t;

/**
 * @brief ADC conversion result alignment.
 */
typedef enum {
    ADC_ALIGN_RIGHT = 0U,
    ADC_ALIGN_LEFT  = 1U
} adc_align_t;

/**
 * @brief ADC channel sampling time in ADC clock cycles.
 */
typedef enum {
    ADC_SAMPLETIME_1_5   = 0U,
    ADC_SAMPLETIME_7_5   = 1U,
    ADC_SAMPLETIME_13_5  = 2U,
    ADC_SAMPLETIME_28_5  = 3U,
    ADC_SAMPLETIME_41_5  = 4U,
    ADC_SAMPLETIME_55_5  = 5U,
    ADC_SAMPLETIME_71_5  = 6U,
    ADC_SAMPLETIME_239_5 = 7U
} adc_sample_time_t;

/**
 * @brief ADC initialization configuration structure.
 */
typedef struct {
    adc_mode_t     mode;            /*!< Independent or dual-ADC mode */
    bool           scan_mode;       /*!< Enable multi-channel scan mode */
    bool           continuous_mode; /*!< Enable continuous conversion mode */
    adc_ext_trig_t ext_trig;        /*!< External trigger source for regular group */
    adc_align_t    data_align;      /*!< Left or right data alignment */
    uint8_t        nbr_of_channel;  /*!< Regular sequence length (1..16) */
} adc_cfg_t;

/**
 * @brief  Reset the specified ADC peripheral registers to their default values.
 * @param  adc  Pointer to ADC instance (ADC1..ADC3).
 */
void adc_deinit(adc_reg_t *adc);

/**
 * @brief  Fill an adc_cfg_t structure with default configuration values.
 * @param  cfg  Pointer to the ADC configuration structure.
 */
void adc_cfg_default(adc_cfg_t *cfg);

/**
 * @brief  Initialize the specified ADC peripheral according to cfg.
 * @param  adc  Pointer to ADC instance (ADC1..ADC3).
 * @param  cfg  Pointer to an initialized adc_cfg_t structure.
 */
void adc_init(adc_reg_t *adc, const adc_cfg_t *cfg);

/**
 * @brief  Enable (power on) the specified ADC peripheral.
 * @param  adc  Pointer to ADC instance (ADC1..ADC3).
 */
void adc_enable(adc_reg_t *adc);

/**
 * @brief  Disable (power down) the specified ADC peripheral.
 * @param  adc  Pointer to ADC instance (ADC1..ADC3).
 */
void adc_disable(adc_reg_t *adc);

/**
 * @brief  Enable DMA request generation for the specified ADC peripheral.
 * @param  adc  Pointer to ADC instance (ADC1..ADC3).
 */
void adc_dma_enable(adc_reg_t *adc);

/**
 * @brief  Disable DMA request generation for the specified ADC peripheral.
 * @param  adc  Pointer to ADC instance (ADC1..ADC3).
 */
void adc_dma_disable(adc_reg_t *adc);

/**
 * @brief  Reset the calibration registers of the specified ADC peripheral.
 * @param  adc  Pointer to ADC instance (ADC1..ADC3).
 */
void adc_calibration_reset(adc_reg_t *adc);

/**
 * @brief  Check whether ADC calibration reset is still in progress.
 * @param  adc  Pointer to ADC instance (ADC1..ADC3).
 * @return true if calibration reset is busy, false once completed.
 */
bool adc_calibration_reset_busy(const adc_reg_t *adc);

/**
 * @brief  Start self-calibration of the specified ADC peripheral.
 * @param  adc  Pointer to ADC instance (ADC1..ADC3).
 */
void adc_calibration_start(adc_reg_t *adc);

/**
 * @brief  Check whether ADC self-calibration is still in progress.
 * @param  adc  Pointer to ADC instance (ADC1..ADC3).
 * @return true if calibration is busy, false once completed.
 */
bool adc_calibration_busy(const adc_reg_t *adc);

/**
 * @brief  Trigger a software conversion start on regular channels.
 * @param  adc  Pointer to ADC instance (ADC1..ADC3).
 */
void adc_sw_start(adc_reg_t *adc);

/** @brief Disable regular triggering and clear the software start request. */
void adc_sw_start_clear(adc_reg_t *adc);

/**
 * @brief  Enable external trigger conversion for regular channels.
 * @param  adc  Pointer to ADC instance (ADC1..ADC3).
 */
void adc_ext_trig_enable(adc_reg_t *adc);

/**
 * @brief  Disable external trigger conversion for regular channels.
 * @param  adc  Pointer to ADC instance (ADC1..ADC3).
 */
void adc_ext_trig_disable(adc_reg_t *adc);

/**
 * @brief  Configure a channel's rank and sampling time in the regular sequence.
 * @param  adc          Pointer to ADC instance (ADC1..ADC3).
 * @param  ch           ADC input channel (ADC_CH_0..ADC_CH_17).
 * @param  rank         1-based sequence rank (ADC_RANK_1..ADC_RANK_16).
 * @param  sample_time  Channel sampling time (adc_sample_time_t).
 */
void adc_regular_channel_config(adc_reg_t *adc, adc_channel_t ch, adc_rank_t rank, adc_sample_time_t sample_time);

/**
 * @brief  Read the latest 16-bit regular conversion result.
 * @param  adc  Pointer to ADC instance (ADC1..ADC3).
 * @return 16-bit conversion data from ADC->dr.
 */
uint16_t adc_conversion_value_get(const adc_reg_t *adc);

/**
 * @brief  Read the combined 32-bit dual-ADC conversion result from ADC1->dr.
 * @return Upper 16 bits: ADC2 data; lower 16 bits: ADC1 data.
 */
uint32_t adc_dual_conversion_value_get(void);

/**
 * @brief  Enable the internal temperature sensor and VREFINT channel on ADC1.
 */
void adc_temp_vref_enable(void);

/**
 * @brief  Disable the internal temperature sensor and VREFINT channel on ADC1.
 */
void adc_temp_vref_disable(void);

/**
 * @brief  Enable the internal reference voltage routing for the specified ADC via SYSCFG.
 * @param  adc  Pointer to ADC instance (ADC1..ADC3).
 */
void adc_internal_vref_enable(adc_reg_t *adc);

/**
 * @brief  Disable the internal reference voltage routing for the specified ADC via SYSCFG.
 * @param  adc  Pointer to ADC instance (ADC1..ADC3).
 */
void adc_internal_vref_disable(adc_reg_t *adc);

/**
 * @brief  Set the analog watchdog high and low threshold values.
 * @param  adc   Pointer to ADC instance (ADC1..ADC3).
 * @param  high  12-bit upper threshold (0..4095).
 * @param  low   12-bit lower threshold (0..4095).
 */
void adc_watchdog_thresholds_set(adc_reg_t *adc, uint16_t high, uint16_t low);

/**
 * @brief  Select the single channel monitored by the analog watchdog.
 * @param  adc  Pointer to ADC instance (ADC1..ADC3).
 * @param  ch   ADC input channel (ADC_CH_0..ADC_CH_17).
 */
void adc_watchdog_single_channel_set(adc_reg_t *adc, adc_channel_t ch);

/**
 * @brief  Enable the analog watchdog on regular and/or injected channels.
 * @param  adc             Pointer to ADC instance (ADC1..ADC3).
 * @param  single_channel  true to guard one selected channel, false for all channels.
 * @param  regular         true to guard regular channel conversions.
 * @param  injected        true to guard injected channel conversions.
 */
void adc_watchdog_enable(adc_reg_t *adc, bool single_channel, bool regular, bool injected);

/**
 * @brief  Disable the analog watchdog.
 * @param  adc  Pointer to ADC instance (ADC1..ADC3).
 */
void adc_watchdog_disable(adc_reg_t *adc);

/**
 * @brief  Enable one or more ADC interrupt sources.
 * @param  adc      Pointer to ADC instance (ADC1..ADC3).
 * @param  it_mask  Bitwise OR of ADC_IT_* masks.
 */
void adc_it_enable(adc_reg_t *adc, adc_it_mask_t it_mask);

/**
 * @brief  Disable one or more ADC interrupt sources.
 * @param  adc      Pointer to ADC instance (ADC1..ADC3).
 * @param  it_mask  Bitwise OR of ADC_IT_* masks.
 */
void adc_it_disable(adc_reg_t *adc, adc_it_mask_t it_mask);

/**
 * @brief  Check whether the specified ADC status flag is set.
 * @param  adc   Pointer to ADC instance (ADC1..ADC3).
 * @param  flag  Single or combined ADC_FLAG_* mask.
 * @return true if any masked flag is set, false otherwise.
 */
bool adc_flag_get(const adc_reg_t *adc, adc_flag_mask_t flag);

/**
 * @brief  Clear one or more ADC status flags.
 * @param  adc    Pointer to ADC instance (ADC1..ADC3).
 * @param  flags  Bitwise OR of ADC_FLAG_* masks to clear.
 */
void adc_flag_clear(adc_reg_t *adc, adc_flag_mask_t flags);

/**
 * @brief  Check whether the specified ADC interrupt is enabled and pending.
 * @param  adc      Pointer to ADC instance (ADC1..ADC3).
 * @param  it_flag  ADC_IT_* interrupt mask.
 * @return true if the interrupt is enabled and its status flag is set.
 */
bool adc_it_flag_get(const adc_reg_t *adc, adc_it_mask_t it_flag);

/**
 * @brief  Clear pending status flags corresponding to the specified ADC interrupts.
 * @param  adc      Pointer to ADC instance (ADC1..ADC3).
 * @param  it_mask  Bitwise OR of ADC_IT_* masks to clear.
 */
void adc_it_flag_clear(adc_reg_t *adc, adc_it_mask_t it_mask);

/** @brief Injected trigger selection. Entries with the same value are instance-specific. */
typedef enum {
    ADC_INJECTED_TRIG_T1_TRGO = 0U,
    ADC_INJECTED_TRIG_T1_CC4 = 1U,
    ADC_INJECTED_TRIG_T2_TRGO = 2U,       /*!< ADC1/ADC2 */
    ADC_INJECTED_TRIG_T2_CC1 = 3U,        /*!< ADC1/ADC2 */
    ADC_INJECTED_TRIG_T3_CC4 = 4U,        /*!< ADC1/ADC2 */
    ADC_INJECTED_TRIG_T4_TRGO = 5U,       /*!< ADC1/ADC2 */
    ADC_INJECTED_TRIG_EXTI15_T8_CC4 = 6U, /*!< ADC1/ADC2, selected by AFIO */
    ADC_INJECTED_TRIG_T4_CC3 = 2U,        /*!< ADC3 */
    ADC_INJECTED_TRIG_T8_CC2 = 3U,        /*!< ADC3 */
    ADC_INJECTED_TRIG_T8_CC4 = 4U,        /*!< ADC3 */
    ADC_INJECTED_TRIG_T5_TRGO = 5U,       /*!< ADC3 */
    ADC_INJECTED_TRIG_T5_CC4 = 6U,        /*!< ADC3 */
    ADC_INJECTED_TRIG_SOFTWARE = 7U
} adc_injected_trig_t;

#define ADC_INJECTED_LENGTH_VALID(x) (((x) >= 1U) && ((x) <= 4U))
#define ADC_DISC_COUNT_VALID(x)      (((x) >= 1U) && ((x) <= 8U))

/** @brief Test whether the regular software start bit is still set. */
bool adc_sw_start_pending(const adc_reg_t *adc);
/** @brief Set the number of regular conversions per discontinuous trigger (1..8). */
void adc_regular_disc_count_set(adc_reg_t *adc, uint8_t count);
/** @brief Enable regular-group discontinuous mode and disable injected discontinuous mode. */
void adc_regular_disc_enable(adc_reg_t *adc);
/** @brief Disable regular-group discontinuous mode. */
void adc_regular_disc_disable(adc_reg_t *adc);
/** @brief Enable automatic injected conversions after the regular group. */
void adc_auto_injected_enable(adc_reg_t *adc);
/** @brief Disable automatic injected conversions. */
void adc_auto_injected_disable(adc_reg_t *adc);
/** @brief Enable injected discontinuous mode and disable regular discontinuous mode. */
void adc_injected_disc_enable(adc_reg_t *adc);
/** @brief Disable injected discontinuous mode. */
void adc_injected_disc_disable(adc_reg_t *adc);
/** @brief Select the injected trigger valid for this ADC instance. */
void adc_injected_trig_set(adc_reg_t *adc, adc_injected_trig_t trigger);
/** @brief Enable the selected injected trigger. */
void adc_injected_trig_enable(adc_reg_t *adc);
/** @brief Disable the selected injected trigger. */
void adc_injected_trig_disable(adc_reg_t *adc);
/** @brief Start an injected conversion after selecting the software trigger. */
void adc_injected_sw_start(adc_reg_t *adc);

/** @brief Disable injected triggering and clear the software start request. */
void adc_injected_sw_start_clear(adc_reg_t *adc);
/** @brief Test whether the injected software start bit is still set. */
bool adc_injected_sw_start_pending(const adc_reg_t *adc);
/** @brief Set injected sequence length (1..4) before configuring its channels. */
void adc_injected_sequence_length_set(adc_reg_t *adc, uint8_t length);
/** @brief Configure an injected channel at a 1-based rank within the programmed length. */
void adc_injected_channel_config(adc_reg_t *adc, adc_channel_t ch, adc_rank_t rank,
                                 adc_sample_time_t sample_time);
/** @brief Set the injected data offset for a 1-based rank (1..4). */
void adc_injected_offset_set(adc_reg_t *adc, adc_rank_t rank, uint16_t offset);
/** @brief Return the injected conversion result for a 1-based rank (1..4). */
uint16_t adc_injected_value_get(const adc_reg_t *adc, adc_rank_t rank);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_ADC_H */
