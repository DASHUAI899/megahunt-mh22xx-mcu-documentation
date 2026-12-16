/**
 * @file    bsp_sdcard.c
 * @brief   Clean-room SDIO SD/SDHC/SDXC card driver implementation for MH22xx series MCUs.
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

#include "bsp_sdcard.h"

/* SDIO clock dividers: ~400 kHz for identification, high-speed for data transfer */
#define SD_INIT_CLK_DIV     (0xFFU)
#define SD_TRANSFER_CLK_DIV (0x02U)

/* SD command indices (SD Physical Layer Specification) */
#define SD_CMD_GO_IDLE_STATE        (0U)
#define SD_CMD_ALL_SEND_CID         (2U)
#define SD_CMD_SEND_REL_ADDR        (3U)
#define SD_CMD_SET_BUS_WIDTH        (6U)  /* ACMD6 */
#define SD_CMD_SEL_DESEL_CARD       (7U)
#define SD_CMD_SEND_IF_COND         (8U)
#define SD_CMD_SEND_CSD             (9U)
#define SD_CMD_STOP_TRANSMISSION    (12U)
#define SD_CMD_SEND_STATUS          (13U)
#define SD_CMD_SET_BLOCKLEN         (16U)
#define SD_CMD_READ_SINGLE_BLOCK    (17U)
#define SD_CMD_READ_MULT_BLOCK      (18U)
#define SD_CMD_WRITE_SINGLE_BLOCK   (24U)
#define SD_CMD_WRITE_MULT_BLOCK     (25U)
#define SD_CMD_ERASE_START_ADDR     (32U)
#define SD_CMD_ERASE_END_ADDR       (33U)
#define SD_CMD_ERASE                (38U)
#define SD_CMD_SD_SEND_OP_COND      (41U) /* ACMD41 */
#define SD_CMD_APP_CMD              (55U)

/* SD R1 status masks */
#define SD_R1_ERR_MASK              (0xFDFFE008UL)
#define SD_R1_STATE_MASK            (0x00001E00UL)
#define SD_R1_STATE_TRAN            (4UL << 9U)
#define SD_R1_READY_FOR_DATA        MH_BIT(8U)

/* SDIO combined flag masks */
#define SDIO_STATIC_FLAGS           (0x000005FFUL)
#define SDIO_CMD_FLAGS              (SDIO_FLAG_CCRCFAIL | SDIO_FLAG_CTIMEOUT | \
                                     SDIO_FLAG_CMDREND | SDIO_FLAG_CMDSENT)
#define SDIO_DATA_ERR_FLAGS         (SDIO_FLAG_DCRCFAIL | SDIO_FLAG_DTIMEOUT | \
                                     SDIO_FLAG_RXOVERR | SDIO_FLAG_TXUNDERR | SDIO_FLAG_STBITERR)
#define SDIO_CMD_TIMEOUT_LOOPS      (0x00080000UL)
#define SDIO_XFER_TIMEOUT_LOOPS     (0x02000000UL)
#define SD_OCR_VOLTAGE_WINDOW       (0x80100000UL)
#define SD_OCR_HCS_BIT              (0x40000000UL)
#define SD_OCR_BUSY_BIT             (0x80000000UL)

static bsp_sdcard_info_t s_card_info;
static volatile bool     s_xfer_done  = true;
static volatile uint32_t s_xfer_error = 0UL;

