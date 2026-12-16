/**
 * @file    mh22xx_reg.h
 * @brief   Peripheral register structures, instance pointers, and bitfield masks for MH22xx MCUs.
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

#ifndef MH22XX_REG_H
#define MH22XX_REG_H

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================================
 * 1. RCC (Reset and Clock Control)
 * ========================================================================== */
typedef struct {
    __IO uint32_t cr;                /* 0x00: Clock control register */
    __IO uint32_t cfgr;              /* 0x04: Clock configuration register */
    __IO uint32_t cir;               /* 0x08: Clock interrupt register */
    __IO uint32_t apb2rstr;          /* 0x0C: APB2 peripheral reset register */
    __IO uint32_t apb1rstr;          /* 0x10: APB1 peripheral reset register */
    __IO uint32_t ahbenr;            /* 0x14: AHB peripheral clock enable register */
    __IO uint32_t apb2enr;           /* 0x18: APB2 peripheral clock enable register */
    __IO uint32_t apb1enr;           /* 0x1C: APB1 peripheral clock enable register */
    __IO uint32_t bdcr;              /* 0x20: Backup domain control register */
    __IO uint32_t csr;               /* 0x24: Control/status register */
    uint32_t      reserved0[2];      /* 0x28-0x2C: Reserved */
    __IO uint32_t mco_val;           /* 0x30: Extended MCO divider/value register */
    uint32_t      reserved1[47];     /* 0x34-0xEC: Reserved */
    __IO uint32_t syscfg_config;     /* 0xF0: Extended AHB clock config (QSPI/DSP/SYSCFG) */
} rcc_reg_t;

#define RCC ((rcc_reg_t *)RCC_BASE)

/* RCC_CR */
#define RCC_CR_HSION_POS               (0U)
#define RCC_CR_HSION_MASK              (1UL << RCC_CR_HSION_POS)
#define RCC_CR_HSIRDY_POS              (1U)
#define RCC_CR_HSIRDY_MASK             (1UL << RCC_CR_HSIRDY_POS)
#define RCC_CR_HSITRIM_POS             (3U)
#define RCC_CR_HSITRIM_MASK            (0x1FUL << RCC_CR_HSITRIM_POS)
#define RCC_CR_HSICAL_POS              (8U)
#define RCC_CR_HSICAL_MASK             (0xFFUL << RCC_CR_HSICAL_POS)
#define RCC_CR_HSEON_POS               (16U)
#define RCC_CR_HSEON_MASK              (1UL << RCC_CR_HSEON_POS)
#define RCC_CR_HSERDY_POS              (17U)
#define RCC_CR_HSERDY_MASK             (1UL << RCC_CR_HSERDY_POS)
#define RCC_CR_HSEBYP_POS              (18U)
#define RCC_CR_HSEBYP_MASK             (1UL << RCC_CR_HSEBYP_POS)
#define RCC_CR_CSSON_POS               (19U)
#define RCC_CR_CSSON_MASK              (1UL << RCC_CR_CSSON_POS)
#define RCC_CR_PLLON_POS               (24U)
#define RCC_CR_PLLON_MASK              (1UL << RCC_CR_PLLON_POS)
#define RCC_CR_PLLRDY_POS              (25U)
#define RCC_CR_PLLRDY_MASK             (1UL << RCC_CR_PLLRDY_POS)

/* RCC_CFGR */
#define RCC_CFGR_SW_POS                (0U)
#define RCC_CFGR_SW_MASK               (0x03UL << RCC_CFGR_SW_POS)
#define RCC_CFGR_SWS_POS               (2U)
#define RCC_CFGR_SWS_MASK              (0x03UL << RCC_CFGR_SWS_POS)
#define RCC_CFGR_HPRE_POS              (4U)
#define RCC_CFGR_HPRE_MASK             (0x0FUL << RCC_CFGR_HPRE_POS)
#define RCC_CFGR_PPRE1_POS             (8U)
#define RCC_CFGR_PPRE1_MASK            (0x07UL << RCC_CFGR_PPRE1_POS)
#define RCC_CFGR_PPRE2_POS             (11U)
#define RCC_CFGR_PPRE2_MASK            (0x07UL << RCC_CFGR_PPRE2_POS)
#define RCC_CFGR_ADCPRE_POS            (14U)
#define RCC_CFGR_ADCPRE_MASK           (0x03UL << RCC_CFGR_ADCPRE_POS)
#define RCC_CFGR_ADCPRE_EXT_POS        (28U)
#define RCC_CFGR_ADCPRE_EXT_MASK       (0x03UL << RCC_CFGR_ADCPRE_EXT_POS)
#define RCC_CFGR_PLLSRC_POS            (16U)
#define RCC_CFGR_PLLSRC_MASK           (1UL << RCC_CFGR_PLLSRC_POS)
#define RCC_CFGR_PLLXTPRE_POS          (17U)
#define RCC_CFGR_PLLXTPRE_MASK         (1UL << RCC_CFGR_PLLXTPRE_POS)
#define RCC_CFGR_PLLMUL_POS            (18U)
#define RCC_CFGR_PLLMUL_MASK           (0x0FUL << RCC_CFGR_PLLMUL_POS)
#define RCC_CFGR_USBPRE_POS            (22U)
#define RCC_CFGR_USBPRE_MASK           (1UL << RCC_CFGR_USBPRE_POS)
#define RCC_CFGR_MCO_POS               (24U)
#define RCC_CFGR_MCO_MASK              (0x07UL << RCC_CFGR_MCO_POS)
#define RCC_CFGR_PLLMUL_EXT_POS        (27U)
#define RCC_CFGR_PLLMUL_EXT_MASK       (1UL << RCC_CFGR_PLLMUL_EXT_POS)
#define RCC_CFGR_PLLSRC_HSI_NODIV_POS  (30U)
#define RCC_CFGR_PLLSRC_HSI_NODIV_MASK (1UL << RCC_CFGR_PLLSRC_HSI_NODIV_POS)
#define RCC_CFGR_USBPRE_EXT_POS        (31U)
#define RCC_CFGR_USBPRE_EXT_MASK       (1UL << RCC_CFGR_USBPRE_EXT_POS)

