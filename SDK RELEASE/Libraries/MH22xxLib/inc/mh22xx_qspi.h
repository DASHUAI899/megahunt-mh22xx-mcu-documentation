/**
 * @file    mh22xx_qspi.h
 * @brief   Quad-SPI (QSPI) peripheral driver interface for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#ifndef MH22XX_QSPI_H
#define MH22XX_QSPI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* QSPI status flags (in QUADSPI->sr, combinable with bitwise OR) */
#define QSPI_FLAG_TE   MH_BIT(0U)
#define QSPI_FLAG_TC   MH_BIT(1U)
#define QSPI_FLAG_FT   MH_BIT(2U)
#define QSPI_FLAG_SM   MH_BIT(3U)
#define QSPI_FLAG_TO   MH_BIT(4U)
#define QSPI_FLAG_BUSY MH_BIT(5U)
typedef uint32_t qspi_flag_mask_t;

/* QSPI interrupt masks (in QUADSPI->cr, combinable with bitwise OR) */
#define QSPI_IT_TE     MH_BIT(16U)
#define QSPI_IT_TC     MH_BIT(17U)
#define QSPI_IT_FT     MH_BIT(18U)
#define QSPI_IT_SM     MH_BIT(19U)
#define QSPI_IT_TO     MH_BIT(20U)
typedef uint32_t qspi_it_mask_t;

#define QSPI_FLAG_VALID(x)                                                              \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(QSPI_FLAG_TE | QSPI_FLAG_TC | QSPI_FLAG_FT | QSPI_FLAG_SM |              \
               QSPI_FLAG_TO | QSPI_FLAG_BUSY)) == 0UL))

#define QSPI_IT_VALID(x)                                                                \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(QSPI_IT_TE | QSPI_IT_TC | QSPI_IT_FT | QSPI_IT_SM | QSPI_IT_TO)) == 0UL))

/**
 * @brief QSPI input data sampling shift.
 */
typedef enum {
    QSPI_SSHIFT_NONE      = 0x00000000UL,
    QSPI_SSHIFT_HALFCYCLE = 0x00000010UL
} qspi_sshift_t;

/**
 * @brief QSPI clock mode (CLK idle polarity).
 */
typedef enum {
    QSPI_CKMODE_0 = 0x00000000UL,
    QSPI_CKMODE_3 = 0x00000001UL
} qspi_ckmode_t;

/**
 * @brief QSPI flash bank selection.
 */
typedef enum {
    QSPI_FLASH_SEL_1 = 0x00000000UL,
    QSPI_FLASH_SEL_2 = 0x00000080UL
} qspi_flash_sel_t;

/**
 * @brief QSPI functional transfer mode (CCR.FMODE).
 */
typedef enum {
    QSPI_FMODE_INDIRECT_WRITE = 0x00000000UL,
    QSPI_FMODE_INDIRECT_READ  = 0x04000000UL,
    QSPI_FMODE_AUTO_POLLING   = 0x08000000UL,
    QSPI_FMODE_MEMORY_MAPPED  = 0x0C000000UL
} qspi_fmode_t;

/**
 * @brief QSPI bus line width for instruction, address, alternate bytes, or data phase.
 */
typedef enum {
    QSPI_LINE_NONE = 0U,
    QSPI_LINE_1    = 1U,
    QSPI_LINE_2    = 2U,
    QSPI_LINE_4    = 3U
} qspi_line_mode_t;

/**
 * @brief QSPI address or alternate-bytes field width.
 */
typedef enum {
    QSPI_SIZE_8B  = 0U,
    QSPI_SIZE_16B = 1U,
    QSPI_SIZE_24B = 2U,
    QSPI_SIZE_32B = 3U
} qspi_size_t;

/**
 * @brief QSPI automatic status-polling match mode.
 */
typedef enum {
    QSPI_PMM_AND = 0x00000000UL,
    QSPI_PMM_OR  = 0x00800000UL
} qspi_pmm_t;

#define QSPI_SSHIFT_VALID(x)                                                            \
    (((x) == QSPI_SSHIFT_NONE) || ((x) == QSPI_SSHIFT_HALFCYCLE))

#define QSPI_CKMODE_VALID(x)    (((x) == QSPI_CKMODE_0) || ((x) == QSPI_CKMODE_3))

#define QSPI_FLASH_SEL_VALID(x)                                                         \
    (((x) == QSPI_FLASH_SEL_1) || ((x) == QSPI_FLASH_SEL_2))

#define QSPI_FMODE_VALID(x)                                                             \
    (((x) == QSPI_FMODE_INDIRECT_WRITE) || ((x) == QSPI_FMODE_INDIRECT_READ) ||         \
     ((x) == QSPI_FMODE_AUTO_POLLING) || ((x) == QSPI_FMODE_MEMORY_MAPPED))

#define QSPI_LINE_MODE_VALID(x) ((uint32_t)(x) <= (uint32_t)QSPI_LINE_4)

