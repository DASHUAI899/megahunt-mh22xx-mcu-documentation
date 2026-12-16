/**
 * @file    mh22xx_dac.h
 * @brief   DAC peripheral driver interface for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#ifndef MH22XX_DAC_H
#define MH22XX_DAC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/**
 * @brief DAC channel selection (bit shift offset inside DAC->cr).
 */
typedef enum {
    DAC_CH_1 = 0U,
    DAC_CH_2 = 16U
} dac_channel_t;

/**
 * @brief DAC conversion trigger source.
 */
typedef enum {
    DAC_TRIG_NONE     = 0x00000000UL,
    DAC_TRIG_TIM6     = 0x00000004UL,
    DAC_TRIG_TIM8     = 0x0000000CUL,
    DAC_TRIG_TIM7     = 0x00000014UL,
    DAC_TRIG_TIM5     = 0x0000001CUL,
    DAC_TRIG_TIM2     = 0x00000024UL,
    DAC_TRIG_TIM4     = 0x0000002CUL,
    DAC_TRIG_EXTI9    = 0x00000034UL,
    DAC_TRIG_SOFTWARE = 0x0000003CUL
} dac_trigger_t;

/**
 * @brief DAC internal waveform generator selection.
 */
typedef enum {
    DAC_WAVE_NONE     = 0x00000000UL,
    DAC_WAVE_NOISE    = 0x00000040UL,
    DAC_WAVE_TRIANGLE = 0x00000080UL
} dac_wave_t;

/**
 * @brief DAC data holding register alignment.
 */
typedef enum {
    DAC_ALIGN_12B_R = 0U,
    DAC_ALIGN_12B_L = 1U,
    DAC_ALIGN_8B_R  = 2U
} dac_align_t;

/* DAC LFSR unmask / triangle wave amplitude constants (CR.MAMP[3:0]) */
#define DAC_LFSR_UNMASK_BIT0     (0x00000000UL)
#define DAC_LFSR_UNMASK_BITS1_0  (0x00000100UL)
#define DAC_LFSR_UNMASK_BITS2_0  (0x00000200UL)
#define DAC_LFSR_UNMASK_BITS3_0  (0x00000300UL)
#define DAC_LFSR_UNMASK_BITS4_0  (0x00000400UL)
#define DAC_LFSR_UNMASK_BITS5_0  (0x00000500UL)
#define DAC_LFSR_UNMASK_BITS6_0  (0x00000600UL)
#define DAC_LFSR_UNMASK_BITS7_0  (0x00000700UL)
#define DAC_LFSR_UNMASK_BITS8_0  (0x00000800UL)
#define DAC_LFSR_UNMASK_BITS9_0  (0x00000900UL)
#define DAC_LFSR_UNMASK_BITS10_0 (0x00000A00UL)
#define DAC_LFSR_UNMASK_BITS11_0 (0x00000B00UL)

#define DAC_TRIANGLE_AMP_1       (0x00000000UL)
#define DAC_TRIANGLE_AMP_3       (0x00000100UL)
#define DAC_TRIANGLE_AMP_7       (0x00000200UL)
#define DAC_TRIANGLE_AMP_15      (0x00000300UL)
#define DAC_TRIANGLE_AMP_31      (0x00000400UL)
#define DAC_TRIANGLE_AMP_63      (0x00000500UL)
#define DAC_TRIANGLE_AMP_127     (0x00000600UL)
#define DAC_TRIANGLE_AMP_255     (0x00000700UL)
#define DAC_TRIANGLE_AMP_511     (0x00000800UL)
#define DAC_TRIANGLE_AMP_1023    (0x00000900UL)
#define DAC_TRIANGLE_AMP_2047    (0x00000A00UL)
#define DAC_TRIANGLE_AMP_4095    (0x00000B00UL)
typedef uint32_t dac_mamp_t;

#define DAC_CHANNEL_VALID(x) (((x) == DAC_CH_1) || ((x) == DAC_CH_2))

#define DAC_TRIG_VALID(x)                                                               \
    (((x) == DAC_TRIG_NONE) || ((x) == DAC_TRIG_TIM6) || ((x) == DAC_TRIG_TIM8) ||      \
     ((x) == DAC_TRIG_TIM7) || ((x) == DAC_TRIG_TIM5) || ((x) == DAC_TRIG_TIM2) ||      \
     ((x) == DAC_TRIG_TIM4) || ((x) == DAC_TRIG_EXTI9) || ((x) == DAC_TRIG_SOFTWARE))

#define DAC_WAVE_VALID(x)                                                               \
    (((x) == DAC_WAVE_NONE) || ((x) == DAC_WAVE_NOISE) || ((x) == DAC_WAVE_TRIANGLE))

