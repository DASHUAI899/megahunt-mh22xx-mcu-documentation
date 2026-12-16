/*
    说明：
    1、本工程是MH2203的的浮点运算单元FPU的示例工程。主要使用了
       __aeabi_xx()接口来调用MCU所支持的FPU。在mh22xx_dsp.c
       文件中定义了可以使用的__aeabi_xx()接口函数。
    2、本工程Software_Sin()函数以泰勒展开的形式计算了正弦函数sin()。
       在该函数中包含了浮点数的加减乘操作，在函数被执行时将会调用
       FPU的__aeabi_xx()接口。
*/
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"
#include "math.h"

void uart_config(void);
void rcc_clk_config(void);

/*
    绝对值函数；
*/
double myabs(double num1)
{
    return((num1 > 0) ? num1 : -num1);
}
/*
    软件计算sin()的泰勒展开；
*/
float software_sin(float num2)
{
    float dat =  fmodf(num2, 6.2831852);        
    int i = 1, negation = 1; // 取反
    float sum;
    float index = dat;   // 指数
    float Factorial = 1;  // 阶乘
    float TaylorExpansion = dat; // 泰勒展开式求和
    
    do
    {
        Factorial = Factorial * (i + 1) * (i + 2);//求阶乘
        index *= dat * dat;  //求num2的次方
        negation = -negation;  //每次循环取反
        sum = index / Factorial * negation;
        TaylorExpansion += sum;
        i += 2;
    } while (myabs(sum) > 1e-8);
    return(TaylorExpansion);
}

int main(void)
{     
    rcc_clocks_t clocks = {0};
    
    rcc_clk_config();
    uart_config();

    rcc_ahb_clock_enable(RCC_AHB_DSP);
    rcc_ahb_reset_enable(RCC_AHB_RST_DSP);
    rcc_ahb_reset_disable(RCC_AHB_RST_DSP);
    
    rcc_clocks_get(&clocks);
    bsp_log_info("\nSYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n", \
    (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000);    
    bsp_log_info("FPU Demo...\n");
    
    bsp_log_info("software_sin() = %f\n", software_sin(1.0472));  // 计算1.0472弧度的正弦值，并打印结果
    while(1) {;}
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

