/**
 * @file    mh22xx_usart.h
 * @brief   USART peripheral driver interface for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#ifndef MH22XX_USART_H
#define MH22XX_USART_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* Valid USART/UART peripheral instances */
#define USART_INSTANCE_VALID(x)                                                         \
    (((x) == USART1) || ((x) == USART2) || ((x) == USART3) || ((x) == UART4) ||         \
     ((x) == UART5))

/* USART status flags (in USART->sr, combinable with bitwise OR) */
#define USART_FLAG_PE   MH_BIT(0U)
#define USART_FLAG_FE   MH_BIT(1U)
#define USART_FLAG_NE   MH_BIT(2U)
#define USART_FLAG_ORE  MH_BIT(3U)
#define USART_FLAG_IDLE MH_BIT(4U)
#define USART_FLAG_RXNE MH_BIT(5U)
#define USART_FLAG_TC   MH_BIT(6U)
#define USART_FLAG_TXE  MH_BIT(7U)
#define USART_FLAG_LBD  MH_BIT(8U)
#define USART_FLAG_CTS  MH_BIT(9U)
typedef uint32_t usart_flag_mask_t;

/* USART interrupt masks (combinable with bitwise OR) */
#define USART_IT_IDLE   MH_BIT(4U)
#define USART_IT_RXNE   MH_BIT(5U)
#define USART_IT_TC     MH_BIT(6U)
#define USART_IT_TXE    MH_BIT(7U)
#define USART_IT_PE     MH_BIT(8U)
#define USART_IT_LBD    MH_BIT(16U) /*!< CR2 bit 6 */
#define USART_IT_ERR    MH_BIT(17U) /*!< CR3 bit 0 */
#define USART_IT_CTS    MH_BIT(18U) /*!< CR3 bit 10 */
typedef uint32_t usart_it_mask_t;

/* USART DMA request masks (in USART->cr3, combinable with bitwise OR) */
#define USART_DMA_RX    MH_BIT(6U)
#define USART_DMA_TX    MH_BIT(7U)
typedef uint32_t usart_dma_mask_t;

#define USART_FLAG_VALID(x)                                                             \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(USART_FLAG_PE | USART_FLAG_FE | USART_FLAG_NE | USART_FLAG_ORE |         \
               USART_FLAG_IDLE | USART_FLAG_RXNE | USART_FLAG_TC | USART_FLAG_TXE |     \
               USART_FLAG_LBD | USART_FLAG_CTS)) == 0UL))

#define USART_IT_VALID(x)                                                               \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(USART_IT_IDLE | USART_IT_RXNE | USART_IT_TC | USART_IT_TXE |             \
               USART_IT_PE | USART_IT_LBD | USART_IT_ERR | USART_IT_CTS)) == 0UL))

#define USART_DMA_VALID(x)                                                              \
    (((x) != 0UL) && (((x) & ~(USART_DMA_RX | USART_DMA_TX)) == 0UL))

/**
 * @brief USART data word length.
 */
typedef enum {
    USART_WORD_LEN_8B = 0U,
    USART_WORD_LEN_9B = 1U
} usart_word_len_t;

/**
 * @brief USART stop bits configuration.
 */
typedef enum {
    USART_STOP_BITS_1   = 0x0000U,
    USART_STOP_BITS_0_5 = 0x1000U,
    USART_STOP_BITS_2   = 0x2000U,
    USART_STOP_BITS_1_5 = 0x3000U
} usart_stop_bits_t;

/**
 * @brief USART parity control.
 */
typedef enum {
    USART_PARITY_NONE = 0x0000U,
    USART_PARITY_EVEN = 0x0400U,
    USART_PARITY_ODD  = 0x0600U
} usart_parity_t;

/**
 * @brief USART transmit/receive direction mode.
 */
typedef enum {
    USART_MODE_RX    = 0x0004U,
    USART_MODE_TX    = 0x0008U,
    USART_MODE_TX_RX = 0x000CU
} usart_mode_t;

/**
 * @brief USART hardware flow control selection.
 */
typedef enum {
    USART_FLOW_NONE    = 0x0000U,
    USART_FLOW_RTS     = 0x0100U,
    USART_FLOW_CTS     = 0x0200U,
    USART_FLOW_RTS_CTS = 0x0300U
} usart_flow_ctrl_t;

#define USART_WORD_LEN_VALID(x)                                                         \
    (((x) == USART_WORD_LEN_8B) || ((x) == USART_WORD_LEN_9B))

#define USART_STOP_BITS_VALID(x)                                                        \
    (((x) == USART_STOP_BITS_1) || ((x) == USART_STOP_BITS_0_5) ||                      \
     ((x) == USART_STOP_BITS_2) || ((x) == USART_STOP_BITS_1_5))

#define USART_PARITY_VALID(x)                                                           \
    (((x) == USART_PARITY_NONE) || ((x) == USART_PARITY_EVEN) ||                        \
     ((x) == USART_PARITY_ODD))

