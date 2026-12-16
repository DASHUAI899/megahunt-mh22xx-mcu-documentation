#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"

usart_reg_t* USART_TEST = USART1;

void uart_config(uint32_t bound);
void dma_recv_config(void);
void dma_send_config(void);
void rcc_clk_config(void);
#define BUFFSIZE     8
uint8_t Buff[BUFFSIZE];

int main(void)
{    
    uint32_t i;
    rcc_clocks_t clocks;
    
    rcc_clk_config();
    delay_init();
    uart_config(115200);
    rcc_clocks_get(&clocks);
    
    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n", \
    (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000);
    
    bsp_log_info("USART Asyn DMA Test.\n");
    
    while(1)
    {
        dma_disable(DMA1_CHANNEL4); 
        usart_dma_enable(USART1,USART_DMA_RX);
        dma_recv_config();
        while(dma_flag_get(DMA1_FLAG_TC5) == false);
        bsp_log_info("USART Asyn DMA Recv Complete\n");
        for(i = 0 ; i < BUFFSIZE; i++)
        {
            bsp_log_info("%c  ,",Buff[i]);
        }
        
        
        dma_disable(DMA1_CHANNEL5); 
        usart_dma_enable(USART1,USART_DMA_TX);
        dma_send_config();
        while(dma_flag_get(DMA1_FLAG_TC4) == false);
        bsp_log_info("USART Asyn DMA Send Complete\n");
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

void dma_recv_config(void)
{
    dma_cfg_t dma_cfg;
    
    rcc_ahb_clock_enable(RCC_AHB_DMA1); 
    
    //USART1_RX DMA Config
    dma_deinit(DMA1_CHANNEL5); 
    dma_cfg.periph_addr = (uint32_t )&USART1->dr; 
    dma_cfg.mem_addr = (uint32_t )Buff; 
    dma_cfg.dir = DMA_DIR_PERIPH_TO_MEM; 
    dma_cfg.buffer_size = BUFFSIZE; 
    dma_cfg.periph_inc = false; 
    dma_cfg.mem_inc = true; 
    dma_cfg.periph_size = DMA_DATA_SIZE_BYTE; 
    dma_cfg.mem_size = DMA_DATA_SIZE_BYTE; 
    dma_cfg.mode = DMA_MODE_NORMAL; 
    dma_cfg.priority = DMA_PRIO_MEDIUM; 
    dma_cfg.mem_to_mem = false; 
    dma_init(DMA1_CHANNEL5, &dma_cfg); 
    
    dma_enable(DMA1_CHANNEL5); 
}

void dma_send_config(void)
{
    dma_cfg_t dma_cfg;
    
    rcc_ahb_clock_enable(RCC_AHB_DMA1); 
    
    //USART1_TX DMA Config
    dma_deinit(DMA1_CHANNEL4); 
    dma_cfg.periph_addr = (uint32_t )&USART1->dr; 
    dma_cfg.mem_addr = (uint32_t )Buff; 
    dma_cfg.dir = DMA_DIR_MEM_TO_PERIPH; 
    dma_cfg.buffer_size = BUFFSIZE; 
    dma_cfg.periph_inc = false; 
    dma_cfg.mem_inc = true; 
    dma_cfg.periph_size = DMA_DATA_SIZE_BYTE; 
    dma_cfg.mem_size = DMA_DATA_SIZE_BYTE; 
    dma_cfg.mode = DMA_MODE_NORMAL; 
    dma_cfg.priority = DMA_PRIO_MEDIUM; 
    dma_cfg.mem_to_mem = false; 
    dma_init(DMA1_CHANNEL4, &dma_cfg); 
    
    dma_enable(DMA1_CHANNEL4); 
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

