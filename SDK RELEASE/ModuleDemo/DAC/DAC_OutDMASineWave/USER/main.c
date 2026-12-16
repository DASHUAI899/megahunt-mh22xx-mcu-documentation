/*
1.系统时钟周期为 T1 = 1/72000000
2.定时器TIM2 触发周期 T2 = (20)*(1*T1)
3.正弦波单个周期时间T3 = T2*32
*/


#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"

#define DAC1_DHR12RD_ADDRESS        (DAC_BASE+0x00000008+DAC_ALIGN_12B_R)
#define DAC2_DHR12RD_ADDRESS        (DAC_BASE+0x00000014+DAC_ALIGN_12B_R)

//正弦波单个周期的点数
#define POINT_NUM 32
 
/* 波形数据 */
uint16_t Sine12bit[POINT_NUM] = {
2048    , 2460    , 2856    , 3218    , 3532    , 3786    , 3969    , 4072    ,
4093    , 4031    , 3887    , 3668    , 3382    , 3042    , 2661    , 2255    , 
1841    , 1435    , 1054    , 714    , 428    , 209    , 65    , 3    ,
24        , 127    , 310    , 564    , 878    , 1240    , 1636    , 2048
};

uint32_t DualSine12bit[POINT_NUM];

usart_reg_t* USART_TEST = USART1;
rcc_clocks_t clocks;

void uart_config(uint32_t bound);
void gpio_config(void);
void dac_config(void);
void tim_config(void);
void dma_config(void);
void rcc_clk_config(void);

int main(void)
{    
    uint32_t i;
    rcc_clocks_t clocks;
    
    rcc_ahb_clock_enable(RCC_AHB_CRC);

    rcc_clk_config();
    delay_init();
    uart_config(115200);

    rcc_clocks_get(&clocks);
    
    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n", \
    (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000);

    bsp_log_info("DAC Out Software Sine Wave Test.\n");

    gpio_config();
    dac_config();
    tim_config();
    
    for (i = 0; i < POINT_NUM; i++)
    {
        DualSine12bit[i] = (Sine12bit[i] << 16) + (Sine12bit[i]);
    }
  
    dma_config();
    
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

void dma_config(void)
{
    dma_cfg_t  dma_cfg;
        
    rcc_ahb_clock_enable(RCC_AHB_DMA2);

    dma_cfg.periph_addr = DAC2_DHR12RD_ADDRESS;
    dma_cfg.mem_addr = (uint32_t)&DualSine12bit;        
    dma_cfg.dir = DMA_DIR_MEM_TO_PERIPH;                    
    dma_cfg.buffer_size = POINT_NUM;                            
    dma_cfg.periph_inc = false;        
    dma_cfg.mem_inc = true;                
    dma_cfg.periph_size = DMA_DATA_SIZE_WORD;
    dma_cfg.mem_size = DMA_DATA_SIZE_WORD;                
    dma_cfg.mode = DMA_MODE_CIRCULAR;                                
    dma_cfg.priority = DMA_PRIO_HIGH;                            
    dma_cfg.mem_to_mem = false;                                    

    dma_init(DMA2_CHANNEL4, &dma_cfg);
    dma_enable(DMA2_CHANNEL4);
    
    dma_cfg.periph_addr = DAC1_DHR12RD_ADDRESS;
    dma_init(DMA2_CHANNEL3, &dma_cfg);
    dma_enable(DMA2_CHANNEL3);
}

void tim_config(void)
{
    tim_base_cfg_t    tim_base_cfg;
    
    rcc_apb1_clock_enable(RCC_APB1_TIM2);

    tim_base_cfg.period = (20-1);
    tim_base_cfg.prescaler = 0;        
    tim_base_cfg.clock_div = 0x0;
    tim_base_cfg.counter_mode = TIM_CNT_UP;      
    tim_base_init(TIM2, &tim_base_cfg); 

    tim_trgo_set(TIM2, TIM_TRGO_UPDATE);

    tim_enable(TIM2);
}

void gpio_config(void)
{
    gpio_cfg_t gpio_cfg;

    rcc_apb2_clock_enable(RCC_APB2_GPIOA);
    
    gpio_cfg.pins =  GPIO_PIN_4|GPIO_PIN_5;
    gpio_cfg.mode = GPIO_MODE_AIN;
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_init(GPIOA, &gpio_cfg);
}

void dac_config(void)
{
    dac_cfg_t    dac_cfg;

    rcc_apb1_clock_enable(RCC_APB1_DAC);
    
    dac_cfg.trigger = DAC_TRIG_TIM2;
    dac_cfg.wave = DAC_WAVE_NONE;
    dac_cfg.lfsr_unmask_triangle_amp = DAC_TRIANGLE_AMP_4095;
    dac_cfg.output_buffer_enable = true;
    dac_init(DAC_CH_1, &dac_cfg);
    dac_init(DAC_CH_2, &dac_cfg);
    
    dac_enable(DAC_CH_1);
    dac_enable(DAC_CH_2);

    dac_dma_enable(DAC_CH_1);    
    dac_dma_enable(DAC_CH_2);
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

