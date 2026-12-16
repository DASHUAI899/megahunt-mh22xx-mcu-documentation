/**
 * @file    mh22xx_rcc.h
 * @brief   RCC peripheral driver interface for MH22xx series MCUs.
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

#ifndef MH22XX_RCC_H
#define MH22XX_RCC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh22xx.h"

/* AHB peripheral clock masks (combinable with bitwise OR per register group) */
#define RCC_AHB_DMA1          (0x00000001UL)
#define RCC_AHB_DMA2          (0x00000002UL)
#define RCC_AHB_SRAM          (0x00000004UL)
#define RCC_AHB_FLITF         (0x00000010UL)
#define RCC_AHB_CRC           (0x00000040UL)
#define RCC_AHB_FSMC          (0x00000100UL)
#define RCC_AHB_SDIO          (0x00000400UL)
#define RCC_AHB_SYSCFG        (0x80000001UL)
#define RCC_AHB_QSPI          (0x80000002UL)
#define RCC_AHB_DSP           (0x80000004UL)
typedef uint32_t rcc_ahb_periph_mask_t;

/* AHB extended peripheral reset masks (in RCC->syscfg_config, combinable with bitwise OR) */
#define RCC_AHB_RST_SYSCFG    (0x00000100UL)
#define RCC_AHB_RST_QSPI      (0x00000200UL)
#define RCC_AHB_RST_DSP       (0x00000400UL)
typedef uint32_t rcc_ahb_rst_mask_t;

/* APB2 peripheral clock / reset masks (combinable with bitwise OR) */
#define RCC_APB2_AFIO         MH_BIT(0U)
#define RCC_APB2_GPIOA        MH_BIT(2U)
#define RCC_APB2_GPIOB        MH_BIT(3U)
#define RCC_APB2_GPIOC        MH_BIT(4U)
#define RCC_APB2_GPIOD        MH_BIT(5U)
#define RCC_APB2_GPIOE        MH_BIT(6U)
#define RCC_APB2_GPIOF        MH_BIT(7U)
#define RCC_APB2_GPIOG        MH_BIT(8U)
#define RCC_APB2_ADC1         MH_BIT(9U)
#define RCC_APB2_ADC2         MH_BIT(10U)
#define RCC_APB2_TIM1         MH_BIT(11U)
#define RCC_APB2_SPI1         MH_BIT(12U)
#define RCC_APB2_TIM8         MH_BIT(13U)
#define RCC_APB2_USART1       MH_BIT(14U)
#define RCC_APB2_ADC3         MH_BIT(15U)
#define RCC_APB2_TIM10        MH_BIT(20U)
#define RCC_APB2_TIM11        MH_BIT(21U)
typedef uint32_t rcc_apb2_periph_mask_t;

/* APB1 peripheral clock / reset masks (combinable with bitwise OR) */
#define RCC_APB1_TIM2         MH_BIT(0U)
#define RCC_APB1_TIM3         MH_BIT(1U)
#define RCC_APB1_TIM4         MH_BIT(2U)
#define RCC_APB1_TIM5         MH_BIT(3U)
#define RCC_APB1_TIM6         MH_BIT(4U)
#define RCC_APB1_TIM7         MH_BIT(5U)
#define RCC_APB1_WWDG         MH_BIT(11U)
#define RCC_APB1_SPI2         MH_BIT(14U)
#define RCC_APB1_SPI3         MH_BIT(15U)
#define RCC_APB1_USART2       MH_BIT(17U)
#define RCC_APB1_USART3       MH_BIT(18U)
#define RCC_APB1_UART4        MH_BIT(19U)
#define RCC_APB1_UART5        MH_BIT(20U)
#define RCC_APB1_I2C1         MH_BIT(21U)
#define RCC_APB1_I2C2         MH_BIT(22U)
#define RCC_APB1_USB          MH_BIT(23U)
#define RCC_APB1_CAN1         MH_BIT(25U)
#define RCC_APB1_BKP          MH_BIT(27U)
#define RCC_APB1_PWR          MH_BIT(28U)
#define RCC_APB1_DAC          MH_BIT(29U)
typedef uint32_t rcc_apb1_periph_mask_t;