static void sdcard_gpio_dma_init(void)
{
    gpio_cfg_t gpio_cfg;

    rcc_apb2_clock_enable(RCC_APB2_GPIOA | RCC_APB2_GPIOB | RCC_APB2_AFIO);
    rcc_ahb_clock_enable(RCC_AHB_SDIO | RCC_AHB_DMA2);

    /* MH22xx SDIO AF1 remap: PB0, PB1, PB8, PB9, PB11 + PA15 */
    gpio_remap_enable(GPIO_REMAP_SDIO_AF1);

    gpio_cfg_default(&gpio_cfg);
    gpio_cfg.pins  = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_11;
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_cfg.mode  = GPIO_MODE_AF_PP;
    gpio_init(GPIOB, &gpio_cfg);

    gpio_cfg.pins = GPIO_PIN_15;
    gpio_init(GPIOA, &gpio_cfg);

    nvic_priority_group_set(NVIC_PRIO_GROUP_1);
    nvic_irq_enable(SDIO_IRQn, 0U, 0U);
}

static void sdcard_dma_start(void *buf, uint32_t byte_len, dma_dir_t dir)
{
    dma_cfg_t dma_cfg;

    dma_flag_clear(DMA2_FLAG_TC4 | DMA2_FLAG_TE4 | DMA2_FLAG_HT4 | DMA2_FLAG_GL4);
    dma_disable(DMA2_CHANNEL4);

    dma_cfg_default(&dma_cfg);
    dma_cfg.periph_addr = (uint32_t)&SDIO->fifo;
    dma_cfg.mem_addr    = (uint32_t)buf;
    dma_cfg.dir         = dir;
    dma_cfg.buffer_size = byte_len / 4UL;
    dma_cfg.periph_inc  = false;
    dma_cfg.mem_inc     = true;
    dma_cfg.periph_size = DMA_DATA_SIZE_WORD;
    dma_cfg.mem_size    = DMA_DATA_SIZE_WORD;
    dma_cfg.mode        = DMA_MODE_NORMAL;
    dma_cfg.priority    = DMA_PRIO_VERY_HIGH;
    dma_cfg.mem_to_mem  = false;

    dma_init(DMA2_CHANNEL4, &dma_cfg);
    dma_enable(DMA2_CHANNEL4);
}

static mh_status_t sdcard_send_cmd(uint8_t index, uint32_t arg, sdio_resp_t resp)
{
    sdio_cmd_cfg_t cmd;
    uint32_t       timeout = SDIO_CMD_TIMEOUT_LOOPS;

    sdio_flag_clear(SDIO_CMD_FLAGS);

    sdio_cmd_cfg_default(&cmd);
    cmd.argument    = arg;
    cmd.cmd_index   = index;
    cmd.response    = resp;
    cmd.wait        = SDIO_WAIT_NO;
    cmd.cpsm_enable = true;
    sdio_cmd_send(&cmd);

    if (resp == SDIO_RESP_NO) {
        while (!sdio_flag_get(SDIO_FLAG_CMDSENT)) {
            if (timeout-- == 0UL) {
                return MH_ERR_TIMEOUT;
            }
        }
        sdio_flag_clear(SDIO_CMD_FLAGS);
        return MH_OK;
    }

    while (!sdio_flag_get(SDIO_FLAG_CCRCFAIL | SDIO_FLAG_CMDREND | SDIO_FLAG_CTIMEOUT)) {
        if (timeout-- == 0UL) {
            return MH_ERR_TIMEOUT;
        }
    }

    if (sdio_flag_get(SDIO_FLAG_CTIMEOUT)) {
        sdio_flag_clear(SDIO_FLAG_CTIMEOUT);
        return MH_ERR_TIMEOUT;
    }

    /* R3 (ACMD41) does not include a valid CRC7 */
    if (sdio_flag_get(SDIO_FLAG_CCRCFAIL) && (index != SD_CMD_SD_SEND_OP_COND)) {
        sdio_flag_clear(SDIO_FLAG_CCRCFAIL);
        return MH_ERR_HW;
    }

    sdio_flag_clear(SDIO_CMD_FLAGS);
    return MH_OK;
}

