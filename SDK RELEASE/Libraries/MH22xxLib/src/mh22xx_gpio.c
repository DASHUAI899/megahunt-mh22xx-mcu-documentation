/**
 * @file    mh22xx_gpio.c
 * @brief   GPIO and AFIO peripheral driver implementation for MH22xx series MCUs.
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

#include "mh22xx_gpio.h"
#include "mh22xx_rcc.h"

#define GPIO_PUPD_ENABLE_KEY       (0xA5A5A5A5UL)
#define GPIO_PUPD_DOWN_POS         (16U)
#define SYSCFG_CR3_KEY_MASK        (0xFFFF0000UL)
#define SYSCFG_CR3_KEY             (0xA55A0000UL)
#define SYSCFG_CR3_GPIO_DS_POS     (5U)
#define SYSCFG_CR3_GPIO_DS_MASK    (0x03UL << SYSCFG_CR3_GPIO_DS_POS)
#define SYSCFG_CR3_GPIO_DS_EN_MASK MH_BIT(7U)

#define AFIO_EVCR_PORT_POS      (4U)
#define AFIO_EVCR_PIN_MASK      (0x0FUL)
#define AFIO_EVCR_PORT_PIN_MASK (0xFFFFFF80UL)
#define AFIO_EVCR_EVOE_MASK     MH_BIT(7U)

#define AFIO_REMAP_POS_POS      (16U)
#define AFIO_REMAP_POS_MASK     (0x000F0000UL)
#define AFIO_REMAP_LOC_MASK     (0x00200000UL)
#define AFIO_REMAP_NUMBITS_MASK (0x00100000UL)
#define AFIO_REMAP_LSB_MASK     (0x0000FFFFUL)
#define AFIO_REMAP_MAPR2_TAG    (0x80000000UL)
#define AFIO_REMAP_MAPR3_TAG    (0xF0000000UL)
#define AFIO_MAPR3_FIELD_MASK   (0x03UL)
#define AFIO_MAPR3_FIELD_WIDTH  (2UL)
#define AFIO_MAPR3_MAX_BIT      (28UL)
#define AFIO_SWJ_CFG_MASK       (0xF0FFFFFFUL)

#define GPIO_MODE_CFG_MASK      (0x0FUL)
#define GPIO_MODE_OUTPUT_BIT    (0x10UL)
#define GPIO_CRL_PINS_MASK      (0x00FFU)
#define GPIO_CRH_PINS_MASK      (0xFF00U)
#define GPIO_CR_PIN_WIDTH       (4UL)
#define GPIO_CR_PIN_MASK        (0x0FUL)
#define GPIO_HALF_PORT_PINS     (8UL)
#define GPIO_LCKR_LCKK_MASK     MH_BIT(16U)
#define GPIO_PIN_INDEX_MAX      (15U)

#define AFIO_EXTICR_SHIFT_WIDTH (4UL)
#define AFIO_EXTICR_FIELD_MASK  (0x0FUL)
#define AFIO_EXTICR_INDEX_MASK  (0x03U)

static void gpio_remap_apply(gpio_remap_t remap, bool enable)
{
    uint32_t reg_val;
    uint32_t pos_mask;
    uint32_t lsb;
    uint32_t loc_shift;

    MH_ASSERT(GPIO_REMAP_VALID(remap));

    if ((remap & AFIO_REMAP_MAPR3_TAG) == AFIO_REMAP_MAPR3_TAG) {
        uint32_t shift = 0UL;
        uint32_t i;
        for (i = 0UL; i < AFIO_MAPR3_MAX_BIT; i += AFIO_MAPR3_FIELD_WIDTH) {
            if (((remap >> i) & AFIO_MAPR3_FIELD_MASK) != 0UL) {
                shift = i;
                break;
            }
        }
        AFIO->mapr3 &= ~(AFIO_MAPR3_FIELD_MASK << shift);
        if (enable) {
            AFIO->mapr3 |= (remap & ~AFIO_REMAP_MAPR3_TAG);
        }
        return;
    }

    reg_val   = ((remap & AFIO_REMAP_MAPR2_TAG) != 0UL) ? AFIO->mapr2 : AFIO->mapr1;
    pos_mask  = MH_FIELD_GET(AFIO_REMAP_POS_MASK, AFIO_REMAP_POS_POS, remap);
    lsb       = remap & AFIO_REMAP_LSB_MASK;
    loc_shift = ((remap & AFIO_REMAP_LOC_MASK) != 0UL) ? 16U : 0U;

    if ((remap & (AFIO_REMAP_LOC_MASK | AFIO_REMAP_NUMBITS_MASK)) ==
        (AFIO_REMAP_LOC_MASK | AFIO_REMAP_NUMBITS_MASK)) {
        reg_val &= AFIO_SWJ_CFG_MASK;
        AFIO->mapr1 &= AFIO_SWJ_CFG_MASK;
    } else if ((remap & AFIO_REMAP_NUMBITS_MASK) != 0UL) {
        uint32_t clr = AFIO_MAPR3_FIELD_MASK << pos_mask;
        reg_val &= ~clr;
        reg_val |= ~AFIO_SWJ_CFG_MASK;
    } else {
        reg_val &= ~(lsb << loc_shift);
        if ((remap & AFIO_REMAP_MAPR2_TAG) == 0UL) {
            reg_val |= ~AFIO_SWJ_CFG_MASK;
        }
    }

    if (enable) {
        reg_val |= (lsb << loc_shift);
    }

    if ((remap & AFIO_REMAP_MAPR2_TAG) != 0UL) {
        AFIO->mapr2 = reg_val;
    } else {
        AFIO->mapr1 = reg_val;
    }
}

void gpio_deinit(gpio_reg_t *gpio)
{
    uint32_t mask = 0UL;

    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    if (gpio == GPIOA) {
        mask = RCC_APB2_GPIOA;
    } else if (gpio == GPIOB) {
        mask = RCC_APB2_GPIOB;
    } else if (gpio == GPIOC) {
        mask = RCC_APB2_GPIOC;
    } else if (gpio == GPIOD) {
        mask = RCC_APB2_GPIOD;
    } else if (gpio == GPIOE) {
        mask = RCC_APB2_GPIOE;
    } else if (gpio == GPIOF) {
        mask = RCC_APB2_GPIOF;
    } else if (gpio == GPIOG) {
        mask = RCC_APB2_GPIOG;
    }

    if (mask != 0UL) {
        rcc_apb2_reset_enable(mask);
        rcc_apb2_reset_disable(mask);
    }
}

void gpio_afio_deinit(void)
{
    rcc_apb2_reset_enable(RCC_APB2_AFIO);
    rcc_apb2_reset_disable(RCC_APB2_AFIO);
}

void gpio_cfg_default(gpio_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->pins  = GPIO_PIN_ALL;
    cfg->speed = GPIO_SPEED_2MHZ;
    cfg->mode  = GPIO_MODE_IN_FLOATING;
}

void gpio_init(gpio_reg_t *gpio, const gpio_cfg_t *cfg)
{
    uint32_t mode_bits;
    uint32_t pin_idx;

    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));
    MH_ASSERT(cfg != NULL);
    if ((gpio == NULL) || (cfg == NULL)) {
        return;
    }
    MH_ASSERT(GPIO_PIN_VALID(cfg->pins));
    MH_ASSERT(GPIO_MODE_VALID(cfg->mode));
    MH_ASSERT((((uint32_t)cfg->mode & GPIO_MODE_OUTPUT_BIT) == 0UL) || GPIO_SPEED_VALID(cfg->speed));

    mode_bits = (uint32_t)cfg->mode & GPIO_MODE_CFG_MASK;
    if (((uint32_t)cfg->mode & GPIO_MODE_OUTPUT_BIT) != 0UL) {
        mode_bits |= (uint32_t)cfg->speed;
    }

    /* Configure low pins (0..7) in CRL */
    if ((cfg->pins & GPIO_CRL_PINS_MASK) != 0U) {
        uint32_t crl = gpio->crl;
        for (pin_idx = 0UL; pin_idx < GPIO_HALF_PORT_PINS; pin_idx++) {
            uint32_t pin_mask = MH_BIT(pin_idx);
            if ((cfg->pins & pin_mask) != 0UL) {
                uint32_t pos = pin_idx * GPIO_CR_PIN_WIDTH;
                crl &= ~(GPIO_CR_PIN_MASK << pos);
                crl |= (mode_bits << pos);
                if (cfg->mode == GPIO_MODE_IN_PD) {
                    gpio->brr = pin_mask;
                } else if (cfg->mode == GPIO_MODE_IN_PU) {
                    gpio->bsrr = pin_mask;
                }
            }
        }
        gpio->crl = crl;
    }

    /* Configure high pins (8..15) in CRH */
    if ((cfg->pins & GPIO_CRH_PINS_MASK) != 0U) {
        uint32_t crh = gpio->crh;
        for (pin_idx = 0UL; pin_idx < GPIO_HALF_PORT_PINS; pin_idx++) {
            uint32_t pin_mask = MH_BIT(pin_idx + GPIO_HALF_PORT_PINS);
            if ((cfg->pins & pin_mask) != 0UL) {
                uint32_t pos = pin_idx * GPIO_CR_PIN_WIDTH;
                crh &= ~(GPIO_CR_PIN_MASK << pos);
                crh |= (mode_bits << pos);
                if (cfg->mode == GPIO_MODE_IN_PD) {
                    gpio->brr = pin_mask;
                } else if (cfg->mode == GPIO_MODE_IN_PU) {
                    gpio->bsrr = pin_mask;
                }
            }
        }
        gpio->crh = crh;
    }
}

