/**
 * @file    mh22xx_dma.h
 * @brief   DMA peripheral driver interface for MH22xx series MCUs.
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

#ifndef MH22XX_DMA_H
#define MH22XX_DMA_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* Valid DMA channel instances */
#define DMA_CHANNEL_VALID(x)                                                               \
    (((x) == DMA1_CHANNEL1) || ((x) == DMA1_CHANNEL2) || ((x) == DMA1_CHANNEL3) ||         \
     ((x) == DMA1_CHANNEL4) || ((x) == DMA1_CHANNEL5) || ((x) == DMA1_CHANNEL6) ||         \
     ((x) == DMA1_CHANNEL7) || ((x) == DMA2_CHANNEL1) || ((x) == DMA2_CHANNEL2) ||         \
     ((x) == DMA2_CHANNEL3) || ((x) == DMA2_CHANNEL4) || ((x) == DMA2_CHANNEL5))

/* DMA channel interrupt masks (combinable with bitwise OR) */
#define DMA_IT_TC     MH_BIT(1U)
#define DMA_IT_HT     MH_BIT(2U)
#define DMA_IT_TE     MH_BIT(3U)
typedef uint32_t dma_it_mask_t;
#define DMA_IT_VALID(x)                                                                    \
    (((x) != 0UL) && (((x) & ~(DMA_IT_TC | DMA_IT_HT | DMA_IT_TE)) == 0UL))
#define DMA_DIR_VALID(x)       (((x) == DMA_DIR_PERIPH_TO_MEM) || ((x) == DMA_DIR_MEM_TO_PERIPH))
#define DMA_DATA_SIZE_VALID(x) ((uint32_t)(x) <= (uint32_t)DMA_DATA_SIZE_WORD)
#define DMA_MODE_VALID(x)      (((x) == DMA_MODE_NORMAL) || ((x) == DMA_MODE_CIRCULAR))
#define DMA_PRIO_VALID(x)      ((uint32_t)(x) <= (uint32_t)DMA_PRIO_VERY_HIGH)

/* DMA controller status flags (bit 28 selects DMA2 when set, combinable per controller) */
#define DMA1_FLAG_GL1 (0x00000001UL)
#define DMA1_FLAG_TC1 (0x00000002UL)
#define DMA1_FLAG_HT1 (0x00000004UL)
#define DMA1_FLAG_TE1 (0x00000008UL)
#define DMA1_FLAG_GL2 (0x00000010UL)
#define DMA1_FLAG_TC2 (0x00000020UL)
#define DMA1_FLAG_HT2 (0x00000040UL)
#define DMA1_FLAG_TE2 (0x00000080UL)
#define DMA1_FLAG_GL3 (0x00000100UL)
#define DMA1_FLAG_TC3 (0x00000200UL)
#define DMA1_FLAG_HT3 (0x00000400UL)
#define DMA1_FLAG_TE3 (0x00000800UL)
#define DMA1_FLAG_GL4 (0x00001000UL)
#define DMA1_FLAG_TC4 (0x00002000UL)
#define DMA1_FLAG_HT4 (0x00004000UL)
#define DMA1_FLAG_TE4 (0x00008000UL)
#define DMA1_FLAG_GL5 (0x00010000UL)
#define DMA1_FLAG_TC5 (0x00020000UL)
#define DMA1_FLAG_HT5 (0x00040000UL)
#define DMA1_FLAG_TE5 (0x00080000UL)
#define DMA1_FLAG_GL6 (0x00100000UL)
#define DMA1_FLAG_TC6 (0x00200000UL)
#define DMA1_FLAG_HT6 (0x00400000UL)
#define DMA1_FLAG_TE6 (0x00800000UL)
#define DMA1_FLAG_GL7 (0x01000000UL)
#define DMA1_FLAG_TC7 (0x02000000UL)
#define DMA1_FLAG_HT7 (0x04000000UL)
#define DMA1_FLAG_TE7 (0x08000000UL)

#define DMA2_FLAG_GL1 (0x10000001UL)
#define DMA2_FLAG_TC1 (0x10000002UL)
#define DMA2_FLAG_HT1 (0x10000004UL)
#define DMA2_FLAG_TE1 (0x10000008UL)
#define DMA2_FLAG_GL2 (0x10000010UL)
#define DMA2_FLAG_TC2 (0x10000020UL)
#define DMA2_FLAG_HT2 (0x10000040UL)
#define DMA2_FLAG_TE2 (0x10000080UL)
#define DMA2_FLAG_GL3 (0x10000100UL)
#define DMA2_FLAG_TC3 (0x10000200UL)
#define DMA2_FLAG_HT3 (0x10000400UL)
#define DMA2_FLAG_TE3 (0x10000800UL)
#define DMA2_FLAG_GL4 (0x10001000UL)
#define DMA2_FLAG_TC4 (0x10002000UL)
#define DMA2_FLAG_HT4 (0x10004000UL)
#define DMA2_FLAG_TE4 (0x10008000UL)
#define DMA2_FLAG_GL5 (0x10010000UL)
#define DMA2_FLAG_TC5 (0x10020000UL)
#define DMA2_FLAG_HT5 (0x10040000UL)
#define DMA2_FLAG_TE5 (0x10080000UL)
typedef uint32_t dma_flag_mask_t;

/**
 * @brief DMA transfer direction.
 */
typedef enum {
    DMA_DIR_PERIPH_TO_MEM = 0U,
    DMA_DIR_MEM_TO_PERIPH = 1U
} dma_dir_t;

/**
 * @brief DMA transfer element width.
 */