/* RCC interrupt masks (in RCC->cir, combinable with bitwise OR) */
#define RCC_IT_LSIRDY         MH_BIT(0U)
#define RCC_IT_LSERDY         MH_BIT(1U)
#define RCC_IT_HSIRDY         MH_BIT(2U)
#define RCC_IT_HSERDY         MH_BIT(3U)
#define RCC_IT_PLLRDY         MH_BIT(4U)
#define RCC_IT_CSS            MH_BIT(7U)
typedef uint32_t rcc_it_mask_t;

/* RCC status flags (single-bit masks) */
#define RCC_FLAG_HSIRDY       MH_BIT(0U)
#define RCC_FLAG_HSERDY       MH_BIT(1U)
#define RCC_FLAG_PLLRDY       MH_BIT(2U)
#define RCC_FLAG_LSERDY       MH_BIT(3U)
#define RCC_FLAG_LSIRDY       MH_BIT(4U)
#define RCC_FLAG_PINRST       MH_BIT(5U)
#define RCC_FLAG_PORRST       MH_BIT(6U)
#define RCC_FLAG_SFTRST       MH_BIT(7U)
#define RCC_FLAG_IWDGRST      MH_BIT(8U)
#define RCC_FLAG_WWDGRST      MH_BIT(9U)
#define RCC_FLAG_LPWRRST      MH_BIT(10U)
typedef uint32_t rcc_flag_mask_t;

#define RCC_HSI_TRIM_VALID(x) ((x) <= 0x1FU)

#define RCC_AHB_STD_ALL_MASK                                                            \
    (RCC_AHB_DMA1 | RCC_AHB_DMA2 | RCC_AHB_SRAM | RCC_AHB_FLITF | RCC_AHB_CRC |         \
     RCC_AHB_FSMC | RCC_AHB_SDIO)

#define RCC_AHB_EXT_ALL_MASK (RCC_AHB_SYSCFG | RCC_AHB_QSPI | RCC_AHB_DSP)

#define RCC_AHB_PERIPH_VALID(x)                                                         \
    ((((x) & 0x80000000UL) != 0UL)                                                      \
         ? ((((x) & 0x7FFFFFFFUL) != 0UL) && (((x) & ~RCC_AHB_EXT_ALL_MASK) == 0UL))    \
         : (((x) != 0UL) && (((x) & ~RCC_AHB_STD_ALL_MASK) == 0UL)))

#define RCC_AHB_RST_VALID(x)                                                            \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(RCC_AHB_RST_SYSCFG | RCC_AHB_RST_QSPI | RCC_AHB_RST_DSP)) == 0UL))

#define RCC_APB2_PERIPH_VALID(x)                                                        \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(RCC_APB2_AFIO | RCC_APB2_GPIOA | RCC_APB2_GPIOB | RCC_APB2_GPIOC |       \
               RCC_APB2_GPIOD | RCC_APB2_GPIOE | RCC_APB2_GPIOF | RCC_APB2_GPIOG |      \
               RCC_APB2_ADC1 | RCC_APB2_ADC2 | RCC_APB2_TIM1 | RCC_APB2_SPI1 |          \
               RCC_APB2_TIM8 | RCC_APB2_USART1 | RCC_APB2_ADC3 |                        \
               RCC_APB2_TIM10 | RCC_APB2_TIM11)) == 0UL))

#define RCC_APB1_PERIPH_VALID(x)                                                        \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(RCC_APB1_TIM2 | RCC_APB1_TIM3 | RCC_APB1_TIM4 | RCC_APB1_TIM5 |          \
               RCC_APB1_TIM6 | RCC_APB1_TIM7 |                                          \
               RCC_APB1_WWDG | RCC_APB1_SPI2 | RCC_APB1_SPI3 |                          \
               RCC_APB1_USART2 | RCC_APB1_USART3 | RCC_APB1_UART4 | RCC_APB1_UART5 |    \
               RCC_APB1_I2C1 | RCC_APB1_I2C2 | RCC_APB1_USB | RCC_APB1_CAN1 |           \
               RCC_APB1_BKP | RCC_APB1_PWR | RCC_APB1_DAC)) == 0UL))

#define RCC_IT_VALID(x)                                                                 \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(RCC_IT_LSIRDY | RCC_IT_LSERDY | RCC_IT_HSIRDY | RCC_IT_HSERDY |          \
               RCC_IT_PLLRDY | RCC_IT_CSS)) == 0UL))