bool gpio_pin_read(const gpio_reg_t *gpio, gpio_pin_mask_t pin)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));
    return (gpio->idr & pin) != 0UL;
}

uint16_t gpio_port_read(const gpio_reg_t *gpio)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));
    return (uint16_t)gpio->idr;
}

bool gpio_output_pin_read(const gpio_reg_t *gpio, gpio_pin_mask_t pin)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));
    return (gpio->odr & pin) != 0UL;
}

uint16_t gpio_output_port_read(const gpio_reg_t *gpio)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));
    return (uint16_t)gpio->odr;
}

void gpio_pin_set(gpio_reg_t *gpio, gpio_pin_mask_t pins)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));
    gpio->bsrr = (uint32_t)pins;
}

void gpio_pin_reset(gpio_reg_t *gpio, gpio_pin_mask_t pins)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));
    gpio->brr = (uint32_t)pins;
}

void gpio_pin_toggle(gpio_reg_t *gpio, gpio_pin_mask_t pins)
{
    uint32_t odr;

    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));
    odr        = gpio->odr;
    gpio->bsrr = ((odr & (uint32_t)pins) << 16U) | (~odr & (uint32_t)pins);
}

void gpio_pin_write(gpio_reg_t *gpio, gpio_pin_mask_t pins, bool level)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));
    if (level) {
        gpio->bsrr = (uint32_t)pins;
    } else {
        gpio->brr = (uint32_t)pins;
    }
}

