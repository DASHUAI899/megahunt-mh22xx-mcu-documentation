/**
 * @file    mh22xx_sdio.h
 * @brief   SDIO peripheral driver interface for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#ifndef MH22XX_SDIO_H
#define MH22XX_SDIO_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* SDIO status / interrupt flags (in SDIO->sta and SDIO->mask, combinable with bitwise OR) */
#define SDIO_FLAG_CCRCFAIL MH_BIT(0U)
#define SDIO_FLAG_DCRCFAIL MH_BIT(1U)
#define SDIO_FLAG_CTIMEOUT MH_BIT(2U)
#define SDIO_FLAG_DTIMEOUT MH_BIT(3U)
#define SDIO_FLAG_TXUNDERR MH_BIT(4U)
#define SDIO_FLAG_RXOVERR  MH_BIT(5U)
#define SDIO_FLAG_CMDREND  MH_BIT(6U)
#define SDIO_FLAG_CMDSENT  MH_BIT(7U)
#define SDIO_FLAG_DATAEND  MH_BIT(8U)
#define SDIO_FLAG_STBITERR MH_BIT(9U)
#define SDIO_FLAG_DBCKEND  MH_BIT(10U)
#define SDIO_FLAG_CMDACT   MH_BIT(11U)
#define SDIO_FLAG_TXACT    MH_BIT(12U)
#define SDIO_FLAG_RXACT    MH_BIT(13U)
#define SDIO_FLAG_TXFIFOHE MH_BIT(14U)
#define SDIO_FLAG_RXFIFOHF MH_BIT(15U)
#define SDIO_FLAG_TXFIFOF  MH_BIT(16U)
#define SDIO_FLAG_RXFIFOF  MH_BIT(17U)
#define SDIO_FLAG_TXFIFOE  MH_BIT(18U)
#define SDIO_FLAG_RXFIFOE  MH_BIT(19U)
#define SDIO_FLAG_TXDAVL   MH_BIT(20U)
#define SDIO_FLAG_RXDAVL   MH_BIT(21U)
#define SDIO_FLAG_SDIOIT   MH_BIT(22U)
#define SDIO_FLAG_CEATAEND MH_BIT(23U)
typedef uint32_t sdio_flag_mask_t;
typedef uint32_t sdio_it_mask_t;

#define SDIO_FLAG_VALID(x) (((x) != 0UL) && (((x) & ~0x00FFFFFFUL) == 0UL))
#define SDIO_IT_VALID(x)   SDIO_FLAG_VALID(x)

/**
 * @brief SDIO response register selector (1-based: RESP1..RESP4).
 */
typedef enum {
    SDIO_RESP_REG_1 = 1U,
    SDIO_RESP_REG_2 = 2U,
    SDIO_RESP_REG_3 = 3U,
    SDIO_RESP_REG_4 = 4U
} sdio_resp_reg_t;

/**
 * @brief SDIO clock sampling edge.
 */
typedef enum {
    SDIO_CLOCK_EDGE_RISING  = 0x00000000UL,
    SDIO_CLOCK_EDGE_FALLING = 0x00002000UL
} sdio_clk_edge_t;

/**
 * @brief SDIO data bus width.
 */
typedef enum {
    SDIO_BUS_WIDE_1B = 0x00000000UL,
    SDIO_BUS_WIDE_4B = 0x00000800UL,
    SDIO_BUS_WIDE_8B = 0x00001000UL
} sdio_bus_wide_t;

/**
 * @brief SDIO expected command response type.
 */
typedef enum {
    SDIO_RESP_NO    = 0x00000000UL,
    SDIO_RESP_SHORT = 0x00000040UL,
    SDIO_RESP_LONG  = 0x000000C0UL
} sdio_resp_t;

/**
 * @brief SDIO command wait mode.
 */
typedef enum {
    SDIO_WAIT_NO   = 0x00000000UL,
    SDIO_WAIT_IT   = 0x00000100UL,
    SDIO_WAIT_PEND = 0x00000200UL
} sdio_wait_t;

