/**
 * @file    mh22xx_fsmc.h
 * @brief   FSMC (NOR/SRAM) peripheral driver interface for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#ifndef MH22XX_FSMC_H
#define MH22XX_FSMC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/**
 * @brief FSMC Bank 1 NOR/SRAM sub-bank index (offset into BTCR[]).
 */
typedef enum {
    FSMC_BANK1_NORSRAM1 = 0U,
    FSMC_BANK1_NORSRAM2 = 2U,
    FSMC_BANK1_NORSRAM3 = 4U,
    FSMC_BANK1_NORSRAM4 = 6U
} fsmc_norsram_bank_t;

/**
 * @brief External memory type attached to FSMC Bank 1.
 */
typedef enum {
    FSMC_MEM_TYPE_SRAM  = 0x00000000UL,
    FSMC_MEM_TYPE_PSRAM = 0x00000004UL,
    FSMC_MEM_TYPE_NOR   = 0x00000008UL
} fsmc_mem_type_t;

/**
 * @brief FSMC external data bus width.
 */
typedef enum {
    FSMC_MEM_WIDTH_8B  = 0x00000000UL,
    FSMC_MEM_WIDTH_16B = 0x00000010UL
} fsmc_mem_width_t;

/**
 * @brief FSMC asynchronous extended access mode (A..D).
 */
typedef enum {
    FSMC_ACCESS_MODE_A = 0x00000000UL,
    FSMC_ACCESS_MODE_B = 0x10000000UL,
    FSMC_ACCESS_MODE_C = 0x20000000UL,
    FSMC_ACCESS_MODE_D = 0x30000000UL
} fsmc_access_mode_t;

#define FSMC_BANK_VALID(x)                                                              \
    (((x) == FSMC_BANK1_NORSRAM1) || ((x) == FSMC_BANK1_NORSRAM2) ||                    \
     ((x) == FSMC_BANK1_NORSRAM3) || ((x) == FSMC_BANK1_NORSRAM4))

#define FSMC_MEM_TYPE_VALID(x)                                                          \
    (((x) == FSMC_MEM_TYPE_SRAM) || ((x) == FSMC_MEM_TYPE_PSRAM) ||                     \
     ((x) == FSMC_MEM_TYPE_NOR))

#define FSMC_MEM_WIDTH_VALID(x)                                                         \
    (((x) == FSMC_MEM_WIDTH_8B) || ((x) == FSMC_MEM_WIDTH_16B))

#define FSMC_ACCESS_MODE_VALID(x)                                                       \
    (((x) == FSMC_ACCESS_MODE_A) || ((x) == FSMC_ACCESS_MODE_B) ||                      \
     ((x) == FSMC_ACCESS_MODE_C) || ((x) == FSMC_ACCESS_MODE_D))

#define FSMC_TIMING_4BIT_VALID(x) ((x) <= 0x0FUL)
#define FSMC_DATA_SETUP_VALID(x)  ((x) <= 0xFFUL)

/**
 * @brief FSMC NAND Flash bank selection (Bank 2 or Bank 3).
 */
typedef enum {
    FSMC_BANK2_NAND = 0x00000010UL,
    FSMC_BANK3_NAND = 0x00000100UL
} fsmc_nand_bank_t;

/**
 * @brief FSMC bank selection for NAND/PC Card interrupts and status flags.
 */
typedef enum {
    FSMC_IT_BANK2_NAND   = 0x00000010UL,
    FSMC_IT_BANK3_NAND   = 0x00000100UL,
    FSMC_IT_BANK4_PCCARD = 0x00001000UL
} fsmc_it_bank_t;

/**
 * @brief FSMC NAND hardware ECC page size.
 */
typedef enum {
    FSMC_ECC_PAGE_256B  = 0x00000000UL,
    FSMC_ECC_PAGE_512B  = 0x00020000UL,
    FSMC_ECC_PAGE_1024B = 0x00040000UL,
    FSMC_ECC_PAGE_2048B = 0x00060000UL,
    FSMC_ECC_PAGE_4096B = 0x00080000UL,
    FSMC_ECC_PAGE_8192B = 0x000A0000UL
} fsmc_ecc_page_size_t;

/* FSMC NAND/PC Card status flags (in SR2/SR3/SR4, combinable with bitwise OR) */
#define FSMC_FLAG_RISING_EDGE  MH_BIT(0U)
#define FSMC_FLAG_LEVEL        MH_BIT(1U)
#define FSMC_FLAG_FALLING_EDGE MH_BIT(2U)
#define FSMC_FLAG_FEMPT        MH_BIT(6U)
typedef uint32_t fsmc_flag_mask_t;