void gpio_port_write(gpio_reg_t *gpio, uint16_t value)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));
    gpio->odr = (uint32_t)value;
}

void gpio_pin_lock(gpio_reg_t *gpio, gpio_pin_mask_t pins)
{
    uint32_t tmp;

    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));
    tmp        = GPIO_LCKR_LCKK_MASK | (uint32_t)pins;
    gpio->lckr = tmp;
    gpio->lckr = (uint32_t)pins;
    gpio->lckr = tmp;
    (void)gpio->lckr;
    (void)gpio->lckr;
}

void gpio_event_output_config(gpio_port_src_t port_src, uint8_t pin_src)
{
    uint32_t evcr;

    MH_ASSERT(GPIO_PORT_SRC_VALID(port_src));
    MH_ASSERT(GPIO_PIN_SRC_VALID(pin_src));
    if (pin_src > GPIO_PIN_INDEX_MAX) {
        return;
    }

    evcr = AFIO->evcr & AFIO_EVCR_PORT_PIN_MASK;
    evcr |= ((uint32_t)port_src << AFIO_EVCR_PORT_POS) | ((uint32_t)pin_src & AFIO_EVCR_PIN_MASK);
    AFIO->evcr = evcr;
}

void gpio_event_output_enable(void)
{
    AFIO->evcr |= AFIO_EVCR_EVOE_MASK;
}

