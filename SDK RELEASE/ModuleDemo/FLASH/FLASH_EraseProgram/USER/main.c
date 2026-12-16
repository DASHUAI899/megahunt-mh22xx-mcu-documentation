#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"

usart_reg_t* USART_TEST = USART1;

#define FLASH_TEST_ADDR        (0x0800F400)

void uart_config(uint32_t bound);
void systick_reset(void);
void flash_erase_program_test(uint32_t number);
void rcc_clk_config(void);

int main(void)
{    
    uint32_t number = 0;
    
    rcc_clocks_t clocks;
    
    rcc_clk_config();
    delay_init();
    uart_config(115200);

    rcc_clocks_get(&clocks);
    
    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n", \
    (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000);
    
    bsp_log_info("FLASH Erase Program Tset.\n");
    
    while(1)
    {
        flash_erase_program_test(number++);
        if(number == 0xFFFFFFFF)
        {
            bsp_log_info("Test End\n");
            while(1);
        }
    }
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


void systick_reset(void)
{
    SysTick->CTRL = 0;
    SysTick->LOAD = 0xFFFFFF;
    SysTick->VAL = 0;
    SysTick->CTRL = SysTick_CTRL_ENABLE_Msk | SysTick_CTRL_CLKSOURCE_Msk;
}

void flash_erase_program_test(uint32_t number)
{
    uint8_t buff[1024] = {0};
    uint32_t status = 0,value,i;
    
    flash_unlock();
    
    memset(buff,0xFF,sizeof(buff));
    
    systick_reset();
    flash_page_erase(FLASH_TEST_ADDR);
    
    status = flash_status_get();
    while(status == MH_ERR_BUSY)
    {
        status = flash_status_get();
    }
    value = SysTick->VAL;
    
    if(strncmp((char *)FLASH_TEST_ADDR,(char *)buff,1024) == 0)
    {
        bsp_log_info("%d, --> Erase Page Time is %d ms\n", number,(0xFFFFFF - value)/72000);
    }
    else
    {
        bsp_log_info("Erase Page Fail\n");
        while(1);
    }
    
    systick_reset();
    for(i = 0; i < 1024/2; i++)
    {
        flash_halfword_program(FLASH_TEST_ADDR+(2*i),0x5A5A);
        while(status == MH_ERR_BUSY)
        {
            status = flash_status_get();
        }        
    }
    value = SysTick->VAL;
    
    memset(buff,0x5A,sizeof(buff));
    if(strncmp((char *)FLASH_TEST_ADDR,(char *)buff,1024) == 0)
    {
        bsp_log_info("%d, --> Program Half Word is %d ms\n", number,(0xFFFFFF - value)/72000);
    }
    else
    {
        bsp_log_info("Program Half Word Fail\n");
        while(1);
    }
    
    flash_lock();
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