#define QSPI_SIZE_VALID(x)      ((uint32_t)(x) <= (uint32_t)QSPI_SIZE_32B)

#define QSPI_PMM_VALID(x)       (((x) == QSPI_PMM_AND) || ((x) == QSPI_PMM_OR))

#define QSPI_CS_HIGH_TIME_VALID(x)   ((x) <= 7U)
#define QSPI_FLASH_SIZE_VALID(x)     ((x) <= 31U)
#define QSPI_DUMMY_CYCLES_VALID(x)   ((x) <= 31U)
#define QSPI_FIFO_THRESHOLD_VALID(x) ((x) <= 31U)

/**
 * @brief QSPI controller initialization configuration structure.
 */
typedef struct {
    qspi_sshift_t    sample_shift; /*!< Input sampling shift */
    uint8_t          prescaler;    /*!< Clock prescaler (0..255): f_CLK = f_AHB / (prescaler + 1) */
    qspi_ckmode_t    clock_mode;   /*!< Clock mode 0 or 3 */
    uint8_t          cs_high_time; /*!< CS minimum high time (0..7 -> 1..8 cycles) */
    uint8_t          flash_size;   /*!< Flash size exponent (0..31 -> 2^(flash_size + 1) bytes) */
    qspi_flash_sel_t flash_sel;    /*!< Flash bank 1 or 2 selection */
    bool             dual_flash;   /*!< Enable dual-flash mode */
} qspi_cfg_t;

/**
 * @brief QSPI communication command configuration structure.
 */
typedef struct {
    qspi_fmode_t     fmode;           /*!< Indirect write/read, auto-polling, or memory-mapped */
    bool             sioo_only_first; /*!< Send instruction only once */
    bool             ddr_mode;        /*!< Enable double data rate mode */
    bool             ddr_hold_half;   /*!< Delay data output by 1/4 clock cycle in DDR mode */
    qspi_line_mode_t data_mode;       /*!< Data phase line mode */
    uint8_t          dummy_cycles;    /*!< Number of dummy clock cycles (0..31) */
    qspi_size_t      ab_size;         /*!< Alternate bytes width */
    qspi_line_mode_t ab_mode;         /*!< Alternate bytes phase line mode */
    qspi_size_t      addr_size;       /*!< Address width */
    qspi_line_mode_t addr_mode;       /*!< Address phase line mode */
    qspi_line_mode_t instr_mode;      /*!< Instruction phase line mode */
    uint8_t          instruction;     /*!< 8-bit command opcode */
} qspi_cmd_cfg_t;

/**
 * @brief  Reset the QSPI peripheral via AHB reset.
 */
void qspi_deinit(void);

/**
 * @brief  Fill a qspi_cfg_t structure with default configuration values.
 * @param  cfg  Pointer to the QSPI configuration structure.
 */
void qspi_cfg_default(qspi_cfg_t *cfg);

/**
 * @brief  Initialize the QSPI controller timing, flash size, and bank selection.
 * @param  cfg  Pointer to an initialized qspi_cfg_t structure.
 */
void qspi_init(const qspi_cfg_t *cfg);

/**
 * @brief  Fill a qspi_cmd_cfg_t structure with default command values.
 * @param  cfg  Pointer to the QSPI command configuration structure.
 */
void qspi_cmd_cfg_default(qspi_cmd_cfg_t *cfg);

/**
 * @brief  Write the QSPI communication configuration register (CCR) to initiate a transaction.
 * @param  cfg  Pointer to an initialized qspi_cmd_cfg_t structure.
 */
void qspi_cmd_config(const qspi_cmd_cfg_t *cfg);

/**
 * @brief  Configure the memory-mapped write command register (WR_CCR, FMODE forced to 00).
 * @param  cfg  Pointer to an initialized qspi_cmd_cfg_t structure.
 */
void qspi_write_cmd_config(const qspi_cmd_cfg_t *cfg);

/**
 * @brief  Enable the QSPI peripheral (CR.EN).
 */
void qspi_enable(void);

/**
 * @brief  Disable the QSPI peripheral (CR.EN).
 */
void qspi_disable(void);

/**
 * @brief  Abort the ongoing QSPI transaction (CR.ABORT).
 */
void qspi_abort(void);

/**
 * @brief  Enable QSPI DMA requests (CR.DMAEN).
 */
void qspi_dma_enable(void);

/**
 * @brief  Disable QSPI DMA requests (CR.DMAEN).
 */
void qspi_dma_disable(void);

/**
 * @brief  Enable memory-mapped write support (CR1.REMAP_WR).
 */
void qspi_mmw_enable(void);

/**
 * @brief  Disable memory-mapped write support (CR1.REMAP_WR).
 */
void qspi_mmw_disable(void);

/**
 * @brief  Enable QSPI hardware on-the-fly encryption/decryption (CR1.CRYPT_EN).
 */
void qspi_crypt_enable(void);