#define RCC_FLAG_VALID(x)                                                               \
    (((x) != 0UL) &&                                                                    \
     (((x) & ~(RCC_FLAG_HSIRDY | RCC_FLAG_HSERDY | RCC_FLAG_PLLRDY | RCC_FLAG_LSERDY |  \
               RCC_FLAG_LSIRDY | RCC_FLAG_PINRST | RCC_FLAG_PORRST | RCC_FLAG_SFTRST |  \
               RCC_FLAG_IWDGRST | RCC_FLAG_WWDGRST | RCC_FLAG_LPWRRST)) == 0UL))

/**
 * @brief System clock (SYSCLK) source selection.
 */
typedef enum {
    RCC_SYSCLK_HSI = 0x00U,
    RCC_SYSCLK_HSE = 0x01U,
    RCC_SYSCLK_PLL = 0x02U
} rcc_sysclk_src_t;

/**
 * @brief PLL input clock source selection.
 */
typedef enum {
    RCC_PLL_SRC_HSI_DIV2 = 0x00000000UL,
    RCC_PLL_SRC_HSI_DIV1 = 0x40000000UL,
    RCC_PLL_SRC_HSE_DIV1 = 0x00010000UL,
    RCC_PLL_SRC_HSE_DIV2 = 0x00030000UL
} rcc_pll_src_t;

/**
 * @brief PLL multiplication factor (x2..x32).
 */
typedef enum {
    RCC_PLL_MUL_2  = 0x00000000UL,
    RCC_PLL_MUL_3  = 0x00040000UL,
    RCC_PLL_MUL_4  = 0x00080000UL,
    RCC_PLL_MUL_5  = 0x000C0000UL,
    RCC_PLL_MUL_6  = 0x00100000UL,
    RCC_PLL_MUL_7  = 0x00140000UL,
    RCC_PLL_MUL_8  = 0x00180000UL,
    RCC_PLL_MUL_9  = 0x001C0000UL,
    RCC_PLL_MUL_10 = 0x00200000UL,
    RCC_PLL_MUL_11 = 0x00240000UL,
    RCC_PLL_MUL_12 = 0x00280000UL,
    RCC_PLL_MUL_13 = 0x002C0000UL,
    RCC_PLL_MUL_14 = 0x00300000UL,
    RCC_PLL_MUL_15 = 0x00340000UL,
    RCC_PLL_MUL_16 = 0x00380000UL,
    RCC_PLL_MUL_17 = 0x08000000UL,
    RCC_PLL_MUL_18 = 0x08040000UL,
    RCC_PLL_MUL_19 = 0x08080000UL,
    RCC_PLL_MUL_20 = 0x080C0000UL,
    RCC_PLL_MUL_21 = 0x08100000UL,
    RCC_PLL_MUL_22 = 0x08140000UL,
    RCC_PLL_MUL_23 = 0x08180000UL,
    RCC_PLL_MUL_24 = 0x081C0000UL,
    RCC_PLL_MUL_25 = 0x08200000UL,
    RCC_PLL_MUL_26 = 0x08240000UL,
    RCC_PLL_MUL_27 = 0x08280000UL,
    RCC_PLL_MUL_28 = 0x082C0000UL,
    RCC_PLL_MUL_29 = 0x08300000UL,
    RCC_PLL_MUL_30 = 0x08340000UL,
    RCC_PLL_MUL_31 = 0x08380000UL,
    RCC_PLL_MUL_32 = 0x083C0000UL
} rcc_pll_mul_t;

/**
 * @brief AHB (HCLK) prescaler from SYSCLK.
 */
typedef enum {
    RCC_HCLK_DIV1   = 0x00U,
    RCC_HCLK_DIV2   = 0x08U,
    RCC_HCLK_DIV4   = 0x09U,
    RCC_HCLK_DIV8   = 0x0AU,
    RCC_HCLK_DIV16  = 0x0BU,
    RCC_HCLK_DIV64  = 0x0CU,
    RCC_HCLK_DIV128 = 0x0DU,
    RCC_HCLK_DIV256 = 0x0EU,
    RCC_HCLK_DIV512 = 0x0FU
} rcc_hclk_div_t;

/**
 * @brief APB1 / APB2 (PCLK1 / PCLK2) prescaler from HCLK.
 */
