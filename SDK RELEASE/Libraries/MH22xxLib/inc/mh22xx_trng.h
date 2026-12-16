/**
 * @file    mh22xx_trng.h
 * @brief   True Random Number Generator (TRNG) driver interface for MH22xx series MCUs.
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

#ifndef MH22XX_TRNG_H
#define MH22XX_TRNG_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* TRNG interrupt status flags (in TRNG->csr, combinable with bitwise OR) */
#define TRNG_IT_RNG0_S128   MH_BIT(0U)
#define TRNG_IT_RNG0_ATTACK MH_BIT(2U)
typedef uint32_t trng_it_mask_t;

/**
 * @brief TRNG analog entropy power-down source selection.
 */
typedef enum {
    TRNG_PD_SRC_0 = 0x0EU,
    TRNG_PD_SRC_1 = 0x0DU,
    TRNG_PD_SRC_2 = 0x0BU,
    TRNG_PD_SRC_3 = 0x07U
} trng_pd_src_t;

#define TRNG_IT_VALID(x)                                                                \
    (((x) != 0UL) && (((x) & ~(TRNG_IT_RNG0_S128 | TRNG_IT_RNG0_ATTACK)) == 0UL))

#define TRNG_PD_SRC_VALID(x)                                                            \
    (((x) == TRNG_PD_SRC_0) || ((x) == TRNG_PD_SRC_1) ||                                \
     ((x) == TRNG_PD_SRC_2) || ((x) == TRNG_PD_SRC_3))

/** @brief  Enable SYSCFG and TRNG peripheral clocks. */
void trng_clock_enable(void);

/** @brief  Disable TRNG and SYSCFG peripheral clocks. */
void trng_clock_disable(void);

/** @brief  Power up the TRNG entropy sources and start 128-bit random generation. */
void trng_start(void);

/** @brief  Power down the TRNG analog entropy sources. */
void trng_stop(void);

/**
 * @brief  Read a generated 128-bit random block (4 x 32-bit words).
 * @param  data  Output buffer of 4 uint32_t words.
 * @return MH_OK if data was ready and copied, MH_ERR_BUSY if still generating.
 */
mh_status_t trng_data_get(uint32_t data[4]);

/**
 * @brief  Load a 32-bit pseudo-random seed into TRNG->pn.
 * @param  seed  32-bit seed value.
 */
void trng_pseudo_random_set(uint32_t seed);

/** @brief  Enable TRNG analog output test path. */
void trng_analog_out_enable(void);

/** @brief  Disable TRNG analog output test path. */
void trng_analog_out_disable(void);

/**
 * @brief  Select which TRNG analog entropy source remains active.
 * @param  src  Entropy source selection (TRNG_PD_SRC_0..TRNG_PD_SRC_3).
 */
void trng_pd_source_select(trng_pd_src_t src);

/** @brief  Enable TRNG global interrupt generation. */
void trng_it_enable(void);

/** @brief  Disable TRNG global interrupt generation. */
void trng_it_disable(void);

/**
 * @brief  Check whether the specified TRNG interrupt flag is set.
 * @param  it_flag  TRNG_IT_RNG0_S128 or TRNG_IT_RNG0_ATTACK.
 * @return true if set, false otherwise.
 */
bool trng_it_flag_get(trng_it_mask_t it_flag);

/**
 * @brief  Clear one or more TRNG interrupt flags.
 * @param  it_mask  Bitwise OR of TRNG_IT_* masks to clear.
 */
void trng_it_flag_clear(trng_it_mask_t it_mask);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_TRNG_H */