void gpio_event_output_disable(void)
{
    AFIO->evcr &= ~AFIO_EVCR_EVOE_MASK;
}

void gpio_remap_enable(gpio_remap_t remap)
{
    gpio_remap_apply(remap, true);
}

void gpio_remap_disable(gpio_remap_t remap)
{
    gpio_remap_apply(remap, false);
}

void gpio_exti_line_config(gpio_port_src_t port_src, uint8_t pin_src)
{
    uint32_t reg_idx;
    uint32_t shift;

    MH_ASSERT(GPIO_PORT_SRC_VALID(port_src));
    MH_ASSERT(GPIO_PIN_SRC_VALID(pin_src));
    if (pin_src > GPIO_PIN_INDEX_MAX) {
        return;
    }

    reg_idx = (uint32_t)(pin_src >> 2U);
    shift   = (uint32_t)(pin_src & AFIO_EXTICR_INDEX_MASK) * AFIO_EXTICR_SHIFT_WIDTH;
    MH_REG_MOD(AFIO->exticr[reg_idx], (AFIO_EXTICR_FIELD_MASK << shift), ((uint32_t)port_src << shift));
}

void gpio_force_pupd_enable(gpio_reg_t *gpio)
{
    MH_ASSERT(GPIO_PUPD_INSTANCE_VALID(gpio));
    if (GPIO_PUPD_INSTANCE_VALID(gpio)) {
        gpio->pupdlock = GPIO_PUPD_ENABLE_KEY;
    }
}

void gpio_force_pupd_disable(gpio_reg_t *gpio)
{
    MH_ASSERT(GPIO_PUPD_INSTANCE_VALID(gpio));
    if (GPIO_PUPD_INSTANCE_VALID(gpio)) {
        gpio->pupdlock = 0UL;
    }
}

void gpio_force_pull_up_config(gpio_reg_t *gpio, gpio_pin_mask_t pins)
{
    MH_ASSERT(GPIO_PUPD_INSTANCE_VALID(gpio));
    MH_ASSERT(GPIO_PIN_VALID(pins));
    if (GPIO_PUPD_INSTANCE_VALID(gpio)) {
        /* Disable the opposing pull on the same pins. */
        MH_REG_MOD(gpio->pupden, (uint32_t)pins << GPIO_PUPD_DOWN_POS, (uint32_t)pins);
    }
}

void gpio_force_pull_down_config(gpio_reg_t *gpio, gpio_pin_mask_t pins)
{
    MH_ASSERT(GPIO_PUPD_INSTANCE_VALID(gpio));
    MH_ASSERT(GPIO_PIN_VALID(pins));
    if (GPIO_PUPD_INSTANCE_VALID(gpio)) {
        MH_REG_MOD(gpio->pupden, (uint32_t)pins, (uint32_t)pins << GPIO_PUPD_DOWN_POS);
    }
}

void gpio_user_ds_set(gpio_drive_strength_t mode)
{
    uint32_t cr3;

    MH_ASSERT((uint32_t)mode <= (uint32_t)GPIO_DS_MODE3);
    if ((uint32_t)mode > (uint32_t)GPIO_DS_MODE3) {
        return;
    }

    rcc_ahb_clock_enable(RCC_AHB_SYSCFG);
    cr3 = SYSCFG->cr3 & ~(SYSCFG_CR3_KEY_MASK | SYSCFG_CR3_GPIO_DS_MASK);
    SYSCFG->cr3 = cr3 | SYSCFG_CR3_KEY | SYSCFG_CR3_GPIO_DS_EN_MASK |
                  MH_FIELD_PREP(SYSCFG_CR3_GPIO_DS_MASK, SYSCFG_CR3_GPIO_DS_POS, mode);
}

gpio_drive_strength_t gpio_user_ds_get(void)
{
    rcc_ahb_clock_enable(RCC_AHB_SYSCFG);
    return (gpio_drive_strength_t)MH_FIELD_GET(SYSCFG_CR3_GPIO_DS_MASK,
                                               SYSCFG_CR3_GPIO_DS_POS, SYSCFG->cr3);
}
