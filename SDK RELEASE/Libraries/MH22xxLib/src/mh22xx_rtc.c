/**
 * @file    mh22xx_rtc.c
 * @brief   Real-Time Clock (RTC) peripheral driver implementation for MH22xx series MCUs.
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

#include "mh22xx_rtc.h"

#define RTC_CRL_CNF_MASK    (0x0010U)
#define RTC_CRH_IT_ALL_MASK (RTC_IT_SEC | RTC_IT_ALR | RTC_IT_OW)
#define RTC_PRLH_MASK       (0x000FUL)
#define RTC_DIVH_MASK       (0x000FU)
#define RTC_LOW16_MASK      (0xFFFFUL)

void rtc_it_enable(rtc_it_mask_t it_mask)
{
    MH_ASSERT(RTC_IT_VALID(it_mask));
    RTC->crh |= (uint16_t)(it_mask & RTC_CRH_IT_ALL_MASK);
}

void rtc_it_disable(rtc_it_mask_t it_mask)
{
    MH_ASSERT(RTC_IT_VALID(it_mask));
    RTC->crh &= (uint16_t)(~(it_mask & RTC_CRH_IT_ALL_MASK));
}

void rtc_config_mode_enter(void)
{
    RTC->crl |= RTC_CRL_CNF_MASK;
}

void rtc_config_mode_exit(void)
{
    RTC->crl &= (uint16_t)(~RTC_CRL_CNF_MASK);
}

uint32_t rtc_counter_get(void)
{
    uint16_t high = RTC->cnth;
    uint16_t low  = RTC->cntl;
    return (((uint32_t)high << 16U) | (uint32_t)low);
}

void rtc_counter_set(uint32_t value)
{
    rtc_config_mode_enter();
    RTC->cnth = (uint16_t)(value >> 16U);
    RTC->cntl = (uint16_t)(value & RTC_LOW16_MASK);
    rtc_config_mode_exit();
}

void rtc_prescaler_set(uint32_t prescaler)
{
    MH_ASSERT(RTC_PRESCALER_VALID(prescaler));
    rtc_config_mode_enter();
    RTC->prlh = (uint16_t)((prescaler >> 16U) & RTC_PRLH_MASK);
    RTC->prll = (uint16_t)(prescaler & RTC_LOW16_MASK);
    rtc_config_mode_exit();
}

void rtc_alarm_set(uint32_t value)
{
    rtc_config_mode_enter();
    RTC->alrh = (uint16_t)(value >> 16U);
    RTC->alrl = (uint16_t)(value & RTC_LOW16_MASK);
    rtc_config_mode_exit();
}

uint32_t rtc_divider_get(void)
{
    uint32_t high = (uint32_t)(RTC->divh & RTC_DIVH_MASK);
    uint32_t low  = (uint32_t)RTC->divl;
    return ((high << 16U) | low);
}

void rtc_wait_last_task(void)
{
    while ((RTC->crl & (uint16_t)RTC_FLAG_RTOFF) == 0U) {
    }
}

void rtc_wait_synchro(void)
{
    RTC->crl &= (uint16_t)(~RTC_FLAG_RSF);
    while ((RTC->crl & (uint16_t)RTC_FLAG_RSF) == 0U) {
    }
}

bool rtc_flag_get(rtc_flag_mask_t flag)
{
    MH_ASSERT(RTC_FLAG_VALID(flag));
    return (RTC->crl & (uint16_t)flag) != 0U;
}

void rtc_flag_clear(rtc_flag_mask_t flags)
{
    MH_ASSERT(RTC_FLAG_VALID(flags));
    RTC->crl &= (uint16_t)(~flags);
}

bool rtc_it_flag_get(rtc_it_mask_t it_flag)
{
    MH_ASSERT(RTC_IT_VALID(it_flag));
    return ((RTC->crh & (uint16_t)it_flag) != 0U) && ((RTC->crl & (uint16_t)it_flag) != 0U);
}

void rtc_it_flag_clear(rtc_it_mask_t it_mask)
{
    MH_ASSERT(RTC_IT_VALID(it_mask));
    RTC->crl &= (uint16_t)(~it_mask);
}
