/**
 * @file    mh22xx_flash.h
 * @brief   Embedded Flash memory driver interface for MH22xx series MCUs.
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

#ifndef MH22XX_FLASH_H
#define MH22XX_FLASH_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* Flash status flags (Bank 1 / Bank 2, combinable with bitwise OR per bank) */
#define FLASH_FLAG_BSY            MH_BIT(0U)
#define FLASH_FLAG_PGERR          MH_BIT(2U)
#define FLASH_FLAG_WRPRTERR       MH_BIT(4U)
#define FLASH_FLAG_EOP            MH_BIT(5U)
#define FLASH_FLAG_OPTERR         MH_BIT(8U)
#define FLASH_FLAG_BANK2_BSY      (0x80000000UL | MH_BIT(0U))
#define FLASH_FLAG_BANK2_PGERR    (0x80000000UL | MH_BIT(2U))
#define FLASH_FLAG_BANK2_WRPRTERR (0x80000000UL | MH_BIT(4U))
#define FLASH_FLAG_BANK2_EOP      (0x80000000UL | MH_BIT(5U))
typedef uint32_t flash_flag_mask_t;

/* Flash interrupt masks (combinable with bitwise OR per bank) */
#define FLASH_IT_ERROR            MH_BIT(10U)
#define FLASH_IT_EOP              MH_BIT(12U)
#define FLASH_IT_BANK2_ERROR      (0x80000000UL | MH_BIT(10U))
#define FLASH_IT_BANK2_EOP        (0x80000000UL | MH_BIT(12U))
typedef uint32_t flash_it_mask_t;

/* Option byte user flags */
#define FLASH_OB_IWDG_HW          (0x0000U)
#define FLASH_OB_IWDG_SW          (0x0001U)
#define FLASH_OB_STOP_RST         (0x0000U)
#define FLASH_OB_STOP_NORST       (0x0002U)
#define FLASH_OB_STDBY_RST        (0x0000U)
#define FLASH_OB_STDBY_NORST      (0x0004U)

/**
 * @brief Flash read access wait-state latency setting.
 */
typedef enum {
    FLASH_LATENCY_0  = 0x00000000UL,
    FLASH_LATENCY_2  = 0x10000000UL,
    FLASH_LATENCY_4  = 0x20000000UL,
    FLASH_LATENCY_6  = 0x30000000UL,
    FLASH_LATENCY_8  = 0x40000000UL,
    FLASH_LATENCY_16 = 0x50000000UL
} flash_latency_t;

/**
 * @brief Flash dual-bank boot bank selection.
 */
typedef enum {
    FLASH_BOOT_BANK1 = 0x0000U,
    FLASH_BOOT_BANK2 = 0x0001U
} flash_boot_bank_t;

#define FLASH_FLAG_BANK1_ALL_MASK                                                       \
    (FLASH_FLAG_BSY | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR | FLASH_FLAG_EOP |         \
     FLASH_FLAG_OPTERR)

#define FLASH_FLAG_BANK2_ALL_MASK                                                       \
    (FLASH_FLAG_BANK2_BSY | FLASH_FLAG_BANK2_PGERR | FLASH_FLAG_BANK2_WRPRTERR |        \
     FLASH_FLAG_BANK2_EOP)

#define FLASH_FLAG_VALID(x)                                                             \
    ((((x) & 0x80000000UL) != 0UL)                                                      \
         ? ((((x) & 0x7FFFFFFFUL) != 0UL) && (((x) & ~FLASH_FLAG_BANK2_ALL_MASK) == 0UL)) \
         : (((x) != 0UL) && (((x) & ~FLASH_FLAG_BANK1_ALL_MASK) == 0UL)))

#define FLASH_IT_VALID(x)                                                               \
    ((((x) & 0x80000000UL) != 0UL)                                                      \
         ? ((((x) & 0x7FFFFFFFUL) != 0UL) &&                                            \
            (((x) & ~(FLASH_IT_BANK2_ERROR | FLASH_IT_BANK2_EOP)) == 0UL))              \
         : (((x) != 0UL) && (((x) & ~(FLASH_IT_ERROR | FLASH_IT_EOP)) == 0UL)))

#define FLASH_OB_IWDG_VALID(x)                                                          \
    (((x) == FLASH_OB_IWDG_HW) || ((x) == FLASH_OB_IWDG_SW))

#define FLASH_OB_STOP_VALID(x)                                                          \
    (((x) == FLASH_OB_STOP_RST) || ((x) == FLASH_OB_STOP_NORST))

#define FLASH_OB_STDBY_VALID(x)                                                         \
    (((x) == FLASH_OB_STDBY_RST) || ((x) == FLASH_OB_STDBY_NORST))

