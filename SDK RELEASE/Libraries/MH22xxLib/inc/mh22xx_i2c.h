/**
 * @file    mh22xx_i2c.h
 * @brief   I2C peripheral driver interface for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#ifndef MH22XX_I2C_H
#define MH22XX_I2C_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* Valid I2C peripheral instances */
#define I2C_INSTANCE_VALID(x) (((x) == I2C1) || ((x) == I2C2))

/* I2C SR1/SR2 status flags (bit 28 = 0 -> SR1; bit 28 = 1 -> SR2) */
#define I2C_FLAG_SB       MH_BIT(0U)
#define I2C_FLAG_ADDR     MH_BIT(1U)
#define I2C_FLAG_BTF      MH_BIT(2U)
#define I2C_FLAG_ADD10    MH_BIT(3U)
#define I2C_FLAG_STOPF    MH_BIT(4U)
#define I2C_FLAG_RXNE     MH_BIT(6U)
#define I2C_FLAG_TXE      MH_BIT(7U)
#define I2C_FLAG_BERR     MH_BIT(8U)
#define I2C_FLAG_ARLO     MH_BIT(9U)
#define I2C_FLAG_AF       MH_BIT(10U)
#define I2C_FLAG_OVR      MH_BIT(11U)
#define I2C_FLAG_PECERR   MH_BIT(12U)
#define I2C_FLAG_TIMEOUT  MH_BIT(14U)
#define I2C_FLAG_SMBALERT MH_BIT(15U)

#define I2C_FLAG_MSL      (0x10000000UL | MH_BIT(0U))
#define I2C_FLAG_BUSY     (0x10000000UL | MH_BIT(1U))
#define I2C_FLAG_TRA      (0x10000000UL | MH_BIT(2U))
#define I2C_FLAG_GENCALL  (0x10000000UL | MH_BIT(4U))
#define I2C_FLAG_DUALF    (0x10000000UL | MH_BIT(7U))
typedef uint32_t i2c_flag_mask_t;

/* Combined SR2:SR1 master/slave events */
#define I2C_EVENT_MASTER_MODE_SELECT               (0x00030001UL)
#define I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED (0x00070082UL)
#define I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED    (0x00030002UL)
#define I2C_EVENT_MASTER_BYTE_RECEIVED             (0x00030040UL)
#define I2C_EVENT_MASTER_BYTE_TRANSMITTING         (0x00070080UL)
#define I2C_EVENT_MASTER_BYTE_TRANSMITTED          (0x00070084UL)
#define I2C_EVENT_MASTER_MODE_ADDRESS10               (0x00030008UL)
#define I2C_EVENT_SLAVE_RECEIVER_ADDRESS_MATCHED      (0x00020002UL)
#define I2C_EVENT_SLAVE_TRANSMITTER_ADDRESS_MATCHED   (0x00060082UL)
#define I2C_EVENT_SLAVE_RECEIVER_SECONDADDRESS_MATCHED (0x00820000UL)
#define I2C_EVENT_SLAVE_TRANSMITTER_SECONDADDRESS_MATCHED (0x00860080UL)
#define I2C_EVENT_SLAVE_GENERALCALLADDRESS_MATCHED    (0x00120000UL)
#define I2C_EVENT_SLAVE_BYTE_RECEIVED                 (0x00020040UL)
#define I2C_EVENT_SLAVE_STOP_DETECTED                 (0x00000010UL)
#define I2C_EVENT_SLAVE_BYTE_TRANSMITTED              (0x00060084UL)
#define I2C_EVENT_SLAVE_BYTE_TRANSMITTING             (0x00060080UL)
#define I2C_EVENT_SLAVE_ACK_FAILURE                   (0x00000400UL)
typedef uint32_t i2c_event_t;

/* I2C interrupt masks (in I2C->cr2, combinable with bitwise OR) */
#define I2C_IT_ERR        MH_BIT(8U)
#define I2C_IT_EVT        MH_BIT(9U)
#define I2C_IT_BUF        MH_BIT(10U)
typedef uint32_t i2c_it_mask_t;

#define I2C_FLAG_SR1_ALL_MASK                                                           \
    (I2C_FLAG_SB | I2C_FLAG_ADDR | I2C_FLAG_BTF | I2C_FLAG_ADD10 | I2C_FLAG_STOPF |     \
     I2C_FLAG_RXNE | I2C_FLAG_TXE | I2C_FLAG_BERR | I2C_FLAG_ARLO | I2C_FLAG_AF |       \
     I2C_FLAG_OVR | I2C_FLAG_PECERR | I2C_FLAG_TIMEOUT | I2C_FLAG_SMBALERT)