/**
 * @brief SDIO data transfer direction.
 */
typedef enum {
    SDIO_DIR_TO_CARD = 0x00000000UL,
    SDIO_DIR_TO_SDIO = 0x00000002UL
} sdio_dir_t;

/**
 * @brief SDIO data transfer mode.
 */
typedef enum {
    SDIO_MODE_BLOCK  = 0x00000000UL,
    SDIO_MODE_STREAM = 0x00000004UL
} sdio_trans_mode_t;

/**
 * @brief SDIO Read Wait control mode (DCTRL.RWMOD).
 */
typedef enum {
    SDIO_READ_WAIT_DATA2 = 0x00000000UL,
    SDIO_READ_WAIT_CLK   = 0x00000400UL
} sdio_read_wait_mode_t;

#define SDIO_RESP_REG_VALID(x)                                                          \
    (((x) == SDIO_RESP_REG_1) || ((x) == SDIO_RESP_REG_2) ||                            \
     ((x) == SDIO_RESP_REG_3) || ((x) == SDIO_RESP_REG_4))

#define SDIO_CLK_EDGE_VALID(x)                                                          \
    (((x) == SDIO_CLOCK_EDGE_RISING) || ((x) == SDIO_CLOCK_EDGE_FALLING))

#define SDIO_BUS_WIDE_VALID(x)                                                          \
    (((x) == SDIO_BUS_WIDE_1B) || ((x) == SDIO_BUS_WIDE_4B) || ((x) == SDIO_BUS_WIDE_8B))

#define SDIO_RESP_VALID(x)                                                              \
    (((x) == SDIO_RESP_NO) || ((x) == SDIO_RESP_SHORT) || ((x) == SDIO_RESP_LONG))

#define SDIO_WAIT_VALID(x)                                                              \
    (((x) == SDIO_WAIT_NO) || ((x) == SDIO_WAIT_IT) || ((x) == SDIO_WAIT_PEND))

#define SDIO_DIR_VALID(x)                                                               \
    (((x) == SDIO_DIR_TO_CARD) || ((x) == SDIO_DIR_TO_SDIO))

#define SDIO_MODE_VALID(x)                                                              \
    (((x) == SDIO_MODE_BLOCK) || ((x) == SDIO_MODE_STREAM))

#define SDIO_READ_WAIT_MODE_VALID(x)                                                    \
    (((x) == SDIO_READ_WAIT_DATA2) || ((x) == SDIO_READ_WAIT_CLK))

#define SDIO_CMD_INDEX_VALID(x)  ((x) <= 63UL)

#define SDIO_BLOCK_SIZE_VALID(x)                                                        \
    ((((x) & ~0x000000F0UL) == 0UL) && ((x) <= 0x000000E0UL))

/**
 * @brief SDIO clock and bus configuration structure.
 */
typedef struct {
    sdio_clk_edge_t clock_edge;       /*!< Data/command sampling clock edge */
    bool            clock_bypass;     /*!< Bypass clock divider */
    bool            clock_power_save; /*!< Disable clock when bus is idle */
    sdio_bus_wide_t bus_wide;         /*!< 1-bit, 4-bit, or 8-bit bus width */
    bool            hw_flow_ctrl;     /*!< Enable hardware flow control */
    uint8_t         clock_div;        /*!< Clock divider: SDIO_CK = SDIOCLK / (clock_div + 2) */
} sdio_cfg_t;

/**
 * @brief SDIO command descriptor structure.
 */
typedef struct {
    uint32_t    argument;    /*!< 32-bit command argument */
    uint32_t    cmd_index;   /*!< 6-bit command index (0..63) */
    sdio_resp_t response;    /*!< Expected response type */
    sdio_wait_t wait;        /*!< Interrupt/pend wait mode */
    bool        cpsm_enable; /*!< Enable command path state machine */
} sdio_cmd_cfg_t;

/**
 * @brief SDIO data transfer descriptor structure.
 */
