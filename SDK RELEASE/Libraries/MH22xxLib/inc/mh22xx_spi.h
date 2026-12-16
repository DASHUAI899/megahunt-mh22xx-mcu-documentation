/**
 * @file    mh22xx_spi.h
 * @brief   SPI and I2S peripheral driver interface for MH22xx series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 */

#ifndef MH22XX_SPI_H
#define MH22XX_SPI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* Valid SPI/I2S peripheral instances */
#define SPI_INSTANCE_VALID(x) (((x) == SPI1) || ((x) == SPI2) || ((x) == SPI3))
#define I2S_INSTANCE_VALID(x) (((x) == SPI2) || ((x) == SPI3))

/* SPI/I2S status flags (in SPI->sr, combinable with bitwise OR) */
#define SPI_FLAG_RXNE         MH_BIT(0U)
#define SPI_FLAG_TXE          MH_BIT(1U)
#define I2S_FLAG_CHSIDE       MH_BIT(2U)
#define I2S_FLAG_UDR          MH_BIT(3U)
#define SPI_FLAG_CRCERR       MH_BIT(4U)
#define SPI_FLAG_MODF         MH_BIT(5U)
#define SPI_FLAG_OVR          MH_BIT(6U)
#define SPI_FLAG_BSY          MH_BIT(7U)
typedef uint32_t spi_flag_mask_t;

/* SPI/I2S interrupt masks (in SPI->cr2, combinable with bitwise OR) */
#define SPI_IT_ERR            MH_BIT(5U)
#define SPI_IT_RXNE           MH_BIT(6U)
#define SPI_IT_TXE            MH_BIT(7U)
typedef uint32_t spi_it_mask_t;

/* SPI/I2S DMA request masks (in SPI->cr2, combinable with bitwise OR) */
#define SPI_DMA_RX            MH_BIT(0U)
#define SPI_DMA_TX            MH_BIT(1U)
typedef uint32_t spi_dma_mask_t;

#define SPI_FLAG_VALID(x)                                                               \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(SPI_FLAG_RXNE | SPI_FLAG_TXE | I2S_FLAG_CHSIDE | I2S_FLAG_UDR |          \
               SPI_FLAG_CRCERR | SPI_FLAG_MODF | SPI_FLAG_OVR | SPI_FLAG_BSY)) == 0UL))

#define SPI_IT_VALID(x)                                                                 \
    (((x) != 0UL) && (((x) & ~(SPI_IT_ERR | SPI_IT_RXNE | SPI_IT_TXE)) == 0UL))

#define SPI_DMA_VALID(x)                                                                \
    (((x) != 0UL) && (((x) & ~(SPI_DMA_RX | SPI_DMA_TX)) == 0UL))

/**
 * @brief SPI bus direction mode.
 */
typedef enum {
    SPI_DIR_2LINES_FULL_DUPLEX = 0x0000U,
    SPI_DIR_2LINES_RX_ONLY     = 0x0400U,
    SPI_DIR_1LINE_RX           = 0x8000U,
    SPI_DIR_1LINE_TX           = 0xC000U
} spi_dir_t;

/**
 * @brief SPI master or slave role.
 */
typedef enum {
    SPI_MODE_SLAVE  = 0x0000U,
    SPI_MODE_MASTER = 0x0104U
} spi_mode_t;

/**
 * @brief SPI frame data size.
 */
typedef enum {
    SPI_DATA_SIZE_8B  = 0x0000U,
    SPI_DATA_SIZE_16B = 0x0800U
} spi_data_size_t;

/**
 * @brief SPI clock polarity (CPOL).
 */
typedef enum {
    SPI_CPOL_LOW  = 0x0000U,
    SPI_CPOL_HIGH = 0x0002U
} spi_cpol_t;

/**
 * @brief SPI clock phase (CPHA).
 */
typedef enum {
    SPI_CPHA_1EDGE = 0x0000U,
    SPI_CPHA_2EDGE = 0x0001U
} spi_cpha_t;

/**
 * @brief SPI NSS management mode.
 */
typedef enum {
    SPI_NSS_HARD = 0x0000U,
    SPI_NSS_SOFT = 0x0200U
} spi_nss_t;

/**
 * @brief SPI baud rate prescaler divider.
 */
