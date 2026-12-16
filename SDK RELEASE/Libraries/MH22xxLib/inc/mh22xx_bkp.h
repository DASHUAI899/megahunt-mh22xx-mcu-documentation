/**
 * @file    mh22xx_bkp.h
 * @brief   Backup registers (BKP) peripheral driver interface for MH22xx series MCUs.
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

#ifndef MH22XX_BKP_H
#define MH22XX_BKP_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* Backup data register offsets (1..42) */
#define BKP_DR_1  (0x0004U)
#define BKP_DR_2  (0x0008U)
#define BKP_DR_3  (0x000CU)
#define BKP_DR_4  (0x0010U)
#define BKP_DR_5  (0x0014U)
#define BKP_DR_6  (0x0018U)
#define BKP_DR_7  (0x001CU)
#define BKP_DR_8  (0x0020U)
#define BKP_DR_9  (0x0024U)
#define BKP_DR_10 (0x0028U)
#define BKP_DR_11 (0x0040U)
#define BKP_DR_12 (0x0044U)
#define BKP_DR_13 (0x0048U)
#define BKP_DR_14 (0x004CU)
#define BKP_DR_15 (0x0050U)
#define BKP_DR_16 (0x0054U)
#define BKP_DR_17 (0x0058U)
#define BKP_DR_18 (0x005CU)
#define BKP_DR_19 (0x0060U)
#define BKP_DR_20 (0x0064U)
#define BKP_DR_21 (0x0068U)
#define BKP_DR_22 (0x006CU)
#define BKP_DR_23 (0x0070U)
#define BKP_DR_24 (0x0074U)
#define BKP_DR_25 (0x0078U)
#define BKP_DR_26 (0x007CU)
#define BKP_DR_27 (0x0080U)
#define BKP_DR_28 (0x0084U)
#define BKP_DR_29 (0x0088U)
#define BKP_DR_30 (0x008CU)
#define BKP_DR_31 (0x0090U)
#define BKP_DR_32 (0x0094U)
#define BKP_DR_33 (0x0098U)
#define BKP_DR_34 (0x009CU)
#define BKP_DR_35 (0x00A0U)
#define BKP_DR_36 (0x00A4U)
#define BKP_DR_37 (0x00A8U)
#define BKP_DR_38 (0x00ACU)
#define BKP_DR_39 (0x00B0U)
#define BKP_DR_40 (0x00B4U)
#define BKP_DR_41 (0x00B8U)
#define BKP_DR_42 (0x00BCU)
typedef uint16_t bkp_dr_t;

/**
 * @brief Tamper pin active detection level.
 */
typedef enum {
    BKP_TAMPER_LEVEL_HIGH = 0U,
    BKP_TAMPER_LEVEL_LOW  = 1U
} bkp_tamper_level_t;

/**
 * @brief RTC signal routed to the TAMPER/RTC output pin.
 */
typedef enum {
    BKP_RTC_OUT_NONE        = 0x0000U,
    BKP_RTC_OUT_CALIB_CLOCK = 0x0080U,
    BKP_RTC_OUT_ALARM       = 0x0100U,
    BKP_RTC_OUT_SECOND      = 0x0300U
} bkp_rtc_out_t;

#define BKP_DR_VALID(x)                                                                 \
    (((((x) >= BKP_DR_1) && ((x) <= BKP_DR_10)) ||                                      \
      (((x) >= BKP_DR_11) && ((x) <= BKP_DR_42))) &&                                    \
     (((x) & 0x03U) == 0U))

#define BKP_TAMPER_LEVEL_VALID(x)                                                       \
    (((x) == BKP_TAMPER_LEVEL_HIGH) || ((x) == BKP_TAMPER_LEVEL_LOW))

#define BKP_RTC_OUT_VALID(x)                                                            \
    (((x) == BKP_RTC_OUT_NONE) || ((x) == BKP_RTC_OUT_CALIB_CLOCK) ||                   \
     ((x) == BKP_RTC_OUT_ALARM) || ((x) == BKP_RTC_OUT_SECOND))

#define BKP_RTC_CALIB_VALID(x) ((x) <= 0x7FU)

/** @brief  Reset the backup domain registers via RCC backup reset. */
void bkp_deinit(void);

/**
 * @brief  Configure the active logic level of the TAMPER pin.
 * @param  level  BKP_TAMPER_LEVEL_HIGH or BKP_TAMPER_LEVEL_LOW.
 */
void bkp_tamper_level_set(bkp_tamper_level_t level);

/** @brief  Enable the TAMPER pin detection (BKP->cr.TPE = 1). */
void bkp_tamper_enable(void);

/** @brief  Disable the TAMPER pin detection (BKP->cr.TPE = 0). */
void bkp_tamper_disable(void);

/** @brief  Enable the TAMPER event interrupt (BKP->csr.TPIE = 1). */
void bkp_it_enable(void);

/** @brief  Disable the TAMPER event interrupt (BKP->csr.TPIE = 0). */
void bkp_it_disable(void);

/**
 * @brief  Select the RTC signal routed to the TAMPER/RTC output pin.
 * @param  src  Output selection (bkp_rtc_out_t).
 */
void bkp_rtc_output_set(bkp_rtc_out_t src);

/**
 * @brief  Set the 7-bit RTC clock calibration value in BKP->rtccr.
 * @param  value  Calibration value (0..127).
 */
void bkp_rtc_calibration_set(uint8_t value);

/**
 * @brief  Write a 16-bit value to the specified backup data register.
 * @param  reg_offset  Register offset (BKP_DR_1..BKP_DR_42).
 * @param  data        16-bit data value.
 */
void bkp_data_write(bkp_dr_t reg_offset, uint16_t data);

/**
 * @brief  Read a 16-bit value from the specified backup data register.
 * @param  reg_offset  Register offset (BKP_DR_1..BKP_DR_42).
 * @return 16-bit stored data value.
 */
uint16_t bkp_data_read(bkp_dr_t reg_offset);

/**
 * @brief  Check whether the TAMPER event flag (TEF) is set.
 * @return true if set, false otherwise.
 */
bool bkp_flag_get(void);

/** @brief  Clear the TAMPER event flag (CTE). */
void bkp_flag_clear(void);

/**
 * @brief  Check whether the TAMPER interrupt flag (TIF) is set.
 * @return true if set, false otherwise.
 */
bool bkp_it_flag_get(void);

/** @brief  Clear the TAMPER interrupt flag (CTI). */
void bkp_it_flag_clear(void);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_BKP_H */
