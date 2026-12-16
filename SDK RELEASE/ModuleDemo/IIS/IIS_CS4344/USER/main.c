#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"
#include "audio.h"

usart_reg_t* USART_TEST = USART1;

void uart_config(uint32_t bound);
void iis_config(void);
void dma_config(void);
void nvic_config(void);
void data_process(void);

#define BufferSize   (DATA_LEN/2)

uint8_t I2S3_Buffer_Tx[BufferSize];
uint8_t Flag;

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
    
    bsp_log_info("IIS CS4344 Test.\n");

    iis_config();
    dma_config();
    nvic_config();
    data_process();
    
    dma_enable(DMA1_CHANNEL5);

    while(1)
    {
        if(Flag == 1)
        {
            bsp_log_info("IIS DMA Data Send Success\n");
            Flag = 0;
        
            dma_config();
            dma_enable(DMA1_CHANNEL5); 
        }
    }
}

void data_process(void)
{
    uint32_t i;
    
    for(i = 0; i < DATA_LEN/2; i++)
    {
        I2S3_Buffer_Tx[i] = DATA[2*i]<<8 | DATA[2*i+1];
    }
}

void nvic_config(void)
{
    nvic_irq_enable(DMA1_Channel5_IRQn, 0, 0);    
}

void iis_config(void)
{
    i2s_cfg_t i2s_cfg;
    gpio_cfg_t gpio_cfg;

    rcc_apb2_clock_enable(RCC_APB2_GPIOB|RCC_APB2_GPIOA);
    rcc_apb1_clock_enable(RCC_APB1_SPI2);
    
    rcc_apb2_clock_enable(RCC_APB2_AFIO);
    gpio_remap_enable(GPIO_REMAP_SPI2_AF1);
    
    gpio_cfg.pins = GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_15;
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_cfg.mode = GPIO_MODE_AF_PP;
    gpio_init(GPIOB, &gpio_cfg); 
    
    gpio_cfg.pins = GPIO_PIN_2;
    gpio_init(GPIOA ,&gpio_cfg);
        
    spi_deinit(SPI2);
    i2s_cfg.mode = I2S_MODE_MASTER_TX;                                 
    i2s_cfg.standard = I2S_STD_MSB;          
    i2s_cfg.data_format = I2S_DATA_16B;
    i2s_cfg.audio_freq = 8000UL;         
    i2s_cfg.cpol = I2S_CPOL_LOW;                
    i2s_cfg.mclk_output = true;    
    i2s_init(SPI2, &i2s_cfg);
    
    spi_dma_enable(SPI2,SPI_DMA_TX);
    i2s_enable(SPI2);  
    
    //NS4150BÊ¹ÄÜ
    rcc_apb2_clock_enable(RCC_APB2_GPIOC);

    gpio_cfg.pins = GPIO_PIN_13;
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_cfg.mode = GPIO_MODE_OUT_PP;
    gpio_init(GPIOC, &gpio_cfg); 
    gpio_pin_set(GPIOC,GPIO_PIN_13);
    
}

void dma_config(void)
{
    dma_cfg_t dma_cfg;

    rcc_ahb_clock_enable(RCC_AHB_DMA1);
    
    dma_deinit(DMA1_CHANNEL5);  
    
    dma_cfg.periph_addr = (uint32_t)&SPI2->dr;                           
    dma_cfg.mem_addr = (uint32_t)I2S3_Buffer_Tx;                    
    dma_cfg.dir = DMA_DIR_MEM_TO_PERIPH;                               
    dma_cfg.buffer_size = BufferSize;                         
    dma_cfg.periph_inc = false;                 
    dma_cfg.mem_inc = true;                           
    dma_cfg.periph_size = DMA_DATA_SIZE_BYTE;          
    dma_cfg.mem_size = DMA_DATA_SIZE_BYTE;                  
    dma_cfg.mode = DMA_MODE_NORMAL;                                     
    dma_cfg.priority = DMA_PRIO_VERY_HIGH;                           
    dma_cfg.mem_to_mem = false;                                      
    dma_init(DMA1_CHANNEL5, &dma_cfg);
    
    dma_it_enable(DMA1_CHANNEL5,DMA_IT_TC);
    
    /* Enable SPI1 DMA TX request */       
    dma_disable(DMA1_CHANNEL5);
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

void DMA1_Channel5_IRQHandler(void)
{
    if(dma_it_flag_get(DMA1_FLAG_TC5) == true)
    {
        dma_it_flag_clear(DMA1_FLAG_TC5);
        dma_flag_clear(DMA1_FLAG_TC5);   
        dma_disable(DMA1_CHANNEL5); 
        Flag = 1;
        gpio_pin_reset(GPIOA,GPIO_PIN_7);
    }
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