#define USART_MODE_VALID(x)                                                             \
    (((x) == USART_MODE_RX) || ((x) == USART_MODE_TX) || ((x) == USART_MODE_TX_RX))

#define USART_FLOW_CTRL_VALID(x)                                                        \
    (((x) == USART_FLOW_NONE) || ((x) == USART_FLOW_RTS) || ((x) == USART_FLOW_CTS) ||  \
     ((x) == USART_FLOW_RTS_CTS))

/**
 * @brief USART initialization configuration structure.
 */
typedef struct {
    uint32_t          baudrate;  /*!< Communication baud rate in bps */
    usart_word_len_t  word_len;  /*!< Frame word length */
    usart_stop_bits_t stop_bits; /*!< Number of stop bits */
    usart_parity_t    parity;    /*!< Parity mode */
    usart_mode_t      mode;      /*!< RX, TX, or TX/RX mode */
    usart_flow_ctrl_t flow_ctrl; /*!< Hardware flow control */
} usart_cfg_t;

/**
 * @brief  Reset the specified USART/UART peripheral to its default state.
 * @param  usart  Pointer to USART instance (USART1..USART3, UART4..UART5).
 */
void usart_deinit(usart_reg_t *usart);

/**
 * @brief  Fill a usart_cfg_t structure with default configuration values (115200 8N1).
 * @param  cfg  Pointer to the USART configuration structure.
 */
void usart_cfg_default(usart_cfg_t *cfg);

/**
 * @brief  Initialize the specified USART/UART peripheral according to cfg.
 * @param  usart  Pointer to USART instance (USART1..USART3, UART4..UART5).
 * @param  cfg    Pointer to an initialized usart_cfg_t structure.
 */
void usart_init(usart_reg_t *usart, const usart_cfg_t *cfg);

/**
 * @brief  Compute and program the baud rate register (BRR) for the current APB clock.
 * @param  usart     Pointer to USART instance (USART1..USART3, UART4..UART5).
 * @param  baudrate  Target baud rate in bps (must be > 0).
 */
void usart_baudrate_set(usart_reg_t *usart, uint32_t baudrate);

/**
 * @brief  Enable the specified USART/UART peripheral.
 * @param  usart  Pointer to USART instance (USART1..USART3, UART4..UART5).
 */
void usart_enable(usart_reg_t *usart);

/**
 * @brief  Disable the specified USART/UART peripheral.
 * @param  usart  Pointer to USART instance (USART1..USART3, UART4..UART5).
 */
void usart_disable(usart_reg_t *usart);

/**
 * @brief  Write one 8-bit or 9-bit data frame to the transmit data register.
 * @param  usart  Pointer to USART instance (USART1..USART3, UART4..UART5).
 * @param  data   Data value to transmit (bits 8..0 used).
 */
void usart_data_send(usart_reg_t *usart, uint16_t data);

/**
 * @brief  Read the most recently received 8-bit or 9-bit data frame.
 * @param  usart  Pointer to USART instance (USART1..USART3, UART4..UART5).
 * @return Received data word (bits 8..0).
 */
uint16_t usart_data_recv(const usart_reg_t *usart);

/**
 * @brief  Enable DMA request generation for RX and/or TX.
 * @param  usart     Pointer to USART instance (USART1..USART3, UART4..UART5).
 * @param  dma_mask  Bitwise OR of USART_DMA_RX / USART_DMA_TX.
 */
void usart_dma_enable(usart_reg_t *usart, usart_dma_mask_t dma_mask);

/**
 * @brief  Disable DMA request generation for RX and/or TX.
 * @param  usart     Pointer to USART instance (USART1..USART3, UART4..UART5).
 * @param  dma_mask  Bitwise OR of USART_DMA_RX / USART_DMA_TX.
 */
void usart_dma_disable(usart_reg_t *usart, usart_dma_mask_t dma_mask);

/**
 * @brief  Enable one or more USART interrupt sources.
 * @param  usart    Pointer to USART instance (USART1..USART3, UART4..UART5).
 * @param  it_mask  Bitwise OR of USART_IT_* masks.
 */
void usart_it_enable(usart_reg_t *usart, usart_it_mask_t it_mask);

/**
 * @brief  Disable one or more USART interrupt sources.
 * @param  usart    Pointer to USART instance (USART1..USART3, UART4..UART5).
 * @param  it_mask  Bitwise OR of USART_IT_* masks.
 */
void usart_it_disable(usart_reg_t *usart, usart_it_mask_t it_mask);

/**
 * @brief  Check whether the specified USART status flag is set.
 * @param  usart  Pointer to USART instance (USART1..USART3, UART4..UART5).
 * @param  flag   USART_FLAG_* mask.
 * @return true if the flag is set, false otherwise.
 */
bool usart_flag_get(const usart_reg_t *usart, usart_flag_mask_t flag);

/**
 * @brief  Clear one or more software-clearable USART status flags.
 * @param  usart  Pointer to USART instance (USART1..USART3, UART4..UART5).
 * @param  flags  Bitwise OR of USART_FLAG_* masks to clear.
 */