#define FLASH_LATENCY_VALID(x)                                                          \
    (((x) == FLASH_LATENCY_0) || ((x) == FLASH_LATENCY_2) || ((x) == FLASH_LATENCY_4) || \
     ((x) == FLASH_LATENCY_6) || ((x) == FLASH_LATENCY_8) || ((x) == FLASH_LATENCY_16))

#define FLASH_BOOT_BANK_VALID(x)                                                        \
    (((x) == FLASH_BOOT_BANK1) || ((x) == FLASH_BOOT_BANK2))

/**
 * @brief  Configure the Flash read wait-state latency in FLASH->acr.
 * @param  latency  Wait-state selection (flash_latency_t).
 */
void flash_latency_set(flash_latency_t latency);

/** @brief  Enable Flash half-cycle access (ACR.HLFCYA). */
void flash_half_cycle_enable(void);

/** @brief  Disable Flash half-cycle access (ACR.HLFCYA). */
void flash_half_cycle_disable(void);

/** @brief  Enable the Flash prefetch buffer (ACR.PRFTBE). */
void flash_prefetch_enable(void);

/** @brief  Disable the Flash prefetch buffer (ACR.PRFTBE). */
void flash_prefetch_disable(void);

/**
 * @brief  Check whether the Flash prefetch buffer is currently active.
 * @return true if enabled, false otherwise.
 */
bool flash_prefetch_status_get(void);

/** @brief  Unlock Flash Bank 1 control register for erase/program operations. */
void flash_unlock(void);

/** @brief  Lock Flash Bank 1 control register. */
void flash_lock(void);

/** @brief  Unlock Flash Bank 1 control register (alias of flash_unlock). */
void flash_bank1_unlock(void);

/** @brief  Lock Flash Bank 1 control register (alias of flash_lock). */
void flash_bank1_lock(void);

/** @brief  Unlock Flash Bank 2 control register for erase/program operations. */
void flash_bank2_unlock(void);

/** @brief  Lock Flash Bank 2 control register. */
void flash_bank2_lock(void);

/**
 * @brief  Erase a single Flash page at the specified address.
 * @param  page_addr  Start address of the Flash page to erase.
 * @return MH_OK on success, MH_ERR_HW on error, or MH_ERR_TIMEOUT on timeout.
 */
mh_status_t flash_page_erase(uint32_t page_addr);

/**
 * @brief  Mass-erase Flash Bank 1.
 * @return MH_OK on success, MH_ERR_HW on error, or MH_ERR_TIMEOUT on timeout.
 */
mh_status_t flash_mass_erase(void);

/**
 * @brief  Mass-erase Flash Bank 1.
 * @return MH_OK on success, MH_ERR_HW on error, or MH_ERR_TIMEOUT on timeout.
 */
mh_status_t flash_bank1_mass_erase(void);

/**
 * @brief  Mass-erase Flash Bank 2.
 * @return MH_OK on success, MH_ERR_HW on error, or MH_ERR_TIMEOUT on timeout.
 */
mh_status_t flash_bank2_mass_erase(void);

/**
 * @brief  Erase the Flash option bytes while preserving the current readout protection state.
 * @return MH_OK on success, MH_ERR_HW on error, or MH_ERR_TIMEOUT on timeout.
 */
mh_status_t flash_option_bytes_erase(void);

/**
 * @brief  Program a 32-bit word at the specified half-word-aligned Flash address.
 * @param  addr  Destination Flash address.
 * @param  data  32-bit word to program.
 * @return MH_OK on success, MH_ERR_HW on error, or MH_ERR_TIMEOUT on timeout.
 */
mh_status_t flash_word_program(uint32_t addr, uint32_t data);

/**
 * @brief  Program a 16-bit half-word at the specified Flash address.
 * @param  addr  Destination Flash address.
 * @param  data  16-bit half-word to program.
 * @return MH_OK on success, MH_ERR_HW on error, or MH_ERR_TIMEOUT on timeout.
 */
mh_status_t flash_halfword_program(uint32_t addr, uint16_t data);

/**
 * @brief  Program a user data byte in the Option Bytes area.
 * @param  addr  Option byte data address (0x1FFFF804 or 0x1FFFF806).
 * @param  data  8-bit data value.
 * @return MH_OK on success, MH_ERR_HW on error, or MH_ERR_TIMEOUT on timeout.
 */
mh_status_t flash_option_byte_data_program(uint32_t addr, uint8_t data);

/**
 * @brief  Enable write protection on the Flash page groups specified by pages_mask.
 * @param  pages_mask  32-bit page-group mask (1 = write-protect).
 * @return MH_OK on success, MH_ERR_HW on error, or MH_ERR_TIMEOUT on timeout.
 */