static mh_status_t sdcard_send_r1(uint8_t index, uint32_t arg)
{
    mh_status_t st = sdcard_send_cmd(index, arg, SDIO_RESP_SHORT);
    if (st != MH_OK) {
        return st;
    }
    if (sdio_cmd_response_get() != index) {
        return MH_ERR_HW;
    }
    if ((sdio_response_get(SDIO_RESP_REG_1) & SD_R1_ERR_MASK) != 0UL) {
        return MH_ERR_HW;
    }
    return MH_OK;
}

static mh_status_t sdcard_wait_card_ready(void)
{
    uint32_t timeout = 0x00100000UL;

    while (timeout-- > 0UL) {
        if (sdcard_send_cmd(SD_CMD_SEND_STATUS, (uint32_t)s_card_info.rca << 16U, SDIO_RESP_SHORT) == MH_OK) {
            uint32_t r1 = sdio_response_get(SDIO_RESP_REG_1);
            if (((r1 & SD_R1_READY_FOR_DATA) != 0UL) && ((r1 & SD_R1_STATE_MASK) == SD_R1_STATE_TRAN)) {
                return MH_OK;
            }
        }
    }
    return MH_ERR_TIMEOUT;
}

static void sdcard_parse_csd(void)
{
    uint32_t csd_ver = (s_card_info.csd[0] >> 30U) & 0x03UL;

    s_card_info.block_size = BSP_SDCARD_BLOCK_SIZE;

    if (csd_ver == 1UL) {
        /* CSD Version 2.0 (SDHC / SDXC) */
        uint32_t c_size = ((s_card_info.csd[1] & 0x0000003FUL) << 16U) |
                          ((s_card_info.csd[2] & 0xFFFF0000UL) >> 16U);
        s_card_info.block_count    = (c_size + 1UL) * 1024UL;
        s_card_info.capacity_bytes = (uint64_t)s_card_info.block_count * BSP_SDCARD_BLOCK_SIZE;
    } else {
        /* CSD Version 1.0 (SDSC) */
        uint32_t read_bl_len = (s_card_info.csd[1] >> 16U) & 0x0FUL;
        uint32_t c_size      = ((s_card_info.csd[1] & 0x000003FFUL) << 2U) |
                               ((s_card_info.csd[2] >> 30U) & 0x03UL);
        uint32_t c_size_mult = (s_card_info.csd[2] >> 15U) & 0x07UL;
        uint64_t cap         = (uint64_t)(c_size + 1UL) << (c_size_mult + 2UL + read_bl_len);
        s_card_info.capacity_bytes = cap;
        s_card_info.block_count    = (uint32_t)(cap / BSP_SDCARD_BLOCK_SIZE);
    }
}

static mh_status_t sdcard_wait_transfer(bool multi_block)
{
    uint32_t timeout = SDIO_XFER_TIMEOUT_LOOPS;

    while (!s_xfer_done) {
        if (timeout-- == 0UL) {
            sdio_it_disable(SDIO_FLAG_DATAEND | SDIO_DATA_ERR_FLAGS);
            return MH_ERR_TIMEOUT;
        }
    }

    while (!dma_flag_get(DMA2_FLAG_TC4)) {
        if (s_xfer_error != 0UL) {
            break;
        }
        if (timeout-- == 0UL) {
            return MH_ERR_TIMEOUT;
        }
    }
    dma_flag_clear(DMA2_FLAG_TC4 | DMA2_FLAG_TE4 | DMA2_FLAG_HT4 | DMA2_FLAG_GL4);

    if (multi_block) {
        (void)sdcard_send_r1(SD_CMD_STOP_TRANSMISSION, 0UL);
    }

    if (s_xfer_error != 0UL) {
        return MH_ERR_HW;
    }

    while (sdio_flag_get(SDIO_FLAG_TXACT | SDIO_FLAG_RXACT)) {
        if (timeout-- == 0UL) {
            return MH_ERR_TIMEOUT;
        }
    }

    return sdcard_wait_card_ready();
}