/* FSMC NAND/PC Card interrupt enable masks (in SR2/SR3/SR4, combinable with bitwise OR) */
#define FSMC_IT_RISING_EDGE    MH_BIT(3U)
#define FSMC_IT_LEVEL          MH_BIT(4U)
#define FSMC_IT_FALLING_EDGE   MH_BIT(5U)
typedef uint32_t fsmc_it_mask_t;

#define FSMC_NAND_BANK_VALID(x)                                                         \
    (((x) == FSMC_BANK2_NAND) || ((x) == FSMC_BANK3_NAND))

#define FSMC_IT_BANK_VALID(x)                                                           \
    (((x) == FSMC_IT_BANK2_NAND) || ((x) == FSMC_IT_BANK3_NAND) ||                      \
     ((x) == FSMC_IT_BANK4_PCCARD))

#define FSMC_ECC_PAGE_SIZE_VALID(x)                                                     \
    (((x) == FSMC_ECC_PAGE_256B) || ((x) == FSMC_ECC_PAGE_512B) ||                      \
     ((x) == FSMC_ECC_PAGE_1024B) || ((x) == FSMC_ECC_PAGE_2048B) ||                    \
     ((x) == FSMC_ECC_PAGE_4096B) || ((x) == FSMC_ECC_PAGE_8192B))

#define FSMC_NAND_TIMING_VALID(x) ((x) <= 0xFFUL)

#define FSMC_FLAG_VALID(x)                                                              \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(FSMC_FLAG_RISING_EDGE | FSMC_FLAG_LEVEL | FSMC_FLAG_FALLING_EDGE |       \
               FSMC_FLAG_FEMPT)) == 0UL))

#define FSMC_FLAG_CLEAR_VALID(x)                                                        \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(FSMC_FLAG_RISING_EDGE | FSMC_FLAG_LEVEL | FSMC_FLAG_FALLING_EDGE)) ==    \
      0UL))

#define FSMC_IT_VALID(x)                                                                \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(FSMC_IT_RISING_EDGE | FSMC_IT_LEVEL | FSMC_IT_FALLING_EDGE)) == 0UL))

/**
 * @brief FSMC NOR/SRAM bus timing configuration structure.
 */
typedef struct {
    uint32_t           address_setup_time; /*!< Address setup duration (0..15 HCLK cycles) */
    uint32_t           address_hold_time;  /*!< Address hold duration (0..15 HCLK cycles) */
    uint32_t           data_setup_time;    /*!< Data setup duration (0..255 HCLK cycles) */
    uint32_t           bus_turn_around;    /*!< Bus turnaround duration (0..15 HCLK cycles) */
    uint32_t           clk_division;       /*!< Synchronous CLK divider (0..15) */
    uint32_t           data_latency;       /*!< Synchronous data latency (0..15) */
    fsmc_access_mode_t access_mode;        /*!< Extended access mode (A..D) */
} fsmc_norsram_timing_cfg_t;

/**
 * @brief FSMC NOR/SRAM bank initialization configuration structure.
 */
typedef struct {
    fsmc_norsram_bank_t              bank;                      /*!< Bank 1 sub-bank (NORSRAM1..4) */
    bool                             data_addr_mux;             /*!< Multiplex address and data bus */
    fsmc_mem_type_t                  mem_type;                  /*!< SRAM, PSRAM, or NOR */
    fsmc_mem_width_t                 mem_width;                 /*!< 8-bit or 16-bit data bus */
    bool                             burst_access;              /*!< Enable synchronous burst read */
    bool                             wait_polarity_high;        /*!< NWAIT active high polarity */
    bool                             wrap_mode;                 /*!< Enable wrapped burst mode */
    bool                             wait_signal_active_during; /*!< NWAIT active during wait state */
    bool                             write_enable;              /*!< Enable write operations */
    bool                             wait_signal_enable;        /*!< Enable NWAIT input */
    bool                             extended_mode;             /*!< Separate read and write timings */
    bool                             write_burst;               /*!< Enable synchronous burst write */
    const fsmc_norsram_timing_cfg_t *read_write_timing;         /*!< Read (or shared R/W) timing */
    const fsmc_norsram_timing_cfg_t *write_timing;              /*!< Write timing (when extended_mode) */
} fsmc_norsram_cfg_t;

/**
 * @brief  Reset the specified FSMC NOR/SRAM bank registers to their default values.
 * @param  bank  FSMC_BANK1_NORSRAM1..FSMC_BANK1_NORSRAM4.
 */
void fsmc_norsram_deinit(fsmc_norsram_bank_t bank);

/**
 * @brief  Fill an fsmc_norsram_cfg_t structure with default configuration values.
 * @param  cfg  Pointer to the FSMC configuration structure.
 */
void fsmc_norsram_cfg_default(fsmc_norsram_cfg_t *cfg);

