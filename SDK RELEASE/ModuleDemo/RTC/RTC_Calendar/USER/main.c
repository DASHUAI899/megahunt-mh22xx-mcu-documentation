#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"

usart_reg_t* USART_TEST = USART1;

void uart_config(uint32_t bound);
void nvic_config(void);
void rcc_clk_config(void);
void rtc_config(void);
void rtc_time_adjust(void);
void rtc_time_show(void);
void rcc_clk_config(void);

__IO uint32_t TimeDisplay = 0;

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
    
    bsp_log_info("RTC Calendar Test.\n");
    
    nvic_config();
    if (bkp_data_read(BKP_DR_1) != 0xA5A5)
    {
        bsp_log_info("\rRTC not yet configured....\n");
        rtc_config();

        bsp_log_info("RTC configured....\n");
        
        rtc_time_adjust();
        bkp_data_write(BKP_DR_1, 0xA5A5);
    }
    else
    {
        if (rcc_flag_get(RCC_FLAG_PORRST) != false)
        {
          bsp_log_info("Power On Reset occurred....\n");
        }
        else if (rcc_flag_get(RCC_FLAG_PINRST) != false)
        {
          bsp_log_info("External Reset occurred....\n");
        }

        bsp_log_info("No need to configure RTC....\n");
        rtc_wait_synchro();

        rtc_it_enable(RTC_IT_SEC);
        rtc_wait_last_task();
    }

    rcc_reset_flags_clear();

    rtc_time_show();
    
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

void rtc_time_display(uint32_t TimeVar)
{
    uint32_t THH = 0, TMM = 0, TSS = 0;

    if (rtc_counter_get() == 0x0001517F)
    {
         rtc_counter_set(0x0);
         rtc_wait_last_task();
    }

    THH = TimeVar / 3600;
    TMM = (TimeVar % 3600) / 60;
    TSS = (TimeVar % 3600) % 60;

    bsp_log_info("Time: %0.2d:%0.2d:%0.2d\n", THH, TMM, TSS);
}

void rtc_time_show(void)
{
    bsp_log_info("\n\r");
    while (1)
    {
        if (TimeDisplay == 1)
        {
          rtc_time_display(rtc_counter_get());
          TimeDisplay = 0;
        }
    }
}

void rtc_config(void)
{
    rcc_apb1_clock_enable(RCC_APB1_PWR | RCC_APB1_BKP);

    pwr_backup_access_enable();

    bkp_deinit();

    rcc_lsi_enable();
    while (rcc_flag_get(RCC_FLAG_LSIRDY) == false)
    {}

    rcc_rtc_clock_select(RCC_RTC_CLK_LSI);

    rcc_rtc_clock_enable();

    rtc_wait_synchro();

    rtc_wait_last_task();

    rtc_it_enable(RTC_IT_SEC);

    rtc_wait_last_task();

    rtc_prescaler_set(32767); /* RTC period = RTCCLK/RTC_PR = (32.768 KHz)/(32767+1) */

    rtc_wait_last_task();
}

uint8_t usart_scanf(uint32_t value)
{
    uint32_t index = 0;
    uint32_t tmp[2] = {0, 0};

    while (index < 2)
    {
        while (usart_flag_get(USART_TEST, USART_FLAG_RXNE) == false)
        {}
        tmp[index++] = (usart_data_recv(USART_TEST));
        if ((tmp[index - 1] < 0x30) || (tmp[index - 1] > 0x39))
        {
          bsp_log_info("\n\rPlease enter valid number between 0 and 9");
          index--;
        }
    }
    index = (tmp[1] - 0x30) + ((tmp[0] - 0x30) * 10);

    if (index > value)
    {
        bsp_log_info("\n\rPlease enter valid number between 0 and %d", value);
        return 0xFF;
    }
    return index;
}

uint32_t time_regulate(void)
{
    uint32_t Tmp_HH = 0xFF, Tmp_MM = 0xFF, Tmp_SS = 0xFF;

    bsp_log_info("\r\n==============Time Settings=====================================");
    bsp_log_info("\r\n  Please Set Hours");

    while (Tmp_HH == 0xFF)
    {
        Tmp_HH = usart_scanf(23);
    }
    bsp_log_info(":  %d", Tmp_HH);
    bsp_log_info("\r\n  Please Set Minutes");
    while (Tmp_MM == 0xFF)
    {
        Tmp_MM = usart_scanf(59);
    }
    bsp_log_info(":  %d", Tmp_MM);
    bsp_log_info("\r\n  Please Set Seconds");
    while (Tmp_SS == 0xFF)
    {
        Tmp_SS = usart_scanf(59);
    }
    bsp_log_info(":  %d", Tmp_SS);

    return((Tmp_HH*3600 + Tmp_MM*60 + Tmp_SS));
}

void rtc_time_adjust(void)
{
    rtc_wait_last_task();
    rtc_counter_set(time_regulate());
    rtc_wait_last_task();
}

void nvic_config(void)
{
    /* Configure one bit for preemption priority */
    nvic_priority_group_set(NVIC_PRIO_GROUP_1);

    /* Enable the RTC Interrupt */
    nvic_irq_enable(RTC_IRQn, 1, 0);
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

