/**
 * @file    mh22xx.h
 * @brief   Top-level CMSIS device header and common definitions for MH22xx series MCUs.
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

#ifndef MH22XX_H
#define MH22XX_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Cortex-M3 processor and core peripheral configuration */
#define __MPU_PRESENT          1U /*!< MPU present */
#define __NVIC_PRIO_BITS       4U /*!< 4 priority bits */
#define __Vendor_SysTickConfig 0U /*!< Standard CMSIS SysTick configuration */

/* Default oscillator frequencies (Hz) */
#ifndef HSE_VALUE
#define HSE_VALUE              (8000000UL)
#endif

#ifndef HSE_STARTUP_TIMEOUT
#define HSE_STARTUP_TIMEOUT    (0x0F00U)
#endif

#ifndef HSI_VALUE
#define HSI_VALUE              (8000000UL)
#endif

#ifndef LSE_VALUE
#define LSE_VALUE              (32768UL)
#endif

#ifndef LSI_VALUE
#define LSI_VALUE              (40000UL)
#endif

/**
 * @brief MH22xx interrupt numbers.
 */
typedef enum IRQn {
    /* Cortex-M3 processor exceptions */
    NonMaskableInt_IRQn   = -14, /*!< Non-maskable interrupt */
    MemoryManagement_IRQn = -12, /*!< Memory management fault */
    BusFault_IRQn         = -11, /*!< Bus fault */
    UsageFault_IRQn       = -10, /*!< Usage fault */
    SVCall_IRQn           = -5,  /*!< Supervisor call */
    DebugMonitor_IRQn     = -4,  /*!< Debug monitor */
    PendSV_IRQn           = -2,  /*!< Pendable service request */
    SysTick_IRQn          = -1,  /*!< System tick timer */

    /* MH22xx peripheral interrupts */
    WWDG_IRQn               = 0,  /*!< Window watchdog */
    PVD_IRQn                = 1,  /*!< PVD via EXTI */
    TAMPER_IRQn             = 2,  /*!< Tamper */
    RTC_IRQn                = 3,  /*!< RTC global */
    FLASH_IRQn              = 4,  /*!< Flash global */
    RCC_IRQn                = 5,  /*!< RCC global */
    EXTI0_IRQn              = 6,  /*!< EXTI line 0 */
    EXTI1_IRQn              = 7,  /*!< EXTI line 1 */
    EXTI2_IRQn              = 8,  /*!< EXTI line 2 */
    EXTI3_IRQn              = 9,  /*!< EXTI line 3 */
    EXTI4_IRQn              = 10, /*!< EXTI line 4 */
    DMA1_Channel1_IRQn      = 11, /*!< DMA1 channel 1 */
    DMA1_Channel2_IRQn      = 12, /*!< DMA1 channel 2 */
    DMA1_Channel3_IRQn      = 13, /*!< DMA1 channel 3 */
    DMA1_Channel4_IRQn      = 14, /*!< DMA1 channel 4 */
    DMA1_Channel5_IRQn      = 15, /*!< DMA1 channel 5 */
    DMA1_Channel6_IRQn      = 16, /*!< DMA1 channel 6 */
    DMA1_Channel7_IRQn      = 17, /*!< DMA1 channel 7 */
    ADC1_2_IRQn             = 18, /*!< ADC1 and ADC2 global */
    USB_HP_CAN1_TX_IRQn     = 19, /*!< USB high priority or CAN1 TX */
    USB_LP_CAN1_RX0_IRQn    = 20, /*!< USB low priority or CAN1 RX0 */
    CAN1_RX1_IRQn           = 21, /*!< CAN1 RX1 */
    CAN1_SCE_IRQn           = 22, /*!< CAN1 SCE */
    EXTI9_5_IRQn            = 23, /*!< EXTI lines 9..5 */
    TIM1_BRK_TIM9_IRQn      = 24, /*!< TIM1 break (legacy vector name) */
    TIM1_UP_TIM10_IRQn      = 25, /*!< TIM1 update and TIM10 */
    TIM1_TRG_COM_TIM11_IRQn = 26, /*!< TIM1 trigger/commutation and TIM11 */
    TIM1_CC_IRQn            = 27, /*!< TIM1 capture compare */
    TIM2_IRQn               = 28, /*!< TIM2 global */
    TIM3_IRQn               = 29, /*!< TIM3 global */
    TIM4_IRQn               = 30, /*!< TIM4 global */
    I2C1_EV_IRQn            = 31, /*!< I2C1 event */
    I2C1_ER_IRQn            = 32, /*!< I2C1 error */
    I2C2_EV_IRQn            = 33, /*!< I2C2 event */
    I2C2_ER_IRQn            = 34, /*!< I2C2 error */
    SPI1_IRQn               = 35, /*!< SPI1 global */
    SPI2_IRQn               = 36, /*!< SPI2 global */
    USART1_IRQn             = 37, /*!< USART1 global */
    USART2_IRQn             = 38, /*!< USART2 global */
    USART3_IRQn             = 39, /*!< USART3 global */
    EXTI15_10_IRQn          = 40, /*!< EXTI lines 15..10 */
    RTCAlarm_IRQn           = 41, /*!< RTC alarm via EXTI */
    USBWakeUp_IRQn          = 42, /*!< USB wakeup via EXTI */
    TIM8_BRK_TIM12_IRQn     = 43, /*!< TIM8 break (legacy vector name) */
    TIM8_UP_TIM13_IRQn      = 44, /*!< TIM8 update (legacy vector name) */
    TIM8_TRG_COM_TIM14_IRQn = 45, /*!< TIM8 trigger/commutation (legacy vector name) */
    TIM8_CC_IRQn            = 46, /*!< TIM8 capture compare */
    ADC3_IRQn               = 47, /*!< ADC3 global */
    FSMC_IRQn               = 48, /*!< FSMC global */
    SDIO_IRQn               = 49, /*!< SDIO global */
    TIM5_IRQn               = 50, /*!< TIM5 global */
    SPI3_IRQn               = 51, /*!< SPI3 global */
    UART4_IRQn              = 52, /*!< UART4 global */
    UART5_IRQn              = 53, /*!< UART5 global */
    TIM6_IRQn               = 54, /*!< TIM6 global */
    TIM7_IRQn               = 55, /*!< TIM7 global */
    DMA2_Channel1_IRQn      = 56, /*!< DMA2 channel 1 */
    DMA2_Channel2_IRQn      = 57, /*!< DMA2 channel 2 */
    DMA2_Channel3_IRQn      = 58, /*!< DMA2 channel 3 */
    DMA2_Channel4_5_IRQn    = 59, /*!< DMA2 channel 4 and channel 5 */
    QUADSPI_IRQn            = 60, /*!< QuadSPI global */
    SYMC_IRQn               = 68, /*!< Symmetric crypto global */
    TRNG_IRQn               = 69, /*!< True random number generator */
    SENSOR_IRQn             = 70  /*!< Security sensor global */
} IRQn_Type;