/**
 * @brief  Initialize an FSMC NOR/SRAM bank and its timing registers according to cfg.
 * @param  cfg  Pointer to an initialized fsmc_norsram_cfg_t structure.
 */
void fsmc_norsram_init(const fsmc_norsram_cfg_t *cfg);

/**
 * @brief  Enable the specified FSMC NOR/SRAM bank (BCR.MBKEN = 1).
 * @param  bank  FSMC_BANK1_NORSRAM1..FSMC_BANK1_NORSRAM4.
 */
void fsmc_norsram_enable(fsmc_norsram_bank_t bank);

/**
 * @brief  Disable the specified FSMC NOR/SRAM bank (BCR.MBKEN = 0).
 * @param  bank  FSMC_BANK1_NORSRAM1..FSMC_BANK1_NORSRAM4.
 */
void fsmc_norsram_disable(fsmc_norsram_bank_t bank);

/**
 * @brief FSMC NAND / PC Card memory space timing configuration structure.
 */
typedef struct {
    uint32_t setup_time;      /*!< Address setup time (0..255 HCLK cycles) */
    uint32_t wait_setup_time; /*!< Wait setup time (0..255 HCLK cycles) */
    uint32_t hold_setup_time; /*!< Hold setup time (0..255 HCLK cycles) */
    uint32_t hiz_setup_time;  /*!< Data bus HiZ setup time (0..255 HCLK cycles) */
} fsmc_nand_pccard_timing_cfg_t;

/**
 * @brief FSMC NAND Flash bank initialization configuration structure.
 */
typedef struct {
    fsmc_nand_bank_t                     bank;             /*!< FSMC_BANK2_NAND or FSMC_BANK3_NAND */
    bool                                 wait_feature;     /*!< Enable NWAIT input feature */
    fsmc_mem_width_t                     mem_width;        /*!< 8-bit or 16-bit data bus */
    bool                                 ecc_enable;       /*!< Enable hardware ECC calculation */
    fsmc_ecc_page_size_t                 ecc_page_size;    /*!< ECC page size (256B..8192B) */
    uint32_t                             tclr_setup_time;  /*!< CLE to RE delay (0..15 HCLK cycles) */
    uint32_t                             tar_setup_time;   /*!< ALE to RE delay (0..15 HCLK cycles) */
    const fsmc_nand_pccard_timing_cfg_t *common_timing;    /*!< Common memory space timing */
    const fsmc_nand_pccard_timing_cfg_t *attribute_timing; /*!< Attribute memory space timing */
} fsmc_nand_cfg_t;

/**
 * @brief FSMC PC Card (Bank 4) initialization configuration structure.
 */
typedef struct {
    bool                                 wait_feature;     /*!< Enable NWAIT input feature */
    uint32_t                             tclr_setup_time;  /*!< CLE to RE delay (0..15 HCLK cycles) */
    uint32_t                             tar_setup_time;   /*!< ALE to RE delay (0..15 HCLK cycles) */
    const fsmc_nand_pccard_timing_cfg_t *common_timing;    /*!< Common memory space timing */
    const fsmc_nand_pccard_timing_cfg_t *attribute_timing; /*!< Attribute memory space timing */
    const fsmc_nand_pccard_timing_cfg_t *io_timing;        /*!< I/O space timing */
} fsmc_pccard_cfg_t;

/**
 * @brief  Fill an fsmc_nand_pccard_timing_cfg_t structure with default timing values (0xFC).
 * @param  cfg  Pointer to the NAND/PC Card timing configuration structure.
 */
void fsmc_nand_pccard_timing_cfg_default(fsmc_nand_pccard_timing_cfg_t *cfg);

/**
 * @brief  Reset the specified FSMC NAND bank registers to their default values.
 * @param  bank  FSMC_BANK2_NAND or FSMC_BANK3_NAND.
 */
void fsmc_nand_deinit(fsmc_nand_bank_t bank);

/**
 * @brief  Fill an fsmc_nand_cfg_t structure with default configuration values.
 * @param  cfg  Pointer to the FSMC NAND configuration structure.
 */
void fsmc_nand_cfg_default(fsmc_nand_cfg_t *cfg);

/**
 * @brief  Initialize an FSMC NAND bank and its common/attribute timing registers.
 * @param  cfg  Pointer to an initialized fsmc_nand_cfg_t structure.
 */
void fsmc_nand_init(const fsmc_nand_cfg_t *cfg);

/**
 * @brief  Enable the specified FSMC NAND bank (PCR.PBKEN = 1).
 * @param  bank  FSMC_BANK2_NAND or FSMC_BANK3_NAND.
 */
void fsmc_nand_enable(fsmc_nand_bank_t bank);

/**
 * @brief  Disable the specified FSMC NAND bank (PCR.PBKEN = 0).
 * @param  bank  FSMC_BANK2_NAND or FSMC_BANK3_NAND.
 */