/* RCC_BDCR */
#define RCC_BDCR_LSEON_POS             (0U)
#define RCC_BDCR_LSEON_MASK            (1UL << RCC_BDCR_LSEON_POS)
#define RCC_BDCR_LSERDY_POS            (1U)
#define RCC_BDCR_LSERDY_MASK           (1UL << RCC_BDCR_LSERDY_POS)
#define RCC_BDCR_LSEBYP_POS            (2U)
#define RCC_BDCR_LSEBYP_MASK           (1UL << RCC_BDCR_LSEBYP_POS)
#define RCC_BDCR_RTCSEL_POS            (8U)
#define RCC_BDCR_RTCSEL_MASK           (0x03UL << RCC_BDCR_RTCSEL_POS)
#define RCC_BDCR_RTCEN_POS             (15U)
#define RCC_BDCR_RTCEN_MASK            (1UL << RCC_BDCR_RTCEN_POS)
#define RCC_BDCR_BDRST_POS             (16U)
#define RCC_BDCR_BDRST_MASK            (1UL << RCC_BDCR_BDRST_POS)

/* RCC_CSR */
#define RCC_CSR_LSION_POS              (0U)
#define RCC_CSR_LSION_MASK             (1UL << RCC_CSR_LSION_POS)
#define RCC_CSR_LSIRDY_POS             (1U)
#define RCC_CSR_LSIRDY_MASK            (1UL << RCC_CSR_LSIRDY_POS)
#define RCC_CSR_RMVF_POS               (24U)
#define RCC_CSR_RMVF_MASK              (1UL << RCC_CSR_RMVF_POS)

/* ============================================================================
 * 2. GPIO & AFIO
 * ========================================================================== */
typedef struct {
    __IO uint32_t crl;          /* 0x00: Port configuration register low */
    __IO uint32_t crh;          /* 0x04: Port configuration register high */
    __I  uint32_t idr;          /* 0x08: Port input data register */
    __IO uint32_t odr;          /* 0x0C: Port output data register */
    __O  uint32_t bsrr;         /* 0x10: Port bit set/reset register */
    __O  uint32_t brr;          /* 0x14: Port bit reset register */
    __IO uint32_t lckr;         /* 0x18: Port configuration lock register */
    uint32_t      reserved0[5]; /* 0x1C-0x2C: Reserved */
    __IO uint32_t pupden;       /* 0x30: Pull-up/pull-down enable extension */
    __IO uint32_t pupdlock;     /* 0x34: Pull-up/pull-down lock extension */
} gpio_reg_t;

typedef struct {
    __IO uint32_t evcr;         /* 0x00: Event control register */
    __IO uint32_t mapr1;        /* 0x04: AF remap and debug I/O config register 1 */
    __IO uint32_t exticr[4];    /* 0x08-0x14: External interrupt config registers 1..4 */
    uint32_t      reserved0;    /* 0x18: Reserved */
    __IO uint32_t mapr2;        /* 0x1C: AF remap and debug I/O config register 2 */
    __IO uint32_t mapr3;        /* 0x20: AF remap and debug I/O config register 3 */
} afio_reg_t;

#define GPIOA ((gpio_reg_t *)GPIOA_BASE)
#define GPIOB ((gpio_reg_t *)GPIOB_BASE)
#define GPIOC ((gpio_reg_t *)GPIOC_BASE)
#define GPIOD ((gpio_reg_t *)GPIOD_BASE)
#define GPIOE ((gpio_reg_t *)GPIOE_BASE)
#define GPIOF ((gpio_reg_t *)GPIOF_BASE)
#define GPIOG ((gpio_reg_t *)GPIOG_BASE)
#define AFIO  ((afio_reg_t *)AFIO_BASE)

/* ============================================================================
 * 3. EXTI (External Interrupt / Event Controller)
 * ========================================================================== */
typedef struct {
    __IO uint32_t imr;   /* 0x00: Interrupt mask register */
    __IO uint32_t emr;   /* 0x04: Event mask register */
    __IO uint32_t rtsr;  /* 0x08: Rising trigger selection register */
    __IO uint32_t ftsr;  /* 0x0C: Falling trigger selection register */
    __IO uint32_t swier; /* 0x10: Software interrupt event register */
    __IO uint32_t pr;    /* 0x14: Pending register */
} exti_reg_t;

#define EXTI ((exti_reg_t *)EXTI_BASE)

/* ============================================================================
 * 4. PWR & BKP
 * ========================================================================== */
typedef struct {
    __IO uint32_t cr;           /* 0x00: Power control register */
    __IO uint32_t csr;          /* 0x04: Power control/status register */
    uint32_t      reserved0[2]; /* 0x08-0x0C: Reserved */
    __IO uint32_t csr2;         /* 0x10: Extended power control/status register */
} pwr_reg_t;