#include "core_cm3.h"
#include "system_mh22xx.h"

/**
 * @brief Common driver return status codes.
 */
typedef enum {
    MH_OK          = 0,  /*!< Operation succeeded */
    MH_ERR_PARAM   = -1, /*!< Invalid parameter */
    MH_ERR_TIMEOUT = -2, /*!< Hardware wait timeout */
    MH_ERR_BUSY    = -3, /*!< Peripheral busy */
    MH_ERR_HW      = -4  /*!< Hardware error */
} mh_status_t;

/* Bit and register access helpers */
#define MH_BIT(n)                     (1UL << (n))
#define MH_FIELD_PREP(mask, pos, val) ((((uint32_t)(val)) << (pos)) & (mask))
#define MH_FIELD_GET(mask, pos, reg)  ((((uint32_t)(reg)) & (mask)) >> (pos))
#define MH_REG_SET(reg, mask)         ((reg) |= (mask))
#define MH_REG_CLR(reg, mask)         ((reg) &= ~(mask))
#define MH_REG_MOD(reg, clr, set)     ((reg) = ((reg) & ~(clr)) | (set))
#define MH_REG_READ(reg)              ((reg))
#define MH_REG_WRITE(reg, val)        ((reg) = (val))

/* Optional runtime assertion */
#ifdef MH_USE_ASSERT
void mh_assert_failed(const char *file, uint32_t line);
#define MH_ASSERT(expr)            ((expr) ? (void)0 : mh_assert_failed(__FILE__, __LINE__))
#else
#define MH_ASSERT(expr)            ((void)0)
#endif

/* Memory base addresses */
#define FLASH_BASE                 (0x08000000UL)
#define SRAM_BASE                  (0x20000000UL)
#define PERIPH_BASE                (0x40000000UL)
#define SRAM_BB_BASE               (0x22000000UL)
#define PERIPH_BB_BASE             (0x42000000UL)
#define FSMC_REG_BASE              (0xA0000000UL)
#define QSPI_REG_BASE              (0xB0000000UL)
#define DSP_BASE                   (0x50061000UL)
#define OB_BASE                    (0x1FFFF800UL)

/* Peripheral bus base addresses */
#define APB1_BASE                  (PERIPH_BASE)
#define APB2_BASE                  (PERIPH_BASE + 0x00010000UL)
#define AHB_BASE                   (PERIPH_BASE + 0x00020000UL)
#define SDIO_BASE                  (PERIPH_BASE + 0x00018000UL)