typedef enum {
    SPI_BAUD_DIV2   = 0x0000U,
    SPI_BAUD_DIV4   = 0x0008U,
    SPI_BAUD_DIV8   = 0x0010U,
    SPI_BAUD_DIV16  = 0x0018U,
    SPI_BAUD_DIV32  = 0x0020U,
    SPI_BAUD_DIV64  = 0x0028U,
    SPI_BAUD_DIV128 = 0x0030U,
    SPI_BAUD_DIV256 = 0x0038U
} spi_baud_div_t;

/**
 * @brief SPI bit transmission order.
 */
typedef enum {
    SPI_FIRST_BIT_MSB = 0x0000U,
    SPI_FIRST_BIT_LSB = 0x0080U
} spi_first_bit_t;

#define SPI_DIR_VALID(x)                                                                \
    (((x) == SPI_DIR_2LINES_FULL_DUPLEX) || ((x) == SPI_DIR_2LINES_RX_ONLY) ||          \
     ((x) == SPI_DIR_1LINE_RX) || ((x) == SPI_DIR_1LINE_TX))

#define SPI_MODE_VALID(x) (((x) == SPI_MODE_SLAVE) || ((x) == SPI_MODE_MASTER))

#define SPI_DATA_SIZE_VALID(x)                                                          \
    (((x) == SPI_DATA_SIZE_8B) || ((x) == SPI_DATA_SIZE_16B))

#define SPI_CPOL_VALID(x) (((x) == SPI_CPOL_LOW) || ((x) == SPI_CPOL_HIGH))

#define SPI_CPHA_VALID(x) (((x) == SPI_CPHA_1EDGE) || ((x) == SPI_CPHA_2EDGE))

#define SPI_NSS_VALID(x) (((x) == SPI_NSS_HARD) || ((x) == SPI_NSS_SOFT))

#define SPI_BAUD_DIV_VALID(x)                                                           \
    (((x) == SPI_BAUD_DIV2) || ((x) == SPI_BAUD_DIV4) || ((x) == SPI_BAUD_DIV8) ||      \
     ((x) == SPI_BAUD_DIV16) || ((x) == SPI_BAUD_DIV32) || ((x) == SPI_BAUD_DIV64) ||   \
     ((x) == SPI_BAUD_DIV128) || ((x) == SPI_BAUD_DIV256))

#define SPI_FIRST_BIT_VALID(x)                                                          \
    (((x) == SPI_FIRST_BIT_MSB) || ((x) == SPI_FIRST_BIT_LSB))

/**
 * @brief SPI initialization configuration structure.
 */
typedef struct {
    spi_dir_t       dir;       /*!< Bus direction mode */
    spi_mode_t      mode;      /*!< Master or slave mode */
    spi_data_size_t data_size; /*!< 8-bit or 16-bit frame size */
    spi_cpol_t      cpol;      /*!< Clock polarity */
    spi_cpha_t      cpha;      /*!< Clock phase */
    spi_nss_t       nss;       /*!< Hardware or software NSS management */
    spi_baud_div_t  baud_div;  /*!< Master clock prescaler */
    spi_first_bit_t first_bit; /*!< MSB or LSB first */
    uint16_t        crc_poly;  /*!< CRC polynomial */
} spi_cfg_t;

/**
 * @brief I2S operating role.
 */
typedef enum {
    I2S_MODE_SLAVE_TX  = 0x0000U,
    I2S_MODE_SLAVE_RX  = 0x0100U,
    I2S_MODE_MASTER_TX = 0x0200U,
    I2S_MODE_MASTER_RX = 0x0300U
} i2s_mode_t;

/**
 * @brief I2S audio protocol standard.
 */
typedef enum {
    I2S_STD_PHILIPS   = 0x0000U,
    I2S_STD_MSB       = 0x0010U,
    I2S_STD_LSB       = 0x0020U,
    I2S_STD_PCM_SHORT = 0x0030U,
    I2S_STD_PCM_LONG  = 0x00B0U
} i2s_std_t;

/**
 * @brief I2S data length and channel frame format.
 */
typedef enum {
    I2S_DATA_16B     = 0x0000U,
    I2S_DATA_16B_EXT = 0x0001U,
    I2S_DATA_24B     = 0x0003U,
    I2S_DATA_32B     = 0x0005U
} i2s_data_fmt_t;

/**
 * @brief I2S steady-state clock polarity.
 */
typedef enum {
    I2S_CPOL_LOW  = 0x0000U,
    I2S_CPOL_HIGH = 0x0008U
} i2s_cpol_t;