typedef struct {
    uint32_t      reserved0;     /* 0x00: Reserved */
    __IO uint16_t dr1;           /* 0x04: Backup data register 1 */
    uint16_t      reserved1;
    __IO uint16_t dr2;           /* 0x08: Backup data register 2 */
    uint16_t      reserved2;
    __IO uint16_t dr3;           /* 0x0C: Backup data register 3 */
    uint16_t      reserved3;
    __IO uint16_t dr4;           /* 0x10: Backup data register 4 */
    uint16_t      reserved4;
    __IO uint16_t dr5;           /* 0x14: Backup data register 5 */
    uint16_t      reserved5;
    __IO uint16_t dr6;           /* 0x18: Backup data register 6 */
    uint16_t      reserved6;
    __IO uint16_t dr7;           /* 0x1C: Backup data register 7 */
    uint16_t      reserved7;
    __IO uint16_t dr8;           /* 0x20: Backup data register 8 */
    uint16_t      reserved8;
    __IO uint16_t dr9;           /* 0x24: Backup data register 9 */
    uint16_t      reserved9;
    __IO uint16_t dr10;          /* 0x28: Backup data register 10 */
    uint16_t      reserved10;
    __IO uint16_t rtccr;         /* 0x2C: RTC clock calibration register */
    uint16_t      reserved11;
    __IO uint16_t cr;            /* 0x30: Backup control register */
    uint16_t      reserved12;
    __IO uint16_t csr;           /* 0x34: Backup control/status register */
    uint16_t      reserved13[5]; /* 0x36-0x3E: Reserved */
    __IO uint16_t dr11;
    uint16_t      reserved14;
    __IO uint16_t dr12;
    uint16_t      reserved15;
    __IO uint16_t dr13;
    uint16_t      reserved16;
    __IO uint16_t dr14;
    uint16_t      reserved17;
    __IO uint16_t dr15;
    uint16_t      reserved18;
    __IO uint16_t dr16;
    uint16_t      reserved19;
    __IO uint16_t dr17;
    uint16_t      reserved20;
    __IO uint16_t dr18;
    uint16_t      reserved21;
    __IO uint16_t dr19;
    uint16_t      reserved22;
    __IO uint16_t dr20;
    uint16_t      reserved23;
    __IO uint16_t dr21;
    uint16_t      reserved24;
    __IO uint16_t dr22;
    uint16_t      reserved25;
    __IO uint16_t dr23;
    uint16_t      reserved26;
    __IO uint16_t dr24;
    uint16_t      reserved27;
    __IO uint16_t dr25;
    uint16_t      reserved28;
    __IO uint16_t dr26;
    uint16_t      reserved29;
    __IO uint16_t dr27;
    uint16_t      reserved30;
    __IO uint16_t dr28;
    uint16_t      reserved31;
    __IO uint16_t dr29;
    uint16_t      reserved32;
    __IO uint16_t dr30;
    uint16_t      reserved33;
    __IO uint16_t dr31;
    uint16_t      reserved34;
    __IO uint16_t dr32;
    uint16_t      reserved35;
    __IO uint16_t dr33;
    uint16_t      reserved36;
    __IO uint16_t dr34;
    uint16_t      reserved37;
    __IO uint16_t dr35;
    uint16_t      reserved38;
    __IO uint16_t dr36;
    uint16_t      reserved39;
    __IO uint16_t dr37;
    uint16_t      reserved40;
    __IO uint16_t dr38;
    uint16_t      reserved41;
    __IO uint16_t dr39;
    uint16_t      reserved42;
    __IO uint16_t dr40;
    uint16_t      reserved43;
    __IO uint16_t dr41;
    uint16_t      reserved44;
    __IO uint16_t dr42;
    uint16_t      reserved45;
} bkp_reg_t;

#define PWR ((pwr_reg_t *)PWR_BASE)
#define BKP ((bkp_reg_t *)BKP_BASE)

/* PWR_CR */
#define PWR_CR_LPDS_POS    (0U)
#define PWR_CR_LPDS_MASK   (1UL << PWR_CR_LPDS_POS)
#define PWR_CR_PDDS_POS    (1U)
#define PWR_CR_PDDS_MASK   (1UL << PWR_CR_PDDS_POS)
#define PWR_CR_CWUF_POS    (2U)
#define PWR_CR_CWUF_MASK   (1UL << PWR_CR_CWUF_POS)
#define PWR_CR_CSBF_POS    (3U)
#define PWR_CR_CSBF_MASK   (1UL << PWR_CR_CSBF_POS)
#define PWR_CR_PVDE_POS    (4U)
#define PWR_CR_PVDE_MASK   (1UL << PWR_CR_PVDE_POS)
#define PWR_CR_PLS_POS     (5U)
#define PWR_CR_PLS_MASK    (0x07UL << PWR_CR_PLS_POS)
#define PWR_CR_DBP_POS     (8U)
#define PWR_CR_DBP_MASK    (1UL << PWR_CR_DBP_POS)

/* PWR_CSR */
#define PWR_CSR_WUF_POS    (0U)
#define PWR_CSR_WUF_MASK   (1UL << PWR_CSR_WUF_POS)
#define PWR_CSR_SBF_POS    (1U)
#define PWR_CSR_SBF_MASK   (1UL << PWR_CSR_SBF_POS)
#define PWR_CSR_PVDO_POS   (2U)
#define PWR_CSR_PVDO_MASK  (1UL << PWR_CSR_PVDO_POS)
#define PWR_CSR_EWUP_POS   (8U)
#define PWR_CSR_EWUP_MASK  (1UL << PWR_CSR_EWUP_POS)

/* ============================================================================
 * 5. FLASH & Option Bytes
 * ========================================================================== */
typedef struct {
    __IO uint32_t acr;          /* 0x00: Flash access control register */
    __IO uint32_t keyr;         /* 0x04: Flash key register */
    __IO uint32_t optkeyr;      /* 0x08: Flash option key register */
    __IO uint32_t sr;           /* 0x0C: Flash status register */
    __IO uint32_t cr;           /* 0x10: Flash control register */
    __IO uint32_t ar;           /* 0x14: Flash address register */
    uint32_t      reserved0;    /* 0x18: Reserved */
    __IO uint32_t obr;          /* 0x1C: Option byte register */
    __IO uint32_t wrpr;         /* 0x20: Write protection register */
    uint32_t      reserved1[8]; /* 0x24-0x40: Reserved */
    __IO uint32_t keyr2;        /* 0x44: Bank 2 key register */
    uint32_t      reserved2;    /* 0x48: Reserved */
    __IO uint32_t sr2;          /* 0x4C: Bank 2 status register */
    __IO uint32_t cr2;          /* 0x50: Bank 2 control register */
    __IO uint32_t ar2;          /* 0x54: Bank 2 address register */
} flash_reg_t;

typedef struct {
    __IO uint16_t rdp;   /* 0x00: Read protection */
    __IO uint16_t user;  /* 0x02: User option byte */
    __IO uint16_t data0; /* 0x04: User data 0 */
    __IO uint16_t data1; /* 0x06: User data 1 */
    __IO uint16_t wrp0;  /* 0x08: Write protection 0 */
    __IO uint16_t wrp1;  /* 0x0A: Write protection 1 */
    __IO uint16_t wrp2;  /* 0x0C: Write protection 2 */
    __IO uint16_t wrp3;  /* 0x0E: Write protection 3 */
} ob_reg_t;