typedef enum {
    RCC_PCLK_DIV1  = 0x00U,
    RCC_PCLK_DIV2  = 0x04U,
    RCC_PCLK_DIV4  = 0x05U,
    RCC_PCLK_DIV8  = 0x06U,
    RCC_PCLK_DIV16 = 0x07U
} rcc_pclk_div_t;

/**
 * @brief ADC clock prescaler from PCLK2.
 */
typedef enum {
    RCC_ADCCLK_DIV2   = 0x00000000UL,
    RCC_ADCCLK_DIV4   = 0x00004000UL,
    RCC_ADCCLK_DIV6   = 0x00008000UL,
    RCC_ADCCLK_DIV8   = 0x0000C000UL,
    RCC_ADCCLK_DIV16  = 0x10000000UL,
    RCC_ADCCLK_DIV32  = 0x10004000UL,
    RCC_ADCCLK_DIV36  = 0x10008000UL,
    RCC_ADCCLK_DIV48  = 0x1000C000UL,
    RCC_ADCCLK_DIV64  = 0x20000000UL,
    RCC_ADCCLK_DIV72  = 0x20004000UL,
    RCC_ADCCLK_DIV96  = 0x20008000UL,
    RCC_ADCCLK_DIV120 = 0x2000C000UL,
    RCC_ADCCLK_DIV144 = 0x30000000UL,
    RCC_ADCCLK_DIV168 = 0x30004000UL,
    RCC_ADCCLK_DIV192 = 0x30008000UL,
    RCC_ADCCLK_DIV216 = 0x3000C000UL
} rcc_adcclk_div_t;

/**
 * @brief USB 48 MHz clock prescaler from PLLCLK.
 */
typedef enum {
    RCC_USBCLK_PLL_DIV1_5 = 0U,
    RCC_USBCLK_PLL_DIV1   = 1U,
    RCC_USBCLK_PLL_DIV2_5 = 2U,
    RCC_USBCLK_PLL_DIV2   = 3U,
    RCC_USBCLK_PLL_DIV3_5 = 4U,
    RCC_USBCLK_PLL_DIV3   = 5U,
    RCC_USBCLK_PLL_DIV4_5 = 6U,
    RCC_USBCLK_PLL_DIV4   = 7U
} rcc_usbclk_div_t;

/**
 * @brief RTC clock source selection.
 */
typedef enum {
    RCC_RTC_CLK_NONE       = 0x00U,
    RCC_RTC_CLK_LSE        = 0x01U,
    RCC_RTC_CLK_LSI        = 0x02U,
    RCC_RTC_CLK_HSE_DIV128 = 0x03U
} rcc_rtc_clk_t;

/**
 * @brief MCO clock output source selection.
 */
typedef enum {
    RCC_MCO_NONE      = 0x00U,
    RCC_MCO_SYSCLK    = 0x04U,
    RCC_MCO_HSI       = 0x05U,
    RCC_MCO_HSE       = 0x06U,
    RCC_MCO_PLL_DIV2  = 0x07U,
    RCC_MCO_PLL_DIV3  = 0x08U,
    RCC_MCO_PLL_DIV4  = 0x09U,
    RCC_MCO_PLL_DIV5  = 0x0AU,
    RCC_MCO_PLL_DIV6  = 0x0BU,
    RCC_MCO_PLL_DIV7  = 0x0CU,
    RCC_MCO_PLL_DIV8  = 0x0DU,
    RCC_MCO_PLL_DIV9  = 0x0EU,
    RCC_MCO_PLL_DIV10 = 0x0FU,
    RCC_MCO_PLL_DIV11 = 0x10U,
    RCC_MCO_PLL_DIV12 = 0x11U,
    RCC_MCO_PLL_DIV13 = 0x12U,
    RCC_MCO_PLL_DIV14 = 0x13U,
    RCC_MCO_PLL_DIV15 = 0x14U,
    RCC_MCO_PLL_DIV16 = 0x15U
} rcc_mco_src_t;

#define RCC_SYSCLK_SRC_VALID(x)                                                         \
    (((x) == RCC_SYSCLK_HSI) || ((x) == RCC_SYSCLK_HSE) || ((x) == RCC_SYSCLK_PLL))

