/**
 * @file    mh22xx_dsp.c
 * @brief   Hardware DSP / FPU coprocessor driver implementation for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#include "mh22xx_dsp.h"

#define DSP_CR_ADDR_MASK            (0x0000FFFFUL)
#define DSP_CR_START_MASK           MH_BIT(16U)
#define DSP_CR_STOP_MASK            MH_BIT(17U)
#define DSP_CR_DMA_MASK             MH_BIT(21U)
#define DSP_CR_RESUME_MASK          MH_BIT(22U)
#define DSP_CR_DMA_AUTO_RESUME_MASK MH_BIT(23U)
#define DSP_CR_DEBUG_EN_MASK        MH_BIT(24U)
#define DSP_CR_DEBUG_STEP_MASK      MH_BIT(25U)
#define DSP_IT_ALL_MASK             (DSP_IT_DONE | DSP_IT_EVINT | DSP_IT_ERR)
#define DSP_CR2_F_RND_MASK          (0x00000007UL)
#define DSP_CR2_S_ADDR_32K_MASK     MH_BIT(31U)

#ifdef MH22XX_DSP_FPU_AEABI
float __aeabi_fadd(float a, float b);
float __aeabi_fsub(float a, float b);
float __aeabi_frsub(float a, float b);
float __aeabi_fmul(float a, float b);
float __aeabi_fdiv(float a, float b);

float __aeabi_fadd(float a, float b)
{
    uint32_t primask = __get_PRIMASK();
    float    res;

    __set_PRIMASK(1UL);
    DSP->f_add_a = a;
    DSP->f_add_b = b;
    res          = DSP->f_add_d;
    __set_PRIMASK(primask);
    return res;
}

float __aeabi_fsub(float a, float b)
{
    uint32_t primask = __get_PRIMASK();
    float    res;

    __set_PRIMASK(1UL);
    DSP->f_sub_a = a;
    DSP->f_sub_b = b;
    res          = DSP->f_sub_d;
    __set_PRIMASK(primask);
    return res;
}

float __aeabi_frsub(float a, float b)
{
    uint32_t primask = __get_PRIMASK();
    float    res;

    __set_PRIMASK(1UL);
    DSP->f_sub_a = b;
    DSP->f_sub_b = a;
    res          = DSP->f_sub_d;
    __set_PRIMASK(primask);
    return res;
}

float __aeabi_fmul(float a, float b)
{
    uint32_t primask = __get_PRIMASK();
    float    res;

    __set_PRIMASK(1UL);
    DSP->f_mul_a = a;
    DSP->f_mul_b = b;
    res          = DSP->f_mul_d;
    __set_PRIMASK(primask);
    return res;
}

float __aeabi_fdiv(float a, float b)
{
    uint32_t primask = __get_PRIMASK();
    float    res;

    __set_PRIMASK(1UL);
    DSP->f_div_a = a;
    DSP->f_div_b = b;
    res          = DSP->f_div_d;
    __set_PRIMASK(primask);
    return res;
}
#endif

void dsp_it_enable(dsp_it_mask_t it_mask)
{
    MH_ASSERT(DSP_IT_VALID(it_mask));
    DSP->cr |= (it_mask & DSP_IT_ALL_MASK);
}

void dsp_it_disable(dsp_it_mask_t it_mask)
{
    MH_ASSERT(DSP_IT_VALID(it_mask));
    DSP->cr &= ~(it_mask & DSP_IT_ALL_MASK);
}

bool dsp_flag_get(dsp_flag_mask_t flag)
{
    MH_ASSERT(DSP_FLAG_VALID(flag));
    return (DSP->cr & flag) != 0UL;
}

void dsp_flag_clear(dsp_flag_mask_t flags)
{
    MH_ASSERT(DSP_FLAG_VALID(flags));
    DSP->cr |= flags;
}

void dsp_start(uint16_t start_addr)
{
    DSP->cr &= ~(DSP_CR_START_MASK | DSP_CR_STOP_MASK | DSP_CR_ADDR_MASK);
    DSP->cr |= ((uint32_t)start_addr >> 2U) | DSP_CR_START_MASK;
}

void dsp_stop(void)
{
    DSP->cr &= ~(DSP_CR_START_MASK | DSP_CR_STOP_MASK | DSP_CR_ADDR_MASK);
    DSP->cr |= DSP_CR_STOP_MASK;
}

void dsp_resume(void)
{
    DSP->cr |= DSP_CR_RESUME_MASK;
}

void dsp_dma_enable(void)
{
    DSP->cr |= DSP_CR_DMA_MASK;
}

void dsp_dma_disable(void)
{
    DSP->cr &= ~DSP_CR_DMA_MASK;
}

void dsp_dma_auto_resume_enable(void)
{
    DSP->cr |= DSP_CR_DMA_AUTO_RESUME_MASK;
}

void dsp_dma_auto_resume_disable(void)
{
    DSP->cr &= ~DSP_CR_DMA_AUTO_RESUME_MASK;
}

void dsp_debug_enable(void)
{
    DSP->cr |= DSP_CR_DEBUG_EN_MASK;
}

void dsp_debug_disable(void)
{
    DSP->cr &= ~DSP_CR_DEBUG_EN_MASK;
}

void dsp_debug_step(void)
{
    DSP->cr |= DSP_CR_DEBUG_STEP_MASK;
}

void dsp_round_mode_set(dsp_round_mode_t mode)
{
    MH_ASSERT(DSP_ROUND_MODE_VALID(mode));
    MH_REG_MOD(DSP->cr2, DSP_CR2_F_RND_MASK, ((uint32_t)mode & DSP_CR2_F_RND_MASK));
}

void dsp_space_mode_set(dsp_space_mode_t mode)
{
    MH_ASSERT(DSP_SPACE_MODE_VALID(mode));
    if (mode == DSP_SPACE_32K) {
        DSP->cr2 |= DSP_CR2_S_ADDR_32K_MASK;
    } else {
        DSP->cr2 &= ~DSP_CR2_S_ADDR_32K_MASK;
    }
}
