/**
 * @file    mh22xx_trng.c
 * @brief   True Random Number Generator (TRNG) driver implementation for MH22xx series MCUs.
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

#include "mh22xx_trng.h"
#include "mh22xx_rcc.h"

#define TRNG_CSR_S128_MASK    MH_BIT(0U)
#define TRNG_CSR_INTP_EN_MASK MH_BIT(4U)
#define TRNG_AMA_PD_POS       (12U)
#define TRNG_AMA_PD_ALL_MASK  (0x0000F000UL)
#define TRNG_AMA_OUT0_MASK    MH_BIT(28U)
#define SYSCFG_TRNG_KEY       (0xD9A25E3AUL)
#define SYSCFG_SSC_CLK_EN_BIT MH_BIT(0U)

void trng_clock_enable(void)
{
    rcc_ahb_clock_enable(RCC_AHB_SYSCFG);
    SYSCFG->lock        = SYSCFG_TRNG_KEY;
    SYSCFG->ssc_clk_en |= SYSCFG_SSC_CLK_EN_BIT;
}

void trng_clock_disable(void)
{
    SYSCFG->ssc_clk_en &= ~SYSCFG_SSC_CLK_EN_BIT;
    rcc_ahb_clock_disable(RCC_AHB_SYSCFG);
}

void trng_start(void)
{
    TRNG->ama &= ~TRNG_AMA_PD_ALL_MASK;
    TRNG->csr &= ~TRNG_CSR_S128_MASK;
}

void trng_stop(void)
{
    TRNG->ama |= TRNG_AMA_PD_ALL_MASK;
}

mh_status_t trng_data_get(uint32_t data[4])
{
    MH_ASSERT(data != NULL);
    if (data == NULL) {
        return MH_ERR_PARAM;
    }

    if ((TRNG->csr & TRNG_CSR_S128_MASK) == 0UL) {
        return MH_ERR_BUSY;
    }

    data[0] = TRNG->data;
    data[1] = TRNG->data;
    data[2] = TRNG->data;
    data[3] = TRNG->data;
    return MH_OK;
}

void trng_pseudo_random_set(uint32_t seed)
{
    TRNG->pn = seed;
}

void trng_analog_out_enable(void)
{
    TRNG->ama |= TRNG_AMA_OUT0_MASK;
}

void trng_analog_out_disable(void)
{
    TRNG->ama &= ~TRNG_AMA_OUT0_MASK;
}

void trng_pd_source_select(trng_pd_src_t src)
{
    MH_ASSERT(TRNG_PD_SRC_VALID(src));
    MH_REG_MOD(TRNG->ama, TRNG_AMA_PD_ALL_MASK, MH_FIELD_PREP(TRNG_AMA_PD_ALL_MASK, TRNG_AMA_PD_POS, src));
}

void trng_it_enable(void)
{
    TRNG->csr |= TRNG_CSR_INTP_EN_MASK;
}

void trng_it_disable(void)
{
    TRNG->csr &= ~TRNG_CSR_INTP_EN_MASK;
}

bool trng_it_flag_get(trng_it_mask_t it_flag)
{
    MH_ASSERT(TRNG_IT_VALID(it_flag));
    return (TRNG->csr & it_flag) != 0UL;
}

void trng_it_flag_clear(trng_it_mask_t it_mask)
{
    MH_ASSERT(TRNG_IT_VALID(it_mask));
    TRNG->csr &= ~it_mask;
}