#define FLASH ((flash_reg_t *)FLASH_REG_BASE)
#define OB    ((ob_reg_t *)OB_BASE)

/* FLASH_ACR */
#define FLASH_ACR_LATENCY_POS   (0U)
#define FLASH_ACR_LATENCY_MASK  (0x07UL << FLASH_ACR_LATENCY_POS)
#define FLASH_ACR_HLFCYA_POS    (3U)
#define FLASH_ACR_HLFCYA_MASK   (1UL << FLASH_ACR_HLFCYA_POS)
#define FLASH_ACR_PRFTBE_POS    (4U)
#define FLASH_ACR_PRFTBE_MASK   (1UL << FLASH_ACR_PRFTBE_POS)
#define FLASH_ACR_PRFTBS_POS    (5U)
#define FLASH_ACR_PRFTBS_MASK   (1UL << FLASH_ACR_PRFTBS_POS)

/* FLASH_SR */
#define FLASH_SR_BSY_POS        (0U)
#define FLASH_SR_BSY_MASK       (1UL << FLASH_SR_BSY_POS)
#define FLASH_SR_PGERR_POS      (2U)
#define FLASH_SR_PGERR_MASK     (1UL << FLASH_SR_PGERR_POS)
#define FLASH_SR_WRPRTERR_POS   (4U)
#define FLASH_SR_WRPRTERR_MASK  (1UL << FLASH_SR_WRPRTERR_POS)
#define FLASH_SR_EOP_POS        (5U)
#define FLASH_SR_EOP_MASK       (1UL << FLASH_SR_EOP_POS)

/* FLASH_CR */
#define FLASH_CR_PG_POS         (0U)
#define FLASH_CR_PG_MASK        (1UL << FLASH_CR_PG_POS)
#define FLASH_CR_PER_POS        (1U)
#define FLASH_CR_PER_MASK       (1UL << FLASH_CR_PER_POS)
#define FLASH_CR_MER_POS        (2U)
#define FLASH_CR_MER_MASK       (1UL << FLASH_CR_MER_POS)
#define FLASH_CR_OPTPG_POS      (4U)
#define FLASH_CR_OPTPG_MASK     (1UL << FLASH_CR_OPTPG_POS)
#define FLASH_CR_OPTER_POS      (5U)
#define FLASH_CR_OPTER_MASK     (1UL << FLASH_CR_OPTER_POS)
#define FLASH_CR_STRT_POS       (6U)
#define FLASH_CR_STRT_MASK      (1UL << FLASH_CR_STRT_POS)
#define FLASH_CR_LOCK_POS       (7U)
#define FLASH_CR_LOCK_MASK      (1UL << FLASH_CR_LOCK_POS)
#define FLASH_CR_OPTWRE_POS     (9U)
#define FLASH_CR_OPTWRE_MASK    (1UL << FLASH_CR_OPTWRE_POS)
#define FLASH_CR_ERRIE_POS      (10U)
#define FLASH_CR_ERRIE_MASK     (1UL << FLASH_CR_ERRIE_POS)
#define FLASH_CR_EOPIE_POS      (12U)
#define FLASH_CR_EOPIE_MASK     (1UL << FLASH_CR_EOPIE_POS)

/* ============================================================================
 * 6. DMA
 * ========================================================================== */
typedef struct {
    __IO uint32_t ccr;   /* 0x00: Channel configuration register */
    __IO uint32_t cndtr; /* 0x04: Channel number of data register */
    __IO uint32_t cpar;  /* 0x08: Channel peripheral address register */
    __IO uint32_t cmar;  /* 0x0C: Channel memory address register */
} dma_channel_reg_t;

typedef struct {
    __I  uint32_t isr;   /* 0x00: Interrupt status register */
    __O  uint32_t ifcr;  /* 0x04: Interrupt flag clear register */
} dma_reg_t;

#define DMA1          ((dma_reg_t *)DMA1_BASE)
#define DMA1_CHANNEL1 ((dma_channel_reg_t *)DMA1_CHANNEL1_BASE)
#define DMA1_CHANNEL2 ((dma_channel_reg_t *)DMA1_CHANNEL2_BASE)
#define DMA1_CHANNEL3 ((dma_channel_reg_t *)DMA1_CHANNEL3_BASE)
#define DMA1_CHANNEL4 ((dma_channel_reg_t *)DMA1_CHANNEL4_BASE)
#define DMA1_CHANNEL5 ((dma_channel_reg_t *)DMA1_CHANNEL5_BASE)
#define DMA1_CHANNEL6 ((dma_channel_reg_t *)DMA1_CHANNEL6_BASE)
#define DMA1_CHANNEL7 ((dma_channel_reg_t *)DMA1_CHANNEL7_BASE)
#define DMA2          ((dma_reg_t *)DMA2_BASE)
#define DMA2_CHANNEL1 ((dma_channel_reg_t *)DMA2_CHANNEL1_BASE)
#define DMA2_CHANNEL2 ((dma_channel_reg_t *)DMA2_CHANNEL2_BASE)
#define DMA2_CHANNEL3 ((dma_channel_reg_t *)DMA2_CHANNEL3_BASE)
#define DMA2_CHANNEL4 ((dma_channel_reg_t *)DMA2_CHANNEL4_BASE)
#define DMA2_CHANNEL5 ((dma_channel_reg_t *)DMA2_CHANNEL5_BASE)

