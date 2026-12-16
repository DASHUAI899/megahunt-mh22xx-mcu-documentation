/**
 * @file    mh22xx_dbgmcu.h
 * @brief   DBGMCU peripheral driver interface for MH22xx series MCUs.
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

#ifndef MH22XX_DBGMCU_H
#define MH22XX_DBGMCU_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* DBGMCU control bitmasks (combinable with bitwise OR) */
#define DBGMCU_SLEEP         MH_BIT(0U)
#define DBGMCU_STOP          MH_BIT(1U)
#define DBGMCU_STANDBY       MH_BIT(2U)
#define DBGMCU_IWDG_STOP     MH_BIT(8U)
#define DBGMCU_WWDG_STOP     MH_BIT(9U)
#define DBGMCU_TIM1_STOP     MH_BIT(10U)
#define DBGMCU_TIM2_STOP     MH_BIT(11U)
#define DBGMCU_TIM3_STOP     MH_BIT(12U)
#define DBGMCU_TIM4_STOP     MH_BIT(13U)
#define DBGMCU_CAN1_STOP     MH_BIT(14U)
#define DBGMCU_I2C1_SMBUS_TO MH_BIT(15U)
#define DBGMCU_I2C2_SMBUS_TO MH_BIT(16U)
#define DBGMCU_TIM8_STOP     MH_BIT(17U)
#define DBGMCU_TIM5_STOP     MH_BIT(18U)
#define DBGMCU_TIM6_STOP     MH_BIT(19U)
#define DBGMCU_TIM7_STOP     MH_BIT(20U)
#define DBGMCU_TIM10_STOP    MH_BIT(29U)
#define DBGMCU_TIM11_STOP    MH_BIT(30U)
typedef uint32_t dbgmcu_ctrl_mask_t;

#define DBGMCU_CTRL_VALID(x)                                                            \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(DBGMCU_SLEEP | DBGMCU_STOP | DBGMCU_STANDBY | DBGMCU_IWDG_STOP |         \
               DBGMCU_WWDG_STOP | DBGMCU_TIM1_STOP | DBGMCU_TIM2_STOP |                 \
               DBGMCU_TIM3_STOP | DBGMCU_TIM4_STOP | DBGMCU_CAN1_STOP |                 \
               DBGMCU_I2C1_SMBUS_TO | DBGMCU_I2C2_SMBUS_TO | DBGMCU_TIM8_STOP |         \
               DBGMCU_TIM5_STOP | DBGMCU_TIM6_STOP | DBGMCU_TIM7_STOP | \
               DBGMCU_TIM10_STOP | DBGMCU_TIM11_STOP)) == 0UL))

/**
 * @brief  Read the silicon revision identifier from DBGMCU->idcode[31:16].
 * @return 16-bit revision identifier.
 */
uint32_t dbgmcu_rev_id_get(void);

/**
 * @brief  Read the device identifier from DBGMCU->idcode[11:0].
 * @return 12-bit device identifier.
 */
uint32_t dbgmcu_dev_id_get(void);

/**
 * @brief  Enable one or more low-power debug or peripheral freeze options.
 * @param  mask  Bitwise OR of DBGMCU_* masks.
 */
void dbgmcu_enable(dbgmcu_ctrl_mask_t mask);

/**
 * @brief  Disable one or more low-power debug or peripheral freeze options.
 * @param  mask  Bitwise OR of DBGMCU_* masks.
 */
void dbgmcu_disable(dbgmcu_ctrl_mask_t mask);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_DBGMCU_H */