mh_status_t bsp_sdcard_init(bsp_sdcard_info_t *info)
{
    sdio_cfg_t  sdio_cfg;
    mh_status_t st;
    uint32_t    acmd41_arg = SD_OCR_VOLTAGE_WINDOW;
    uint32_t    retries    = 0xFFFFUL;
    bool        is_v2      = false;

    s_card_info.type           = BSP_SDCARD_TYPE_UNKNOWN;
    s_card_info.rca            = 0U;
    s_card_info.block_size     = BSP_SDCARD_BLOCK_SIZE;
    s_card_info.block_count    = 0UL;
    s_card_info.capacity_bytes = 0ULL;

    sdcard_gpio_dma_init();
    sdio_deinit();

    /* Step 1: 1-bit bus, ~400 kHz identification clock */
    sdio_cfg_default(&sdio_cfg);
    sdio_cfg.clock_div = SD_INIT_CLK_DIV;
    sdio_cfg.bus_wide  = SDIO_BUS_WIDE_1B;
    sdio_init(&sdio_cfg);
    sdio_power_on();
    sdio_clock_enable();

    /* Step 2: CMD0 - Reset card to idle state */
    st = sdcard_send_cmd(SD_CMD_GO_IDLE_STATE, 0UL, SDIO_RESP_NO);
    if (st != MH_OK) {
        return st;
    }

    /* Step 3: CMD8 - Check SD v2.0+ voltage range and pattern (0x1AA) */
    if (sdcard_send_cmd(SD_CMD_SEND_IF_COND, 0x000001AAUL, SDIO_RESP_SHORT) == MH_OK) {
        if ((sdio_response_get(SDIO_RESP_REG_1) & 0xFFUL) == 0xAAUL) {
            is_v2 = true;
            acmd41_arg |= SD_OCR_HCS_BIT;
        }
    }

    /* Step 4: ACMD41 loop until card completes power-up */
    while (retries-- > 0UL) {
        st = sdcard_send_r1(SD_CMD_APP_CMD, 0UL);
        if (st != MH_OK) {
            return st;
        }
        st = sdcard_send_cmd(SD_CMD_SD_SEND_OP_COND, acmd41_arg, SDIO_RESP_SHORT);
        if (st != MH_OK) {
            return st;
        }
        uint32_t ocr = sdio_response_get(SDIO_RESP_REG_1);
        if ((ocr & SD_OCR_BUSY_BIT) != 0UL) {
            if (is_v2) {
                s_card_info.type = ((ocr & SD_OCR_HCS_BIT) != 0UL) ? BSP_SDCARD_TYPE_SDHC
                                                                   : BSP_SDCARD_TYPE_SDSC_V2;
            } else {
                s_card_info.type = BSP_SDCARD_TYPE_SDSC_V1;
            }
            break;
        }
    }
    if (s_card_info.type == BSP_SDCARD_TYPE_UNKNOWN) {
        return MH_ERR_TIMEOUT;
    }

    /* Step 5: CMD2 - Read CID */
    st = sdcard_send_cmd(SD_CMD_ALL_SEND_CID, 0UL, SDIO_RESP_LONG);
    if (st != MH_OK) {
        return st;
    }
    s_card_info.cid[0] = sdio_response_get(SDIO_RESP_REG_1);
    s_card_info.cid[1] = sdio_response_get(SDIO_RESP_REG_2);
    s_card_info.cid[2] = sdio_response_get(SDIO_RESP_REG_3);
    s_card_info.cid[3] = sdio_response_get(SDIO_RESP_REG_4);

    /* Step 6: CMD3 - Obtain Relative Card Address (RCA) */
    st = sdcard_send_cmd(SD_CMD_SEND_REL_ADDR, 0UL, SDIO_RESP_SHORT);
    if (st != MH_OK) {
        return st;
    }
    s_card_info.rca = (uint16_t)(sdio_response_get(SDIO_RESP_REG_1) >> 16U);

    /* Step 7: CMD9 - Read CSD and compute capacity */
    st = sdcard_send_cmd(SD_CMD_SEND_CSD, (uint32_t)s_card_info.rca << 16U, SDIO_RESP_LONG);
    if (st != MH_OK) {
        return st;
    }
    s_card_info.csd[0] = sdio_response_get(SDIO_RESP_REG_1);
    s_card_info.csd[1] = sdio_response_get(SDIO_RESP_REG_2);
    s_card_info.csd[2] = sdio_response_get(SDIO_RESP_REG_3);
    s_card_info.csd[3] = sdio_response_get(SDIO_RESP_REG_4);
    sdcard_parse_csd();

    /* Step 8: CMD7 - Select card into transfer state */
    st = sdcard_send_r1(SD_CMD_SEL_DESEL_CARD, (uint32_t)s_card_info.rca << 16U);
    if (st != MH_OK) {
        return st;
    }

    /* Step 9: CMD16 - Ensure 512-byte block length */
    st = sdcard_send_r1(SD_CMD_SET_BLOCKLEN, BSP_SDCARD_BLOCK_SIZE);
    if (st != MH_OK) {
        return st;
    }

    /* Step 10: ACMD6 - Configure 1-bit bus width (matching MH22xx EVB) and transfer clock */
    st = sdcard_send_r1(SD_CMD_APP_CMD, (uint32_t)s_card_info.rca << 16U);
    if (st == MH_OK) {
        st = sdcard_send_r1(SD_CMD_SET_BUS_WIDTH, 0UL);
    }
    if (st != MH_OK) {
        return st;
    }

    sdio_cfg.clock_div    = SD_TRANSFER_CLK_DIV;
    sdio_cfg.bus_wide     = SDIO_BUS_WIDE_1B;
    sdio_cfg.hw_flow_ctrl = false;
    sdio_init(&sdio_cfg);

    if (info != NULL) {
        *info = s_card_info;
    }
    return MH_OK;
}

