#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"

usart_reg_t* USART_TEST = USART1;

void uart_config(uint32_t bound);
void nvic_config(void);
void rtc_config(void);
void tim_config(void);
void rcc_clk_config(void);

uint32_t OperationComplete = 0;
uint32_t PeriodValue = 0,  LsiFreq = 0;
int main(void)
{    
    rcc_clocks_t clocks;
    
    rcc_clk_config();
    delay_init();
    uart_config(115200);

    rcc_clocks_get(&clocks);
    
    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n", \
    (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000);
    
    bsp_log_info("RTC LSI Calib Test.\n");
    
    rtc_config();  
    tim_config();
    nvic_config();

    /* Wait the TIM5 measuring operation to be completed */
    while (OperationComplete != 2);
    
    /* Compute the actual frequency of the LSI. (TIM5_CLK = 2 * PCLK1)  */
    if (PeriodValue != 0)
    {
        LsiFreq = (uint32_t)((uint32_t)(clocks.pclk1 *2) / (uint32_t)PeriodValue);
    }
    bsp_log_info("LsiFreq: %d Hz\n",LsiFreq);
    
    rtc_prescaler_set(LsiFreq - 1);

    rtc_wait_last_task();
    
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

void tim_config(void)
{
    tim_base_cfg_t  tim_base_cfg;
    tim_ic_cfg_t  tim_ic_cfg;
    
    rcc_apb2_clock_enable(RCC_APB2_AFIO);
    rcc_apb1_clock_enable(RCC_APB1_TIM5);
    gpio_remap_enable(GPIO_REMAP_TIM5CH4_LSI);
    
    /* TIM5 Time base configuration */
    tim_base_cfg.prescaler = 0;
    tim_base_cfg.counter_mode = TIM_CNT_UP;
    tim_base_cfg.period = 0xFFFF;
    tim_base_cfg.clock_div = TIM_CKD_DIV1;
    tim_base_init(TIM5, &tim_base_cfg);

    /* TIM5 Channel4 Input capture Mode configuration */
    tim_ic_cfg.channel = TIM_CH_4;
    tim_ic_cfg.polarity = TIM_IC_POLARITY_RISING;
    tim_ic_cfg.selection = TIM_IC_SEL_DIRECT;
    tim_ic_cfg.prescaler = TIM_IC_PSC_DIV1;
    tim_ic_cfg.filter = 0;
    tim_ic_init(TIM5, &tim_ic_cfg);
    
    tim_enable(TIM5);
    TIM5->sr = 0;
    tim_it_enable(TIM5, TIM_IT_CC4);
}

void rtc_config(void)
{
    rcc_apb1_clock_enable(RCC_APB1_PWR | RCC_APB1_BKP);

    pwr_backup_access_enable();

    bkp_deinit();

    rcc_lsi_enable();
    rcc_rtc_clock_select(RCC_RTC_CLK_LSI);

    rcc_rtc_clock_enable();

    rtc_wait_synchro();

    rtc_wait_last_task();

    rtc_it_enable(RTC_IT_SEC);

    rtc_wait_last_task();

    rtc_prescaler_set(40000);

    rtc_wait_last_task();

    bkp_tamper_disable();

    bkp_rtc_output_set(BKP_RTC_OUT_SECOND);
}

uint32_t op_complete_inc(void)
{
    OperationComplete++;

    return (uint32_t)(OperationComplete -1);
}

uint32_t op_complete_get(void)
{
    return (uint32_t)OperationComplete;
}

void period_value_set(uint32_t Value)
{
    PeriodValue = (uint32_t)(Value);
}

void nvic_config(void)
{
    nvic_priority_group_set(NVIC_PRIO_GROUP_1);
    nvic_irq_enable(RTC_IRQn, 0, 0);

    nvic_irq_enable(TIM5_IRQn, 0, 0);
}

void uart_config(uint32_t bound)
{
    gpio_cfg_t gpio_cfg;
    usart_cfg_t usart_cfg;

    rcc_apb2_clock_enable(RCC_APB2_USART1);
    rcc_apb2_clock_enable(RCC_APB2_GPIOA);

    gpio_cfg.pins = GPIO_PIN_9; 
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_cfg.mode = GPIO_MODE_AF_PP;    
    gpio_init(GPIOA, &gpio_cfg);

    gpio_cfg.pins = GPIO_PIN_10;
    gpio_cfg.mode = GPIO_MODE_IN_FLOATING;
    gpio_init(GPIOA, &gpio_cfg);
    
    usart_cfg.baudrate = bound;
    usart_cfg.word_len = USART_WORD_LEN_8B;
    usart_cfg.stop_bits = USART_STOP_BITS_1;
    usart_cfg.parity = USART_PARITY_NONE;
    usart_cfg.flow_ctrl = USART_FLOW_NONE;
    usart_cfg.mode = USART_MODE_TX_RX;

    usart_init(USART_TEST, &usart_cfg);
    usart_enable(USART_TEST);
}


int uart_putc (int ch)
{
    while(!usart_flag_get(USART_TEST,USART_FLAG_TC));
    usart_data_send(USART_TEST, (uint8_t) ch);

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