#define I2S_MODE_VALID(x)                                                               \
    (((x) == I2S_MODE_SLAVE_TX) || ((x) == I2S_MODE_SLAVE_RX) ||                        \
     ((x) == I2S_MODE_MASTER_TX) || ((x) == I2S_MODE_MASTER_RX))

#define I2S_STD_VALID(x)                                                                \
    (((x) == I2S_STD_PHILIPS) || ((x) == I2S_STD_MSB) || ((x) == I2S_STD_LSB) ||        \
     ((x) == I2S_STD_PCM_SHORT) || ((x) == I2S_STD_PCM_LONG))

#define I2S_DATA_FMT_VALID(x)                                                           \
    (((x) == I2S_DATA_16B) || ((x) == I2S_DATA_16B_EXT) || ((x) == I2S_DATA_24B) ||     \
     ((x) == I2S_DATA_32B))

#define I2S_CPOL_VALID(x) (((x) == I2S_CPOL_LOW) || ((x) == I2S_CPOL_HIGH))

/**
 * @brief I2S initialization configuration structure.
 */
typedef struct {
    i2s_mode_t     mode;        /*!< I2S master/slave TX/RX mode */
    i2s_std_t      standard;    /*!< Audio protocol standard */
    i2s_data_fmt_t data_format; /*!< Sample width and channel length */
    bool           mclk_output; /*!< Enable master clock (MCK) output */
    uint32_t       audio_freq;  /*!< Target audio sampling frequency in Hz */
    i2s_cpol_t     cpol;        /*!< Clock polarity */
} i2s_cfg_t;

/**
 * @brief  Reset the specified SPI/I2S peripheral to its default state.
 * @param  spi  Pointer to SPI instance (SPI1..SPI3).
 */
void spi_deinit(spi_reg_t *spi);

/**
 * @brief  Fill a spi_cfg_t structure with default configuration values.
 * @param  cfg  Pointer to the SPI configuration structure.
 */
void spi_cfg_default(spi_cfg_t *cfg);

/**
 * @brief  Initialize the specified SPI peripheral according to cfg.
 * @param  spi  Pointer to SPI instance (SPI1..SPI3).
 * @param  cfg  Pointer to an initialized spi_cfg_t structure.
 */
void spi_init(spi_reg_t *spi, const spi_cfg_t *cfg);

/**
 * @brief  Enable the specified SPI peripheral.
 * @param  spi  Pointer to SPI instance (SPI1..SPI3).
 */
void spi_enable(spi_reg_t *spi);

/**
 * @brief  Disable the specified SPI peripheral.
 * @param  spi  Pointer to SPI instance (SPI1..SPI3).
 */
void spi_disable(spi_reg_t *spi);

/**
 * @brief  Write one 8-bit or 16-bit data frame to the SPI data register.
 * @param  spi   Pointer to SPI instance (SPI1..SPI3).
 * @param  data  Data value to transmit.
 */
void spi_data_send(spi_reg_t *spi, uint16_t data);

/**
 * @brief  Read the most recently received data frame from the SPI data register.
 * @param  spi  Pointer to SPI instance (SPI1..SPI3).
 * @return Received 8-bit or 16-bit data value.
 */
uint16_t spi_data_recv(const spi_reg_t *spi);

/**
 * @brief  Switch the SPI data frame size between 8-bit and 16-bit.
 * @param  spi   Pointer to SPI instance (SPI1..SPI3).
 * @param  size  SPI_DATA_SIZE_8B or SPI_DATA_SIZE_16B.
 */
void spi_data_size_set(spi_reg_t *spi, spi_data_size_t size);

/**
 * @brief  Drive the internal software NSS bit (SSI) high or low.
 * @param  spi   Pointer to SPI instance (SPI1..SPI3).
 * @param  high  true to set SSI high, false to clear SSI low.
 */
void spi_nss_internal_set(spi_reg_t *spi, bool high);

/**
 * @brief  Enable hardware NSS output (SSOE) in master mode.
 * @param  spi  Pointer to SPI instance (SPI1..SPI3).
 */
void spi_ssoe_enable(spi_reg_t *spi);

/**
 * @brief  Disable hardware NSS output (SSOE).
 * @param  spi  Pointer to SPI instance (SPI1..SPI3).
 */
void spi_ssoe_disable(spi_reg_t *spi);

/**
 * @brief  Enable SPI/I2S DMA requests for RX and/or TX.
 * @param  spi       Pointer to SPI instance (SPI1..SPI3).
 * @param  dma_mask  Bitwise OR of SPI_DMA_RX / SPI_DMA_TX.
 */