#define I2C_FLAG_SR2_ALL_MASK                                                           \
    (I2C_FLAG_MSL | I2C_FLAG_BUSY | I2C_FLAG_TRA | I2C_FLAG_GENCALL | I2C_FLAG_DUALF)

#define I2C_FLAG_VALID(x)                                                               \
    ((((x) & 0x10000000UL) != 0UL)                                                      \
         ? ((((x) & 0x0000FFFFUL) != 0UL) && (((x) & ~I2C_FLAG_SR2_ALL_MASK) == 0UL))   \
         : (((x) != 0UL) && (((x) & ~I2C_FLAG_SR1_ALL_MASK) == 0UL)))

#define I2C_EVENT_VALID(x) (((x) != 0UL) && (((x) & ~0x00FFFFFFUL) == 0UL))

#define I2C_IT_VALID(x)                                                                 \
    (((x) != 0UL) && (((x) & ~(I2C_IT_ERR | I2C_IT_EVT | I2C_IT_BUF)) == 0UL))

#define I2C_CLOCK_SPEED_VALID(x) (((x) > 0UL) && ((x) <= 400000UL))

/**
 * @brief I2C protocol operating mode.
 */
typedef enum {
    I2C_MODE_I2C          = 0x0000U,
    I2C_MODE_SMBUS_DEVICE = 0x0002U,
    I2C_MODE_SMBUS_HOST   = 0x000AU
} i2c_mode_t;

/**
 * @brief I2C fast-mode SCL duty cycle.
 */
typedef enum {
    I2C_DUTY_2    = 0x0000U,
    I2C_DUTY_16_9 = 0x4000U
} i2c_duty_t;

/**
 * @brief I2C own address width.
 */
typedef enum {
    I2C_ADDR_7BIT  = 0x4000U,
    I2C_ADDR_10BIT = 0xC000U
} i2c_addr_mode_t;

/**
 * @brief I2C master transfer direction.
 */
typedef enum {
    I2C_DIR_TX = 0U,
    I2C_DIR_RX = 1U
} i2c_dir_t;

#define I2C_MODE_VALID(x)                                                               \
    (((x) == I2C_MODE_I2C) || ((x) == I2C_MODE_SMBUS_DEVICE) ||                         \
     ((x) == I2C_MODE_SMBUS_HOST))

#define I2C_DUTY_VALID(x) (((x) == I2C_DUTY_2) || ((x) == I2C_DUTY_16_9))

#define I2C_ADDR_MODE_VALID(x)                                                          \
    (((x) == I2C_ADDR_7BIT) || ((x) == I2C_ADDR_10BIT))

#define I2C_DIR_VALID(x) (((x) == I2C_DIR_TX) || ((x) == I2C_DIR_RX))

/**
 * @brief I2C initialization configuration structure.
 */
typedef struct {
    uint32_t        clock_speed; /*!< Target SCL clock speed in Hz (<= 400000) */
    i2c_mode_t      mode;        /*!< I2C or SMBus mode */
    i2c_duty_t      duty_cycle;  /*!< Fast-mode duty cycle */
    uint16_t        own_addr1;   /*!< Own 7-bit or 10-bit device address */
    bool            ack_enable;  /*!< Enable automatic acknowledge */
    i2c_addr_mode_t addr_mode;   /*!< 7-bit or 10-bit addressing mode */
} i2c_cfg_t;

/**
 * @brief  Reset the specified I2C peripheral to its default state.
 * @param  i2c  Pointer to I2C instance (I2C1 or I2C2).
 */
void i2c_deinit(i2c_reg_t *i2c);

/**
 * @brief  Fill an i2c_cfg_t structure with default configuration values (100 kHz).
 * @param  cfg  Pointer to the I2C configuration structure.
 */
void i2c_cfg_default(i2c_cfg_t *cfg);

/**
 * @brief  Initialize the specified I2C peripheral timing and addressing according to cfg.
 * @param  i2c  Pointer to I2C instance (I2C1 or I2C2).
 * @param  cfg  Pointer to an initialized i2c_cfg_t structure.
 */
void i2c_init(i2c_reg_t *i2c, const i2c_cfg_t *cfg);

/**
 * @brief  Enable the specified I2C peripheral.
 * @param  i2c  Pointer to I2C instance (I2C1 or I2C2).
 */
void i2c_enable(i2c_reg_t *i2c);

/**
 * @brief  Disable the specified I2C peripheral.
 * @param  i2c  Pointer to I2C instance (I2C1 or I2C2).
 */
void i2c_disable(i2c_reg_t *i2c);

/**
 * @brief  Generate a START (or repeated START) condition on the I2C bus.
 * @param  i2c  Pointer to I2C instance (I2C1 or I2C2).
 */
void i2c_start_generate(i2c_reg_t *i2c);

