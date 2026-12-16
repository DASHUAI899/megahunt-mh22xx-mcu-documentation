/**
 * @file    mh22xx_rcc.c
 * @brief   RCC peripheral driver implementation for MH22xx series MCUs.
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

#include "mh22xx_rcc.h"

#define RCC_CFGR_DEINIT_MASK1     (0xF8FF0000UL)
#define RCC_CFGR_DEINIT_MASK2     (0xFF80FFFFUL)
#define RCC_CIR_CLEAR_ALL_MASK    (0x009F0000UL)

#define RCC_CFGR_USBPRE_LOW_POS   (22U)
#define RCC_CFGR_USBPRE_LOW_MASK  (0x03UL << RCC_CFGR_USBPRE_LOW_POS)
#define RCC_CFGR_USBPRE_HIGH_POS  (31U)
#define RCC_CFGR_USBPRE_HIGH_MASK MH_BIT(RCC_CFGR_USBPRE_HIGH_POS)
#define RCC_CFGR_USBPRE_ALL_MASK  (RCC_CFGR_USBPRE_LOW_MASK | RCC_CFGR_USBPRE_HIGH_MASK)

#define RCC_CFGR_ADCPRE_EXT_SHIFT (26U)
#define RCC_ADCPRE_LOW_MASK       (0x03UL)
#define RCC_ADCPRE_HIGH_MASK      (0x0CUL)
#define RCC_PLLMUL_EXT_BASE       (0x10UL)

#define RCC_AHB_EXT_TAG_MASK      (0x80000000UL)
#define RCC_AHB_EXT_VAL_MASK      (0x7FFFFFFFUL)

#define RCC_CSR_PINRSTF_MASK      MH_BIT(26U)
#define RCC_CSR_PORRSTF_MASK      MH_BIT(27U)
#define RCC_CSR_SFTRSTF_MASK      MH_BIT(28U)
#define RCC_CSR_IWDGRSTF_MASK     MH_BIT(29U)
#define RCC_CSR_WWDGRSTF_MASK     MH_BIT(30U)
#define RCC_CSR_LPWRRSTF_MASK     MH_BIT(31U)

#define RCC_CIR_IT_EN_POS         (8U)
#define RCC_CIR_IT_EN_MASK        (0x1FUL)
#define RCC_CIR_IT_FLAG_MASK      (0x9FUL)
#define RCC_CIR_IT_CLR_POS        (16U)

static const uint8_t s_ahb_apb_presc[16] = {
    0U, 0U, 0U, 0U, 1U, 2U, 3U, 4U,
    1U, 2U, 3U, 4U, 6U, 7U, 8U, 9U
};

static const uint16_t s_adc_presc[16] = {
    2U, 4U, 6U, 8U,
    16U, 32U, 36U, 48U,
    64U, 72U, 96U, 120U,
    144U, 168U, 192U, 216U
};

void rcc_deinit(void)
{
    RCC->cr   |= RCC_CR_HSION_MASK;
    RCC->cfgr &= RCC_CFGR_DEINIT_MASK1;
    RCC->cr   &= ~(RCC_CR_HSEON_MASK | RCC_CR_CSSON_MASK | RCC_CR_PLLON_MASK);
    RCC->cr   &= ~RCC_CR_HSEBYP_MASK;
    RCC->cfgr &= RCC_CFGR_DEINIT_MASK2;
    RCC->cir   = RCC_CIR_CLEAR_ALL_MASK;
}

void rcc_hse_enable(void)
{
    RCC->cr |= RCC_CR_HSEON_MASK;
}

void rcc_hse_disable(void)
{
    RCC->cr &= ~(RCC_CR_HSEON_MASK | RCC_CR_HSEBYP_MASK);
}

void rcc_hse_bypass_enable(void)
{
    RCC->cr |= (RCC_CR_HSEON_MASK | RCC_CR_HSEBYP_MASK);
}

void rcc_hse_bypass_disable(void)
{
    RCC->cr &= ~RCC_CR_HSEBYP_MASK;
}

mh_status_t rcc_hse_wait_ready(void)
{
    uint32_t timeout = HSE_STARTUP_TIMEOUT;

    while (!rcc_flag_get(RCC_FLAG_HSERDY)) {
        if (timeout == 0UL) {
            return MH_ERR_TIMEOUT;
        }
        timeout--;
    }
    return MH_OK;
}

void rcc_hsi_enable(void)
{
    RCC->cr |= RCC_CR_HSION_MASK;
}

void rcc_hsi_disable(void)
{
    RCC->cr &= ~RCC_CR_HSION_MASK;
}

void rcc_hsi_trim_set(uint8_t trim)
{
    MH_ASSERT(RCC_HSI_TRIM_VALID(trim));
    MH_REG_MOD(RCC->cr, RCC_CR_HSITRIM_MASK, MH_FIELD_PREP(RCC_CR_HSITRIM_MASK, RCC_CR_HSITRIM_POS, trim));
}

void rcc_lse_enable(void)
{
    RCC->bdcr |= RCC_BDCR_LSEON_MASK;
}

void rcc_lse_disable(void)
{
    RCC->bdcr &= ~(RCC_BDCR_LSEON_MASK | RCC_BDCR_LSEBYP_MASK);
}

void rcc_lse_bypass_enable(void)
{
    RCC->bdcr |= (RCC_BDCR_LSEON_MASK | RCC_BDCR_LSEBYP_MASK);
}

void rcc_lse_bypass_disable(void)
{
    RCC->bdcr &= ~RCC_BDCR_LSEBYP_MASK;
}

void rcc_lsi_enable(void)
{
    RCC->csr |= RCC_CSR_LSION_MASK;
}

void rcc_lsi_disable(void)
{
    RCC->csr &= ~RCC_CSR_LSION_MASK;
}

void rcc_pll_config(rcc_pll_src_t src, rcc_pll_mul_t mul)
{
    uint32_t clr_mask = RCC_CFGR_PLLSRC_MASK | RCC_CFGR_PLLXTPRE_MASK |
                        RCC_CFGR_PLLMUL_MASK | RCC_CFGR_PLLMUL_EXT_MASK |
                        RCC_CFGR_PLLSRC_HSI_NODIV_MASK;

    MH_ASSERT(RCC_PLL_SRC_VALID(src));
    MH_ASSERT(RCC_PLL_MUL_VALID(mul));
    MH_REG_MOD(RCC->cfgr, clr_mask, ((uint32_t)src | (uint32_t)mul));
}

void rcc_pll_enable(void)
{
    RCC->cr |= RCC_CR_PLLON_MASK;
}

void rcc_pll_disable(void)
{
    RCC->cr &= ~RCC_CR_PLLON_MASK;
}

void rcc_css_enable(void)
{
    RCC->cr |= RCC_CR_CSSON_MASK;
}

void rcc_css_disable(void)
{
    RCC->cr &= ~RCC_CR_CSSON_MASK;
}

void rcc_sysclk_select(rcc_sysclk_src_t src)
{
    MH_ASSERT(RCC_SYSCLK_SRC_VALID(src));
    MH_REG_MOD(RCC->cfgr, RCC_CFGR_SW_MASK, MH_FIELD_PREP(RCC_CFGR_SW_MASK, RCC_CFGR_SW_POS, src));
}

rcc_sysclk_src_t rcc_sysclk_source_get(void)
{
    return (rcc_sysclk_src_t)MH_FIELD_GET(RCC_CFGR_SWS_MASK, RCC_CFGR_SWS_POS, RCC->cfgr);
}

void rcc_hclk_div_set(rcc_hclk_div_t div)
{
    MH_ASSERT(RCC_HCLK_DIV_VALID(div));
    MH_REG_MOD(RCC->cfgr, RCC_CFGR_HPRE_MASK, MH_FIELD_PREP(RCC_CFGR_HPRE_MASK, RCC_CFGR_HPRE_POS, div));
}

void rcc_pclk1_div_set(rcc_pclk_div_t div)
{
    MH_ASSERT(RCC_PCLK_DIV_VALID(div));
    MH_REG_MOD(RCC->cfgr, RCC_CFGR_PPRE1_MASK, MH_FIELD_PREP(RCC_CFGR_PPRE1_MASK, RCC_CFGR_PPRE1_POS, div));
}

void rcc_pclk2_div_set(rcc_pclk_div_t div)
{
    MH_ASSERT(RCC_PCLK_DIV_VALID(div));
    MH_REG_MOD(RCC->cfgr, RCC_CFGR_PPRE2_MASK, MH_FIELD_PREP(RCC_CFGR_PPRE2_MASK, RCC_CFGR_PPRE2_POS, div));
}

void rcc_adcclk_div_set(rcc_adcclk_div_t div)
{
    uint32_t clr_mask = RCC_CFGR_ADCPRE_MASK | RCC_CFGR_ADCPRE_EXT_MASK;

    MH_ASSERT(RCC_ADCCLK_DIV_VALID(div));
    MH_REG_MOD(RCC->cfgr, clr_mask, (uint32_t)div);
}

void rcc_usbclk_div_set(rcc_usbclk_div_t div)
{
    uint32_t val;

    MH_ASSERT(RCC_USBCLK_DIV_VALID(div));
    val = MH_FIELD_PREP(RCC_CFGR_USBPRE_LOW_MASK, RCC_CFGR_USBPRE_LOW_POS, div) |
          MH_FIELD_PREP(RCC_CFGR_USBPRE_HIGH_MASK, RCC_CFGR_USBPRE_HIGH_POS, ((uint32_t)div >> 2U));
    MH_REG_MOD(RCC->cfgr, RCC_CFGR_USBPRE_ALL_MASK, val);
}

void rcc_rtc_clock_select(rcc_rtc_clk_t src)
{
    MH_ASSERT(RCC_RTC_CLK_VALID(src));
    MH_REG_MOD(RCC->bdcr, RCC_BDCR_RTCSEL_MASK, MH_FIELD_PREP(RCC_BDCR_RTCSEL_MASK, RCC_BDCR_RTCSEL_POS, src));
}

void rcc_rtc_clock_enable(void)
{
    RCC->bdcr |= RCC_BDCR_RTCEN_MASK;
}

void rcc_rtc_clock_disable(void)
{
    RCC->bdcr &= ~RCC_BDCR_RTCEN_MASK;
}

void rcc_backup_reset_enable(void)
{
    RCC->bdcr |= RCC_BDCR_BDRST_MASK;
}

void rcc_backup_reset_disable(void)
{
    RCC->bdcr &= ~RCC_BDCR_BDRST_MASK;
}

void rcc_mco_config(rcc_mco_src_t src)
{
    MH_ASSERT(RCC_MCO_SRC_VALID(src));
    if ((uint32_t)src <= (uint32_t)RCC_MCO_PLL_DIV2) {
        MH_REG_MOD(RCC->cfgr, RCC_CFGR_MCO_MASK, MH_FIELD_PREP(RCC_CFGR_MCO_MASK, RCC_CFGR_MCO_POS, src));
        if ((uint32_t)src >= (uint32_t)RCC_MCO_HSE) {
            RCC->mco_val = (uint32_t)src - (uint32_t)RCC_MCO_HSE;
        }
    } else {
        MH_REG_MOD(RCC->cfgr, RCC_CFGR_MCO_MASK,
                   MH_FIELD_PREP(RCC_CFGR_MCO_MASK, RCC_CFGR_MCO_POS, RCC_MCO_PLL_DIV2));
        RCC->mco_val = (uint32_t)src - (uint32_t)RCC_MCO_HSE;
    }
}

void rcc_clocks_get(rcc_clocks_t *clocks)
{
    uint32_t cfgr = RCC->cfgr;
    uint32_t sws  = MH_FIELD_GET(RCC_CFGR_SWS_MASK, RCC_CFGR_SWS_POS, cfgr);
    uint32_t idx;

    MH_ASSERT(clocks != NULL);
    if (clocks == NULL) {
        return;
    }

    switch (sws) {
    case RCC_SYSCLK_HSI:
        clocks->sysclk = HSI_VALUE;
        break;
    case RCC_SYSCLK_HSE:
        clocks->sysclk = HSE_VALUE;
        break;
    case RCC_SYSCLK_PLL: {
        uint32_t pllmul = MH_FIELD_GET(RCC_CFGR_PLLMUL_MASK, RCC_CFGR_PLLMUL_POS, cfgr);

        if ((cfgr & RCC_CFGR_PLLMUL_EXT_MASK) != 0UL) {
            pllmul = (RCC_PLLMUL_EXT_BASE | pllmul) + 1UL;
        } else {
            pllmul = pllmul + 2UL;
        }

        if ((cfgr & RCC_CFGR_PLLSRC_MASK) != 0UL) {
            if ((cfgr & RCC_CFGR_PLLXTPRE_MASK) != 0UL) {
                clocks->sysclk = (HSE_VALUE >> 1U) * pllmul;
            } else {
                clocks->sysclk = HSE_VALUE * pllmul;
            }
        } else if ((cfgr & RCC_CFGR_PLLSRC_HSI_NODIV_MASK) != 0UL) {
            clocks->sysclk = HSI_VALUE * pllmul;
        } else {
            clocks->sysclk = (HSI_VALUE >> 1U) * pllmul;
        }
        break;
    }
    default:
        clocks->sysclk = HSI_VALUE;
        break;
    }

    idx           = MH_FIELD_GET(RCC_CFGR_HPRE_MASK, RCC_CFGR_HPRE_POS, cfgr);
    clocks->hclk  = clocks->sysclk >> s_ahb_apb_presc[idx];

    idx           = MH_FIELD_GET(RCC_CFGR_PPRE1_MASK, RCC_CFGR_PPRE1_POS, cfgr);
    clocks->pclk1 = clocks->hclk >> s_ahb_apb_presc[idx];

    idx           = MH_FIELD_GET(RCC_CFGR_PPRE2_MASK, RCC_CFGR_PPRE2_POS, cfgr);
    clocks->pclk2 = clocks->hclk >> s_ahb_apb_presc[idx];

    idx            = (MH_FIELD_GET(RCC_CFGR_ADCPRE_MASK, RCC_CFGR_ADCPRE_POS, cfgr) & RCC_ADCPRE_LOW_MASK) |
                     (((cfgr & RCC_CFGR_ADCPRE_EXT_MASK) >> RCC_CFGR_ADCPRE_EXT_SHIFT) & RCC_ADCPRE_HIGH_MASK);
    clocks->adcclk = clocks->pclk2 / (uint32_t)s_adc_presc[idx];
}

void rcc_ahb_clock_enable(rcc_ahb_periph_mask_t periph)
{
    MH_ASSERT(RCC_AHB_PERIPH_VALID(periph));
    if ((periph & RCC_AHB_EXT_TAG_MASK) != 0UL) {
        RCC->syscfg_config |= (periph & RCC_AHB_EXT_VAL_MASK);
    } else {
        RCC->ahbenr |= periph;
    }
}

void rcc_ahb_clock_disable(rcc_ahb_periph_mask_t periph)
{
    MH_ASSERT(RCC_AHB_PERIPH_VALID(periph));
    if ((periph & RCC_AHB_EXT_TAG_MASK) != 0UL) {
        RCC->syscfg_config &= ~(periph & RCC_AHB_EXT_VAL_MASK);
    } else {
        RCC->ahbenr &= ~periph;
    }
}

void rcc_apb1_clock_enable(rcc_apb1_periph_mask_t periph)
{
    MH_ASSERT(RCC_APB1_PERIPH_VALID(periph));
    RCC->apb1enr |= periph;
}

void rcc_apb1_clock_disable(rcc_apb1_periph_mask_t periph)
{
    MH_ASSERT(RCC_APB1_PERIPH_VALID(periph));
    RCC->apb1enr &= ~periph;
}

void rcc_apb2_clock_enable(rcc_apb2_periph_mask_t periph)
{
    MH_ASSERT(RCC_APB2_PERIPH_VALID(periph));
    RCC->apb2enr |= periph;
}

void rcc_apb2_clock_disable(rcc_apb2_periph_mask_t periph)
{
    MH_ASSERT(RCC_APB2_PERIPH_VALID(periph));
    RCC->apb2enr &= ~periph;
}

void rcc_ahb_reset_enable(rcc_ahb_rst_mask_t periph)
{
    MH_ASSERT(RCC_AHB_RST_VALID(periph));
    RCC->syscfg_config |= periph;
}

void rcc_ahb_reset_disable(rcc_ahb_rst_mask_t periph)
{
    MH_ASSERT(RCC_AHB_RST_VALID(periph));
    RCC->syscfg_config &= ~periph;
}

void rcc_apb1_reset_enable(rcc_apb1_periph_mask_t periph)
{
    MH_ASSERT(RCC_APB1_PERIPH_VALID(periph));
    RCC->apb1rstr |= periph;
}

void rcc_apb1_reset_disable(rcc_apb1_periph_mask_t periph)
{
    MH_ASSERT(RCC_APB1_PERIPH_VALID(periph));
    RCC->apb1rstr &= ~periph;
}

void rcc_apb2_reset_enable(rcc_apb2_periph_mask_t periph)
{
    MH_ASSERT(RCC_APB2_PERIPH_VALID(periph));
    RCC->apb2rstr |= periph;
}

void rcc_apb2_reset_disable(rcc_apb2_periph_mask_t periph)
{
    MH_ASSERT(RCC_APB2_PERIPH_VALID(periph));
    RCC->apb2rstr &= ~periph;
}

bool rcc_flag_get(rcc_flag_mask_t flag)
{
    MH_ASSERT(RCC_FLAG_VALID(flag));
    if ((flag & RCC_FLAG_HSIRDY) != 0UL) {
        return (RCC->cr & RCC_CR_HSIRDY_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_HSERDY) != 0UL) {
        return (RCC->cr & RCC_CR_HSERDY_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_PLLRDY) != 0UL) {
        return (RCC->cr & RCC_CR_PLLRDY_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_LSERDY) != 0UL) {
        return (RCC->bdcr & RCC_BDCR_LSERDY_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_LSIRDY) != 0UL) {
        return (RCC->csr & RCC_CSR_LSIRDY_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_PINRST) != 0UL) {
        return (RCC->csr & RCC_CSR_PINRSTF_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_PORRST) != 0UL) {
        return (RCC->csr & RCC_CSR_PORRSTF_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_SFTRST) != 0UL) {
        return (RCC->csr & RCC_CSR_SFTRSTF_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_IWDGRST) != 0UL) {
        return (RCC->csr & RCC_CSR_IWDGRSTF_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_WWDGRST) != 0UL) {
        return (RCC->csr & RCC_CSR_WWDGRSTF_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_LPWRRST) != 0UL) {
        return (RCC->csr & RCC_CSR_LPWRRSTF_MASK) != 0UL;
    }
    return false;
}

void rcc_flag_wait(rcc_flag_mask_t flag, bool state)
{
    MH_ASSERT(RCC_FLAG_VALID(flag));
    while (rcc_flag_get(flag) != state) {
    }
}

void rcc_reset_flags_clear(void)
{
    RCC->csr |= RCC_CSR_RMVF_MASK;
}

void rcc_it_enable(rcc_it_mask_t it_mask)
{
    MH_ASSERT(RCC_IT_VALID(it_mask));
    RCC->cir |= ((it_mask & RCC_CIR_IT_EN_MASK) << RCC_CIR_IT_EN_POS);
}

void rcc_it_disable(rcc_it_mask_t it_mask)
{
    MH_ASSERT(RCC_IT_VALID(it_mask));
    RCC->cir &= ~((it_mask & RCC_CIR_IT_EN_MASK) << RCC_CIR_IT_EN_POS);
}

bool rcc_it_flag_get(rcc_it_mask_t it_flag)
{
    MH_ASSERT(RCC_IT_VALID(it_flag));
    return (RCC->cir & (it_flag & RCC_CIR_IT_FLAG_MASK)) != 0UL;
}

void rcc_it_flag_clear(rcc_it_mask_t it_mask)
{
    MH_ASSERT(RCC_IT_VALID(it_mask));
    RCC->cir |= ((it_mask & RCC_CIR_IT_FLAG_MASK) << RCC_CIR_IT_CLR_POS);
}