#define RCC_PLL_SRC_VALID(x)                                                            \
    (((x) == RCC_PLL_SRC_HSI_DIV2) || ((x) == RCC_PLL_SRC_HSI_DIV1) ||                  \
     ((x) == RCC_PLL_SRC_HSE_DIV1) || ((x) == RCC_PLL_SRC_HSE_DIV2))

#define RCC_PLL_MUL_VALID(x)                                                            \
    (((((uint32_t)(x) & ~0x003C0000UL) == 0UL) &&                                       \
      ((uint32_t)(x) <= (uint32_t)RCC_PLL_MUL_16)) ||                                   \
     ((((uint32_t)(x) & ~0x083C0000UL) == 0UL) &&                                       \
      (((uint32_t)(x) & 0x08000000UL) != 0UL)))

#define RCC_HCLK_DIV_VALID(x)                                                           \
    (((x) == RCC_HCLK_DIV1) || ((x) == RCC_HCLK_DIV2) || ((x) == RCC_HCLK_DIV4) ||      \
     ((x) == RCC_HCLK_DIV8) || ((x) == RCC_HCLK_DIV16) || ((x) == RCC_HCLK_DIV64) ||    \
     ((x) == RCC_HCLK_DIV128) || ((x) == RCC_HCLK_DIV256) || ((x) == RCC_HCLK_DIV512))

#define RCC_PCLK_DIV_VALID(x)                                                           \
    (((x) == RCC_PCLK_DIV1) || ((x) == RCC_PCLK_DIV2) || ((x) == RCC_PCLK_DIV4) ||      \
     ((x) == RCC_PCLK_DIV8) || ((x) == RCC_PCLK_DIV16))

#define RCC_ADCCLK_DIV_VALID(x) (((uint32_t)(x) & ~0x3000C000UL) == 0UL)

#define RCC_USBCLK_DIV_VALID(x) ((uint32_t)(x) <= (uint32_t)RCC_USBCLK_PLL_DIV4)

#define RCC_RTC_CLK_VALID(x)    ((uint32_t)(x) <= (uint32_t)RCC_RTC_CLK_HSE_DIV128)

#define RCC_MCO_SRC_VALID(x)                                                            \
    (((x) == RCC_MCO_NONE) ||                                                           \
     (((uint32_t)(x) >= (uint32_t)RCC_MCO_SYSCLK) &&                                    \
      ((uint32_t)(x) <= (uint32_t)RCC_MCO_PLL_DIV16)))

/**
 * @brief Current bus and peripheral clock frequencies in Hz.
 */
typedef struct {
    uint32_t sysclk; /*!< System clock frequency in Hz */
    uint32_t hclk;   /*!< AHB clock frequency in Hz */
    uint32_t pclk1;  /*!< APB1 clock frequency in Hz */
    uint32_t pclk2;  /*!< APB2 clock frequency in Hz */
    uint32_t adcclk; /*!< ADC clock frequency in Hz */
} rcc_clocks_t;

/**
 * @brief  Reset the RCC clock configuration to the default HSI state.
 */
void rcc_deinit(void);

/* Oscillators and PLL */

/** @brief  Enable the High-Speed External (HSE) oscillator. */
void rcc_hse_enable(void);

/** @brief  Disable the High-Speed External (HSE) oscillator and bypass. */
void rcc_hse_disable(void);

/** @brief  Enable HSE with external clock bypass mode. */
void rcc_hse_bypass_enable(void);

/** @brief  Disable HSE external clock bypass mode. */
void rcc_hse_bypass_disable(void);

/**
 * @brief  Wait until the HSE oscillator becomes ready or times out.
 * @return MH_OK if HSE is ready, MH_ERR_TIMEOUT otherwise.
 */
mh_status_t rcc_hse_wait_ready(void);

/** @brief  Enable the High-Speed Internal (HSI) oscillator. */
void rcc_hsi_enable(void);

/** @brief  Disable the High-Speed Internal (HSI) oscillator. */
void rcc_hsi_disable(void);

/**
 * @brief  Adjust the HSI oscillator calibration trimming value.
 * @param  trim  5-bit trimming value (0..31).
 */
void rcc_hsi_trim_set(uint8_t trim);

/** @brief  Enable the Low-Speed External (LSE) 32.768 kHz oscillator. */
void rcc_lse_enable(void);

/** @brief  Disable the Low-Speed External (LSE) oscillator and bypass. */
void rcc_lse_disable(void);