/**
 * @brief  Disable QSPI hardware on-the-fly encryption/decryption (CR1.CRYPT_EN).
 */
void qspi_crypt_disable(void);

/**
 * @brief  Set the QSPI transaction address register (AR).
 * @param  addr  Target device address.
 */
void qspi_address_set(uint32_t addr);

/**
 * @brief  Set the QSPI alternate bytes register (ABR).
 * @param  alt_bytes  Alternate bytes value.
 */
void qspi_alt_bytes_set(uint32_t alt_bytes);

/**
 * @brief  Set the QSPI data length register (DLR = bytes - 1).
 * @param  len  Number of bytes to transfer minus 1.
 */
void qspi_data_length_set(uint32_t len);

/**
 * @brief  Set the QSPI FIFO threshold level (0..31).
 * @param  threshold  FIFO threshold minus 1 (0..31).
 */
void qspi_fifo_threshold_set(uint8_t threshold);

/**
 * @brief  Configure automatic status-polling match value, bit mask, and AND/OR mode.
 * @param  match  Expected masked status value (PSMAR).
 * @param  mask   Bit mask applied to received status (PSMKR).
 * @param  mode   QSPI_PMM_AND or QSPI_PMM_OR.
 */
void qspi_auto_polling_config(uint32_t match, uint32_t mask, qspi_pmm_t mode);

/**
 * @brief  Set the polling interval between consecutive status reads (PIR).
 * @param  interval  Interval in QSPI clock cycles.
 */
void qspi_auto_polling_interval_set(uint16_t interval);

/**
 * @brief  Enable automatic stop when auto-polling match occurs (CR.APMS).
 */
void qspi_auto_polling_stop_enable(void);

/**
 * @brief  Disable automatic stop on auto-polling match (CR.APMS).
 */
void qspi_auto_polling_stop_disable(void);

/**
 * @brief  Set the memory-mapped mode low-power timeout period (LPTR).
 * @param  timeout  Timeout in QSPI clock cycles.
 */
void qspi_timeout_set(uint16_t timeout);

/**
 * @brief  Enable memory-mapped mode timeout counter (CR.TCEN).
 */
void qspi_timeout_enable(void);

/**
 * @brief  Disable memory-mapped mode timeout counter (CR.TCEN).
 */
void qspi_timeout_disable(void);

/**
 * @brief  Write an 8-bit byte to the QSPI data register.
 * @param  data  Byte to transmit.
 */
void qspi_data8_send(uint8_t data);

/**
 * @brief  Write a 16-bit half-word to the QSPI data register.
 * @param  data  Half-word to transmit.
 */
void qspi_data16_send(uint16_t data);

/**
 * @brief  Write a 32-bit word to the QSPI data register.
 * @param  data  Word to transmit.
 */
void qspi_data32_send(uint32_t data);

/**
 * @brief  Read an 8-bit byte from the QSPI data register.
 * @return Received byte.
 */
uint8_t qspi_data8_recv(void);

/**
 * @brief  Read a 16-bit half-word from the QSPI data register.
 * @return Received half-word.
 */
uint16_t qspi_data16_recv(void);

/**
 * @brief  Read a 32-bit word from the QSPI data register.
 * @return Received word.
 */
uint32_t qspi_data32_recv(void);

/**
 * @brief  Read the current number of valid bytes in the QSPI FIFO (SR.FLEVEL).
 * @return FIFO occupancy in bytes (0..32).
 */
uint32_t qspi_fifo_level_get(void);

/**
 * @brief  Enable one or more QSPI interrupt sources in QUADSPI->cr.
 * @param  it_mask  Bitwise OR of QSPI_IT_* masks.
 */
void qspi_it_enable(qspi_it_mask_t it_mask);

/**
 * @brief  Disable one or more QSPI interrupt sources in QUADSPI->cr.
 * @param  it_mask  Bitwise OR of QSPI_IT_* masks.
 */
void qspi_it_disable(qspi_it_mask_t it_mask);

/**
 * @brief  Check whether the specified QSPI status flag is set in QUADSPI->sr.
 * @param  flag  QSPI_FLAG_* mask.
 * @return true if set, false otherwise.
 */
bool qspi_flag_get(qspi_flag_mask_t flag);

/**
 * @brief  Clear one or more QSPI status flags via QUADSPI->fcr.
 * @param  flags  Bitwise OR of clearable QSPI_FLAG_* masks.
 */
void qspi_flag_clear(qspi_flag_mask_t flags);

/** @brief Read the current functional mode from the communication configuration register. */
qspi_fmode_t qspi_fmode_get(void);
/** @brief Test whether any selected QSPI interrupt is both enabled and pending. */
bool qspi_it_flag_get(qspi_it_mask_t it_mask);
/** @brief Clear selected transfer-error, complete, match, and timeout interrupt flags.
 *  The FIFO-threshold interrupt condition follows the FIFO level.
 */
void qspi_it_flag_clear(qspi_it_mask_t it_mask);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_QSPI_H */