/* DMA_CCR */
#define DMA_CCR_EN_POS         (0U)
#define DMA_CCR_EN_MASK        (1UL << DMA_CCR_EN_POS)
#define DMA_CCR_TCIE_POS       (1U)
#define DMA_CCR_TCIE_MASK      (1UL << DMA_CCR_TCIE_POS)
#define DMA_CCR_HTIE_POS       (2U)
#define DMA_CCR_HTIE_MASK      (1UL << DMA_CCR_HTIE_POS)
#define DMA_CCR_TEIE_POS       (3U)
#define DMA_CCR_TEIE_MASK      (1UL << DMA_CCR_TEIE_POS)
#define DMA_CCR_DIR_POS        (4U)
#define DMA_CCR_DIR_MASK       (1UL << DMA_CCR_DIR_POS)
#define DMA_CCR_CIRC_POS       (5U)
#define DMA_CCR_CIRC_MASK      (1UL << DMA_CCR_CIRC_POS)
#define DMA_CCR_PINC_POS       (6U)
#define DMA_CCR_PINC_MASK      (1UL << DMA_CCR_PINC_POS)
#define DMA_CCR_MINC_POS       (7U)
#define DMA_CCR_MINC_MASK      (1UL << DMA_CCR_MINC_POS)
#define DMA_CCR_PSIZE_POS      (8U)
#define DMA_CCR_PSIZE_MASK     (0x03UL << DMA_CCR_PSIZE_POS)
#define DMA_CCR_MSIZE_POS      (10U)
#define DMA_CCR_MSIZE_MASK     (0x03UL << DMA_CCR_MSIZE_POS)
#define DMA_CCR_PL_POS         (12U)
#define DMA_CCR_PL_MASK        (0x03UL << DMA_CCR_PL_POS)
#define DMA_CCR_MEM2MEM_POS    (14U)
#define DMA_CCR_MEM2MEM_MASK   (1UL << DMA_CCR_MEM2MEM_POS)

/* ============================================================================
 * 7. ADC & DAC
 * ========================================================================== */
typedef struct {
    __IO uint32_t sr;    /* 0x00: Status register */
    __IO uint32_t cr1;   /* 0x04: Control register 1 */
    __IO uint32_t cr2;   /* 0x08: Control register 2 */
    __IO uint32_t smpr1; /* 0x0C: Sample time register 1 */
    __IO uint32_t smpr2; /* 0x10: Sample time register 2 */
    __IO uint32_t jofr1; /* 0x14: Injected channel data offset register 1 */
    __IO uint32_t jofr2; /* 0x18: Injected channel data offset register 2 */
    __IO uint32_t jofr3; /* 0x1C: Injected channel data offset register 3 */
    __IO uint32_t jofr4; /* 0x20: Injected channel data offset register 4 */
    __IO uint32_t htr;   /* 0x24: Watchdog high threshold register */
    __IO uint32_t ltr;   /* 0x28: Watchdog low threshold register */
    __IO uint32_t sqr1;  /* 0x2C: Regular sequence register 1 */
    __IO uint32_t sqr2;  /* 0x30: Regular sequence register 2 */
    __IO uint32_t sqr3;  /* 0x34: Regular sequence register 3 */
    __IO uint32_t jsqr;  /* 0x38: Injected sequence register */
    __I  uint32_t jdr1;  /* 0x3C: Injected data register 1 */
    __I  uint32_t jdr2;  /* 0x40: Injected data register 2 */
    __I  uint32_t jdr3;  /* 0x44: Injected data register 3 */
    __I  uint32_t jdr4;  /* 0x48: Injected data register 4 */
    __I  uint32_t dr;    /* 0x4C: Regular data register */
} adc_reg_t;

typedef struct {
    __IO uint32_t cr;      /* 0x00: Control register */
    __O  uint32_t swtrigr; /* 0x04: Software trigger register */
    __IO uint32_t dhr12r1; /* 0x08: Channel 1 12-bit right-aligned data */
    __IO uint32_t dhr12l1; /* 0x0C: Channel 1 12-bit left-aligned data */
    __IO uint32_t dhr8r1;  /* 0x10: Channel 1 8-bit right-aligned data */
    __IO uint32_t dhr12r2; /* 0x14: Channel 2 12-bit right-aligned data */
    __IO uint32_t dhr12l2; /* 0x18: Channel 2 12-bit left-aligned data */
    __IO uint32_t dhr8r2;  /* 0x1C: Channel 2 8-bit right-aligned data */
    __IO uint32_t dhr12rd; /* 0x20: Dual 12-bit right-aligned data */
    __IO uint32_t dhr12ld; /* 0x24: Dual 12-bit left-aligned data */
    __IO uint32_t dhr8rd;  /* 0x28: Dual 8-bit right-aligned data */
    __I  uint32_t dor1;    /* 0x2C: Channel 1 data output register */
    __I  uint32_t dor2;    /* 0x30: Channel 2 data output register */
} dac_reg_t;

#define ADC1 ((adc_reg_t *)ADC1_BASE)
#define ADC2 ((adc_reg_t *)ADC2_BASE)
#define ADC3 ((adc_reg_t *)ADC3_BASE)
#define DAC  ((dac_reg_t *)DAC_BASE)

/* ============================================================================
 * 8. TIM (Timers)
 * ========================================================================== */
typedef struct {
    __IO uint16_t cr1;
    uint16_t      reserved0;
    __IO uint16_t cr2;
    uint16_t      reserved1;
    __IO uint16_t smcr;
    uint16_t      reserved2;
    __IO uint16_t dier;
    uint16_t      reserved3;
    __IO uint16_t sr;
    uint16_t      reserved4;
    __IO uint16_t egr;
    uint16_t      reserved5;
    __IO uint16_t ccmr1;
    uint16_t      reserved6;
    __IO uint16_t ccmr2;
    uint16_t      reserved7;
    __IO uint16_t ccer;
    uint16_t      reserved8;
    __IO uint16_t cnt;
    uint16_t      reserved9;
    __IO uint16_t psc;
    uint16_t      reserved10;
    __IO uint16_t arr;
    uint16_t      reserved11;
    __IO uint16_t rcr;
    uint16_t      reserved12;
    __IO uint16_t ccr1;
    uint16_t      reserved13;
    __IO uint16_t ccr2;
    uint16_t      reserved14;
    __IO uint16_t ccr3;
    uint16_t      reserved15;
    __IO uint16_t ccr4;
    uint16_t      reserved16;
    __IO uint16_t bdtr;
    uint16_t      reserved17;
    __IO uint16_t dcr;
    uint16_t      reserved18;
    __IO uint16_t dmar;
    uint16_t      reserved19;
} tim_reg_t;