/** @brief  Enable LSE with external clock bypass mode. */
void rcc_lse_bypass_enable(void);

/** @brief  Disable LSE external clock bypass mode. */
void rcc_lse_bypass_disable(void);

/** @brief  Enable the Low-Speed Internal (LSI) 40 kHz oscillator. */
void rcc_lsi_enable(void);

/** @brief  Disable the Low-Speed Internal (LSI) oscillator. */
void rcc_lsi_disable(void);

/**
 * @brief  Configure the PLL clock source and multiplication factor.
 * @param  src  PLL input clock source (rcc_pll_src_t).
 * @param  mul  PLL multiplication factor (rcc_pll_mul_t).
 */
void rcc_pll_config(rcc_pll_src_t src, rcc_pll_mul_t mul);

/** @brief  Enable the main PLL. */
void rcc_pll_enable(void);

/** @brief  Disable the main PLL. */
void rcc_pll_disable(void);

/** @brief  Enable the Clock Security System (CSS). */
void rcc_css_enable(void);

/** @brief  Disable the Clock Security System (CSS). */
void rcc_css_disable(void);

/* System and bus clocks */

/**
 * @brief  Select the system clock (SYSCLK) source.
 * @param  src  RCC_SYSCLK_HSI, RCC_SYSCLK_HSE, or RCC_SYSCLK_PLL.
 */
void rcc_sysclk_select(rcc_sysclk_src_t src);

/**
 * @brief  Return the currently active system clock (SYSCLK) source.
 * @return Active rcc_sysclk_src_t value.
 */
rcc_sysclk_src_t rcc_sysclk_source_get(void);

/**
 * @brief  Configure the AHB (HCLK) clock divider.
 * @param  div  AHB prescaler (rcc_hclk_div_t).
 */
void rcc_hclk_div_set(rcc_hclk_div_t div);

/**
 * @brief  Configure the APB1 (PCLK1) clock divider.
 * @param  div  APB1 prescaler (rcc_pclk_div_t).
 */
void rcc_pclk1_div_set(rcc_pclk_div_t div);

/**
 * @brief  Configure the APB2 (PCLK2) clock divider.
 * @param  div  APB2 prescaler (rcc_pclk_div_t).
 */
void rcc_pclk2_div_set(rcc_pclk_div_t div);

/**
 * @brief  Configure the ADC clock prescaler from PCLK2.
 * @param  div  ADC clock divider (rcc_adcclk_div_t).
 */
void rcc_adcclk_div_set(rcc_adcclk_div_t div);

/**
 * @brief  Configure the USB clock prescaler from PLLCLK.
 * @param  div  USB clock divider (rcc_usbclk_div_t).
 */
void rcc_usbclk_div_set(rcc_usbclk_div_t div);

/**
 * @brief  Select the RTC clock source (requires backup domain write access).
 * @param  src  RTC clock source (rcc_rtc_clk_t).
 */
void rcc_rtc_clock_select(rcc_rtc_clk_t src);

/** @brief  Enable the RTC clock (BDCR.RTCEN). */
void rcc_rtc_clock_enable(void);

/** @brief  Disable the RTC clock (BDCR.RTCEN). */
void rcc_rtc_clock_disable(void);

/** @brief  Assert backup domain software reset (BDCR.BDRST). */
void rcc_backup_reset_enable(void);

/** @brief  Release backup domain software reset (BDCR.BDRST). */
void rcc_backup_reset_disable(void);

/**
 * @brief  Select the clock source routed to the MCO pin.
 * @param  src  MCO clock source (rcc_mco_src_t).
 */
void rcc_mco_config(rcc_mco_src_t src);

/**
 * @brief  Compute and return the current SYSCLK, HCLK, PCLK1, PCLK2, and ADCCLK frequencies.
 * @param  clocks  Pointer to an rcc_clocks_t structure to populate.
 */
void rcc_clocks_get(rcc_clocks_t *clocks);

/* Peripheral clock enable / disable */

/**
 * @brief  Enable one or more AHB peripheral clocks.
 * @param  periph  Bitwise OR of RCC_AHB_* masks (standard or extended group).
 */
void rcc_ahb_clock_enable(rcc_ahb_periph_mask_t periph);

