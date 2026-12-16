#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"

usart_reg_t* USART_TEST = USART1;

void uart_config(uint32_t bound);
void tim_config(void);
void rcc_clk_config(void);
void gpio_config(void);

#define GPIO_GROUP_TEST        GPIOA
#define GPIO_MODE_TEST        GPIO_MODE_OUT_PP
#define GPIO_SPEED_TEST        GPIO_SPEED_50MHZ
#define GPIO_PIN1_TEST        GPIO_PIN_0
#define GPIO_PIN2_TEST        GPIO_PIN_1

rcc_clocks_t clocks;
int main(void)
{    
    rcc_clk_config();
    delay_init();
    uart_config(115200);
    rcc_clocks_get(&clocks);
    
    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n", \
    (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000);

    bsp_log_info("TIM Basic Test.\n");
    
    gpio_config();
    tim_config();
    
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

void gpio_config(void)
{
    gpio_cfg_t gpio_cfg;
    
    rcc_apb2_clock_enable(RCC_APB2_GPIOA);
    
    gpio_cfg.pins = GPIO_PIN1_TEST|GPIO_PIN2_TEST; 
    gpio_cfg.speed = GPIO_SPEED_TEST;
    gpio_cfg.mode = GPIO_MODE_TEST;    
    gpio_init(GPIO_GROUP_TEST, &gpio_cfg);
}

void tim_config(void)
{
    tim_base_cfg_t  tim_base_cfg;
    rcc_apb1_clock_enable(RCC_APB1_TIM3); //时钟使能
    
    //定时器TIM3初始化
    tim_base_cfg.period = 9999; //设置在下一个更新事件装入活动的自动重装载寄存器周期的值    
    tim_base_cfg.prescaler = clocks.pclk1*2/1000000 - 1; //设置用来作为TIMx时钟频率除数的预分频值
    tim_base_cfg.clock_div = TIM_CKD_DIV1; //设置时钟分割:TDTS = Tck_tim
    tim_base_cfg.counter_mode = TIM_CNT_UP;  //TIM向上计数模式
    tim_base_init(TIM3, &tim_base_cfg); //根据指定的参数初始化TIMx的时间基数单位
    
    tim_it_enable(TIM3,TIM_IT_UPDATE); //使能指定的TIM3中断,允许更新中断
    
    //中断优先级NVIC设置
    nvic_irq_enable(TIM3_IRQn, 0, 3);  //初始化NVIC寄存器

    tim_enable(TIM3);  //使能TIMx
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

//定时器3中断服务程序
void TIM3_IRQHandler(void)   //TIM3中断
{
    if (tim_it_flag_get(TIM3, TIM_IT_UPDATE) != false)  //检查TIM3更新中断发生与否
    {
        tim_it_flag_clear(TIM3, TIM_IT_UPDATE);  //清除TIMx更新中断标志 
        
        if(gpio_output_pin_read(GPIOA,GPIO_PIN_0) == true)
        {
            gpio_pin_reset(GPIO_GROUP_TEST, GPIO_PIN1_TEST);
        }
        else
        {
            gpio_pin_set(GPIO_GROUP_TEST, GPIO_PIN1_TEST);
        }

//        bsp_log_info("%s\n",__FUNCTION__);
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