#define TIM1  ((tim_reg_t *)TIM1_BASE)
#define TIM2  ((tim_reg_t *)TIM2_BASE)
#define TIM3  ((tim_reg_t *)TIM3_BASE)
#define TIM4  ((tim_reg_t *)TIM4_BASE)
#define TIM5  ((tim_reg_t *)TIM5_BASE)
#define TIM6  ((tim_reg_t *)TIM6_BASE)
#define TIM7  ((tim_reg_t *)TIM7_BASE)
#define TIM8  ((tim_reg_t *)TIM8_BASE)
#define TIM10 ((tim_reg_t *)TIM10_BASE)
#define TIM11 ((tim_reg_t *)TIM11_BASE)

/* ============================================================================
 * 9. USART
 * ========================================================================== */
typedef struct {
    __IO uint16_t sr;
    uint16_t      reserved0;
    __IO uint16_t dr;
    uint16_t      reserved1;
    __IO uint16_t brr;
    uint16_t      reserved2;
    __IO uint16_t cr1;
    uint16_t      reserved3;
    __IO uint16_t cr2;
    uint16_t      reserved4;
    __IO uint16_t cr3;
    uint16_t      reserved5;
    __IO uint16_t gtpr;
    uint16_t      reserved6;
    __IO uint32_t cr4;
} usart_reg_t;

#define USART1 ((usart_reg_t *)USART1_BASE)
#define USART2 ((usart_reg_t *)USART2_BASE)
#define USART3 ((usart_reg_t *)USART3_BASE)
#define UART4  ((usart_reg_t *)UART4_BASE)
#define UART5  ((usart_reg_t *)UART5_BASE)

/* USART_CR1 */
#define USART_CR1_SBK_POS    (0U)
#define USART_CR1_SBK_MASK   (1UL << USART_CR1_SBK_POS)
#define USART_CR1_RWU_POS    (1U)
#define USART_CR1_RWU_MASK   (1UL << USART_CR1_RWU_POS)
#define USART_CR1_RE_POS     (2U)
#define USART_CR1_RE_MASK    (1UL << USART_CR1_RE_POS)
#define USART_CR1_TE_POS     (3U)
#define USART_CR1_TE_MASK    (1UL << USART_CR1_TE_POS)
#define USART_CR1_IDLEIE_POS (4U)
#define USART_CR1_IDLEIE_MASK (1UL << USART_CR1_IDLEIE_POS)
#define USART_CR1_RXNEIE_POS (5U)
#define USART_CR1_RXNEIE_MASK (1UL << USART_CR1_RXNEIE_POS)
#define USART_CR1_TCIE_POS   (6U)
#define USART_CR1_TCIE_MASK  (1UL << USART_CR1_TCIE_POS)
#define USART_CR1_TXEIE_POS  (7U)
#define USART_CR1_TXEIE_MASK (1UL << USART_CR1_TXEIE_POS)
#define USART_CR1_PEIE_POS   (8U)
#define USART_CR1_PEIE_MASK  (1UL << USART_CR1_PEIE_POS)
#define USART_CR1_PS_POS     (9U)
#define USART_CR1_PS_MASK    (1UL << USART_CR1_PS_POS)
#define USART_CR1_PCE_POS    (10U)
#define USART_CR1_PCE_MASK   (1UL << USART_CR1_PCE_POS)
#define USART_CR1_WAKE_POS   (11U)
#define USART_CR1_WAKE_MASK  (1UL << USART_CR1_WAKE_POS)
#define USART_CR1_M_POS      (12U)
#define USART_CR1_M_MASK     (1UL << USART_CR1_M_POS)
#define USART_CR1_UE_POS     (13U)
#define USART_CR1_UE_MASK    (1UL << USART_CR1_UE_POS)
#define USART_CR1_OVER8_POS  (15U)
#define USART_CR1_OVER8_MASK (1UL << USART_CR1_OVER8_POS)

/* ============================================================================
 * 10. SPI / I2S
 * ========================================================================== */
typedef struct {
    __IO uint16_t cr1;
    uint16_t      reserved0;
    __IO uint16_t cr2;
    uint16_t      reserved1;
    __IO uint16_t sr;
    uint16_t      reserved2;
    __IO uint16_t dr;
    uint16_t      reserved3;
    __IO uint16_t crcpr;
    uint16_t      reserved4;
    __IO uint16_t rxcrcr;
    uint16_t      reserved5;
    __IO uint16_t txcrcr;
    uint16_t      reserved6;
    __IO uint16_t i2scfgr;
    uint16_t      reserved7;
    __IO uint16_t i2spr;
    uint16_t      reserved8;
    uint32_t      reserved9[7]; /* 0x24-0x3C: Reserved */
    __IO uint32_t cr3;          /* 0x40: Extended control register 3 */
    __IO uint32_t sr2;          /* 0x44: Extended status register 2 */
    __IO uint32_t fifo_clr;     /* 0x48: FIFO clear register */
    __IO uint32_t i2s_ext;      /* 0x4C: Extended I2S configuration register */
    __IO uint32_t spi_ext;      /* 0x50: Extended SPI configuration register */
} spi_reg_t;

#define SPI1 ((spi_reg_t *)SPI1_BASE)
#define SPI2 ((spi_reg_t *)SPI2_BASE)
#define SPI3 ((spi_reg_t *)SPI3_BASE)

/* ============================================================================
 * 11. I2C
 * ========================================================================== */
typedef struct {
    __IO uint16_t cr1;
    uint16_t      reserved0;
    __IO uint16_t cr2;
    uint16_t      reserved1;
    __IO uint16_t oar1;
    uint16_t      reserved2;
    __IO uint16_t oar2;
    uint16_t      reserved3;
    __IO uint16_t dr;
    uint16_t      reserved4;
    __IO uint16_t sr1;
    uint16_t      reserved5;
    __IO uint16_t sr2;
    uint16_t      reserved6;
    __IO uint16_t ccr;
    uint16_t      reserved7;
    __IO uint16_t trise;
    uint16_t      reserved8;
    uint32_t      reserved9[51]; /* 0x24-0xEC: Reserved */
    __IO uint32_t pec_ctrl;      /* 0xF0: PEC control register */
    __IO uint32_t cr3;           /* 0xF4: Extended control register 3 */
    uint32_t      reserved10;    /* 0xF8: Reserved */
    __IO uint32_t filter;        /* 0xFC: Digital filter register */
} i2c_reg_t;