/**
 * @brief  Disable one or more AHB peripheral clocks.
 * @param  periph  Bitwise OR of RCC_AHB_* masks (standard or extended group).
 */
void rcc_ahb_clock_disable(rcc_ahb_periph_mask_t periph);

/**
 * @brief  Enable one or more APB1 peripheral clocks.
 * @param  periph  Bitwise OR of RCC_APB1_* masks.
 */
void rcc_apb1_clock_enable(rcc_apb1_periph_mask_t periph);

/**
 * @brief  Disable one or more APB1 peripheral clocks.
 * @param  periph  Bitwise OR of RCC_APB1_* masks.
 */
void rcc_apb1_clock_disable(rcc_apb1_periph_mask_t periph);

/**
 * @brief  Enable one or more APB2 peripheral clocks.
 * @param  periph  Bitwise OR of RCC_APB2_* masks.
 */
void rcc_apb2_clock_enable(rcc_apb2_periph_mask_t periph);

/**
 * @brief  Disable one or more APB2 peripheral clocks.
 * @param  periph  Bitwise OR of RCC_APB2_* masks.
 */
void rcc_apb2_clock_disable(rcc_apb2_periph_mask_t periph);

/* Peripheral reset assert / release */

/**
 * @brief  Assert reset for one or more extended AHB peripherals.
 * @param  periph  Bitwise OR of RCC_AHB_RST_* masks.
 */
void rcc_ahb_reset_enable(rcc_ahb_rst_mask_t periph);

/**
 * @brief  Release reset for one or more extended AHB peripherals.
 * @param  periph  Bitwise OR of RCC_AHB_RST_* masks.
 */
void rcc_ahb_reset_disable(rcc_ahb_rst_mask_t periph);

/**
 * @brief  Assert reset for one or more APB1 peripherals.
 * @param  periph  Bitwise OR of RCC_APB1_* masks.
 */
void rcc_apb1_reset_enable(rcc_apb1_periph_mask_t periph);

/**
 * @brief  Release reset for one or more APB1 peripherals.
 * @param  periph  Bitwise OR of RCC_APB1_* masks.
 */
void rcc_apb1_reset_disable(rcc_apb1_periph_mask_t periph);

/**
 * @brief  Assert reset for one or more APB2 peripherals.
 * @param  periph  Bitwise OR of RCC_APB2_* masks.
 */
void rcc_apb2_reset_enable(rcc_apb2_periph_mask_t periph);

/**
 * @brief  Release reset for one or more APB2 peripherals.
 * @param  periph  Bitwise OR of RCC_APB2_* masks.
 */
void rcc_apb2_reset_disable(rcc_apb2_periph_mask_t periph);

/* Flags and interrupts */

/**
 * @brief  Check whether the specified RCC oscillator or reset flag is set.
 * @param  flag  Single RCC_FLAG_* mask.
 * @return true if the flag is set, false otherwise.
 */
bool rcc_flag_get(rcc_flag_mask_t flag);

/**
 * @brief  Poll until the specified RCC flag reaches the desired state.
 * @param  flag   Single RCC_FLAG_* mask.
 * @param  state  Target boolean state (true or false).
 */
void rcc_flag_wait(rcc_flag_mask_t flag, bool state);

/** @brief  Clear all reset cause flags in RCC->csr (CSR.RMVF). */
void rcc_reset_flags_clear(void);

/**
 * @brief  Enable one or more RCC clock-ready interrupts.
 * @param  it_mask  Bitwise OR of RCC_IT_* masks.
 */
void rcc_it_enable(rcc_it_mask_t it_mask);

/**
 * @brief  Disable one or more RCC clock-ready interrupts.
 * @param  it_mask  Bitwise OR of RCC_IT_* masks.
 */
void rcc_it_disable(rcc_it_mask_t it_mask);

/**
 * @brief  Check whether the specified RCC interrupt flag is set in RCC->cir.
 * @param  it_flag  RCC_IT_* mask.
 * @return true if set, false otherwise.
 */
bool rcc_it_flag_get(rcc_it_mask_t it_flag);

/**
 * @brief  Clear one or more RCC interrupt flags via RCC->cir.
 * @param  it_mask  Bitwise OR of RCC_IT_* masks to clear.
 */
void rcc_it_flag_clear(rcc_it_mask_t it_mask);

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_RCC_H */