#define DAC_ALIGN_VALID(x)                                                              \
    (((x) == DAC_ALIGN_12B_R) || ((x) == DAC_ALIGN_12B_L) || ((x) == DAC_ALIGN_8B_R))

#define DAC_MAMP_VALID(x)                                                               \
    ((((x) & ~0x00000F00UL) == 0UL) && ((x) <= DAC_LFSR_UNMASK_BITS11_0))

/**
 * @brief DAC channel initialization configuration structure.
 */
typedef struct {
    dac_trigger_t trigger;                  /*!< External or software trigger source */
    dac_wave_t    wave;                     /*!< Noise or triangle wave generator */
    dac_mamp_t    lfsr_unmask_triangle_amp; /*!< DAC_LFSR_UNMASK_* or DAC_TRIANGLE_AMP_* */
    bool          output_buffer_enable;     /*!< Enable analog output buffer */
} dac_cfg_t;

/** @brief  Reset the DAC peripheral registers to their default values. */
void dac_deinit(void);

/**
 * @brief  Fill a dac_cfg_t structure with default configuration values.
 * @param  cfg  Pointer to the DAC configuration structure.
 */
void dac_cfg_default(dac_cfg_t *cfg);

/**
 * @brief  Initialize the specified DAC channel according to cfg.
 * @param  ch   DAC_CH_1 or DAC_CH_2.
 * @param  cfg  Pointer to an initialized dac_cfg_t structure.
 */
void dac_init(dac_channel_t ch, const dac_cfg_t *cfg);

/**
 * @brief  Enable the specified DAC channel.
 * @param  ch  DAC_CH_1 or DAC_CH_2.
 */
void dac_enable(dac_channel_t ch);

/**
 * @brief  Disable the specified DAC channel.
 * @param  ch  DAC_CH_1 or DAC_CH_2.
 */
void dac_disable(dac_channel_t ch);

/**
 * @brief  Enable DMA request generation for the specified DAC channel.
 * @param  ch  DAC_CH_1 or DAC_CH_2.
 */
void dac_dma_enable(dac_channel_t ch);

/**
 * @brief  Disable DMA request generation for the specified DAC channel.
 * @param  ch  DAC_CH_1 or DAC_CH_2.
 */
void dac_dma_disable(dac_channel_t ch);

/**
 * @brief  Issue a software trigger on the specified DAC channel.
 * @param  ch  DAC_CH_1 or DAC_CH_2.
 */
void dac_sw_trigger(dac_channel_t ch);

/** @brief Clear the channel software trigger. */
void dac_sw_trigger_clear(dac_channel_t ch);

/** @brief  Issue a simultaneous software trigger on both DAC channels. */
void dac_dual_sw_trigger(void);

/** @brief Clear both software triggers. */
void dac_dual_sw_trigger_clear(void);

/**
 * @brief  Enable noise or triangle wave generation on the specified DAC channel.
 * @param  ch    DAC_CH_1 or DAC_CH_2.
 * @param  wave  DAC_WAVE_NOISE or DAC_WAVE_TRIANGLE.
 */
void dac_wave_enable(dac_channel_t ch, dac_wave_t wave);

/**
 * @brief  Disable noise or triangle wave generation on the specified DAC channel.
 * @param  ch    DAC_CH_1 or DAC_CH_2.
 * @param  wave  DAC_WAVE_NOISE or DAC_WAVE_TRIANGLE.
 */
void dac_wave_disable(dac_channel_t ch, dac_wave_t wave);

/**
 * @brief  Write conversion data to DAC channel 1 holding register.
 * @param  align  DAC_ALIGN_12B_R, DAC_ALIGN_12B_L, or DAC_ALIGN_8B_R.
 * @param  data   Output code.
 */
void dac_ch1_data_set(dac_align_t align, uint16_t data);

/**
 * @brief  Write conversion data to DAC channel 2 holding register.
 * @param  align  DAC_ALIGN_12B_R, DAC_ALIGN_12B_L, or DAC_ALIGN_8B_R.
 * @param  data   Output code.
 */
void dac_ch2_data_set(dac_align_t align, uint16_t data);

/**
 * @brief  Write conversion data simultaneously to both DAC channels.
 * @param  align  DAC_ALIGN_12B_R, DAC_ALIGN_12B_L, or DAC_ALIGN_8B_R.
 * @param  data2  Channel 2 output code.
 * @param  data1  Channel 1 output code.
 */
void dac_dual_data_set(dac_align_t align, uint16_t data2, uint16_t data1);

/**
 * @brief  Read the current data output register value (DORx) of a DAC channel.
 * @param  ch  DAC_CH_1 or DAC_CH_2.
 * @return Current 12-bit DAC output code.
 */
uint16_t dac_data_output_get(dac_channel_t ch);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_DAC_H */