/** @brief Clear the START request. */
void i2c_start_clear(i2c_reg_t *i2c);

/**
 * @brief  Generate a STOP condition on the I2C bus.
 * @param  i2c  Pointer to I2C instance (I2C1 or I2C2).
 */
void i2c_stop_generate(i2c_reg_t *i2c);

/** @brief Clear the STOP request. */
void i2c_stop_clear(i2c_reg_t *i2c);

/**
 * @brief  Enable ACK generation after byte reception.
 * @param  i2c  Pointer to I2C instance (I2C1 or I2C2).
 */
void i2c_ack_enable(i2c_reg_t *i2c);

/**
 * @brief  Disable ACK generation (send NACK on next received byte).
 * @param  i2c  Pointer to I2C instance (I2C1 or I2C2).
 */
void i2c_ack_disable(i2c_reg_t *i2c);

/**
 * @brief  Assert software reset on the specified I2C peripheral.
 * @param  i2c  Pointer to I2C instance (I2C1 or I2C2).
 */
void i2c_sw_reset_enable(i2c_reg_t *i2c);

/**
 * @brief  Release software reset on the specified I2C peripheral.
 * @param  i2c  Pointer to I2C instance (I2C1 or I2C2).
 */
void i2c_sw_reset_disable(i2c_reg_t *i2c);

/**
 * @brief  Transmit a 7-bit slave address byte with the R/W direction bit.
 * @param  i2c   Pointer to I2C instance (I2C1 or I2C2).
 * @param  addr  8-bit left-aligned slave address (bits 7..1).
 * @param  dir   I2C_DIR_TX or I2C_DIR_RX.
 */
void i2c_7bit_addr_send(i2c_reg_t *i2c, uint8_t addr, i2c_dir_t dir);

/**
 * @brief  Write one data byte to the I2C data register for transmission.
 * @param  i2c   Pointer to I2C instance (I2C1 or I2C2).
 * @param  data  Byte to transmit.
 */
void i2c_data_send(i2c_reg_t *i2c, uint8_t data);

/**
 * @brief  Read one received data byte from the I2C data register.
 * @param  i2c  Pointer to I2C instance (I2C1 or I2C2).
 * @return Received byte.
 */
uint8_t i2c_data_recv(const i2c_reg_t *i2c);

/**
 * @brief  Enable DMA request generation for the specified I2C peripheral.
 * @param  i2c  Pointer to I2C instance (I2C1 or I2C2).
 */
void i2c_dma_enable(i2c_reg_t *i2c);

/**
 * @brief  Disable DMA request generation for the specified I2C peripheral.
 * @param  i2c  Pointer to I2C instance (I2C1 or I2C2).
 */
void i2c_dma_disable(i2c_reg_t *i2c);

/**
 * @brief  Enable one or more I2C interrupt sources.
 * @param  i2c      Pointer to I2C instance (I2C1 or I2C2).
 * @param  it_mask  Bitwise OR of I2C_IT_ERR / I2C_IT_EVT / I2C_IT_BUF.
 */
void i2c_it_enable(i2c_reg_t *i2c, i2c_it_mask_t it_mask);

/**
 * @brief  Disable one or more I2C interrupt sources.
 * @param  i2c      Pointer to I2C instance (I2C1 or I2C2).
 * @param  it_mask  Bitwise OR of I2C_IT_ERR / I2C_IT_EVT / I2C_IT_BUF.
 */
void i2c_it_disable(i2c_reg_t *i2c, i2c_it_mask_t it_mask);

/**
 * @brief  Check whether the combined SR2:SR1 state matches the specified I2C event.
 * @param  i2c    Pointer to I2C instance (I2C1 or I2C2).
 * @param  event  Expected I2C_EVENT_* constant.
 * @return true if all bits of event are set, false otherwise.
 */
bool i2c_event_check(const i2c_reg_t *i2c, i2c_event_t event);

/**
 * @brief  Check whether the specified I2C SR1 or SR2 status flag is set.
 * @param  i2c   Pointer to I2C instance (I2C1 or I2C2).
 * @param  flag  I2C_FLAG_* mask.
 * @return true if the flag is set, false otherwise.
 */
bool i2c_flag_get(const i2c_reg_t *i2c, i2c_flag_mask_t flag);

/**
 * @brief  Clear software-clearable error flags in I2C SR1 (bits 15..8).
 * @param  i2c    Pointer to I2C instance (I2C1 or I2C2).
 * @param  flags  Bitwise OR of clearable I2C_FLAG_* error masks.
 */
void i2c_flag_clear(i2c_reg_t *i2c, i2c_flag_mask_t flags);

/** @brief Shared NACK/PEC byte-position selection. */
typedef enum {
    I2C_RX_POSITION_CURRENT = 0U,
    I2C_RX_POSITION_NEXT
} i2c_rx_position_t;

