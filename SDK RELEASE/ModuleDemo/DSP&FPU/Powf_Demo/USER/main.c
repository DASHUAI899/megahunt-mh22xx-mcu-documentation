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
void gpio_config(void);

float f_dat[256] = {0};
float f_dat2[256] = {0};
float f_dat3[256] = {0};
float f_dat4[256] = {0};

float a = 0;
float b = 0;
float result = 1.8;


/*
 * 最小运算量 POWF 实现
 * 原理: x^y = 2^( y * log2(x) )
 * 多项式: 2 阶 minimax (非 Taylor), 系数拟合端点 + 中点, 误差 < 1.8%
 * 运算量: ~12 条浮点指令
 */

#include <stdint.h>

typedef union { float f; uint32_t u; } f32_t;

static float powf_pos(float x, float y) {
    f32_t vx;

    /*---- 1. log2(x) ----*/
    vx.f = x;
    int E = ((vx.u >> 23) & 0xFF) - 127;        /* 取指数, 免算 frexp   */
    vx.u = (vx.u & 0x7FFFFF) | 0x3F800000;       /* 尾数归到 [1, 2)     */

    float m  = vx.f - 1.0f;                       /* m ∈ [0, 1)          */
    float log2x = (float)E
                + m * (1.33985f - 0.33985f * m);  /* minimax 二次拟合    */

    /*---- 2. 指数 ----*/
    float t = y * log2x;

    /*---- 3. exp2(t) ----*/
    int n = (int)t;
    if (t < 0.0f && (float)n != t) n--;           /* floor, 防负小量     */
    float f = t - (float)n;

    float exp2f = 1.0f
                + f * (0.65685f + 0.34315f * f);  /* minimax 二次拟合    */

    /* overflow / underflow */
    if (n >= 128) { return INFINITY;}
     
    if (n <= -127) return 0.0f;

    vx.u = (uint32_t)(n + 127) << 23;             /* 2^n 写入浮点位      */
    return vx.f * exp2f;
}

float my_powf_1_8precision_368us(float x, float y) {
    /* x = 0 */
    if (x == 0.0f) {
        if (y < 0.0f) {return INFINITY; }
        if (y > 0.0f) return 0.0f;
        return 1.0f;                              /* 0^0 = 1             */
    }

    /* x < 0: 只有整数次方合法 */
    if (x < 0.0f) {
        int yi = (int)y;
        if ((float)yi != y) { return NAN; }
        float r = powf_pos(-x, y);
        return (yi & 1) ? -r : r;
    }

    /* x > 0 */
    return powf_pos(x, y);
}

/*
 * 高精度 POWF (无 IF, 三次 minimax)
 * 原理: x^y = 2^( y * log2(x) )
 *
 * - log2(1+m): 三次 minimax, 匹配 z=0, 1/3, 2/3, 1
 * - exp2(f):   三次 minimax, 匹配 f=0, 1/3, 2/3, 1
 * - floor: 无分支减法
 * - 溢出: 三元运算符 (编译为 cmov, 不做分支跳转)
 *
 * 前提: x > 0  (不处理负数/零/NaN, 省掉分支)
 * 浮点指令: ~14 条
 * 相对误差: < 0.3%
 */

float my_powf_hp_0_2precision_499us(float x, float y) {
    f32_t v;
    v.f = x;

    /*--- 取指数, 归一化尾数到 [1,2) ---*/
    int E = ((v.u >> 23) & 0xFF) - 127;
    v.u = (v.u & 0x7FFFFF) | 0x3F800000;
    float m = v.f - 1.0f;                           /* m ∈ [0, 1)            */

    /*--- log2(x) = E + log2(1+m)
          三次 minimax: 匹配 z=0, 1/3, 2/3, 1
          log2(1+z) ≈ z*(1.419 - 0.573*z + 0.154*z^2)              ---*/
    float log2x = (float)E
                + m * (1.419f
                + m * (-0.573f
                + m *  0.154f));

    float t = y * log2x;

    /*--- floor(t):  无分支                                        ---*/
    int n = (int)t;
    n -= (t < 0.0f);                                 /* t<0 → 真(1)          */
    float f = t - (float)n;

    /*--- exp2(f):  三次 minimax, 匹配 f=0, 1/3, 2/3, 1
          exp2(f) ≈ 1 + f*(0.696 + 0.225*f + 0.0791*f^2)            ---*/
    float exp2f = 1.0f
                + f * (0.6960f
                + f * (0.2249f
                + f * 0.0791f));

    /*--- 指数饱和 (三元 → cmov, 无分支跳转)                     ---*/
    n = n > 127  ? 127  : n;
    n = n < -126 ? -126 : n;

    v.u = (uint32_t)(n + 127) << 23;
    return v.f * exp2f;
}


int main(void)
{     
    rcc_clocks_t clocks;
    uint16_t i = 0;
    
    rcc_clk_config();
    delay_init();
    uart_config();
    gpio_config();

    rcc_clocks_get(&clocks);
    
    rcc_ahb_clock_enable(RCC_AHB_DSP);
    rcc_ahb_reset_enable(RCC_AHB_RST_DSP);
    rcc_ahb_reset_disable(RCC_AHB_RST_DSP);
    
    bsp_log_info("\nSYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n", \
    (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000);    
    bsp_log_info("FPU Demo...\n");
            
    /* 数组填充 */
    for(i = 0; i < 256; i++) {
        f_dat[i] = 1.1 * (i+1);    
    }
    
    // 精度1.8% 函数，耗时368us;
//    for(uint32_t i = 0; i< 256; i++) {
//        f_dat2[i] = my_powf_1_8precision_368us(f_dat[i], 2.5);
//    }    
    
    // 精度0.2%，耗时499us;
    for(uint32_t i = 0; i< 256; i++) {
        f_dat2[i] = my_powf_hp_0_2precision_499us(f_dat[i], 2.5);
    }        
     
    // math库计算powf函数值;    
    for(uint32_t i = 0; i< 256; i++) {
        f_dat3[i] = powf(f_dat[i], 2.5);
    }    
    
    // 误差输出
    for(uint32_t i = 0; i< 256; i++) {
        f_dat4[i] = f_dat2[i] - f_dat3[i];
        bsp_log_info("err = %0.1f%%\n\n", f_dat4[i] / f_dat3[i]*100);        
    }        
    
    bsp_log_info("End..\n\n");
            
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



void gpio_config(void)
{
    //GPIO端口设置
    gpio_cfg_t gpio_cfg = {0};

    rcc_apb2_clock_enable(RCC_APB2_GPIOA);    

    gpio_cfg.pins = GPIO_PIN_0; 
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_cfg.mode = GPIO_MODE_OUT_PP;    
    gpio_init(GPIOA, &gpio_cfg);
    
    GPIOA->brr = GPIO_PIN_0;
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