#define I2C1 ((i2c_reg_t *)I2C1_BASE)
#define I2C2 ((i2c_reg_t *)I2C2_BASE)

/* ============================================================================
 * 12. CAN
 * ========================================================================== */
typedef struct {
    __IO uint32_t tir;
    __IO uint32_t tdtr;
    __IO uint32_t tdlr;
    __IO uint32_t tdhr;
} can_tx_mailbox_reg_t;

typedef struct {
    __IO uint32_t rir;
    __IO uint32_t rdtr;
    __IO uint32_t rdlr;
    __IO uint32_t rdhr;
} can_fifo_mailbox_reg_t;

typedef struct {
    __IO uint32_t fr1;
    __IO uint32_t fr2;
} can_filter_reg_t;

typedef struct {
    __IO uint32_t          mcr;
    __IO uint32_t          msr;
    __IO uint32_t          tsr;
    __IO uint32_t          rf0r;
    __IO uint32_t          rf1r;
    __IO uint32_t          ier;
    __IO uint32_t          esr;
    __IO uint32_t          btr;
    uint32_t               reserved0[88];
    can_tx_mailbox_reg_t   tx_mailbox[3];
    can_fifo_mailbox_reg_t fifo_mailbox[2];
    uint32_t               reserved1[12];
    __IO uint32_t          fmr;
    __IO uint32_t          fm1r;
    uint32_t               reserved2;
    __IO uint32_t          fs1r;
    uint32_t               reserved3;
    __IO uint32_t          ffa1r;
    uint32_t               reserved4;
    __IO uint32_t          fa1r;
    uint32_t               reserved5[8];
    can_filter_reg_t       filter[28];
} can_reg_t;

#define CAN1 ((can_reg_t *)CAN1_BASE)

/* ============================================================================
 * 13. RTC, IWDG, WWDG, CRC, DBGMCU
 * ========================================================================== */
typedef struct {
    __IO uint16_t crh;
    uint16_t      reserved0;
    __IO uint16_t crl;
    uint16_t      reserved1;
    __IO uint16_t prlh;
    uint16_t      reserved2;
    __IO uint16_t prll;
    uint16_t      reserved3;
    __IO uint16_t divh;
    uint16_t      reserved4;
    __IO uint16_t divl;
    uint16_t      reserved5;
    __IO uint16_t cnth;
    uint16_t      reserved6;
    __IO uint16_t cntl;
    uint16_t      reserved7;
    __IO uint16_t alrh;
    uint16_t      reserved8;
    __IO uint16_t alrl;
    uint16_t      reserved9;
} rtc_reg_t;

typedef struct {
    __O  uint32_t kr;
    __IO uint32_t pr;
    __IO uint32_t rlr;
    __I  uint32_t sr;
} iwdg_reg_t;

typedef struct {
    __IO uint32_t cr;
    __IO uint32_t cfr;
    __IO uint32_t sr;
} wwdg_reg_t;

typedef struct {
    __IO uint32_t dr;
    __IO uint8_t  idr;
    uint8_t       reserved0;
    uint16_t      reserved1;
    __IO uint32_t cr;
    __IO uint32_t csr;
    __IO uint32_t ini;
    __IO uint32_t xor_val;
} crc_reg_t;

typedef struct {
    __I  uint32_t idcode;
    __IO uint32_t cr;
} dbgmcu_reg_t;

#define RTC    ((rtc_reg_t *)RTC_BASE)
#define IWDG   ((iwdg_reg_t *)IWDG_BASE)
#define WWDG   ((wwdg_reg_t *)WWDG_BASE)
#define CRC    ((crc_reg_t *)CRC_BASE)
#define DBGMCU ((dbgmcu_reg_t *)DBGMCU_BASE)

/* ============================================================================
 * 14. SDIO & FSMC
 * ========================================================================== */
typedef struct {
    __IO uint32_t power;
    __IO uint32_t clkcr;
    __IO uint32_t arg;
    __IO uint32_t cmd;
    __I  uint32_t respcmd;
    __I  uint32_t resp1;
    __I  uint32_t resp2;
    __I  uint32_t resp3;
    __I  uint32_t resp4;
    __IO uint32_t dtimer;
    __IO uint32_t dlen;
    __IO uint32_t dctrl;
    __I  uint32_t dcount;
    __I  uint32_t sta;
    __IO uint32_t icr;
    __IO uint32_t mask;
    uint32_t      reserved0[2];
    __I  uint32_t fifocnt;
    uint32_t      reserved1[13];
    __IO uint32_t fifo;
} sdio_reg_t;

typedef struct {
    __IO uint32_t btcr[8];
} fsmc_bank1_reg_t;

typedef struct {
    __IO uint32_t bwtr[7];
} fsmc_bank1e_reg_t;

typedef struct {
    __IO uint32_t pcr2;
    __IO uint32_t sr2;
    __IO uint32_t pmem2;
    __IO uint32_t patt2;
    uint32_t      reserved0;
    __IO uint32_t eccr2;
} fsmc_bank2_reg_t;

typedef struct {
    __IO uint32_t pcr3;
    __IO uint32_t sr3;
    __IO uint32_t pmem3;
    __IO uint32_t patt3;
    uint32_t      reserved0;
    __IO uint32_t eccr3;
} fsmc_bank3_reg_t;

typedef struct {
    __IO uint32_t pcr4;
    __IO uint32_t sr4;
    __IO uint32_t pmem4;
    __IO uint32_t patt4;
    __IO uint32_t pio4;
} fsmc_bank4_reg_t;

#define SDIO        ((sdio_reg_t *)SDIO_BASE)
#define FSMC_BANK1  ((fsmc_bank1_reg_t *)FSMC_BANK1_BASE)
#define FSMC_BANK1E ((fsmc_bank1e_reg_t *)FSMC_BANK1E_BASE)
#define FSMC_BANK2  ((fsmc_bank2_reg_t *)FSMC_BANK2_BASE)
#define FSMC_BANK3  ((fsmc_bank3_reg_t *)FSMC_BANK3_BASE)
#define FSMC_BANK4  ((fsmc_bank4_reg_t *)FSMC_BANK4_BASE)

