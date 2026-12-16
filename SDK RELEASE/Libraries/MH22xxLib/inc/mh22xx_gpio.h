/**
 * @file    mh22xx_gpio.h
 * @brief   GPIO and AFIO peripheral driver interface for MH22xx series MCUs.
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

#ifndef MH22XX_GPIO_H
#define MH22XX_GPIO_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* Valid GPIO peripheral instances */
#define GPIO_INSTANCE_VALID(x)                                                          \
    (((x) == GPIOA) || ((x) == GPIOB) || ((x) == GPIOC) || ((x) == GPIOD) ||            \
     ((x) == GPIOE) || ((x) == GPIOF) || ((x) == GPIOG))

/* GPIO pin bitmasks (combinable with bitwise OR) */
#define GPIO_PIN_0                  (0x0001U)
#define GPIO_PIN_1                  (0x0002U)
#define GPIO_PIN_2                  (0x0004U)
#define GPIO_PIN_3                  (0x0008U)
#define GPIO_PIN_4                  (0x0010U)
#define GPIO_PIN_5                  (0x0020U)
#define GPIO_PIN_6                  (0x0040U)
#define GPIO_PIN_7                  (0x0080U)
#define GPIO_PIN_8                  (0x0100U)
#define GPIO_PIN_9                  (0x0200U)
#define GPIO_PIN_10                 (0x0400U)
#define GPIO_PIN_11                 (0x0800U)
#define GPIO_PIN_12                 (0x1000U)
#define GPIO_PIN_13                 (0x2000U)
#define GPIO_PIN_14                 (0x4000U)
#define GPIO_PIN_15                 (0x8000U)
#define GPIO_PIN_ALL                (0xFFFFU)
typedef uint16_t gpio_pin_mask_t;
#define GPIO_PIN_VALID(x)           ((x) != 0U)

/**
 * @brief Port source selection for EXTI and EVENTOUT routing.
 */
typedef enum {
    GPIO_PORT_SRC_A = 0x00U,
    GPIO_PORT_SRC_B = 0x01U,
    GPIO_PORT_SRC_C = 0x02U,
    GPIO_PORT_SRC_D = 0x03U,
    GPIO_PORT_SRC_E = 0x04U,
    GPIO_PORT_SRC_F = 0x05U,
    GPIO_PORT_SRC_G = 0x06U
} gpio_port_src_t;

#define GPIO_PORT_SRC_VALID(x)      ((uint32_t)(x) <= (uint32_t)GPIO_PORT_SRC_G)
#define GPIO_PIN_SRC_VALID(x)       ((x) <= 15U)