/** @brief I2C register selector for i2c_reg_read(). */
typedef enum {
    I2C_REG_CR1   = 0x00U,
    I2C_REG_CR2   = 0x04U,
    I2C_REG_OAR1  = 0x08U,
    I2C_REG_OAR2  = 0x0CU,
    I2C_REG_DR    = 0x10U,
    I2C_REG_SR1   = 0x14U,
    I2C_REG_SR2   = 0x18U,
    I2C_REG_CCR   = 0x1CU,
    I2C_REG_TRISE = 0x20U
} i2c_reg_id_t;

#define I2C_REG_ID_VALID(x)                                                             \
    (((x) == I2C_REG_CR1) || ((x) == I2C_REG_CR2) || ((x) == I2C_REG_OAR1) ||           \
     ((x) == I2C_REG_OAR2) || ((x) == I2C_REG_DR) || ((x) == I2C_REG_SR1) ||            \
     ((x) == I2C_REG_SR2) || ((x) == I2C_REG_CCR) || ((x) == I2C_REG_TRISE))

/** @brief Set the secondary 7-bit own address without changing dual-address enable. */
void i2c_own_addr2_set(i2c_reg_t *i2c, uint8_t address);
/** @brief Select the current or next byte for NACK or PEC reception. */
void i2c_receive_position_set(i2c_reg_t *i2c, i2c_rx_position_t position);
/** @brief Assert or release the SMBus alarm output. */
void i2c_smbus_alert_set(i2c_reg_t *i2c, bool asserted);
/** @brief Read the current hardware packet error check value. */
uint8_t i2c_pec_get(const i2c_reg_t *i2c);
/** @brief Read SR1 followed by SR2; this sequence can acknowledge ADDR. */
i2c_event_t i2c_event_get(const i2c_reg_t *i2c);
/** @brief Test enabled interrupt sources selected by their SR1 status flags. */
bool i2c_it_flag_get(const i2c_reg_t *i2c, i2c_flag_mask_t flags);
/** @brief Clear selected software-clearable error interrupt flags. */
void i2c_it_flag_clear(i2c_reg_t *i2c, i2c_flag_mask_t flags);
/** @brief Mark the next DMA reception as the last transfer. */
void i2c_dma_last_enable(i2c_reg_t *i2c);
/** @brief Clear the last-transfer indication. */
void i2c_dma_last_disable(i2c_reg_t *i2c);
/** @brief Enable recognition of the secondary own address. */
void i2c_dual_addr_enable(i2c_reg_t *i2c);
/** @brief Disable recognition of the secondary own address. */
void i2c_dual_addr_disable(i2c_reg_t *i2c);
/** @brief Enable acknowledgement of general-call addresses. */
void i2c_general_call_enable(i2c_reg_t *i2c);
/** @brief Disable acknowledgement of general-call addresses. */
void i2c_general_call_disable(i2c_reg_t *i2c);
/** @brief Allow the I2C peripheral to stretch SCL. */
void i2c_clock_stretch_enable(i2c_reg_t *i2c);
/** @brief Prevent the I2C peripheral from stretching SCL. */
void i2c_clock_stretch_disable(i2c_reg_t *i2c);
/** @brief Request PEC transfer at the selected byte position. */
void i2c_pec_transfer_enable(i2c_reg_t *i2c);
/** @brief Cancel the PEC transfer request. */
void i2c_pec_transfer_disable(i2c_reg_t *i2c);
/** @brief Enable PEC calculation. */
void i2c_pec_enable(i2c_reg_t *i2c);
/** @brief Disable PEC calculation. */
void i2c_pec_disable(i2c_reg_t *i2c);
/** @brief Enable SMBus address resolution. */
void i2c_arp_enable(i2c_reg_t *i2c);
/** @brief Disable SMBus address resolution. */
void i2c_arp_disable(i2c_reg_t *i2c);

/**
 * @brief  Read the raw 16-bit value of the specified I2C register.
 * @param  i2c  Pointer to I2C instance (I2C1 or I2C2).
 * @param  reg  Register identifier (I2C_REG_CR1..I2C_REG_TRISE).
 * @return Raw 16-bit register contents, or 0 for an invalid selector.
 */
uint16_t i2c_reg_read(const i2c_reg_t *i2c, i2c_reg_id_t reg);

/**
 * @brief  Configure the I2C fast-mode SCL duty cycle bit (CCR.DUTY).
 * @param  i2c   Pointer to I2C instance (I2C1 or I2C2).
 * @param  duty  I2C_DUTY_2 or I2C_DUTY_16_9.
 */
void i2c_fast_mode_duty_set(i2c_reg_t *i2c, i2c_duty_t duty);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_I2C_H */