void fsmc_nand_disable(fsmc_nand_bank_t bank);

/**
 * @brief  Enable hardware ECC computation on the specified FSMC NAND bank (PCR.ECCEN = 1).
 * @param  bank  FSMC_BANK2_NAND or FSMC_BANK3_NAND.
 */
void fsmc_nand_ecc_enable(fsmc_nand_bank_t bank);

/**
 * @brief  Disable hardware ECC computation on the specified FSMC NAND bank (PCR.ECCEN = 0).
 * @param  bank  FSMC_BANK2_NAND or FSMC_BANK3_NAND.
 */
void fsmc_nand_ecc_disable(fsmc_nand_bank_t bank);

/**
 * @brief  Read the computed 32-bit hardware ECC result for the specified NAND bank.
 * @param  bank  FSMC_BANK2_NAND or FSMC_BANK3_NAND.
 * @return 32-bit ECCR2 or ECCR3 register value.
 */
uint32_t fsmc_nand_ecc_get(fsmc_nand_bank_t bank);

/**
 * @brief  Reset the FSMC PC Card (Bank 4) registers to their default values.
 */
void fsmc_pccard_deinit(void);

/**
 * @brief  Fill an fsmc_pccard_cfg_t structure with default configuration values.
 * @param  cfg  Pointer to the FSMC PC Card configuration structure.
 */
void fsmc_pccard_cfg_default(fsmc_pccard_cfg_t *cfg);

/**
 * @brief  Initialize the FSMC PC Card (Bank 4) control and timing registers.
 * @param  cfg  Pointer to an initialized fsmc_pccard_cfg_t structure.
 */
void fsmc_pccard_init(const fsmc_pccard_cfg_t *cfg);

/** @brief  Enable the FSMC PC Card bank (PCR4.PBKEN = 1). */
void fsmc_pccard_enable(void);

/** @brief  Disable the FSMC PC Card bank (PCR4.PBKEN = 0). */
void fsmc_pccard_disable(void);

/**
 * @brief  Enable one or more FSMC NAND/PC Card interrupt sources.
 * @param  bank     FSMC_IT_BANK2_NAND, FSMC_IT_BANK3_NAND, or FSMC_IT_BANK4_PCCARD.
 * @param  it_mask  Bitwise OR of FSMC_IT_* masks.
 */
void fsmc_it_enable(fsmc_it_bank_t bank, fsmc_it_mask_t it_mask);

/**
 * @brief  Disable one or more FSMC NAND/PC Card interrupt sources.
 * @param  bank     FSMC_IT_BANK2_NAND, FSMC_IT_BANK3_NAND, or FSMC_IT_BANK4_PCCARD.
 * @param  it_mask  Bitwise OR of FSMC_IT_* masks.
 */
void fsmc_it_disable(fsmc_it_bank_t bank, fsmc_it_mask_t it_mask);

/**
 * @brief  Check whether the specified FSMC NAND/PC Card status flag is set.
 * @param  bank  FSMC_IT_BANK2_NAND, FSMC_IT_BANK3_NAND, or FSMC_IT_BANK4_PCCARD.
 * @param  flag  FSMC_FLAG_* mask.
 * @return true if set, false otherwise.
 */
bool fsmc_flag_get(fsmc_it_bank_t bank, fsmc_flag_mask_t flag);

/**
 * @brief  Clear one or more software-clearable FSMC NAND/PC Card status flags.
 * @param  bank   FSMC_IT_BANK2_NAND, FSMC_IT_BANK3_NAND, or FSMC_IT_BANK4_PCCARD.
 * @param  flags  Bitwise OR of FSMC_FLAG_RISING_EDGE / LEVEL / FALLING_EDGE.
 */
void fsmc_flag_clear(fsmc_it_bank_t bank, fsmc_flag_mask_t flags);

/**
 * @brief  Check whether the specified FSMC NAND/PC Card interrupt is enabled and pending.
 * @param  bank     FSMC_IT_BANK2_NAND, FSMC_IT_BANK3_NAND, or FSMC_IT_BANK4_PCCARD.
 * @param  it_flag  Single FSMC_IT_* mask.
 * @return true if enabled and pending, false otherwise.
 */
bool fsmc_it_flag_get(fsmc_it_bank_t bank, fsmc_it_mask_t it_flag);

/**
 * @brief  Clear pending status bits corresponding to the specified FSMC interrupts.
 * @param  bank     FSMC_IT_BANK2_NAND, FSMC_IT_BANK3_NAND, or FSMC_IT_BANK4_PCCARD.
 * @param  it_mask  Bitwise OR of FSMC_IT_* masks to clear.
 */
void fsmc_it_flag_clear(fsmc_it_bank_t bank, fsmc_it_mask_t it_mask);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_FSMC_H */