/* AFIO remap constants */
#define GPIO_REMAP_SPI1             (0x00000001UL)
#define GPIO_REMAP_I2C1             (0x00000002UL)
#define GPIO_REMAP_USART1           (0x00000004UL)
#define GPIO_REMAP_USART2           (0x00000008UL)
#define GPIO_REMAP_USART3_PARTIAL   (0x00140010UL)
#define GPIO_REMAP_USART3_FULL      (0x00140030UL)
#define GPIO_REMAP_TIM1_PARTIAL     (0x00160040UL)
#define GPIO_REMAP_TIM1_FULL        (0x001600C0UL)
#define GPIO_REMAP_TIM2_PARTIAL1    (0x00180100UL)
#define GPIO_REMAP_TIM2_PARTIAL2    (0x00180200UL)
#define GPIO_REMAP_TIM2_FULL        (0x00180300UL)
#define GPIO_REMAP_TIM3_PARTIAL     (0x001A0800UL)
#define GPIO_REMAP_TIM3_FULL        (0x001A0C00UL)
#define GPIO_REMAP_TIM4             (0x00001000UL)
#define GPIO_REMAP_CAN1_1           (0x001D4000UL)
#define GPIO_REMAP_CAN1_2           (0x001D6000UL)
#define GPIO_REMAP_PD01             (0x00008000UL)
#define GPIO_REMAP_TIM5CH4_LSI      (0x00200001UL)
#define GPIO_REMAP_ADC1_ETRGINJ     (0x00200002UL)
#define GPIO_REMAP_ADC1_ETRGREG     (0x00200004UL)
#define GPIO_REMAP_ADC2_ETRGINJ     (0x00200008UL)
#define GPIO_REMAP_ADC2_ETRGREG     (0x00200010UL)
#define GPIO_REMAP_SWJ_NOJTRST      (0x00300100UL)
#define GPIO_REMAP_SWJ_JTAG_DISABLE (0x00300200UL)
#define GPIO_REMAP_SWJ_DISABLE      (0x00300400UL)
#define GPIO_REMAP_SPI3             (0x00201100UL)
#define GPIO_REMAP_TIM1_DMA         (0x80000010UL)
#define GPIO_REMAP_TIM10            (0x80000040UL)
#define GPIO_REMAP_TIM11            (0x80000080UL)
#define GPIO_REMAP_TIM67_DAC_DMA    (0x80000800UL)
#define GPIO_REMAP_MISC             (0x80002000UL)
#define GPIO_REMAP_FSMC_NADV        (0x80000400UL)
#define GPIO_REMAP_QSPI_AF1         (0xF0000001UL)
#define GPIO_REMAP_QSPI_AF2         (0xF0000002UL)
#define GPIO_REMAP_LCD_AF1          (0xF0000004UL)
#define GPIO_REMAP_LCD_AF2          (0xF0000008UL)
#define GPIO_REMAP_LCD_AF3          (0xF000000CUL)
#define GPIO_REMAP_SDIO_AF1         (0xF0010000UL)
#define GPIO_REMAP_SPI2_AF1         (0xF4000000UL)
#define GPIO_REMAP_SPI3_AF1         (0xF1000000UL)
#define GPIO_REMAP_TIM3_AF1         (0xF0004000UL)
#define GPIO_REMAP_TIM4_AF1         (0xF0001000UL)
#define GPIO_REMAP_TIM5_AF1         (0xF0000400UL)
#define GPIO_REMAP_TIM8_AF1         (0xF0000100UL)
#define GPIO_REMAP_I2C1_AF1         (0xF0100000UL)
#define GPIO_REMAP_I2C2_AF1         (0xF0040000UL)
#define GPIO_REMAP_USART1_AF1       (0xF0400000UL)
#define GPIO_REMAP_UART4_AF1        (0xF0000040UL)
#define GPIO_REMAP_UART4_AF2        (0xF0000080UL)
#define GPIO_REMAP_UART5_AF1        (0xF0000010UL)
#define GPIO_REMAP_UART5_AF2        (0xF0000020UL)
typedef uint32_t gpio_remap_t;