typedef enum {
    DMA_DATA_SIZE_BYTE = 0U,
    DMA_DATA_SIZE_HALF = 1U,
    DMA_DATA_SIZE_WORD = 2U
} dma_data_size_t;

/**
 * @brief DMA channel operating mode.
 */
typedef enum {
    DMA_MODE_NORMAL   = 0U,
    DMA_MODE_CIRCULAR = 1U
} dma_mode_t;

/**
 * @brief DMA channel arbitration priority.
 */
typedef enum {
    DMA_PRIO_LOW       = 0U,
    DMA_PRIO_MEDIUM    = 1U,
    DMA_PRIO_HIGH      = 2U,
    DMA_PRIO_VERY_HIGH = 3U
} dma_prio_t;

/**
 * @brief DMA channel initialization configuration structure.
 */
typedef struct {
    uint32_t        periph_addr; /*!< Peripheral base address */
    uint32_t        mem_addr;    /*!< Memory base address */
    dma_dir_t       dir;         /*!< Transfer direction */
    uint32_t        buffer_size; /*!< Number of data units to transfer (0..65535) */
    bool            periph_inc;  /*!< Increment peripheral address after each transfer */
    bool            mem_inc;     /*!< Increment memory address after each transfer */
    dma_data_size_t periph_size; /*!< Peripheral element width */
    dma_data_size_t mem_size;    /*!< Memory element width */
    dma_mode_t      mode;        /*!< Normal or circular mode */
    dma_prio_t      priority;    /*!< Channel priority level */
    bool            mem_to_mem;  /*!< Enable software-triggered memory-to-memory mode */
} dma_cfg_t;

/**
 * @brief  Reset the specified DMA channel registers and clear its interrupt flags.
 * @param  ch  Pointer to DMA channel (DMA1_CHANNEL1..7 or DMA2_CHANNEL1..5).
 */
void dma_deinit(dma_channel_reg_t *ch);

/**
 * @brief  Fill a dma_cfg_t structure with default configuration values.
 * @param  cfg  Pointer to the DMA configuration structure.
 */
void dma_cfg_default(dma_cfg_t *cfg);

/**
 * @brief  Initialize the specified DMA channel according to cfg.
 * @param  ch   Pointer to DMA channel (DMA1_CHANNEL1..7 or DMA2_CHANNEL1..5).
 * @param  cfg  Pointer to an initialized dma_cfg_t structure.
 */
void dma_init(dma_channel_reg_t *ch, const dma_cfg_t *cfg);

/**
 * @brief  Enable the specified DMA channel.
 * @param  ch  Pointer to DMA channel (DMA1_CHANNEL1..7 or DMA2_CHANNEL1..5).
 */
void dma_enable(dma_channel_reg_t *ch);

/**
 * @brief  Disable the specified DMA channel.
 * @param  ch  Pointer to DMA channel (DMA1_CHANNEL1..7 or DMA2_CHANNEL1..5).
 */
void dma_disable(dma_channel_reg_t *ch);

/**
 * @brief  Set the remaining transfer count of a disabled DMA channel.
 * @param  ch     Pointer to DMA channel (DMA1_CHANNEL1..7 or DMA2_CHANNEL1..5).
 * @param  count  Number of data units to transfer (0..65535).
 */
void dma_data_counter_set(dma_channel_reg_t *ch, uint16_t count);

/**
 * @brief  Read the remaining transfer count of a DMA channel.
 * @param  ch  Pointer to DMA channel (DMA1_CHANNEL1..7 or DMA2_CHANNEL1..5).
 * @return Remaining data units in CNDTR.
 */
uint16_t dma_data_counter_get(const dma_channel_reg_t *ch);

/**
 * @brief  Enable one or more interrupt sources on the specified DMA channel.
 * @param  ch       Pointer to DMA channel (DMA1_CHANNEL1..7 or DMA2_CHANNEL1..5).
 * @param  it_mask  Bitwise OR of DMA_IT_TC / DMA_IT_HT / DMA_IT_TE.
 */
void dma_it_enable(dma_channel_reg_t *ch, dma_it_mask_t it_mask);

/**
 * @brief  Disable one or more interrupt sources on the specified DMA channel.
 * @param  ch       Pointer to DMA channel (DMA1_CHANNEL1..7 or DMA2_CHANNEL1..5).
 * @param  it_mask  Bitwise OR of DMA_IT_TC / DMA_IT_HT / DMA_IT_TE.
 */
void dma_it_disable(dma_channel_reg_t *ch, dma_it_mask_t it_mask);

/**
 * @brief  Check whether the specified DMA controller status flag is set.
 * @param  flag  DMA1_FLAG_* or DMA2_FLAG_* mask.
 * @return true if the flag is set, false otherwise.
 */
bool dma_flag_get(dma_flag_mask_t flag);

/**
 * @brief  Clear one or more DMA controller status flags.
 * @param  flags  Bitwise OR of DMA1_FLAG_* (or DMA2_FLAG_*) masks.
 */
void dma_flag_clear(dma_flag_mask_t flags);

/**
 * @brief  Check whether the specified DMA controller interrupt flag is set.
 * @param  flag  DMA1_FLAG_* or DMA2_FLAG_* mask.
 * @return true if the flag is set, false otherwise.
 */
bool dma_it_flag_get(dma_flag_mask_t flag);

/**
 * @brief  Clear one or more DMA controller interrupt flags.
 * @param  flags  Bitwise OR of DMA1_FLAG_* (or DMA2_FLAG_*) masks.
 */
void dma_it_flag_clear(dma_flag_mask_t flags);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_DMA_H */