mh_status_t flash_write_protect_enable(uint32_t pages_mask);

/**
 * @brief  Enable or disable Flash readout protection (RDP).
 * @param  enable  true to enable RDP, false to disable RDP (triggers mass erase).
 * @return MH_OK on success, MH_ERR_HW on error, or MH_ERR_TIMEOUT on timeout.
 */
mh_status_t flash_readout_protect_set(bool enable);

/**
 * @brief  Program the IWDG, Stop, and Standby user option byte bits.
 * @param  ob_iwdg   FLASH_OB_IWDG_HW or FLASH_OB_IWDG_SW.
 * @param  ob_stop   FLASH_OB_STOP_RST or FLASH_OB_STOP_NORST.
 * @param  ob_stdby  FLASH_OB_STDBY_RST or FLASH_OB_STDBY_NORST.
 * @return MH_OK on success, MH_ERR_HW on error, or MH_ERR_TIMEOUT on timeout.
 */
mh_status_t flash_user_option_config(uint16_t ob_iwdg, uint16_t ob_stop, uint16_t ob_stdby);

/**
 * @brief  Select the dual-bank boot bank (Bank 1 or Bank 2) in Option Bytes.
 * @param  bank  FLASH_BOOT_BANK1 or FLASH_BOOT_BANK2.
 * @return MH_OK on success, MH_ERR_HW on error, or MH_ERR_TIMEOUT on timeout.
 */
mh_status_t flash_boot_bank_set(flash_boot_bank_t bank);

/**
 * @brief  Read the user option byte fields from FLASH->obr.
 * @return Option byte user bits (OBR >> 2).
 */
uint32_t flash_user_option_get(void);

/**
 * @brief  Read the Flash write protection register (FLASH->wrpr).
 * @return 32-bit WRPR register value.
 */
uint32_t flash_write_protect_get(void);

/**
 * @brief  Check whether Flash readout protection (RDP) is currently active.
 * @return true if readout protection is enabled, false otherwise.
 */
bool flash_readout_protect_get(void);

/**
 * @brief  Enable one or more Flash interrupt sources.
 * @param  it_mask  Bitwise OR of FLASH_IT_* masks (per bank).
 */
void flash_it_enable(flash_it_mask_t it_mask);

/**
 * @brief  Disable one or more Flash interrupt sources.
 * @param  it_mask  Bitwise OR of FLASH_IT_* masks (per bank).
 */
void flash_it_disable(flash_it_mask_t it_mask);

/**
 * @brief  Check whether the specified Flash status flag is set.
 * @param  flag  FLASH_FLAG_* mask.
 * @return true if set, false otherwise.
 */
bool flash_flag_get(flash_flag_mask_t flag);

/**
 * @brief  Clear one or more Flash status flags.
 * @param  flags  Bitwise OR of clearable FLASH_FLAG_* masks (per bank).
 */
void flash_flag_clear(flash_flag_mask_t flags);

/**
 * @brief  Return the current status of Flash Bank 1.
 * @return MH_OK, MH_ERR_BUSY, or MH_ERR_HW.
 */
mh_status_t flash_status_get(void);

/**
 * @brief  Wait for the ongoing Flash Bank 1 operation to complete or time out.
 * @param  timeout  Maximum poll iterations.
 * @return MH_OK on completion, MH_ERR_HW on error, or MH_ERR_TIMEOUT on timeout.
 */
mh_status_t flash_wait_operation(uint32_t timeout);

/**
 * @brief  Return the current status of Flash Bank 1.
 * @return MH_OK, MH_ERR_BUSY, or MH_ERR_HW.
 */
mh_status_t flash_bank1_status_get(void);

/**
 * @brief  Wait for the ongoing Flash Bank 1 operation to complete or time out.
 * @param  timeout  Maximum poll iterations.
 * @return MH_OK on completion, MH_ERR_HW on error, or MH_ERR_TIMEOUT on timeout.
 */
mh_status_t flash_bank1_wait_operation(uint32_t timeout);

/**
 * @brief  Return the current status of Flash Bank 2.
 * @return MH_OK, MH_ERR_BUSY, or MH_ERR_HW.
 */
mh_status_t flash_bank2_status_get(void);

/**
 * @brief  Wait for the ongoing Flash Bank 2 operation to complete or time out.
 * @param  timeout  Maximum poll iterations.
 * @return MH_OK on completion, MH_ERR_HW on error, or MH_ERR_TIMEOUT on timeout.
 */
mh_status_t flash_bank2_wait_operation(uint32_t timeout);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_FLASH_H */