mh_status_t bsp_sdcard_read_blocks(uint8_t *buf, uint32_t sector, uint32_t count)
{
    sdio_data_cfg_t data_cfg;
    uint32_t        addr;
    uint32_t        total_bytes;
    mh_status_t     st;

    if ((buf == NULL) || (count == 0UL)) {
        return MH_ERR_PARAM;
    }

    addr        = (s_card_info.type == BSP_SDCARD_TYPE_SDHC) ? sector : (sector * BSP_SDCARD_BLOCK_SIZE);
    total_bytes = count * BSP_SDCARD_BLOCK_SIZE;

    SDIO->dctrl  = 0UL;
    s_xfer_done  = false;
    s_xfer_error = 0UL;
    sdio_flag_clear(SDIO_STATIC_FLAGS);

    sdcard_dma_start(buf, total_bytes, DMA_DIR_PERIPH_TO_MEM);
    sdio_dma_enable();
    sdio_it_enable(SDIO_FLAG_DATAEND | SDIO_DATA_ERR_FLAGS);

    sdio_data_cfg_default(&data_cfg);
    data_cfg.timeout     = 0xFFFFFFFFUL;
    data_cfg.length      = total_bytes;
    data_cfg.block_size  = (9UL << 4U); /* 2^9 = 512 bytes */
    data_cfg.dir         = SDIO_DIR_TO_SDIO;
    data_cfg.mode        = SDIO_MODE_BLOCK;
    data_cfg.dpsm_enable = true;
    sdio_data_config(&data_cfg);

    st = sdcard_send_r1((count > 1UL) ? SD_CMD_READ_MULT_BLOCK : SD_CMD_READ_SINGLE_BLOCK, addr);
    if (st != MH_OK) {
        sdio_it_disable(SDIO_FLAG_DATAEND | SDIO_DATA_ERR_FLAGS);
        s_xfer_done = true;
        return st;
    }

    return sdcard_wait_transfer(count > 1UL);
}

