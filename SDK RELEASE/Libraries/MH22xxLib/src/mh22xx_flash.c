/**
 * @file    mh22xx_flash.c
 * @brief   Embedded Flash memory driver implementation for MH22xx series MCUs.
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

#include "mh22xx_flash.h"

#define FLASH_KEY1                  (0x45670123UL)
#define FLASH_KEY2                  (0xCDEF89ABUL)
#define FLASH_RDP_KEY               (0x00A5U)
#define FLASH_RDP_ENABLE_VAL        (0x0000U)
#define FLASH_BANK1_END_ADDR        (0x0807FFFFUL)
#define FLASH_ACR_LAT_EN            (0x80000000UL)
#define FLASH_ACR_LAT_CLR_MASK      (0x70000000UL)
#define FLASH_ERASE_TIMEOUT         (0x000B0000UL)
#define FLASH_PROGRAM_TIMEOUT       (0x00002000UL)

#define FLASH_BANK2_TAG_MASK        (0x80000000UL)
#define FLASH_BANK2_VAL_MASK        (0x7FFFFFFFUL)
#define FLASH_OB_USER_RESERVED_MASK (0x00F8U)
#define FLASH_OB_USER_BFB2_MASK     (0x0008U)
#define FLASH_OBR_OPTERR_MASK       MH_BIT(0U)
#define FLASH_OBR_RDPRT_MASK        MH_BIT(1U)
#define FLASH_OBR_USER_POS          (2U)
#define FLASH_WRP_UNPROTECTED_BYTE  (0xFFU)

mh_status_t flash_bank1_status_get(void)
{
    uint32_t sr = FLASH->sr;
    if ((sr & FLASH_SR_BSY_MASK) != 0UL) {
        return MH_ERR_BUSY;
    }
    if ((sr & (FLASH_SR_PGERR_MASK | FLASH_SR_WRPRTERR_MASK)) != 0UL) {
        return MH_ERR_HW;
    }
    return MH_OK;
}

mh_status_t flash_bank2_status_get(void)
{
    uint32_t sr = FLASH->sr2;
    if ((sr & FLASH_SR_BSY_MASK) != 0UL) {
        return MH_ERR_BUSY;
    }
    if ((sr & (FLASH_SR_PGERR_MASK | FLASH_SR_WRPRTERR_MASK)) != 0UL) {
        return MH_ERR_HW;
    }
    return MH_OK;
}

static mh_status_t flash_wait_bank1(uint32_t timeout)
{
    mh_status_t status = flash_bank1_status_get();
    while ((status == MH_ERR_BUSY) && (timeout > 0UL)) {
        status = flash_bank1_status_get();
        timeout--;
    }
    if (timeout == 0UL) {
        return MH_ERR_TIMEOUT;
    }
    return status;
}

static mh_status_t flash_wait_bank2(uint32_t timeout)
{
    mh_status_t status = flash_bank2_status_get();
    while ((status == MH_ERR_BUSY) && (timeout > 0UL)) {
        status = flash_bank2_status_get();
        timeout--;
    }
    if (timeout == 0UL) {
        return MH_ERR_TIMEOUT;
    }
    return status;
}

void flash_latency_set(flash_latency_t latency)
{
    MH_ASSERT(FLASH_LATENCY_VALID(latency));
    FLASH->acr = FLASH_ACR_LAT_EN;
    MH_REG_MOD(FLASH->acr, FLASH_ACR_LAT_CLR_MASK, (uint32_t)latency);
}

void flash_half_cycle_enable(void)
{
    FLASH->acr |= FLASH_ACR_HLFCYA_MASK;
}

void flash_half_cycle_disable(void)
{
    FLASH->acr &= ~FLASH_ACR_HLFCYA_MASK;
}

void flash_prefetch_enable(void)
{
    FLASH->acr |= FLASH_ACR_PRFTBE_MASK;
}

void flash_prefetch_disable(void)
{
    FLASH->acr &= ~FLASH_ACR_PRFTBE_MASK;
}

bool flash_prefetch_status_get(void)
{
    return (FLASH->acr & FLASH_ACR_PRFTBS_MASK) != 0UL;
}

void flash_unlock(void)
{
    FLASH->keyr = FLASH_KEY1;
    FLASH->keyr = FLASH_KEY2;
}

void flash_lock(void)
{
    FLASH->cr |= FLASH_CR_LOCK_MASK;
}

void flash_bank1_unlock(void)
{
    flash_unlock();
}

void flash_bank1_lock(void)
{
    flash_lock();
}

void flash_bank2_unlock(void)
{
    FLASH->keyr2 = FLASH_KEY1;
    FLASH->keyr2 = FLASH_KEY2;
}

void flash_bank2_lock(void)
{
    FLASH->cr2 |= FLASH_CR_LOCK_MASK;
}

mh_status_t flash_page_erase(uint32_t page_addr)
{
    mh_status_t status;

    if (page_addr <= FLASH_BANK1_END_ADDR) {
        status = flash_wait_bank1(FLASH_ERASE_TIMEOUT);
        if (status == MH_OK) {
            FLASH->cr |= FLASH_CR_PER_MASK;
            FLASH->ar  = page_addr;
            FLASH->cr |= FLASH_CR_STRT_MASK;
            status     = flash_wait_bank1(FLASH_ERASE_TIMEOUT);
            FLASH->cr &= ~FLASH_CR_PER_MASK;
        }
    } else {
        status = flash_wait_bank2(FLASH_ERASE_TIMEOUT);
        if (status == MH_OK) {
            FLASH->cr2 |= FLASH_CR_PER_MASK;
            FLASH->ar2  = page_addr;
            FLASH->cr2 |= FLASH_CR_STRT_MASK;
            status      = flash_wait_bank2(FLASH_ERASE_TIMEOUT);
            FLASH->cr2 &= ~FLASH_CR_PER_MASK;
        }
    }
    return status;
}

mh_status_t flash_bank1_mass_erase(void)
{
    mh_status_t status = flash_wait_bank1(FLASH_ERASE_TIMEOUT);
    if (status == MH_OK) {
        FLASH->cr |= FLASH_CR_MER_MASK;
        FLASH->cr |= FLASH_CR_STRT_MASK;
        status     = flash_wait_bank1(FLASH_ERASE_TIMEOUT);
        FLASH->cr &= ~FLASH_CR_MER_MASK;
    }
    return status;
}

mh_status_t flash_bank2_mass_erase(void)
{
    mh_status_t status = flash_wait_bank2(FLASH_ERASE_TIMEOUT);
    if (status == MH_OK) {
        FLASH->cr2 |= FLASH_CR_MER_MASK;
        FLASH->cr2 |= FLASH_CR_STRT_MASK;
        status      = flash_wait_bank2(FLASH_ERASE_TIMEOUT);
        FLASH->cr2 &= ~FLASH_CR_MER_MASK;
    }
    return status;
}

mh_status_t flash_mass_erase(void)
{
    return flash_bank1_mass_erase();
}

mh_status_t flash_option_bytes_erase(void)
{
    uint16_t    rdp_val = flash_readout_protect_get() ? FLASH_RDP_ENABLE_VAL : FLASH_RDP_KEY;
    mh_status_t status  = flash_wait_bank1(FLASH_ERASE_TIMEOUT);

    if (status == MH_OK) {
        FLASH->optkeyr = FLASH_KEY1;
        FLASH->optkeyr = FLASH_KEY2;
        FLASH->cr     |= FLASH_CR_OPTER_MASK;
        FLASH->cr     |= FLASH_CR_STRT_MASK;
        status         = flash_wait_bank1(FLASH_ERASE_TIMEOUT);
        FLASH->cr     &= ~FLASH_CR_OPTER_MASK;
        if (status == MH_OK) {
            FLASH->cr |= FLASH_CR_OPTPG_MASK;
            OB->rdp    = rdp_val;
            status     = flash_wait_bank1(FLASH_PROGRAM_TIMEOUT);
            FLASH->cr &= ~FLASH_CR_OPTPG_MASK;
        }
    }
    return status;
}

mh_status_t flash_halfword_program(uint32_t addr, uint16_t data)
{
    mh_status_t status;

    if (addr <= FLASH_BANK1_END_ADDR) {
        status = flash_wait_bank1(FLASH_PROGRAM_TIMEOUT);
        if (status == MH_OK) {
            FLASH->cr             |= FLASH_CR_PG_MASK;
            *(__IO uint16_t *)addr = data;
            status                 = flash_wait_bank1(FLASH_PROGRAM_TIMEOUT);
            FLASH->cr             &= ~FLASH_CR_PG_MASK;
        }
    } else {
        status = flash_wait_bank2(FLASH_PROGRAM_TIMEOUT);
        if (status == MH_OK) {
            FLASH->cr2            |= FLASH_CR_PG_MASK;
            *(__IO uint16_t *)addr = data;
            status                 = flash_wait_bank2(FLASH_PROGRAM_TIMEOUT);
            FLASH->cr2            &= ~FLASH_CR_PG_MASK;
        }
    }
    return status;
}

mh_status_t flash_word_program(uint32_t addr, uint32_t data)
{
    mh_status_t status = flash_halfword_program(addr, (uint16_t)(data & 0xFFFFUL));
    if (status == MH_OK) {
        status = flash_halfword_program(addr + 2UL, (uint16_t)(data >> 16U));
    }
    return status;
}

mh_status_t flash_option_byte_data_program(uint32_t addr, uint8_t data)
{
    mh_status_t status = flash_wait_bank1(FLASH_PROGRAM_TIMEOUT);
    if (status == MH_OK) {
        FLASH->optkeyr         = FLASH_KEY1;
        FLASH->optkeyr         = FLASH_KEY2;
        FLASH->cr             |= FLASH_CR_OPTPG_MASK;
        *(__IO uint16_t *)addr = (uint16_t)data;
        status                 = flash_wait_bank1(FLASH_PROGRAM_TIMEOUT);
        FLASH->cr             &= ~FLASH_CR_OPTPG_MASK;
    }
    return status;
}

mh_status_t flash_write_protect_enable(uint32_t pages_mask)
{
    uint32_t    inv    = ~pages_mask;
    uint16_t    wrp[4];
    mh_status_t status = flash_wait_bank1(FLASH_PROGRAM_TIMEOUT);

    wrp[0] = (uint16_t)(inv & 0xFFUL);
    wrp[1] = (uint16_t)((inv >> 8U) & 0xFFUL);
    wrp[2] = (uint16_t)((inv >> 16U) & 0xFFUL);
    wrp[3] = (uint16_t)((inv >> 24U) & 0xFFUL);

    if (status == MH_OK) {
        FLASH->optkeyr = FLASH_KEY1;
        FLASH->optkeyr = FLASH_KEY2;
        FLASH->cr     |= FLASH_CR_OPTPG_MASK;
        if (wrp[0] != FLASH_WRP_UNPROTECTED_BYTE) {
            OB->wrp0 = wrp[0];
            status   = flash_wait_bank1(FLASH_PROGRAM_TIMEOUT);
        }
        if ((status == MH_OK) && (wrp[1] != FLASH_WRP_UNPROTECTED_BYTE)) {
            OB->wrp1 = wrp[1];
            status   = flash_wait_bank1(FLASH_PROGRAM_TIMEOUT);
        }
        if ((status == MH_OK) && (wrp[2] != FLASH_WRP_UNPROTECTED_BYTE)) {
            OB->wrp2 = wrp[2];
            status   = flash_wait_bank1(FLASH_PROGRAM_TIMEOUT);
        }
        if ((status == MH_OK) && (wrp[3] != FLASH_WRP_UNPROTECTED_BYTE)) {
            OB->wrp3 = wrp[3];
            status   = flash_wait_bank1(FLASH_PROGRAM_TIMEOUT);
        }
        FLASH->cr &= ~FLASH_CR_OPTPG_MASK;
    }
    return status;
}

mh_status_t flash_readout_protect_set(bool enable)
{
    mh_status_t status = flash_wait_bank1(FLASH_ERASE_TIMEOUT);
    if (status == MH_OK) {
        FLASH->optkeyr = FLASH_KEY1;
        FLASH->optkeyr = FLASH_KEY2;
        FLASH->cr     |= FLASH_CR_OPTER_MASK;
        FLASH->cr     |= FLASH_CR_STRT_MASK;
        status         = flash_wait_bank1(FLASH_ERASE_TIMEOUT);
        FLASH->cr     &= ~FLASH_CR_OPTER_MASK;
        if (status == MH_OK) {
            FLASH->cr |= FLASH_CR_OPTPG_MASK;
            OB->rdp    = enable ? FLASH_RDP_ENABLE_VAL : FLASH_RDP_KEY;
            status     = flash_wait_bank1(FLASH_ERASE_TIMEOUT);
            FLASH->cr &= ~FLASH_CR_OPTPG_MASK;
        }
    }
    return status;
}

mh_status_t flash_user_option_config(uint16_t ob_iwdg, uint16_t ob_stop, uint16_t ob_stdby)
{
    mh_status_t status;

    MH_ASSERT(FLASH_OB_IWDG_VALID(ob_iwdg));
    MH_ASSERT(FLASH_OB_STOP_VALID(ob_stop));
    MH_ASSERT(FLASH_OB_STDBY_VALID(ob_stdby));

    FLASH->optkeyr = FLASH_KEY1;
    FLASH->optkeyr = FLASH_KEY2;
    status         = flash_wait_bank1(FLASH_PROGRAM_TIMEOUT);
    if (status == MH_OK) {
        FLASH->cr |= FLASH_CR_OPTPG_MASK;
        OB->user   = (uint16_t)(ob_iwdg | ob_stop | ob_stdby | FLASH_OB_USER_RESERVED_MASK);
        status     = flash_wait_bank1(FLASH_PROGRAM_TIMEOUT);
        FLASH->cr &= ~FLASH_CR_OPTPG_MASK;
    }
    return status;
}

mh_status_t flash_boot_bank_set(flash_boot_bank_t bank)
{
    mh_status_t status;

    MH_ASSERT(FLASH_BOOT_BANK_VALID(bank));

    FLASH->optkeyr = FLASH_KEY1;
    FLASH->optkeyr = FLASH_KEY2;
    status         = flash_wait_bank1(FLASH_PROGRAM_TIMEOUT);
    if (status == MH_OK) {
        FLASH->cr |= FLASH_CR_OPTPG_MASK;
        OB->user   = (bank == FLASH_BOOT_BANK1) ? (uint16_t)(OB->user | FLASH_OB_USER_BFB2_MASK)
                                                : (uint16_t)(OB->user & (uint16_t)(~FLASH_OB_USER_BFB2_MASK));
        status     = flash_wait_bank1(FLASH_PROGRAM_TIMEOUT);
        FLASH->cr &= ~FLASH_CR_OPTPG_MASK;
    }
    return status;
}

uint32_t flash_user_option_get(void)
{
    return (FLASH->obr >> FLASH_OBR_USER_POS);
}

uint32_t flash_write_protect_get(void)
{
    return FLASH->wrpr;
}

bool flash_readout_protect_get(void)
{
    return (FLASH->obr & FLASH_OBR_RDPRT_MASK) != 0UL;
}

void flash_it_enable(flash_it_mask_t it_mask)
{
    MH_ASSERT(FLASH_IT_VALID(it_mask));
    if ((it_mask & FLASH_BANK2_TAG_MASK) != 0UL) {
        FLASH->cr2 |= (it_mask & FLASH_BANK2_VAL_MASK);
    } else {
        FLASH->cr |= it_mask;
    }
}

void flash_it_disable(flash_it_mask_t it_mask)
{
    MH_ASSERT(FLASH_IT_VALID(it_mask));
    if ((it_mask & FLASH_BANK2_TAG_MASK) != 0UL) {
        FLASH->cr2 &= ~(it_mask & FLASH_BANK2_VAL_MASK);
    } else {
        FLASH->cr &= ~it_mask;
    }
}

bool flash_flag_get(flash_flag_mask_t flag)
{
    MH_ASSERT(FLASH_FLAG_VALID(flag));
    if (flag == FLASH_FLAG_OPTERR) {
        return (FLASH->obr & FLASH_OBR_OPTERR_MASK) != 0UL;
    }
    if ((flag & FLASH_BANK2_TAG_MASK) != 0UL) {
        return (FLASH->sr2 & (flag & FLASH_BANK2_VAL_MASK)) != 0UL;
    }
    return (FLASH->sr & flag) != 0UL;
}

void flash_flag_clear(flash_flag_mask_t flags)
{
    MH_ASSERT(FLASH_FLAG_VALID(flags));
    if ((flags & FLASH_BANK2_TAG_MASK) != 0UL) {
        FLASH->sr2 = (flags & FLASH_BANK2_VAL_MASK);
    } else {
        FLASH->sr = flags;
    }
}

mh_status_t flash_status_get(void)
{
    return flash_bank1_status_get();
}

mh_status_t flash_wait_operation(uint32_t timeout)
{
    return flash_wait_bank1(timeout);
}

mh_status_t flash_bank1_wait_operation(uint32_t timeout)
{
    return flash_wait_bank1(timeout);
}

mh_status_t flash_bank2_wait_operation(uint32_t timeout)
{
    return flash_wait_bank2(timeout);
}
