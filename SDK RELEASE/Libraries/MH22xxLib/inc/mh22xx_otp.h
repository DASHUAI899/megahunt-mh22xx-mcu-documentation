/**
 * @file    mh22xx_otp.h
 * @brief   OTP memory peripheral driver interface for MH22xx series MCUs.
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

#ifndef MH22XX_OTP_H
#define MH22XX_OTP_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

#define OTP_PAGE_NUM      (32U)
#define OTP_POWERON_TIME  (200UL)
#define OTP_ADDR_VALID(x) ((x) < OTP_PAGE_NUM)

/**
 * @brief  Power on the OTP internal LDO and wait for the specified stabilization count.
 * @param  ldo_time  LDO power-on stabilization count (e.g., OTP_POWERON_TIME).
 */
void otp_power_on(uint32_t ldo_time);

/** @brief  Power off the OTP internal LDO. */
void otp_power_off(void);

/**
 * @brief  Configure the OTP programming pulse timing register.
 * @param  t10ns  Timing count in 10 ns units.
 */
void otp_timing_set(uint16_t t10ns);

/**
 * @brief  Program a single byte into OTP memory at the specified byte address.
 * @param  addr  OTP byte offset (0..255).
 * @param  data  Byte value to program.
 */
void otp_byte_write(uint8_t addr, uint8_t data);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_OTP_H */