mh_status_t bsp_sdcard_write_blocks(const uint8_t *buf, uint32_t sector, uint32_t count)
{
    sdio_data_cfg_t data_cfg;
    uint32_t        addr;
    uint32_t        total_bytes;
    mh_status_t     st;

    if ((buf == NULL) || (count == 0UL)) {
        return MH_ERR_PARAM;
    }

    addr        = (s_card_info.type == BSP_SDCARD_TYPE_SDHC) ? sector : (sector * BSP_SDCARD_BLOCK_SIZE);
    total_bytes = count * BSP_SDCARD_BLOCK_SIZE;

    SDIO->dctrl  = 0UL;
    s_xfer_done  = false;
    s_xfer_error = 0UL;
    sdio_flag_clear(SDIO_STATIC_FLAGS);

    st = sdcard_send_r1((count > 1UL) ? SD_CMD_WRITE_MULT_BLOCK : SD_CMD_WRITE_SINGLE_BLOCK, addr);
    if (st != MH_OK) {
        s_xfer_done = true;
        return st;
    }

    sdcard_dma_start((void *)(uintptr_t)buf, total_bytes, DMA_DIR_MEM_TO_PERIPH);
    sdio_dma_enable();
    sdio_it_enable(SDIO_FLAG_DATAEND | SDIO_DATA_ERR_FLAGS);

    sdio_data_cfg_default(&data_cfg);
    data_cfg.timeout     = 0xFFFFFFFFUL;
    data_cfg.length      = total_bytes;
    data_cfg.block_size  = (9UL << 4U); /* 2^9 = 512 bytes */
    data_cfg.dir         = SDIO_DIR_TO_CARD;
    data_cfg.mode        = SDIO_MODE_BLOCK;
    data_cfg.dpsm_enable = true;
    sdio_data_config(&data_cfg);

    return sdcard_wait_transfer(count > 1UL);
}

mh_status_t bsp_sdcard_erase(uint32_t start_sector, uint32_t end_sector)
{
    uint32_t    start_addr;
    uint32_t    end_addr;
    mh_status_t st;

    start_addr = (s_card_info.type == BSP_SDCARD_TYPE_SDHC) ? start_sector : (start_sector * BSP_SDCARD_BLOCK_SIZE);
    end_addr   = (s_card_info.type == BSP_SDCARD_TYPE_SDHC) ? end_sector : (end_sector * BSP_SDCARD_BLOCK_SIZE);

    st = sdcard_send_r1(SD_CMD_ERASE_START_ADDR, start_addr);
    if (st != MH_OK) {
        return st;
    }
    st = sdcard_send_r1(SD_CMD_ERASE_END_ADDR, end_addr);
    if (st != MH_OK) {
        return st;
    }
    st = sdcard_send_r1(SD_CMD_ERASE, 0UL);
    if (st != MH_OK) {
        return st;
    }

    return sdcard_wait_card_ready();
}

const bsp_sdcard_info_t *bsp_sdcard_info_get(void)
{
    return &s_card_info;
}

bool bsp_sdcard_is_ready(void)
{
    return sdcard_wait_card_ready() == MH_OK;
}

void bsp_sdcard_irq_handler(void)
{
    uint32_t sta = SDIO->sta;

    if ((sta & SDIO_FLAG_DATAEND) != 0UL) {
        sdio_flag_clear(SDIO_FLAG_DATAEND);
        s_xfer_error = 0UL;
        s_xfer_done  = true;
    } else if ((sta & SDIO_DATA_ERR_FLAGS) != 0UL) {
        s_xfer_error = sta & SDIO_DATA_ERR_FLAGS;
        sdio_flag_clear(s_xfer_error);
        s_xfer_done = true;
    }

    sdio_it_disable(SDIO_FLAG_DATAEND | SDIO_DATA_ERR_FLAGS);
}