void usart_flag_clear(usart_reg_t *usart, usart_flag_mask_t flags);

/**
 * @brief  Check whether the specified USART interrupt is enabled and pending.
 * @param  usart    Pointer to USART instance (USART1..USART3, UART4..UART5).
 * @param  it_flag  Single USART_IT_* mask.
 * @return true if enabled and pending, false otherwise.
 */
bool usart_it_flag_get(const usart_reg_t *usart, usart_it_mask_t it_flag);

/**
 * @brief  Clear pending status flags corresponding to the specified USART interrupts.
 * @param  usart    Pointer to USART instance (USART1..USART3, UART4..UART5).
 * @param  it_mask  Bitwise OR of USART_IT_* masks to clear.
 */
void usart_it_flag_clear(usart_reg_t *usart, usart_it_mask_t it_mask);

#define USART_SYNC_INSTANCE_VALID(x) (((x) == USART1) || ((x) == USART2) || ((x) == USART3))

/** @brief Synchronous clock output configuration. */
typedef struct {
    bool enable;
    bool idle_high;
    bool second_edge;
    bool last_bit_clock;
} usart_clock_cfg_t;

/** @brief Multiprocessor receiver wakeup source. */
typedef enum {
    USART_WAKEUP_IDLE_LINE = 0U,
    USART_WAKEUP_ADDRESS_MARK
} usart_wakeup_t;

/** @brief LIN break detection length. */
typedef enum {
    USART_LIN_BREAK_10B = 0U,
    USART_LIN_BREAK_11B
} usart_lin_break_t;

/** @brief IrDA power mode. */
typedef enum {
    USART_IRDA_NORMAL_POWER = 0U,
    USART_IRDA_LOW_POWER
} usart_irda_power_t;

/** @brief Initialize the synchronous clock configuration to disabled, idle low, first edge. */
void usart_clock_cfg_default(usart_clock_cfg_t *cfg);
/** @brief Configure the clock output on USART1, USART2, or USART3. */
void usart_clock_config(usart_reg_t *usart, const usart_clock_cfg_t *cfg);
/** @brief Set the four-bit multiprocessor address. */
void usart_address_set(usart_reg_t *usart, uint8_t address);
/** @brief Select idle-line or address-mark receiver wakeup. */
void usart_wakeup_set(usart_reg_t *usart, usart_wakeup_t source);
/** @brief Select 10-bit or 11-bit LIN break detection. */
void usart_lin_break_length_set(usart_reg_t *usart, usart_lin_break_t length);
/** @brief Request transmission of a break character. */
void usart_break_send(usart_reg_t *usart);
/** @brief Set the SmartCard guard time on USART1, USART2, or USART3. */
void usart_guard_time_set(usart_reg_t *usart, uint8_t guard_time);
/** @brief Set the IrDA or SmartCard prescaler field. */
void usart_prescaler_set(usart_reg_t *usart, uint8_t prescaler);
/** @brief Select normal-power or low-power IrDA mode. */
void usart_irda_power_set(usart_reg_t *usart, usart_irda_power_t power);
/** @brief Enter receiver mute mode. */
void usart_receiver_wakeup_enable(usart_reg_t *usart);
/** @brief Leave receiver mute mode. */
void usart_receiver_wakeup_disable(usart_reg_t *usart);
/** @brief Enable LIN mode. */
void usart_lin_enable(usart_reg_t *usart);
/** @brief Disable LIN mode. */
void usart_lin_disable(usart_reg_t *usart);
/** @brief Enable SmartCard mode on USART1 through USART3. */
void usart_smartcard_enable(usart_reg_t *usart);
/** @brief Disable SmartCard mode. */
void usart_smartcard_disable(usart_reg_t *usart);
/** @brief Enable SmartCard NACK on USART1 through USART3. */
void usart_smartcard_nack_enable(usart_reg_t *usart);
/** @brief Disable SmartCard NACK. */
void usart_smartcard_nack_disable(usart_reg_t *usart);
/** @brief Enable single-wire half-duplex mode. */
void usart_half_duplex_enable(usart_reg_t *usart);
/** @brief Disable single-wire half-duplex mode. */
void usart_half_duplex_disable(usart_reg_t *usart);
/** @brief Select 8x oversampling while disabled, then set the baud rate. */
void usart_oversampling8_enable(usart_reg_t *usart);
/** @brief Select 16x oversampling while disabled, then set the baud rate. */
void usart_oversampling8_disable(usart_reg_t *usart);
/** @brief Select single-sample reception. */
void usart_one_bit_sampling_enable(usart_reg_t *usart);
/** @brief Select three-sample reception. */
void usart_one_bit_sampling_disable(usart_reg_t *usart);
/** @brief Enable IrDA mode. */
void usart_irda_enable(usart_reg_t *usart);
/** @brief Disable IrDA mode. */
void usart_irda_disable(usart_reg_t *usart);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_USART_H */