#define GPIO_REMAP_VALID(x)                                                             \
    (((x) == GPIO_REMAP_SPI1) || ((x) == GPIO_REMAP_I2C1) ||                            \
     ((x) == GPIO_REMAP_USART1) || ((x) == GPIO_REMAP_USART2) ||                        \
     ((x) == GPIO_REMAP_USART3_PARTIAL) || ((x) == GPIO_REMAP_USART3_FULL) ||           \
     ((x) == GPIO_REMAP_TIM1_PARTIAL) || ((x) == GPIO_REMAP_TIM1_FULL) ||               \
     ((x) == GPIO_REMAP_TIM2_PARTIAL1) || ((x) == GPIO_REMAP_TIM2_PARTIAL2) ||          \
     ((x) == GPIO_REMAP_TIM2_FULL) || ((x) == GPIO_REMAP_TIM3_PARTIAL) ||               \
     ((x) == GPIO_REMAP_TIM3_FULL) || ((x) == GPIO_REMAP_TIM4) ||                       \
     ((x) == GPIO_REMAP_CAN1_1) || ((x) == GPIO_REMAP_CAN1_2) ||                        \
     ((x) == GPIO_REMAP_PD01) || ((x) == GPIO_REMAP_TIM5CH4_LSI) ||                     \
     ((x) == GPIO_REMAP_ADC1_ETRGINJ) || ((x) == GPIO_REMAP_ADC1_ETRGREG) ||            \
     ((x) == GPIO_REMAP_ADC2_ETRGINJ) || ((x) == GPIO_REMAP_ADC2_ETRGREG) ||            \
     ((x) == GPIO_REMAP_SWJ_NOJTRST) || ((x) == GPIO_REMAP_SWJ_JTAG_DISABLE) ||         \
     ((x) == GPIO_REMAP_SWJ_DISABLE) || ((x) == GPIO_REMAP_SPI3) ||                     \
     ((x) == GPIO_REMAP_TIM1_DMA) || ((x) == GPIO_REMAP_TIM10) ||                       \
     ((x) == GPIO_REMAP_TIM11) || ((x) == GPIO_REMAP_TIM67_DAC_DMA) ||                  \
     ((x) == GPIO_REMAP_MISC) || ((x) == GPIO_REMAP_FSMC_NADV) ||                       \
     ((x) == GPIO_REMAP_QSPI_AF1) || ((x) == GPIO_REMAP_QSPI_AF2) ||                    \
     ((x) == GPIO_REMAP_LCD_AF1) || ((x) == GPIO_REMAP_LCD_AF2) ||                      \
     ((x) == GPIO_REMAP_LCD_AF3) || ((x) == GPIO_REMAP_SDIO_AF1) ||                     \
     ((x) == GPIO_REMAP_SPI2_AF1) || ((x) == GPIO_REMAP_SPI3_AF1) ||                    \
     ((x) == GPIO_REMAP_TIM3_AF1) || ((x) == GPIO_REMAP_TIM4_AF1) ||                    \
     ((x) == GPIO_REMAP_TIM5_AF1) || ((x) == GPIO_REMAP_TIM8_AF1) ||                    \
     ((x) == GPIO_REMAP_I2C1_AF1) || ((x) == GPIO_REMAP_I2C2_AF1) ||                    \
     ((x) == GPIO_REMAP_USART1_AF1) || ((x) == GPIO_REMAP_UART4_AF1) ||                 \
     ((x) == GPIO_REMAP_UART4_AF2) || ((x) == GPIO_REMAP_UART5_AF1) ||                  \
     ((x) == GPIO_REMAP_UART5_AF2))

/**
 * @brief GPIO output drive speed.
 */
typedef enum {
    GPIO_SPEED_10MHZ = 1U,
    GPIO_SPEED_2MHZ  = 2U,
    GPIO_SPEED_50MHZ = 3U
} gpio_speed_t;

#define GPIO_SPEED_VALID(x)                                                             \
    (((x) == GPIO_SPEED_10MHZ) || ((x) == GPIO_SPEED_2MHZ) || ((x) == GPIO_SPEED_50MHZ))

/**
 * @brief GPIO pin operating mode.
 */
typedef enum {
    GPIO_MODE_AIN         = 0x00U, /*!< Analog input */
    GPIO_MODE_IN_FLOATING = 0x04U, /*!< Floating input */
    GPIO_MODE_IN_PD       = 0x28U, /*!< Input with pull-down */
    GPIO_MODE_IN_PU       = 0x48U, /*!< Input with pull-up */
    GPIO_MODE_OUT_OD      = 0x14U, /*!< General purpose open-drain output */
    GPIO_MODE_OUT_PP      = 0x10U, /*!< General purpose push-pull output */
    GPIO_MODE_AF_OD       = 0x1CU, /*!< Alternate function open-drain output */
    GPIO_MODE_AF_PP       = 0x18U  /*!< Alternate function push-pull output */
} gpio_mode_t;

