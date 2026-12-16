#include "usb_board.h"
#include "mh22xx.h"
#include "tusb.h"
#include "device/dcd.h"

static volatile uint32_t ticks;

void usb_board_tick(void)
{
    ++ticks;
}

uint32_t tusb_time_millis_api(void)
{
    return ticks;
}

static bool clock_init(void)
{
    rcc_deinit();
    rcc_hse_enable();
    if (rcc_hse_wait_ready() != MH_OK) {
        return false;
    }

    flash_latency_set(FLASH_LATENCY_2);
    rcc_hclk_div_set(RCC_HCLK_DIV1);
    rcc_pclk1_div_set(RCC_PCLK_DIV2);
    rcc_pclk2_div_set(RCC_PCLK_DIV1);
    rcc_pll_config(RCC_PLL_SRC_HSE_DIV1, RCC_PLL_MUL_27);
    rcc_pll_enable();

    for (uint32_t timeout = 2000000; !rcc_flag_get(RCC_FLAG_PLLRDY); --timeout) {
        if (timeout == 0) {
            return false;
        }
    }
    rcc_sysclk_select(RCC_SYSCLK_PLL);
    for (uint32_t timeout = 2000000; rcc_sysclk_source_get() != RCC_SYSCLK_PLL; --timeout) {
        if (timeout == 0) {
            return false;
        }
    }
    SystemCoreClockUpdate();
    return SystemCoreClock == 216000000u;
}

bool usb_board_init(void)
{
    if (!clock_init() || SysTick_Config(SystemCoreClock / 1000u) != 0) {
        return false;
    }

    rcc_apb2_clock_enable(RCC_APB2_GPIOA);
    rcc_usbclk_div_set(RCC_USBCLK_PLL_DIV4_5);
    rcc_apb1_clock_enable(RCC_APB1_USB);
    rcc_apb1_reset_enable(RCC_APB1_USB);
    rcc_apb1_reset_disable(RCC_APB1_USB);
    const gpio_cfg_t pins = {
        .pins = GPIO_PIN_11 | GPIO_PIN_12,
        .speed = GPIO_SPEED_50MHZ,
        .mode = GPIO_MODE_IN_FLOATING,
    };
    gpio_init(GPIOA, &pins);

    dcd_disconnect(USB_RHPORT);
    tusb_time_delay_ms_api(20);
    NVIC_ClearPendingIRQ(USB_HP_CAN1_TX_IRQn);
    NVIC_ClearPendingIRQ(USB_LP_CAN1_RX0_IRQn);
    NVIC_SetPriority(USB_HP_CAN1_TX_IRQn, 5);
    NVIC_SetPriority(USB_LP_CAN1_RX0_IRQn, 5);
    return true;
}
