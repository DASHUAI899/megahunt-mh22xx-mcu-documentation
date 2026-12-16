/*
    说明：
    1、本工程是 MH2203 实数 FFT (arm_rfft_fast_f32) 的专用测试工程。
    2、测试 512 / 1024 / 2048 点三种变换长度的速率与正确性。
       计时优先用 DWT CYCCNT, 核内无该寄存器时自动回退 SysTick。
       每档测速前先用 double 做基准, 逐位校验硬件浮点算子。
    3、浮点算子由 mh22xx_dsp.c 里对 __aeabi_f* 的强符号覆盖接入,
       打开/关闭该文件顶部的 __MH_FPU_* 宏即可对比硬件算子与纯软浮点的速度。
*/
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"
#include "math.h"
#include "fft_test.h"

void uart_config(void);
void rcc_clk_config(void);

int main(void)
{    
    rcc_clocks_t clocks;
    
    rcc_clk_config();
    delay_init();
    uart_config();

    rcc_clocks_get(&clocks);
    
    rcc_ahb_clock_enable(RCC_AHB_DSP);
    rcc_ahb_reset_enable(RCC_AHB_RST_DSP);
    rcc_ahb_reset_disable(RCC_AHB_RST_DSP);
    
    bsp_log_info("\nSYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n", \
    (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000);    
    
    /* CMSIS-DSP 实数 FFT 速率测试: 512 / 1024 / 2048 点 */
    FftTest_Run(clocks.sysclk);
    
    while(1);
}

void rcc_clk_config(void)
{
    rcc_deinit();

    rcc_hse_enable();
    while(rcc_flag_get(RCC_FLAG_HSERDY) == false);
    
    rcc_pll_disable();
    
    flash_latency_set(FLASH_LATENCY_2);
    
    rcc_pll_config(RCC_PLL_SRC_HSE_DIV1,RCC_PLL_MUL_27);
    
    rcc_pll_enable();
    while(rcc_flag_get(RCC_FLAG_PLLRDY) == false);
    
    rcc_sysclk_select(RCC_SYSCLK_PLL);
    
    rcc_hclk_div_set(RCC_HCLK_DIV1);
    rcc_pclk1_div_set(RCC_PCLK_DIV2);
    rcc_pclk2_div_set(RCC_PCLK_DIV1);
    
    rcc_lsi_enable();
    while(rcc_flag_get(RCC_FLAG_LSIRDY) == false);
    rcc_hsi_enable();
    while(rcc_flag_get(RCC_FLAG_HSIRDY) == false);
}

void uart_config(void)
{
    //GPIO端口设置
    gpio_cfg_t gpio_cfg;
    usart_cfg_t usart_cfg;

    rcc_apb2_clock_enable(RCC_APB2_USART1|RCC_APB2_GPIOA);    

    gpio_cfg.pins = GPIO_PIN_9;
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_cfg.mode = GPIO_MODE_AF_PP;    
    gpio_init(GPIOA, &gpio_cfg);

    gpio_cfg.pins = GPIO_PIN_10;
    gpio_cfg.mode = GPIO_MODE_IN_FLOATING;
    gpio_init(GPIOA, &gpio_cfg);

    usart_cfg.baudrate = 115200;
    usart_cfg.word_len = USART_WORD_LEN_8B;
    usart_cfg.stop_bits = USART_STOP_BITS_1;
    usart_cfg.parity = USART_PARITY_NONE;
    usart_cfg.flow_ctrl = USART_FLOW_NONE;
    usart_cfg.mode = USART_MODE_TX_RX;    

    usart_init(USART1, &usart_cfg);     
    usart_enable(USART1);
}

//Retarget Printf
int uart_putc (int ch)
{
    while(!usart_flag_get(USART1,USART_FLAG_TC));
    usart_data_send(USART1, (uint8_t) ch);

    return ch;
}

int fputc(int c, FILE *f)
{
    /* Place your implementation of fputc here */
    /* e.g. write a character to the USART */
    if (c == '\n')
    {
        uart_putc('\r');
    }
    return (uart_putc(c));
}