void spi_dma_enable(spi_reg_t *spi, spi_dma_mask_t dma_mask);

/**
 * @brief  Disable SPI/I2S DMA requests for RX and/or TX.
 * @param  spi       Pointer to SPI instance (SPI1..SPI3).
 * @param  dma_mask  Bitwise OR of SPI_DMA_RX / SPI_DMA_TX.
 */
void spi_dma_disable(spi_reg_t *spi, spi_dma_mask_t dma_mask);

/**
 * @brief  Enable one or more SPI/I2S interrupt sources.
 * @param  spi      Pointer to SPI instance (SPI1..SPI3).
 * @param  it_mask  Bitwise OR of SPI_IT_ERR / SPI_IT_RXNE / SPI_IT_TXE.
 */
void spi_it_enable(spi_reg_t *spi, spi_it_mask_t it_mask);

/**
 * @brief  Disable one or more SPI/I2S interrupt sources.
 * @param  spi      Pointer to SPI instance (SPI1..SPI3).
 * @param  it_mask  Bitwise OR of SPI_IT_ERR / SPI_IT_RXNE / SPI_IT_TXE.
 */
void spi_it_disable(spi_reg_t *spi, spi_it_mask_t it_mask);

/**
 * @brief  Check whether the specified SPI/I2S status flag is set.
 * @param  spi   Pointer to SPI instance (SPI1..SPI3).
 * @param  flag  SPI_FLAG_* or I2S_FLAG_* mask.
 * @return true if the flag is set, false otherwise.
 */
bool spi_flag_get(const spi_reg_t *spi, spi_flag_mask_t flag);

/**
 * @brief  Clear software-clearable SPI status flags (such as SPI_FLAG_CRCERR).
 * @param  spi    Pointer to SPI instance (SPI1..SPI3).
 * @param  flags  Bitwise OR of SPI_FLAG_* masks to clear.
 */
void spi_flag_clear(spi_reg_t *spi, spi_flag_mask_t flags);

/**
 * @brief  Fill an i2s_cfg_t structure with default configuration values.
 * @param  cfg  Pointer to the I2S configuration structure.
 */
void i2s_cfg_default(i2s_cfg_t *cfg);

/**
 * @brief  Initialize the specified SPI peripheral in I2S audio mode.
 * @param  spi  Pointer to SPI instance supporting I2S (SPI2 or SPI3).
 * @param  cfg  Pointer to an initialized i2s_cfg_t structure.
 */
void i2s_init(spi_reg_t *spi, const i2s_cfg_t *cfg);

/**
 * @brief  Enable the specified I2S peripheral.
 * @param  spi  Pointer to SPI instance supporting I2S (SPI2 or SPI3).
 */
void i2s_enable(spi_reg_t *spi);

/**
 * @brief  Disable the specified I2S peripheral.
 * @param  spi  Pointer to SPI instance supporting I2S (SPI2 or SPI3).
 */
void i2s_disable(spi_reg_t *spi);

/** @brief Set the direction of a configured single-wire SPI transfer. */
void spi_bidirectional_dir_set(spi_reg_t *spi, spi_dir_t direction);
/** @brief Enable hardware CRC calculation while SPI is disabled. */
void spi_crc_enable(spi_reg_t *spi);
/** @brief Disable hardware CRC calculation while SPI is disabled. */
void spi_crc_disable(spi_reg_t *spi);
/** @brief Schedule the CRC phase after the current SPI data frame. */
void spi_crc_transmit(spi_reg_t *spi);
/** @brief Read the local CRC result for the selected SPI data path. */
uint16_t spi_crc_get(const spi_reg_t *spi, bool transmit);
/** @brief Read the SPI CRC polynomial. */
uint16_t spi_crc_polynomial_get(const spi_reg_t *spi);
/** @brief Test enabled RXNE, TXE, or error interrupt conditions in SPI or I2S mode. */
bool spi_it_flag_get(const spi_reg_t *spi, spi_it_mask_t it_mask);

/**
 * @brief  Clear software-clearable SPI interrupt pending bits (SPI_FLAG_CRCERR).
 * @param  spi    Pointer to SPI instance (SPI1..SPI3).
 * @param  flags  Clearable error flag mask (SPI_FLAG_CRCERR).
 */
void spi_it_flag_clear(spi_reg_t *spi, spi_flag_mask_t flags);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_SPI_H */
