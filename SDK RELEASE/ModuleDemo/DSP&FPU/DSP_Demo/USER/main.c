/*
    说明：
    1、本工程是MH2203的的数字信号处理单元DSP的示例工程。
       根据DSP指令编写DSP代码能够驱动DSP单元独立计算数据。
    2、在mh22xx_dsp_algorithm_lib.c 中定义了可以使用的DSP函数。并且
       与DSP代码相对应的给出了C代码做对比验证。
*/
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"
#include "math.h"
#include "mh22xx_dsp_algorithm_lib.h"

void uart_config(void);
void rcc_clk_config(void);

float f_dat[256] = {0};
float f_dat2[16] = {0};

int main(void)
{     
    rcc_clocks_t clocks;
    uint16_t i = 0;
    uint16_t num = 10;
    
    rcc_clk_config();
    delay_init();
    uart_config();

    rcc_clocks_get(&clocks);
    
    rcc_ahb_clock_enable(RCC_AHB_DSP);
    rcc_ahb_reset_enable(RCC_AHB_RST_DSP);
    rcc_ahb_reset_disable(RCC_AHB_RST_DSP);
    
    bsp_log_info("\nSYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n", \
    (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000);    
    bsp_log_info("FPU Demo...\n");
    
    dsp_space_mode_set(DSP_SPACE_32K);
    
    DSP_FUNC_Write(RAM32K_MODE); // DSP指令写入

    /* 数组填充 */
    for(i = 0; i<255; i++) {
        f_dat[i] = (i + 1) * 1.1;
    }
    for(i = 0; i<16; i++) {
        f_dat2[i] = (i + 1) * 2.5;
    }    
    
    /* sin()正弦函数 */
    bsp_log_info("software_sin() = %f\n", software_sin(1.047));
    bsp_log_info("DSP_SIN() = %f\n\n", DSP_SIN(1.047));        
    
    /* cos()余弦函数 */
    bsp_log_info("Software_Cos() = %f\n", Software_Cos(1.047));
    bsp_log_info("DSP_COS() = %f\n\n", DSP_COS(1.047));    
                    
    /* DOT()数组点乘求和函数 */    
    bsp_log_info("Software_DOT(f_dat, f_dat2, num) = %f\n", Software_DOT(f_dat, f_dat2, num));
    bsp_log_info("DSP_DOT(f_dat, f_dat2, num) = %f\n\n", DSP_DOT(f_dat, f_dat2, num));    
                                
    /* I2F()整型转浮点型函数 */    
    bsp_log_info("Software_I2F(num) = %f\n", Software_I2F(num));
    bsp_log_info("DSP_I2F(num) = %f\n\n", DSP_I2F(num));    

    /* F2I()浮点型转整型函数 */    
    bsp_log_info("Software_F2I(f_dat[0]) = %d\n", Software_F2I(f_dat[8]));
    bsp_log_info("DSP_F2I(f_dat[0]) = %d\n\n", DSP_F2I(f_dat[8]));    
    
    /* CMP_F()浮点数比较函数 */        
    bsp_log_info("Software_CMP_F(f_dat[0], f_dat[1]) = %d\n", Software_CMP_F(f_dat[0], f_dat[1]));
    bsp_log_info("DSP_CMP_F(f_dat[0], f_dat[1]) = %d\n\n",  DSP_CMP_F(f_dat[0], f_dat[1]));        

    /* DIV_F()浮点数除法函数 */        
    bsp_log_info("Software_DIV_F(f_dat[0], f_dat[1]) = %f\n", Software_DIV_F(f_dat[0], f_dat[1]));
    bsp_log_info("DSP_DIV_F(f_dat[0], f_dat[1]) = %f\n\n", DSP_DIV_F(f_dat[0], f_dat[1]));    

    /* INVSQRT_F()平方根倒数函数 */        
    bsp_log_info("Software_INVSQRT_F(f_dat[0]) = %f\n", Software_INVSQRT_F(f_dat[0]));
    bsp_log_info("DSP_INVSQRT_F(f_dat[0]) = %f\n\n", DSP_INVSQRT_F(f_dat[0]));    

    /* MAC_F()乘加函数 */        
    bsp_log_info("Software_MAC_F(f_dat[0], f_dat[1], f_dat[2]) = %f\n", Software_MAC_F(f_dat[0], f_dat[1], f_dat[2]));
    bsp_log_info("DSP_MAC_F(f_dat[0], f_dat[1], f_dat[2]) = %f\n\n", DSP_MAC_F(f_dat[0], f_dat[1], f_dat[2]));

    /* TAN()正切函数 */
    bsp_log_info("Software_tan(theta) = %f\n",  Software_tan(1.8));
    bsp_log_info("DSP_TAN(theta) = %f\n\n", DSP_TAN(1.8));    
        
    /* ASIN()反正弦函数 */        
    bsp_log_info("Software_ASIN(result_func) = %f\n", Software_ASIN(0.8660249));
    bsp_log_info("DSP_ASIN(result_func) = %f\n\n", DSP_ASIN(0.8660249));        

    /************************受限于RAM空间，以下函数只能在32K 模式下装载运行**********************************/ 
    /* sum()数组求和函数 */    
    bsp_log_info("Software_SUM(f_dat, num) = %f\n", Software_SUM(f_dat, num));
    bsp_log_info("DSP_SUM(f_dat, num) = %f\n\n", DSP_SUM(f_dat, num));    
    
    /* sub()数组求差函数 */
    bsp_log_info("Software_SUB(f_dat, num) = %f\n", Software_SUB(f_dat, num));
    bsp_log_info("DSP_SUB(f_dat, num) = %f\n\n", DSP_SUB(f_dat, num));    

    /* prdct()数组求积函数 */
    bsp_log_info("Software_PRDCT(f_dat, num) = %f\n", Software_PRDCT(f_dat, num));
    bsp_log_info("DSP_PRDCT(f_dat, num) = %f\n\n", DSP_PRDCT(f_dat, num));
                
    /* SUMSQ()数组平方求和函数 */
    bsp_log_info("Software_SUMSQ(f_dat, num) = %f\n", Software_SUMSQ(f_dat, num));
    bsp_log_info("DSP_SUMSQ(f_dat, num) = %f\n\n", DSP_SUMSQ(f_dat, num));                

                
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

