/**
 * @file    mh22xx_sdio.c
 * @brief   SDIO peripheral driver implementation for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#include "mh22xx_sdio.h"

#define SDIO_ICR_ALL_MASK          (0x00C007FFUL)
#define SDIO_CLKCR_KEEP_MASK       (0xFFFF8100UL)
#define SDIO_CLKCR_CLKEN_MASK      MH_BIT(8U)
#define SDIO_CLKCR_PWRSAV_MASK     MH_BIT(9U)
#define SDIO_CLKCR_BYPASS_MASK     MH_BIT(10U)
#define SDIO_CLKCR_HWFC_MASK       MH_BIT(14U)

#define SDIO_POWER_OFF_VAL         (0x00UL)
#define SDIO_POWER_ON_VAL          (0x03UL)
#define SDIO_POWER_STATE_MASK      (0x03UL)

#define SDIO_CMD_KEEP_MASK         (0xFFFFF800UL)
#define SDIO_CMD_INDEX_MASK        (0x3FUL)
#define SDIO_CMD_CPSMEN_MASK       MH_BIT(10U)
#define SDIO_CMD_SDIOSUSPEND_MASK  MH_BIT(11U)
#define SDIO_CMD_ENCMDCOMPL_MASK   MH_BIT(12U)
#define SDIO_CMD_NIEN_MASK         MH_BIT(13U)
#define SDIO_CMD_ATACMD_MASK       MH_BIT(14U)

#define SDIO_DCTRL_KEEP_MASK       (0xFFFFFF08UL)
#define SDIO_DCTRL_DTEN_MASK       MH_BIT(0U)
#define SDIO_DCTRL_DMAEN_MASK      MH_BIT(3U)
#define SDIO_DCTRL_DBLOCKSIZE_MASK (0x000000F0UL)
#define SDIO_DCTRL_RWSTART_MASK    MH_BIT(8U)
#define SDIO_DCTRL_RWSTOP_MASK     MH_BIT(9U)
#define SDIO_DCTRL_RWMOD_MASK      MH_BIT(10U)
#define SDIO_DCTRL_SDIOEN_MASK     MH_BIT(11U)

void sdio_deinit(void)
{
    SDIO->power  = 0UL;
    SDIO->clkcr  = 0UL;
    SDIO->arg    = 0UL;
    SDIO->cmd    = 0UL;
    SDIO->dtimer = 0UL;
    SDIO->dlen   = 0UL;
    SDIO->dctrl  = 0UL;
    SDIO->icr    = SDIO_ICR_ALL_MASK;
    SDIO->mask   = 0UL;
}

void sdio_cfg_default(sdio_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->clock_edge       = SDIO_CLOCK_EDGE_RISING;
    cfg->clock_bypass     = false;
    cfg->clock_power_save = false;
    cfg->bus_wide         = SDIO_BUS_WIDE_1B;
    cfg->hw_flow_ctrl     = false;
    cfg->clock_div        = 0U;
}

void sdio_init(const sdio_cfg_t *cfg)
{
    uint32_t clkcr;

    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    MH_ASSERT(SDIO_CLK_EDGE_VALID(cfg->clock_edge));
    MH_ASSERT(SDIO_BUS_WIDE_VALID(cfg->bus_wide));

    clkcr = SDIO->clkcr & SDIO_CLKCR_KEEP_MASK;
    clkcr |= (uint32_t)cfg->clock_div |
             (uint32_t)cfg->clock_edge |
             (uint32_t)cfg->bus_wide |
             (cfg->clock_bypass ? SDIO_CLKCR_BYPASS_MASK : 0UL) |
             (cfg->clock_power_save ? SDIO_CLKCR_PWRSAV_MASK : 0UL) |
             (cfg->hw_flow_ctrl ? SDIO_CLKCR_HWFC_MASK : 0UL);
    SDIO->clkcr = clkcr;
}

void sdio_clock_enable(void)
{
    SDIO->clkcr |= SDIO_CLKCR_CLKEN_MASK;
}

void sdio_clock_disable(void)
{
    SDIO->clkcr &= ~SDIO_CLKCR_CLKEN_MASK;
}

void sdio_power_on(void)
{
    SDIO->power = SDIO_POWER_ON_VAL;
}

void sdio_power_off(void)
{
    SDIO->power = SDIO_POWER_OFF_VAL;
}

uint32_t sdio_power_state_get(void)
{
    return SDIO->power & SDIO_POWER_STATE_MASK;
}

void sdio_dma_enable(void)
{
    SDIO->dctrl |= SDIO_DCTRL_DMAEN_MASK;
}

void sdio_dma_disable(void)
{
    SDIO->dctrl &= ~SDIO_DCTRL_DMAEN_MASK;
}

void sdio_it_enable(sdio_it_mask_t it_mask)
{
    MH_ASSERT(SDIO_IT_VALID(it_mask));
    SDIO->mask |= it_mask;
}

void sdio_it_disable(sdio_it_mask_t it_mask)
{
    MH_ASSERT(SDIO_IT_VALID(it_mask));
    SDIO->mask &= ~it_mask;
}

void sdio_cmd_cfg_default(sdio_cmd_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->argument    = 0UL;
    cfg->cmd_index   = 0UL;
    cfg->response    = SDIO_RESP_NO;
    cfg->wait        = SDIO_WAIT_NO;
    cfg->cpsm_enable = false;
}

void sdio_cmd_send(const sdio_cmd_cfg_t *cfg)
{
    uint32_t cmd;

    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    MH_ASSERT(SDIO_CMD_INDEX_VALID(cfg->cmd_index));
    MH_ASSERT(SDIO_RESP_VALID(cfg->response));
    MH_ASSERT(SDIO_WAIT_VALID(cfg->wait));

    SDIO->arg = cfg->argument;
    cmd       = (SDIO->cmd & SDIO_CMD_KEEP_MASK) |
                (cfg->cmd_index & SDIO_CMD_INDEX_MASK) |
                (uint32_t)cfg->response |
                (uint32_t)cfg->wait |
                (cfg->cpsm_enable ? SDIO_CMD_CPSMEN_MASK : 0UL);
    SDIO->cmd = cmd;
}

uint8_t sdio_cmd_response_get(void)
{
    return (uint8_t)SDIO->respcmd;
}

uint32_t sdio_response_get(sdio_resp_reg_t reg_idx)
{
    MH_ASSERT(SDIO_RESP_REG_VALID(reg_idx));
    switch (reg_idx) {
    case SDIO_RESP_REG_1:
        return SDIO->resp1;
    case SDIO_RESP_REG_2:
        return SDIO->resp2;
    case SDIO_RESP_REG_3:
        return SDIO->resp3;
    case SDIO_RESP_REG_4:
        return SDIO->resp4;
    default:
        return 0UL;
    }
}

void sdio_data_cfg_default(sdio_data_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->timeout     = 0xFFFFFFFFUL;
    cfg->length      = 0UL;
    cfg->block_size  = 0UL;
    cfg->dir         = SDIO_DIR_TO_CARD;
    cfg->mode        = SDIO_MODE_BLOCK;
    cfg->dpsm_enable = false;
}

void sdio_data_config(const sdio_data_cfg_t *cfg)
{
    uint32_t dctrl;

    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    MH_ASSERT(SDIO_BLOCK_SIZE_VALID(cfg->block_size));
    MH_ASSERT(SDIO_DIR_VALID(cfg->dir));
    MH_ASSERT(SDIO_MODE_VALID(cfg->mode));

    SDIO->dtimer = cfg->timeout;
    SDIO->dlen   = cfg->length;
    dctrl        = (SDIO->dctrl & SDIO_DCTRL_KEEP_MASK) |
                   (cfg->block_size & SDIO_DCTRL_DBLOCKSIZE_MASK) |
                   (uint32_t)cfg->dir |
                   (uint32_t)cfg->mode |
                   (cfg->dpsm_enable ? SDIO_DCTRL_DTEN_MASK : 0UL);
    SDIO->dctrl = dctrl;
}

uint32_t sdio_data_counter_get(void)
{
    return SDIO->dcount;
}

uint32_t sdio_data_read(void)
{
    return SDIO->fifo;
}

void sdio_data_write(uint32_t data)
{
    SDIO->fifo = data;
}

uint32_t sdio_fifo_count_get(void)
{
    return SDIO->fifocnt;
}

bool sdio_flag_get(sdio_flag_mask_t flag)
{
    MH_ASSERT(SDIO_FLAG_VALID(flag));
    return (SDIO->sta & flag) != 0UL;
}

void sdio_flag_clear(sdio_flag_mask_t flags)
{
    MH_ASSERT(SDIO_FLAG_VALID(flags));
    SDIO->icr = flags;
}

bool sdio_it_flag_get(sdio_it_mask_t it_flag)
{
    MH_ASSERT(SDIO_IT_VALID(it_flag));
    return ((SDIO->sta & it_flag) != 0UL) && ((SDIO->mask & it_flag) != 0UL);
}

void sdio_it_flag_clear(sdio_it_mask_t it_mask)
{
    MH_ASSERT(SDIO_IT_VALID(it_mask));
    SDIO->icr = it_mask;
}

void sdio_read_wait_start_enable(void)
{
    SDIO->dctrl |= SDIO_DCTRL_RWSTART_MASK;
}

void sdio_read_wait_start_disable(void)
{
    SDIO->dctrl &= ~SDIO_DCTRL_RWSTART_MASK;
}

void sdio_read_wait_stop_enable(void)
{
    SDIO->dctrl |= SDIO_DCTRL_RWSTOP_MASK;
}

void sdio_read_wait_stop_disable(void)
{
    SDIO->dctrl &= ~SDIO_DCTRL_RWSTOP_MASK;
}

void sdio_read_wait_mode_set(sdio_read_wait_mode_t mode)
{
    MH_ASSERT(SDIO_READ_WAIT_MODE_VALID(mode));
    MH_REG_MOD(SDIO->dctrl, SDIO_DCTRL_RWMOD_MASK, (uint32_t)mode);
}

void sdio_operation_enable(void)
{
    SDIO->dctrl |= SDIO_DCTRL_SDIOEN_MASK;
}

void sdio_operation_disable(void)
{
    SDIO->dctrl &= ~SDIO_DCTRL_SDIOEN_MASK;
}

void sdio_suspend_cmd_enable(void)
{
    SDIO->cmd |= SDIO_CMD_SDIOSUSPEND_MASK;
}

void sdio_suspend_cmd_disable(void)
{
    SDIO->cmd &= ~SDIO_CMD_SDIOSUSPEND_MASK;
}

void sdio_cmd_completion_enable(void)
{
    SDIO->cmd |= SDIO_CMD_ENCMDCOMPL_MASK;
}

void sdio_cmd_completion_disable(void)
{
    SDIO->cmd &= ~SDIO_CMD_ENCMDCOMPL_MASK;
}

void sdio_ceata_it_enable(void)
{
    /* CMD.NIEN is active-low: 0 enables CE-ATA interrupt */
    SDIO->cmd &= ~SDIO_CMD_NIEN_MASK;
}

void sdio_ceata_it_disable(void)
{
    /* CMD.NIEN is active-low: 1 disables CE-ATA interrupt */
    SDIO->cmd |= SDIO_CMD_NIEN_MASK;
}

void sdio_ceata_cmd_enable(void)
{
    SDIO->cmd |= SDIO_CMD_ATACMD_MASK;
}

void sdio_ceata_cmd_disable(void)
{
    SDIO->cmd &= ~SDIO_CMD_ATACMD_MASK;
}
