/**
 * @file    mh22xx_pwr.h
 * @brief   PWR peripheral driver interface for MH22xx series MCUs.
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

#ifndef MH22XX_PWR_H
#define MH22XX_PWR_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* PWR status flags (in PWR->csr) */
#define PWR_FLAG_WU       MH_BIT(0U)
#define PWR_FLAG_SB       MH_BIT(1U)
#define PWR_FLAG_PVDO     MH_BIT(2U)
typedef uint32_t pwr_flag_mask_t;

/* Wake-up pins (1..2 in CSR, 3..10 in CSR2) */
#define PWR_WAKEUP_PIN_1  (0x00000100UL)
#define PWR_WAKEUP_PIN_2  (0x00000400UL)
#define PWR_WAKEUP_PIN_3  (0x00000001UL)
#define PWR_WAKEUP_PIN_4  (0x00000002UL)
#define PWR_WAKEUP_PIN_5  (0x00000004UL)
#define PWR_WAKEUP_PIN_6  (0x00000008UL)
#define PWR_WAKEUP_PIN_7  (0x00000010UL)
#define PWR_WAKEUP_PIN_8  (0x00000020UL)
#define PWR_WAKEUP_PIN_9  (0x00000040UL)
#define PWR_WAKEUP_PIN_10 (0x00000080UL)
typedef uint32_t pwr_wakeup_pin_mask_t;

/**
 * @brief Programmable Voltage Detector (PVD) threshold level.
 */
typedef enum {
    PWR_PVD_LEVEL_2V2 = 0U,
    PWR_PVD_LEVEL_2V3 = 1U,
    PWR_PVD_LEVEL_2V4 = 2U,
    PWR_PVD_LEVEL_2V5 = 3U,
    PWR_PVD_LEVEL_2V6 = 4U,
    PWR_PVD_LEVEL_2V7 = 5U,
    PWR_PVD_LEVEL_2V8 = 6U,
    PWR_PVD_LEVEL_2V9 = 7U
} pwr_pvd_level_t;

/**
 * @brief Voltage regulator mode during Stop mode.
 */
typedef enum {
    PWR_REGULATOR_ON       = 0U,
    PWR_REGULATOR_LOWPOWER = 1U
} pwr_regulator_t;

/**
 * @brief Cortex-M3 instruction used to enter Stop mode.
 */
typedef enum {
    PWR_STOP_ENTRY_WFI = 0U,
    PWR_STOP_ENTRY_WFE = 1U
} pwr_stop_entry_t;

#define PWR_FLAG_VALID(x)                                                               \
    (((x) != 0UL) && (((x) & ~(PWR_FLAG_WU | PWR_FLAG_SB | PWR_FLAG_PVDO)) == 0UL))

#define PWR_WAKEUP_PIN_VALID(x)                                                         \
    (((x) == PWR_WAKEUP_PIN_1) || ((x) == PWR_WAKEUP_PIN_2) ||                          \
     ((x) == PWR_WAKEUP_PIN_3) || ((x) == PWR_WAKEUP_PIN_4) ||                          \
     ((x) == PWR_WAKEUP_PIN_5) || ((x) == PWR_WAKEUP_PIN_6) ||                          \
     ((x) == PWR_WAKEUP_PIN_7) || ((x) == PWR_WAKEUP_PIN_8) ||                          \
     ((x) == PWR_WAKEUP_PIN_9) || ((x) == PWR_WAKEUP_PIN_10))

#define PWR_PVD_LEVEL_VALID(x)  ((uint32_t)(x) <= (uint32_t)PWR_PVD_LEVEL_2V9)

#define PWR_REGULATOR_VALID(x)                                                          \
    (((x) == PWR_REGULATOR_ON) || ((x) == PWR_REGULATOR_LOWPOWER))

#define PWR_STOP_ENTRY_VALID(x)                                                         \
    (((x) == PWR_STOP_ENTRY_WFI) || ((x) == PWR_STOP_ENTRY_WFE))

/** @brief  Reset the PWR peripheral registers to their default values. */
void pwr_deinit(void);

/** @brief  Enable write access to RTC and Backup domain registers (CR.DBP = 1). */
void pwr_backup_access_enable(void);

/** @brief  Disable write access to RTC and Backup domain registers (CR.DBP = 0). */
void pwr_backup_access_disable(void);

/**
 * @brief  Select the PVD voltage detection threshold.
 * @param  level  PVD threshold (PWR_PVD_LEVEL_2V2..PWR_PVD_LEVEL_2V9).
 */
void pwr_pvd_level_set(pwr_pvd_level_t level);

/** @brief  Enable the Programmable Voltage Detector (PVD). */
void pwr_pvd_enable(void);

/** @brief  Disable the Programmable Voltage Detector (PVD). */
void pwr_pvd_disable(void);

/**
 * @brief  Enable the specified Standby wake-up pin.
 * @param  pin  Wake-up pin constant (PWR_WAKEUP_PIN_1..PWR_WAKEUP_PIN_10).
 */
void pwr_wakeup_pin_enable(pwr_wakeup_pin_mask_t pin);

/**
 * @brief  Disable the specified Standby wake-up pin.
 * @param  pin  Wake-up pin constant (PWR_WAKEUP_PIN_1..PWR_WAKEUP_PIN_10).
 */
void pwr_wakeup_pin_disable(pwr_wakeup_pin_mask_t pin);

/**
 * @brief  Enter Stop low-power mode with the selected regulator state and WFI/WFE entry.
 * @param  regulator  PWR_REGULATOR_ON or PWR_REGULATOR_LOWPOWER.
 * @param  entry      PWR_STOP_ENTRY_WFI or PWR_STOP_ENTRY_WFE.
 */
void pwr_stop_mode_enter(pwr_regulator_t regulator, pwr_stop_entry_t entry);

/** @brief  Enter Standby low-power mode (clears wakeup flag and executes WFI). */
void pwr_standby_mode_enter(void);

/**
 * @brief  Check whether the specified PWR status flag is set.
 * @param  flag  PWR_FLAG_WU, PWR_FLAG_SB, or PWR_FLAG_PVDO.
 * @return true if set, false otherwise.
 */
bool pwr_flag_get(pwr_flag_mask_t flag);

/**
 * @brief  Clear the PWR wake-up and/or standby flags.
 * @param  flags  Bitwise OR of PWR_FLAG_WU / PWR_FLAG_SB.
 */
void pwr_flag_clear(pwr_flag_mask_t flags);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_PWR_H */