#define GPIO_MODE_VALID(x)                                                              \
    (((x) == GPIO_MODE_AIN) || ((x) == GPIO_MODE_IN_FLOATING) ||                        \
     ((x) == GPIO_MODE_IN_PD) || ((x) == GPIO_MODE_IN_PU) ||                            \
     ((x) == GPIO_MODE_OUT_OD) || ((x) == GPIO_MODE_OUT_PP) ||                          \
     ((x) == GPIO_MODE_AF_OD) || ((x) == GPIO_MODE_AF_PP))

/**
 * @brief GPIO port initialization configuration structure.
 */
typedef struct {
    gpio_pin_mask_t pins;  /*!< Bitmask of GPIO_PIN_0..GPIO_PIN_15 */
    gpio_speed_t    speed; /*!< Output slew rate (applicable to output modes) */
    gpio_mode_t     mode;  /*!< Operating mode */
} gpio_cfg_t;

/**
 * @brief  Reset the specified GPIO port registers to their default values.
 * @param  gpio  Pointer to GPIO port (GPIOA..GPIOG).
 */
void gpio_deinit(gpio_reg_t *gpio);

/**
 * @brief  Reset the AFIO peripheral registers to their default values.
 */
void gpio_afio_deinit(void);

/**
 * @brief  Fill a gpio_cfg_t structure with default configuration values.
 * @param  cfg  Pointer to the GPIO configuration structure.
 */
void gpio_cfg_default(gpio_cfg_t *cfg);

/**
 * @brief  Initialize one or more pins of a GPIO port according to cfg.
 * @param  gpio  Pointer to GPIO port (GPIOA..GPIOG).
 * @param  cfg   Pointer to an initialized gpio_cfg_t structure.
 */
void gpio_init(gpio_reg_t *gpio, const gpio_cfg_t *cfg);

/**
 * @brief  Read the logic input state of the specified GPIO pin.
 * @param  gpio  Pointer to GPIO port (GPIOA..GPIOG).
 * @param  pin   Single GPIO_PIN_x bitmask.
 * @return true if the pin is high, false if low.
 */
bool gpio_pin_read(const gpio_reg_t *gpio, gpio_pin_mask_t pin);

/**
 * @brief  Read the 16-bit input data register (IDR) of a GPIO port.
 * @param  gpio  Pointer to GPIO port (GPIOA..GPIOG).
 * @return 16-bit port input state.
 */
uint16_t gpio_port_read(const gpio_reg_t *gpio);

/**
 * @brief  Read the output latch state (ODR) of the specified GPIO pin.
 * @param  gpio  Pointer to GPIO port (GPIOA..GPIOG).
 * @param  pin   Single GPIO_PIN_x bitmask.
 * @return true if the output bit is high, false if low.
 */
bool gpio_output_pin_read(const gpio_reg_t *gpio, gpio_pin_mask_t pin);

/**
 * @brief  Read the 16-bit output data register (ODR) of a GPIO port.
 * @param  gpio  Pointer to GPIO port (GPIOA..GPIOG).
 * @return 16-bit port output state.
 */
uint16_t gpio_output_port_read(const gpio_reg_t *gpio);

/**
 * @brief  Atomically set one or more GPIO output pins high via BSRR.
 * @param  gpio  Pointer to GPIO port (GPIOA..GPIOG).
 * @param  pins  Bitwise OR of GPIO_PIN_x masks.
 */
void gpio_pin_set(gpio_reg_t *gpio, gpio_pin_mask_t pins);

/**
 * @brief  Atomically reset one or more GPIO output pins low via BRR.
 * @param  gpio  Pointer to GPIO port (GPIOA..GPIOG).
 * @param  pins  Bitwise OR of GPIO_PIN_x masks.
 */
void gpio_pin_reset(gpio_reg_t *gpio, gpio_pin_mask_t pins);

/**
 * @brief  Toggle the output state of one or more GPIO pins.
 * @param  gpio  Pointer to GPIO port (GPIOA..GPIOG).
 * @param  pins  Bitwise OR of GPIO_PIN_x masks.
 */
