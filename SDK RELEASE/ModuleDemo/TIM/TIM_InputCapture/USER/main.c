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
rcc_clocks_t clocks;

uint8_t  TIM3_CAPTURE_STA=0;    //输入捕获状态                            
uint16_t TIM3_CAPTURE_VAL;        //输入捕获值
int main(void)
{    
    uint32_t temp=0; 
    rcc_clk_config();
    delay_init();
    uart_config(115200);
    rcc_clocks_get(&clocks);
    
    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n", \
    (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000);

    bsp_log_info("TIM Input Capture Test.\n");
    
    tim_config();
    
    while(1)
    {
         if(TIM3_CAPTURE_STA&0X80)//成功捕获到了一次上升沿
        {
            temp=TIM3_CAPTURE_STA&0X3F;
            temp*=65536;//溢出时间总和
            temp+=TIM3_CAPTURE_VAL;//得到总的高电平时间
            bsp_log_info("HIGH:%d us\r\n",temp);//打印总的高点平时间
            TIM3_CAPTURE_STA=0;//开启下一次捕获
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


tim_ic_cfg_t  tim_ic_cfg;
void tim_config(void)
{
    gpio_cfg_t gpio_cfg;
    tim_base_cfg_t  tim_base_cfg;
    rcc_apb1_clock_enable(RCC_APB1_TIM3);    //使能定时器3时钟
     rcc_apb2_clock_enable(RCC_APB2_GPIOA  | RCC_APB2_AFIO);  //使能GPIO外设和AFIO复用功能模块时钟
    

   //设置该引脚为复用输出功能,输出TIM3 CH2的PWM脉冲波形
    gpio_cfg.pins = GPIO_PIN_7; //TIM_CH2
    gpio_cfg.mode = GPIO_MODE_IN_PD;  //复用推挽输出
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_init(GPIOA, &gpio_cfg);//初始化GPIO
    
    //定时器TIM3初始化
    tim_base_cfg.period = 0XFFFF; //设置在下一个更新事件装入活动的自动重装载寄存器周期的值    
    tim_base_cfg.prescaler = clocks.pclk1*2/1000000 - 1; //设置用来作为TIMx时钟频率除数的预分频值
    tim_base_cfg.clock_div = TIM_CKD_DIV1; //设置时钟分割:TDTS = Tck_tim
    tim_base_cfg.counter_mode = TIM_CNT_UP;  //TIM向上计数模式
    tim_base_init(TIM3, &tim_base_cfg); //根据指定的参数初始化TIMx的时间基数单位
    
    tim_ic_cfg.channel = TIM_CH_2; 
      tim_ic_cfg.polarity = TIM_IC_POLARITY_RISING;    //上升沿捕获
      tim_ic_cfg.selection = TIM_IC_SEL_DIRECT; //映射到TI1上
      tim_ic_cfg.prescaler = TIM_IC_PSC_DIV1;     //配置输入分频,不分频 
      tim_ic_cfg.filter = 0x00;//IC1F=0000 配置输入滤波器 不滤波
      tim_ic_init(TIM3, &tim_ic_cfg);
    
    //中断分组初始化
    nvic_irq_enable(TIM3_IRQn, 2, 0);  //根据NVIC_InitStruct中指定的参数初始化外设NVIC寄存器 
    
    tim_it_enable(TIM3,TIM_IT_UPDATE|TIM_IT_CC2);//允许更新中断 ,允许CC1IE捕获中断    
    
       tim_enable(TIM3);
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
void TIM3_IRQHandler(void)
{ 
     if((TIM3_CAPTURE_STA&0X80)==0)//还未成功捕获    
    {
        if (tim_it_flag_get(TIM3, TIM_IT_UPDATE) != false)
        {
            if(TIM3_CAPTURE_STA&0X40)//已经捕获到高电平了
            {
                if((TIM3_CAPTURE_STA&0X3F)==0X3F)//高电平太长了
                {
                    TIM3_CAPTURE_STA|=0X80;//标记成功捕获了一次
                    TIM3_CAPTURE_VAL=0XFFFF;
                }else TIM3_CAPTURE_STA++;
            }
        }
        if (tim_it_flag_get(TIM3, TIM_IT_CC2) != false)//捕获1发生捕获事件
        {    
            if(TIM3_CAPTURE_STA&0X40)        //捕获到一个下降沿         
            {                  
                TIM3_CAPTURE_STA|=0X80;        //标记成功捕获到一次高电平脉宽
                TIM3_CAPTURE_VAL=tim_capture_get(TIM3, TIM_CH_2);
                tim_ic_polarity_set(TIM3, TIM_CH_2,TIM_IC_POLARITY_RISING); //设置为上升沿捕获
            }else                              //还未开始,第一次捕获上升沿
            {
                TIM3_CAPTURE_STA=0;            //清空
                TIM3_CAPTURE_VAL=0;
                tim_counter_set(TIM3,0);
                TIM3_CAPTURE_STA|=0X40;        //标记捕获到了上升沿
                tim_ic_polarity_set(TIM3, TIM_CH_2,TIM_IC_POLARITY_FALLING);    //设置为下降沿捕获
            }
        }
     }
    tim_it_flag_clear(TIM3, TIM_IT_CC2|TIM_IT_UPDATE); //清除中断标志位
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