typedef struct {
    uint32_t          timeout;     /*!< Data timeout in card clock cycles */
    uint32_t          length;      /*!< Total transfer length in bytes */
    uint32_t          block_size;  /*!< Block size field: (0..14) << 4 */
    sdio_dir_t        dir;         /*!< Transfer direction */
    sdio_trans_mode_t mode;        /*!< Block or stream transfer mode */
    bool              dpsm_enable; /*!< Enable data path state machine */
} sdio_data_cfg_t;

/**
 * @brief  Reset SDIO control, command, data, and interrupt registers to default values.
 */
void sdio_deinit(void);

/**
 * @brief  Fill an sdio_cfg_t structure with default configuration values.
 * @param  cfg  Pointer to the SDIO configuration structure.
 */
void sdio_cfg_default(sdio_cfg_t *cfg);

/**
 * @brief  Configure SDIO clock divider, edge, bus width, and flow control.
 * @param  cfg  Pointer to an initialized sdio_cfg_t structure.
 */
void sdio_init(const sdio_cfg_t *cfg);

/**
 * @brief  Enable the SDIO card clock output (CLKCR.CLKEN).
 */
void sdio_clock_enable(void);

/**
 * @brief  Disable the SDIO card clock output (CLKCR.CLKEN).
 */
void sdio_clock_disable(void);

/**
 * @brief  Power on the SDIO card clock domain (POWER = 0x03).
 */
void sdio_power_on(void);

/**
 * @brief  Power off the SDIO card clock domain (POWER = 0x00).
 */
void sdio_power_off(void);

/**
 * @brief  Read the current SDIO power control state (POWER[1:0]).
 * @return 0x03 when powered on, 0x00 when powered off.
 */
uint32_t sdio_power_state_get(void);

/**
 * @brief  Enable SDIO DMA request generation (DCTRL.DMAEN).
 */
void sdio_dma_enable(void);

/**
 * @brief  Disable SDIO DMA request generation (DCTRL.DMAEN).
 */
void sdio_dma_disable(void);

/**
 * @brief  Enable one or more SDIO interrupt sources in SDIO->mask.
 * @param  it_mask  Bitwise OR of SDIO_FLAG_* masks.
 */
void sdio_it_enable(sdio_it_mask_t it_mask);

/**
 * @brief  Disable one or more SDIO interrupt sources in SDIO->mask.
 * @param  it_mask  Bitwise OR of SDIO_FLAG_* masks.
 */
void sdio_it_disable(sdio_it_mask_t it_mask);

/**
 * @brief  Fill an sdio_cmd_cfg_t structure with default configuration values.
 * @param  cfg  Pointer to the SDIO command configuration structure.
 */
void sdio_cmd_cfg_default(sdio_cmd_cfg_t *cfg);

/**
 * @brief  Load command argument and trigger the SDIO command path state machine.
 * @param  cfg  Pointer to an initialized sdio_cmd_cfg_t structure.
 */
void sdio_cmd_send(const sdio_cmd_cfg_t *cfg);

/**
 * @brief  Read the command index of the last received response.
 * @return 6-bit command index from RESPCMD.
 */
uint8_t sdio_cmd_response_get(void);

/**
 * @brief  Read one 32-bit word of the card response (RESP1..RESP4).
 * @param  reg_idx  Response register index (SDIO_RESP_REG_1..SDIO_RESP_REG_4).
 * @return 32-bit response register value, or 0 for an invalid index.
 */
uint32_t sdio_response_get(sdio_resp_reg_t reg_idx);

/**
 * @brief  Fill an sdio_data_cfg_t structure with default configuration values.
 * @param  cfg  Pointer to the SDIO data configuration structure.
 */
void sdio_data_cfg_default(sdio_data_cfg_t *cfg);

/**
 * @brief  Configure SDIO data timeout, length, block size, and start DPSM.
 * @param  cfg  Pointer to an initialized sdio_data_cfg_t structure.
 */
void sdio_data_config(const sdio_data_cfg_t *cfg);

/**
 * @brief  Read the remaining number of bytes to be transferred (DCOUNT).
 * @return Remaining byte count.
 */
