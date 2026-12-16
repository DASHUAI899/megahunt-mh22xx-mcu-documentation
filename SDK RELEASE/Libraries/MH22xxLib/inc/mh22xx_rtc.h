/**
 * @file    mh22xx_rtc.h
 * @brief   Real-Time Clock (RTC) peripheral driver interface for MH22xx series MCUs.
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

#ifndef MH22XX_RTC_H
#define MH22XX_RTC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* RTC interrupt masks (in RTC->crh, combinable with bitwise OR) */
#define RTC_IT_SEC     MH_BIT(0U)
#define RTC_IT_ALR     MH_BIT(1U)
#define RTC_IT_OW      MH_BIT(2U)
typedef uint32_t rtc_it_mask_t;

/* RTC status flags (in RTC->crl, combinable with bitwise OR) */
#define RTC_FLAG_SEC   MH_BIT(0U)
#define RTC_FLAG_ALR   MH_BIT(1U)
#define RTC_FLAG_OW    MH_BIT(2U)
#define RTC_FLAG_RSF   MH_BIT(3U)
#define RTC_FLAG_RTOFF MH_BIT(5U)
typedef uint32_t rtc_flag_mask_t;

#define RTC_IT_VALID(x)                                                                 \
    (((x) != 0UL) && (((x) & ~(RTC_IT_SEC | RTC_IT_ALR | RTC_IT_OW)) == 0UL))

#define RTC_FLAG_VALID(x)                                                               \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(RTC_FLAG_SEC | RTC_FLAG_ALR | RTC_FLAG_OW | RTC_FLAG_RSF |               \
               RTC_FLAG_RTOFF)) == 0UL))

#define RTC_PRESCALER_VALID(x) ((x) <= 0x000FFFFFUL)

/**
 * @brief  Enable one or more RTC interrupt sources.
 * @param  it_mask  Bitwise OR of RTC_IT_SEC / RTC_IT_ALR / RTC_IT_OW.
 */
void rtc_it_enable(rtc_it_mask_t it_mask);

/**
 * @brief  Disable one or more RTC interrupt sources.
 * @param  it_mask  Bitwise OR of RTC_IT_SEC / RTC_IT_ALR / RTC_IT_OW.
 */
void rtc_it_disable(rtc_it_mask_t it_mask);

/** @brief  Enter RTC configuration mode (CRL.CNF = 1). */
void rtc_config_mode_enter(void);

/** @brief  Exit RTC configuration mode (CRL.CNF = 0) and trigger write commit. */
void rtc_config_mode_exit(void);

/**
 * @brief  Read the 32-bit RTC counter value (CNTH:CNTL).
 * @return Current 32-bit RTC counter.
 */
uint32_t rtc_counter_get(void);

/**
 * @brief  Set the 32-bit RTC counter value (CNTH:CNTL).
 * @param  value  New 32-bit counter value.
 */
void rtc_counter_set(uint32_t value);

/**
 * @brief  Set the 20-bit RTC prescaler load value (PRLH:PRLL).
 * @param  prescaler  20-bit prescaler value (0..0xFFFFF).
 */
void rtc_prescaler_set(uint32_t prescaler);

/**
 * @brief  Set the 32-bit RTC alarm match value (ALRH:ALRL).
 * @param  value  New 32-bit alarm threshold.
 */
void rtc_alarm_set(uint32_t value);

/**
 * @brief  Read the current 20-bit RTC prescaler divider register (DIVH:DIVL).
 * @return 20-bit divider value.
 */
uint32_t rtc_divider_get(void);

/** @brief  Wait until the last write operation to RTC registers finishes (CRL.RTOFF = 1). */
void rtc_wait_last_task(void);

/** @brief  Wait until RTC shadow registers synchronize with APB1 clock (CRL.RSF = 1). */
void rtc_wait_synchro(void);

/**
 * @brief  Check whether the specified RTC status flag is set.
 * @param  flag  RTC_FLAG_* mask.
 * @return true if set, false otherwise.
 */
bool rtc_flag_get(rtc_flag_mask_t flag);

/**
 * @brief  Clear one or more RTC status flags.
 * @param  flags  Bitwise OR of RTC_FLAG_* masks to clear.
 */
void rtc_flag_clear(rtc_flag_mask_t flags);

/**
 * @brief  Check whether the specified RTC interrupt is enabled and pending.
 * @param  it_flag  RTC_IT_* mask.
 * @return true if enabled and pending, false otherwise.
 */
bool rtc_it_flag_get(rtc_it_mask_t it_flag);

/**
 * @brief  Clear one or more RTC interrupt pending flags.
 * @param  it_mask  Bitwise OR of RTC_IT_* masks to clear.
 */
void rtc_it_flag_clear(rtc_it_mask_t it_mask);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_RTC_H */