/* APB1 peripheral base addresses */
#define TIM2_BASE                  (APB1_BASE + 0x0000UL)
#define TIM3_BASE                  (APB1_BASE + 0x0400UL)
#define TIM4_BASE                  (APB1_BASE + 0x0800UL)
#define TIM5_BASE                  (APB1_BASE + 0x0C00UL)
#define TIM6_BASE                  (APB1_BASE + 0x1000UL)
#define TIM7_BASE                  (APB1_BASE + 0x1400UL)
#define RTC_BASE                   (APB1_BASE + 0x2800UL)
#define WWDG_BASE                  (APB1_BASE + 0x2C00UL)
#define IWDG_BASE                  (APB1_BASE + 0x3000UL)
#define SPI2_BASE                  (APB1_BASE + 0x3800UL)
#define SPI3_BASE                  (APB1_BASE + 0x3C00UL)
#define USART2_BASE                (APB1_BASE + 0x4400UL)
#define USART3_BASE                (APB1_BASE + 0x4800UL)
#define UART4_BASE                 (APB1_BASE + 0x4C00UL)
#define UART5_BASE                 (APB1_BASE + 0x5000UL)
#define I2C1_BASE                  (APB1_BASE + 0x5400UL)
#define I2C2_BASE                  (APB1_BASE + 0x5800UL)
#define CAN1_BASE                  (APB1_BASE + 0x6400UL)
#define BKP_BASE                   (APB1_BASE + 0x6C00UL)
#define PWR_BASE                   (APB1_BASE + 0x7000UL)
#define DAC_BASE                   (APB1_BASE + 0x7400UL)

/* APB2 peripheral base addresses */
#define AFIO_BASE                  (APB2_BASE + 0x0000UL)
#define EXTI_BASE                  (APB2_BASE + 0x0400UL)
#define GPIOA_BASE                 (APB2_BASE + 0x0800UL)
#define GPIOB_BASE                 (APB2_BASE + 0x0C00UL)
#define GPIOC_BASE                 (APB2_BASE + 0x1000UL)
#define GPIOD_BASE                 (APB2_BASE + 0x1400UL)
#define GPIOE_BASE                 (APB2_BASE + 0x1800UL)
#define GPIOF_BASE                 (APB2_BASE + 0x1C00UL)
#define GPIOG_BASE                 (APB2_BASE + 0x2000UL)
#define ADC1_BASE                  (APB2_BASE + 0x2400UL)
#define ADC2_BASE                  (APB2_BASE + 0x2800UL)
#define TIM1_BASE                  (APB2_BASE + 0x2C00UL)
#define SPI1_BASE                  (APB2_BASE + 0x3000UL)
#define TIM8_BASE                  (APB2_BASE + 0x3400UL)
#define USART1_BASE                (APB2_BASE + 0x3800UL)
#define ADC3_BASE                  (APB2_BASE + 0x3C00UL)
#define TIM10_BASE                 (APB2_BASE + 0x5000UL)
#define TIM11_BASE                 (APB2_BASE + 0x5400UL)
#define SYSCFG_BASE                (APB2_BASE + 0x6C00UL)
#define OTP_BASE                   (APB2_BASE + 0x6C50UL)

/* AHB peripheral base addresses */
#define DMA1_BASE                  (AHB_BASE + 0x0000UL)
#define DMA1_CHANNEL1_BASE         (AHB_BASE + 0x0008UL)
#define DMA1_CHANNEL2_BASE         (AHB_BASE + 0x001CUL)
#define DMA1_CHANNEL3_BASE         (AHB_BASE + 0x0030UL)
#define DMA1_CHANNEL4_BASE         (AHB_BASE + 0x0044UL)
#define DMA1_CHANNEL5_BASE         (AHB_BASE + 0x0058UL)
#define DMA1_CHANNEL6_BASE         (AHB_BASE + 0x006CUL)
#define DMA1_CHANNEL7_BASE         (AHB_BASE + 0x0080UL)
#define DMA2_BASE                  (AHB_BASE + 0x0400UL)
#define DMA2_CHANNEL1_BASE         (AHB_BASE + 0x0408UL)
#define DMA2_CHANNEL2_BASE         (AHB_BASE + 0x041CUL)
#define DMA2_CHANNEL3_BASE         (AHB_BASE + 0x0430UL)
#define DMA2_CHANNEL4_BASE         (AHB_BASE + 0x0444UL)
#define DMA2_CHANNEL5_BASE         (AHB_BASE + 0x0458UL)
#define RCC_BASE                   (AHB_BASE + 0x1000UL)
#define FLASH_REG_BASE             (AHB_BASE + 0x2000UL)
#define CRC_BASE                   (AHB_BASE + 0x3000UL)
#define TRNG_BASE                  (AHB_BASE + 0x10040800UL)

/* FSMC bank register base addresses */
#define FSMC_BANK1_BASE            (FSMC_REG_BASE + 0x0000UL)
#define FSMC_BANK1E_BASE           (FSMC_REG_BASE + 0x0104UL)
#define FSMC_BANK2_BASE            (FSMC_REG_BASE + 0x0060UL)
#define FSMC_BANK3_BASE            (FSMC_REG_BASE + 0x0080UL)
#define FSMC_BANK4_BASE            (FSMC_REG_BASE + 0x00A0UL)

/* Debug MCU base address */
#define DBGMCU_BASE                (0xE0042000UL)

#include "mh22xx_reg.h"

#if defined(MH22XX_USE_STDPERIPH) || defined(USE_STDPERIPH_DRIVER)
#include "mh22xx_conf.h"
#endif

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_H */
