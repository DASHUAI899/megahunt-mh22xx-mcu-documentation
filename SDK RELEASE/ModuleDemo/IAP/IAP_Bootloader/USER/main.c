#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"
#include "key.h"
#include "iap.h"

usart_reg_t* USART_TEST = USART1;
#define USART_REC_LEN              32*1024 //定义最大接收字节数 32K

void uart_config(uint32_t bound);
void nvic_config(void);
void rcc_clk_config(void);

uint16_t USART_RX_STA=0;           //接收状态标记      
uint16_t USART_RX_CNT=0;            //接收的字节数     
uint8_t USART_RX_BUF[USART_REC_LEN] __attribute__ ((at(0X20001000)));

int main(void)
{    
    uint8_t key;
    uint16_t oldcount=0;                //老的串口接收数据值
    uint16_t applenth=0;                //接收到的app代码长度
    
    rcc_clocks_t clocks;
    
    rcc_clk_config();
    delay_init();
    uart_config(115200);
    nvic_config();
    rcc_clocks_get(&clocks);
    
    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n", \
    (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000);
    
    bsp_log_info("IAP Bootloader Test.\n");
    bsp_log_info("KEY1:Copy To FLASH\n");
    bsp_log_info("KEY2:Run FLASH APP\n");
    
    key_init();
    while(1)
    {
         if(USART_RX_CNT)
        {
            if(oldcount==USART_RX_CNT)
            {
                applenth=USART_RX_CNT;
                oldcount=0;
                USART_RX_CNT=0;
                bsp_log_info("用户程序接收完成!\r\n");
                bsp_log_info("代码长度:%dBytes\r\n",applenth);
            }
            else 
            {
                oldcount=USART_RX_CNT;            
            }
        }
        
        delay_ms(100);
        
        key=key_scan();
        if(key==KEY1_PRES)
        {        
            if(applenth)
            {
                bsp_log_info("开始更新固件...\r\n");    
                bsp_log_info("Copying To FLASH...\n");
                 if(((*(volatile uint32_t*)(0X20001000+4))&0xFF000000)==0x08000000)//判断是否为0X08XXXXXX.
                {     
                    IAP_Write_Appbin(FLASH_APP1_ADDR,USART_RX_BUF,applenth);//更新FLASH代码   
                    bsp_log_info("Copy APP Successed!!\n");
                    bsp_log_info("固件更新完成!\r\n");    
                }
                else 
                {
                    bsp_log_info("Illegal FLASH APP!  \n");       
                    bsp_log_info("非FLASH应用程序!\r\n");
                }
             }
            else 
            {
                bsp_log_info("没有可以更新的固件!\r\n");
                bsp_log_info("No APP!\n");
            }
        }
        
        if(key==KEY2_PRES)
        {    
            bsp_log_info("开始执行FLASH用户代码!!\r\n");
            if(((*(volatile uint32_t*)(FLASH_APP1_ADDR+4))&0xFF000000)==0x08000000)//判断是否为0X08XXXXXX.
            {     
                IAP_Load_App(FLASH_APP1_ADDR);//执行FLASH APP代码
            }
            else 
            {
                bsp_log_info("非FLASH应用程序,无法执行!\r\n");
                bsp_log_info("Illegal FLASH APP!\n");       
            }            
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

void nvic_config(void)
{
    nvic_irq_enable(USART1_IRQn, 0, 0);    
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
    usart_it_enable(USART_TEST, USART_IT_RXNE);
    usart_enable(USART_TEST);
}

void USART1_IRQHandler(void)
{
    uint8_t  res;    
    if(usart_flag_get(USART_TEST,USART_FLAG_RXNE))
    {     
        res=usart_data_recv(USART_TEST);
        if(USART_RX_CNT<USART_REC_LEN)
        {
            USART_RX_BUF[USART_RX_CNT]=res;
            USART_RX_CNT++;                                                      
        }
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