uint32_t sdio_data_counter_get(void);

/**
 * @brief  Read one 32-bit word from the SDIO receive FIFO.
 * @return 32-bit data word.
 */
uint32_t sdio_data_read(void);

/**
 * @brief  Write one 32-bit word to the SDIO transmit FIFO.
 * @param  data  32-bit data word.
 */
void sdio_data_write(uint32_t data);

/**
 * @brief  Read the remaining word count in the SDIO FIFO (FIFOCNT).
 * @return Remaining 32-bit word count.
 */
uint32_t sdio_fifo_count_get(void);

/**
 * @brief  Check whether the specified SDIO status flag is set in SDIO->sta.
 * @param  flag  SDIO_FLAG_* mask.
 * @return true if set, false otherwise.
 */
bool sdio_flag_get(sdio_flag_mask_t flag);

/**
 * @brief  Clear one or more SDIO static status flags via SDIO->icr.
 * @param  flags  Bitwise OR of SDIO_FLAG_* masks to clear.
 */
void sdio_flag_clear(sdio_flag_mask_t flags);

/**
 * @brief  Check whether the specified SDIO interrupt is enabled and pending.
 * @param  it_flag  SDIO_FLAG_* interrupt mask.
 * @return true if enabled in SDIO->mask and set in SDIO->sta, false otherwise.
 */
bool sdio_it_flag_get(sdio_it_mask_t it_flag);

/**
 * @brief  Clear one or more SDIO interrupt pending flags via SDIO->icr.
 * @param  it_mask  Bitwise OR of SDIO_FLAG_* masks to clear.
 */
void sdio_it_flag_clear(sdio_it_mask_t it_mask);

/** @brief  Start the SDIO Read Wait operation (DCTRL.RWSTART = 1). */
void sdio_read_wait_start_enable(void);

/** @brief  Clear the SDIO Read Wait start bit (DCTRL.RWSTART = 0). */
void sdio_read_wait_start_disable(void);

/** @brief  Stop the SDIO Read Wait operation (DCTRL.RWSTOP = 1). */
void sdio_read_wait_stop_enable(void);

/** @brief  Clear the SDIO Read Wait stop bit (DCTRL.RWSTOP = 0). */
void sdio_read_wait_stop_disable(void);

/**
 * @brief  Select the SDIO Read Wait signaling mode (D2 line or CK stop).
 * @param  mode  SDIO_READ_WAIT_DATA2 or SDIO_READ_WAIT_CLK.
 */
void sdio_read_wait_mode_set(sdio_read_wait_mode_t mode);

/** @brief  Enable SD I/O specific card operations (DCTRL.SDIOEN = 1). */
void sdio_operation_enable(void);

/** @brief  Disable SD I/O specific card operations (DCTRL.SDIOEN = 0). */
void sdio_operation_disable(void);

/** @brief  Mark the next command as an SD I/O suspend command (CMD.SDIOSUSPEND = 1). */
void sdio_suspend_cmd_enable(void);

/** @brief  Clear the SD I/O suspend command flag (CMD.SDIOSUSPEND = 0). */
void sdio_suspend_cmd_disable(void);

/** @brief  Enable CE-ATA command completion signal detection (CMD.ENCMDCOMPL = 1). */
void sdio_cmd_completion_enable(void);

/** @brief  Disable CE-ATA command completion signal detection (CMD.ENCMDCOMPL = 0). */
void sdio_cmd_completion_disable(void);

/** @brief  Enable CE-ATA interrupt generation (CMD.NIEN = 0, active-low). */
void sdio_ceata_it_enable(void);

/** @brief  Disable CE-ATA interrupt generation (CMD.NIEN = 1, active-low). */
void sdio_ceata_it_disable(void);

/** @brief  Enable sending CE-ATA CMD61 (CMD.ATACMD = 1). */
void sdio_ceata_cmd_enable(void);

/** @brief  Disable sending CE-ATA CMD61 (CMD.ATACMD = 0). */
void sdio_ceata_cmd_disable(void);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_SDIO_H */
