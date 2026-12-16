/**
 * @file    mh22xx_dsp.h
 * @brief   Hardware DSP / FPU coprocessor driver interface for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#ifndef MH22XX_DSP_H
#define MH22XX_DSP_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* DSP status flags (in DSP->cr, combinable with bitwise OR) */
#define DSP_FLAG_SUSPEND MH_BIT(27U)
#define DSP_FLAG_ERR     MH_BIT(28U)
#define DSP_FLAG_EVINT   MH_BIT(29U)
#define DSP_FLAG_DONE    MH_BIT(30U)
#define DSP_FLAG_RUN     MH_BIT(31U)
typedef uint32_t dsp_flag_mask_t;

/* DSP interrupt masks (in DSP->cr, combinable with bitwise OR) */
#define DSP_IT_DONE      MH_BIT(18U)
#define DSP_IT_EVINT     MH_BIT(19U)
#define DSP_IT_ERR       MH_BIT(20U)
typedef uint32_t dsp_it_mask_t;

/* DSP instruction opcodes */
#define DSP_OP_NOP       (0U)
#define DSP_OP_LOAD_M    (1U)
#define DSP_OP_MUL       (2U)
#define DSP_OP_STR_M     (3U)
#define DSP_OP_EVINT     (4U)
#define DSP_OP_DONE      (5U)
#define DSP_OP_LOAD_R    (6U)
#define DSP_OP_GOTO      (7U)
#define DSP_OP_CMP       (8U)
#define DSP_OP_CMP_EQ    (9U)
#define DSP_OP_ADD_R     (10U)
#define DSP_OP_SUB_R     (11U)
#define DSP_OP_LOAD_M_A  (14U)
#define DSP_OP_SUSPEND   (15U)
#define DSP_OP_F_ADD     (16U)
#define DSP_OP_F_SUB     (17U)
#define DSP_OP_F_MUL     (18U)
#define DSP_OP_F_DIV     (19U)
#define DSP_OP_F_SQRT    (20U)
#define DSP_OP_F_I2F     (21U)
#define DSP_OP_F_F2I     (22U)
#define DSP_OP_F_CMP     (23U)
#define DSP_OP_F_CMP_EQ  (24U)

/* DSP general register indices */
#define DSP_R0           (0U)
#define DSP_R1           (1U)
#define DSP_R2           (2U)
#define DSP_R3           (3U)
#define DSP_R4           (4U)
#define DSP_R5           (5U)
#define DSP_R6           (6U)
#define DSP_R7           (7U)

/**
 * @brief DSP code/data memory space size selection.
 */
typedef enum {
    DSP_SPACE_1K  = 0U,
    DSP_SPACE_32K = 1U
} dsp_space_mode_t;

/**
 * @brief DSP floating-point rounding mode.
 */
typedef enum {
    DSP_ROUND_EVEN         = 0U,
    DSP_ROUND_ZERO         = 1U,
    DSP_ROUND_POS_INFINITY = 2U,
    DSP_ROUND_NEG_INFINITY = 3U,
    DSP_ROUND_UP           = 4U,
    DSP_ROUND_AWAY         = 5U
} dsp_round_mode_t;

#define DSP_FLAG_VALID(x)                                                               \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(DSP_FLAG_SUSPEND | DSP_FLAG_ERR | DSP_FLAG_EVINT | DSP_FLAG_DONE |       \
               DSP_FLAG_RUN)) == 0UL))

#define DSP_IT_VALID(x)                                                                 \
    (((x) != 0UL) && (((x) & ~(DSP_IT_DONE | DSP_IT_EVINT | DSP_IT_ERR)) == 0UL))

#define DSP_SPACE_MODE_VALID(x) (((x) == DSP_SPACE_1K) || ((x) == DSP_SPACE_32K))

#define DSP_ROUND_MODE_VALID(x) ((uint32_t)(x) <= (uint32_t)DSP_ROUND_AWAY)

/**
 * @brief  Enable one or more DSP interrupt sources.
 * @param  it_mask  Bitwise OR of DSP_IT_DONE / DSP_IT_EVINT / DSP_IT_ERR.
 */
void dsp_it_enable(dsp_it_mask_t it_mask);

/**
 * @brief  Disable one or more DSP interrupt sources.
 * @param  it_mask  Bitwise OR of DSP_IT_DONE / DSP_IT_EVINT / DSP_IT_ERR.
 */
void dsp_it_disable(dsp_it_mask_t it_mask);

/**
 * @brief  Check whether the specified DSP status flag is set.
 * @param  flag  DSP_FLAG_* mask.
 * @return true if set, false otherwise.
 */
bool dsp_flag_get(dsp_flag_mask_t flag);

/**
 * @brief  Clear one or more DSP status flags.
 * @param  flags  Bitwise OR of DSP_FLAG_* masks to clear.
 */
void dsp_flag_clear(dsp_flag_mask_t flags);

/**
 * @brief  Start DSP execution from the specified byte-aligned instruction offset.
 * @param  start_addr  Instruction start offset in bytes.
 */
void dsp_start(uint16_t start_addr);

/** @brief  Stop DSP execution. */
void dsp_stop(void);

/** @brief  Resume DSP execution from a suspended state. */
void dsp_resume(void);

/** @brief  Enable DSP DMA interface. */
void dsp_dma_enable(void);

/** @brief  Disable DSP DMA interface. */
void dsp_dma_disable(void);

/** @brief  Enable automatic DSP resume upon DMA completion. */
void dsp_dma_auto_resume_enable(void);

/** @brief  Disable automatic DSP resume upon DMA completion. */
void dsp_dma_auto_resume_disable(void);

/** @brief  Enable DSP single-step debug mode. */
void dsp_debug_enable(void);

/** @brief  Disable DSP single-step debug mode. */
void dsp_debug_disable(void);

/** @brief  Execute one DSP instruction step in debug mode. */
void dsp_debug_step(void);

/**
 * @brief  Configure the DSP hardware FPU rounding mode.
 * @param  mode  Rounding mode (dsp_round_mode_t).
 */
void dsp_round_mode_set(dsp_round_mode_t mode);

/**
 * @brief  Select the DSP instruction/data memory space size (1 KB or 32 KB).
 * @param  mode  DSP_SPACE_1K or DSP_SPACE_32K.
 */
void dsp_space_mode_set(dsp_space_mode_t mode);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_DSP_H */
