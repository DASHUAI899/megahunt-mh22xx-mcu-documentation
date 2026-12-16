#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"

usart_reg_t* USART_TEST = USART1;

void uart_config(uint32_t bound);
void gpio_config(void);
void rcc_clk_config(void);
void spi_config(void);
void dma_config(uint32_t buffsize);
void spi_dma_send_packet(void);

#define SPI_BUFF_SIZE    256
uint8_t SPI_TX_BUFF[SPI_BUFF_SIZE];
uint8_t SPI_RX_BUFF[SPI_BUFF_SIZE];
    
int main(void)
{    
    rcc_clocks_t clocks;
    uint16_t i;
    
    rcc_clk_config();
    delay_init();
    uart_config(115200);

    rcc_clocks_get(&clocks);
    
    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n", \
    (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000);
    bsp_log_info("SPI DMA Tx Test.\n");
    
    for(i = 0; i < SPI_BUFF_SIZE; i++)
    {
        SPI_TX_BUFF[i] = i+1;
    }
    memset(SPI_RX_BUFF,0, sizeof(SPI_RX_BUFF));
    
    spi_config();
    dma_config(SPI_BUFF_SIZE);
    
    bsp_log_info("Send 256 bytes when UART receives 'r'.\n");
    while(1)
    {
        if(usart_flag_get(USART_TEST, USART_FLAG_RXNE) != false)
        {
            uint8_t ch = (uint8_t)usart_data_recv(USART_TEST);
            if (ch == 'r')
            {
                spi_dma_send_packet();
                bsp_log_info("SPI DMA Tx Complete.\n");
            }
        }
    }
}

void spi_dma_send_packet(void)
{
    /* Reinitialize the normal-mode channel so every trigger sends 256 bytes. */
    gpio_pin_reset(GPIOA, GPIO_PIN_4);
    dma_disable(DMA1_CHANNEL3);
    dma_flag_clear(DMA1_FLAG_TC3 | DMA1_FLAG_TE3 | DMA1_FLAG_HT3 | DMA1_FLAG_GL3);
    dma_config(SPI_BUFF_SIZE);
    dma_enable(DMA1_CHANNEL3);
    while (dma_flag_get(DMA1_FLAG_TC3) == false)
    {
    }
    while (spi_flag_get(SPI1, SPI_FLAG_BSY) != false)
    {
    }
    dma_disable(DMA1_CHANNEL3);
    dma_flag_clear(DMA1_FLAG_TC3);
    gpio_pin_set(GPIOA, GPIO_PIN_4);
}


void dma_config(uint32_t buffsize)
{
    dma_cfg_t dma_cfg;

    rcc_ahb_clock_enable(RCC_AHB_DMA1);
    
    /* DMA1 Channel3 (triggered by SPI1 Tx event) Config */
    dma_deinit(DMA1_CHANNEL3);  
    dma_cfg.periph_addr = (uint32_t)&SPI1->dr;                           
    dma_cfg.mem_addr = (uint32_t)SPI_TX_BUFF;                    
    dma_cfg.dir = DMA_DIR_MEM_TO_PERIPH;                               
    dma_cfg.buffer_size = buffsize;                         
    dma_cfg.periph_inc = false;                 
    dma_cfg.mem_inc = true;                           
    dma_cfg.periph_size = DMA_DATA_SIZE_BYTE;          
    dma_cfg.mem_size = DMA_DATA_SIZE_BYTE;                  
    dma_cfg.mode = DMA_MODE_NORMAL;                                     
    dma_cfg.priority = DMA_PRIO_VERY_HIGH;                           
    dma_cfg.mem_to_mem = false;                                      
    dma_init(DMA1_CHANNEL3, &dma_cfg);
                              
    /* Enable SPI1 DMA TX request */
    spi_dma_enable(SPI1,SPI_DMA_TX);                                                         
    dma_disable(DMA1_CHANNEL3);
}

void spi_config(void)
{
    gpio_cfg_t gpio_cfg;
    spi_cfg_t  spi_cfg;
    
    rcc_apb2_clock_enable(    RCC_APB2_GPIOA);
    rcc_apb2_clock_enable(    RCC_APB2_SPI1);
    
    gpio_cfg.pins = GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7;
    gpio_cfg.mode = GPIO_MODE_AF_PP;  
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_init(GPIOA, &gpio_cfg);

    gpio_cfg.pins = GPIO_PIN_4;
    gpio_cfg.mode = GPIO_MODE_OUT_PP;
    gpio_init(GPIOA, &gpio_cfg);
    gpio_pin_set(GPIOA, GPIO_PIN_4);
    
    spi_cfg.dir = SPI_DIR_2LINES_FULL_DUPLEX;  
    spi_cfg.mode = SPI_MODE_MASTER;    
    spi_cfg.data_size = SPI_DATA_SIZE_8B;    
    spi_cfg.cpol = SPI_CPOL_HIGH;        
    spi_cfg.cpha = SPI_CPHA_2EDGE;    
    spi_cfg.nss = SPI_NSS_SOFT;        
    spi_cfg.baud_div = SPI_BAUD_DIV256;    
    spi_cfg.first_bit = SPI_FIRST_BIT_MSB;
    spi_cfg.crc_poly = 7;
    spi_init(SPI1, &spi_cfg); 
    spi_nss_internal_set(SPI1, true);

    spi_enable(SPI1);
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