/* ============================================================================
 * 15. MH22xx Extended Peripherals: TRNG, SYSCFG, OTP, QSPI, DSP
 * ========================================================================== */
typedef struct {
    __IO uint32_t csr;   /* 0x00: Control/status register */
    __IO uint32_t data;  /* 0x04: Random data register */
    __I  uint32_t res;   /* 0x08: Reserved */
    __IO uint32_t ama;   /* 0x0C: Analog control register */
    __IO uint32_t pn;    /* 0x10: PN register */
    __IO uint32_t index; /* 0x14: Index register */
} trng_reg_t;

typedef struct {
    __IO uint32_t lock;
    uint32_t      reserved0[50]; /* 0x04-0xC8 */
    __IO uint32_t ssc_clk_en;    /* 0xCC */
    uint32_t      reserved1[8];  /* 0xD0-0xEC */
    __IO uint32_t cr1;           /* 0xF0 */
    __IO uint32_t cr2;           /* 0xF4 */
    __IO uint32_t cr3;           /* 0xF8 */
    __IO uint32_t cr4;           /* 0xFC */
} syscfg_reg_t;

typedef struct {
    __IO uint32_t data[8]; /* 0x00-0x1C: OTP data registers 0..7 */
    __IO uint32_t ctrl;    /* 0x20: OTP control register */
    __IO uint32_t wr;      /* 0x24: OTP write register */
    __IO uint32_t t10ns;   /* 0x28: 10ns timing counter register */
    __IO uint32_t ldo;     /* 0x2C: OTP LDO control register */
} otp_reg_t;

typedef struct {
    __IO uint32_t cr;          /* 0x00: Control register */
    __IO uint32_t dcr;         /* 0x04: Device configuration register */
    __IO uint32_t sr;          /* 0x08: Status register */
    __IO uint32_t fcr;         /* 0x0C: Flag clear register */
    __IO uint32_t dlr;         /* 0x10: Data length register */
    __IO uint32_t ccr;         /* 0x14: Communication configuration register */
    __IO uint32_t ar;          /* 0x18: Address register */
    __IO uint32_t abr;         /* 0x1C: Alternate bytes register */
    __IO uint32_t dr;          /* 0x20: Data register */
    __IO uint32_t psmkr;       /* 0x24: Polling status mask register */
    __IO uint32_t psmar;       /* 0x28: Polling status match register */
    __IO uint32_t pir;         /* 0x2C: Polling interval register */
    __IO uint32_t lptr;        /* 0x30: Low power timeout register */
    uint32_t      reserved0[7];/* 0x34-0x4C: Reserved */
    __IO uint32_t cfg;         /* 0x50: Extended configuration register */
    uint32_t      reserved1[3];/* 0x54-0x5C: Reserved */
    __IO uint32_t cr1;         /* 0x60: Data configuration register 1 */
    uint32_t      reserved2[2];/* 0x64-0x68: Reserved */
    __IO uint32_t wr_ccr;      /* 0x6C: Memory-mapped write CCR */
    __IO uint32_t dly0;        /* 0x70: Delay register 0 */
    __IO uint32_t dly1;        /* 0x74: Delay register 1 */
    __IO uint32_t dly2;        /* 0x78: Delay register 2 */
    __IO uint32_t dly3;        /* 0x7C: Delay register 3 */
} qspi_reg_t;

typedef struct {
    __IO uint32_t div_a;
    __IO uint32_t div_b;
    __IO uint32_t div_c;
    __IO uint32_t div_d;
    __IO uint32_t sqrt_a;
    uint32_t      reserved1[2];
    __IO uint32_t sqrt_d;
    __IO uint32_t alu_c;
    __IO uint32_t cr;
    __IO uint32_t cr2;
    uint32_t      reserved2[5]; /* 0x2C-0x3C */
    __IO float    f_add_a;      /* 0x40 */
    __IO float    f_add_b;
    uint32_t      reserved3;
    __IO float    f_add_d;
    __IO float    f_sub_a;
    __IO float    f_sub_b;
    uint32_t      reserved4;
    __IO float    f_sub_d;
    __IO float    f_mul_a;
    __IO float    f_mul_b;
    uint32_t      reserved5;
    __IO float    f_mul_d;
    __IO float    f_div_a;
    __IO float    f_div_b;
    uint32_t      reserved6;
    __IO float    f_div_d;
    __IO float    f_sqrt_a;
    __IO float    f_sqrt_b;
    uint32_t      reserved7;
    __IO float    f_sqrt_d;
    __IO float    f_cmp_a;
    __IO float    f_cmp_b;
    uint32_t      reserved8;
    __IO uint32_t f_cmp_d;
    __IO float    f_f2i_a;
    uint32_t      reserved9[2];
    __IO int32_t  f_f2i_d;
    __IO int32_t  f_i2f_a;
    uint32_t      reserved10[2];
    __IO float    f_i2f_d;
    uint32_t      reserved11[12]; /* 0xC0-0xEC */
    __IO uint32_t f_sr;           /* 0xF0 */
    uint32_t      reserved12[3];  /* 0xF4-0xFC */
    __IO uint32_t r0;             /* 0x100 */
    __IO uint32_t r1;
    __IO uint32_t r2;
    __IO uint32_t r3;
    __IO uint32_t r4;
    __IO uint32_t r5;
    __IO uint32_t r6;
    __IO uint32_t r7;
    __IO uint32_t pc;
    uint32_t      reserved13[3];  /* 0x124-0x12C */
    __IO uint32_t func1_0;        /* 0x130 */
    __IO uint32_t func1_1;        /* 0x134 */
} dsp_reg_t;

#define TRNG    ((trng_reg_t *)TRNG_BASE)
#define SYSCFG  ((syscfg_reg_t *)SYSCFG_BASE)
#define OTP     ((otp_reg_t *)OTP_BASE)
#define QUADSPI ((qspi_reg_t *)QSPI_REG_BASE)
#define DSP     ((dsp_reg_t *)DSP_BASE)

#ifdef __cplusplus
}
#endif

#endif /* MH22XX_REG_H */