void gpio_pin_toggle(gpio_reg_t *gpio, gpio_pin_mask_t pins);

/**
 * @brief  Drive one or more GPIO pins to the specified logic level.
 * @param  gpio   Pointer to GPIO port (GPIOA..GPIOG).
 * @param  pins   Bitwise OR of GPIO_PIN_x masks.
 * @param  level  true for high, false for low.
 */
void gpio_pin_write(gpio_reg_t *gpio, gpio_pin_mask_t pins, bool level);

/**
 * @brief  Write a 16-bit value directly to the GPIO port output data register.
 * @param  gpio   Pointer to GPIO port (GPIOA..GPIOG).
 * @param  value  16-bit output port value.
 */
void gpio_port_write(gpio_reg_t *gpio, uint16_t value);

/**
 * @brief  Lock the configuration of the specified GPIO pins until the next reset.
 * @param  gpio  Pointer to GPIO port (GPIOA..GPIOG).
 * @param  pins  Bitwise OR of GPIO_PIN_x masks to lock.
 */
void gpio_pin_lock(gpio_reg_t *gpio, gpio_pin_mask_t pins);

/**
 * @brief  Select the GPIO port and pin used for Cortex-M3 EVENTOUT output.
 * @param  port_src  Port source (GPIO_PORT_SRC_A..GPIO_PORT_SRC_G).
 * @param  pin_src   Pin index (0..15).
 */
void gpio_event_output_config(gpio_port_src_t port_src, uint8_t pin_src);

/**
 * @brief  Enable Cortex-M3 EVENTOUT output on the configured pin.
 */
void gpio_event_output_enable(void);

/**
 * @brief  Disable Cortex-M3 EVENTOUT output.
 */
void gpio_event_output_disable(void);

/**
 * @brief  Enable the specified AFIO peripheral pin remapping.
 * @param  remap  Remap constant (GPIO_REMAP_*).
 */
void gpio_remap_enable(gpio_remap_t remap);

/**
 * @brief  Disable the specified AFIO peripheral pin remapping.
 * @param  remap  Remap constant (GPIO_REMAP_*).
 */
void gpio_remap_disable(gpio_remap_t remap);

/**
 * @brief  Route a GPIO port pin to the corresponding EXTI line (0..15).
 * @param  port_src  Port source (GPIO_PORT_SRC_A..GPIO_PORT_SRC_G).
 * @param  pin_src   Pin index (0..15).
 */
void gpio_exti_line_config(gpio_port_src_t port_src, uint8_t pin_src);

#define GPIO_PUPD_INSTANCE_VALID(x) GPIO_INSTANCE_VALID(x)

/** @brief User-selectable GPIO drive strength mode. */
typedef enum {
    GPIO_DS_MODE0 = 0U,
    GPIO_DS_MODE1 = 1U,
    GPIO_DS_MODE2 = 2U,
    GPIO_DS_MODE3 = 3U
} gpio_drive_strength_t;

/** @brief Enable forced pull-up/down on GPIOA through GPIOG. */
void gpio_force_pupd_enable(gpio_reg_t *gpio);
/** @brief Disable forced pull-up/down on GPIOA through GPIOG. */
void gpio_force_pupd_disable(gpio_reg_t *gpio);
/** @brief Force selected pins high through their pull-up resistors. */
void gpio_force_pull_up_config(gpio_reg_t *gpio, gpio_pin_mask_t pins);
/** @brief Force selected pins low through their pull-down resistors. */
void gpio_force_pull_down_config(gpio_reg_t *gpio, gpio_pin_mask_t pins);
/** @brief Select and enable the user GPIO drive-strength mode. */
void gpio_user_ds_set(gpio_drive_strength_t mode);
/** @brief Read the selected user GPIO drive-strength mode. */
gpio_drive_strength_t gpio_user_ds_get(void);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_GPIO_H */
