#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"
#include "math.h"

#define CONV_CHANNEL_NUM          1

void uart_config(void);
void adc_config(void);
void dma_config(void);
void rcc_clk_config(void);

#define ADC_TEST_CHANNEL_PIN    (GPIO_PIN_4)
uint8_t ADC_CovChannel[1] = {ADC_CH_4};
uint8_t ADC_SampleTIME[1] = {ADC_SAMPLETIME_239_5};
uint32_t DAM_ADC_Value[1];

uint32_t ADC_VREF[3];

int main(void)
{     
    rcc_clocks_t clocks;
    
    rcc_clk_config();
    
    delay_init();
    
    uart_config();
    
    adc_config();
    
    rcc_clocks_get(&clocks);
    
    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz, ADCCLK: %3.1fMhz\n", \
    (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000, (float)clocks.adcclk / 1000000);
    
    bsp_log_info("ADC Single Internal Reference Test\n");
    bsp_log_info("ADC1 内部参考基准Code: %d\n",*(uint32_t *)(0xE0042040));
    bsp_log_info("ADC2 内部参考基准Code: %d\n",*(uint32_t *)(0xE0042044));
    bsp_log_info("ADC3 内部参考基准Code: %d\n",*(uint32_t *)(0xE0042048));
    
    ADC_VREF[0]= 3300 * (*(uint32_t *)(0xE0042040))/4095;
    ADC_VREF[1]= 3300 * (*(uint32_t *)(0xE0042044))/4095;
    ADC_VREF[2]= 3300 * (*(uint32_t *)(0xE0042048))/4095;
    
    while(1)
    {
        adc_sw_start(ADC1);
        delay_ms(500);
        delay_ms(500);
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

uint8_t cmd_get(void)
{
    uint8_t tmp = 0;

    if(usart_flag_get(USART1,USART_FLAG_RXNE))
    {
        tmp = usart_data_recv(USART1);
    }
    return tmp;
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
 
void adc_config(void)
{     
    uint32_t i;
    adc_cfg_t adc_cfg; 
    gpio_cfg_t gpio_cfg;

    rcc_apb2_clock_enable(RCC_APB2_GPIOA | RCC_APB2_ADC1);
    rcc_ahb_clock_enable(RCC_AHB_SYSCFG);
    
    gpio_cfg.pins = ADC_TEST_CHANNEL_PIN; 
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_cfg.mode = GPIO_MODE_AIN;    
    gpio_init(GPIOA, &gpio_cfg);
    
    rcc_adcclk_div_set(RCC_ADCCLK_DIV16);                   
    adc_deinit(ADC1); 

    adc_cfg.mode = ADC_MODE_INDEPENDENT;    
    adc_cfg.scan_mode = true;        
    adc_cfg.continuous_mode = false;
    adc_cfg.ext_trig = ADC_EXT_TRIG_NONE;    
    adc_cfg.data_align = ADC_ALIGN_RIGHT;    
    adc_cfg.nbr_of_channel = CONV_CHANNEL_NUM;
    adc_init(ADC1, &adc_cfg);    
    
    adc_internal_vref_enable(ADC1);
    
    for(i = 0; i < CONV_CHANNEL_NUM; i++)
    {
        adc_regular_channel_config(ADC1, (adc_channel_t)ADC_CovChannel[i], (adc_rank_t)(i + 1), (adc_sample_time_t)ADC_SampleTIME[i]);
    }
    
    adc_sw_start(ADC1);
    
    adc_enable(ADC1);    
    
    adc_calibration_reset(ADC1);    
    while(adc_calibration_reset_busy(ADC1));
    adc_calibration_start(ADC1);     
    while(adc_calibration_busy(ADC1));    
    
    dma_config();
}    

void dma_config(void)
{
    dma_cfg_t dma_cfg;
    
    rcc_ahb_clock_enable(RCC_AHB_DMA1);        
    dma_deinit(DMA1_CHANNEL1);
    dma_cfg.periph_addr = (uint32_t)&ADC1->dr;
    dma_cfg.mem_addr = (uint32_t)DAM_ADC_Value;
    dma_cfg.dir = DMA_DIR_PERIPH_TO_MEM;
    dma_cfg.buffer_size = CONV_CHANNEL_NUM;      
    dma_cfg.periph_inc = false;
    dma_cfg.mem_inc = true;
    dma_cfg.periph_size = DMA_DATA_SIZE_WORD;
    dma_cfg.mem_size = DMA_DATA_SIZE_WORD;
    dma_cfg.mode = DMA_MODE_CIRCULAR;
    dma_cfg.priority = DMA_PRIO_HIGH;
    dma_cfg.mem_to_mem = false;
    dma_init(DMA1_CHANNEL1,&dma_cfg);
    dma_enable(DMA1_CHANNEL1);
    adc_dma_enable(ADC1);
    nvic_irq_enable(DMA1_Channel1_IRQn, 0, 0);
    dma_it_enable(DMA1_CHANNEL1, DMA_IT_TC);
}

void DMA1_Channel1_IRQHandler(void)
{
    if(dma_it_flag_get(DMA1_FLAG_TC1) != false)
    {
        dma_it_flag_clear(DMA1_FLAG_TC1);
        dma_flag_clear(DMA1_FLAG_TC1);
        
        bsp_log_info("Code Value = %d , 电压值 = %2.4f\n" , DAM_ADC_Value[0] , \
        (float)ADC_VREF[0] * DAM_ADC_Value[0]/4095/1000); 
    }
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

