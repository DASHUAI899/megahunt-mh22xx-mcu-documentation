#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"
#include "bsp_lcd_fonts.h"
#include "bsp_lcd_spi.h"

usart_reg_t* USART_TEST = USART1;
void uart_config(void);
void rcc_clk_config(void);
void lcd_test(void);    
void soft_delay ( __IO uint32_t nCount );
void st7796_color_write(uint16_t color);

extern uint16_t LCD_X_LENGTH ;
extern uint16_t LCD_Y_LENGTH ;
int main(void)
{
    rcc_clocks_t clocks;
    
    rcc_clk_config();
    delay_init();
    lcd_dma_init();
    uart_config();

    rcc_clocks_get(&clocks);
    
    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n", \
    (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000);
    
    bsp_log_info("ST7796 320x480 4Inch Test.\n");

    st7796_init();
    GPIOA->brr|=1<<11;
    GPIOA->bsrr|=1<<11;
    GPIOA->brr|=1<<11;
    GPIOA->bsrr|=1<<11;
    GPIOA->brr|=1<<11;
    delay_ms(1000);
        while(1)
    {
        lcd_test();
        
    }
}



/**
  * @brief  简单延时函数
  * @param  nCount ：延时计数值
  * @retval 无
  */    
static void soft_delay ( __IO uint32_t nCount )
{
  for ( ; nCount != 0; nCount -- );
    
}

/*用于测试各种液晶的函数*/
void lcd_test(void)
{
    /*演示显示变量*/
    static uint8_t testCNT = 0;    
    char dispBuff[100];

    testCNT++;    

    lcd_set_font(&Font8x16);
    lcd_set_colors(RED,BLACK);

    st7796_clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);    /* 清屏，显示全黑 */
    
    /********显示字符串示例*******/
    GPIOA->bsrr|=1<<11;
    st7796_disp_string_line_en(LINE(0),"1.54 TFT SPI");
    st7796_disp_string_line_en(LINE(1),"LCD_W:320");
    st7796_disp_string_line_en(LINE(2),"LCD_H:480");
    GPIOA->brr|=1<<11;
    delay_ms(1000);
    st7796_clear(0,16*5,LCD_X_LENGTH,LCD_Y_LENGTH-16*8);    /* 清屏，显示全黑 */
    /* 画直线 */

    GPIOA->bsrr|=1<<11;

    lcd_set_text_color(RED);
    st7796_draw_line(37,45+100,157,200+100);  
    st7796_draw_line(37,30+100,157,175+100);

    lcd_set_text_color(GREEN);
    st7796_draw_line(75,85+100,220,165+100);  
    st7796_draw_line(50,100+100,165,210+100);

    lcd_set_text_color(BLUE);
    st7796_draw_line(62,85+100,182,165+100);  
    st7796_draw_line(37,10+100,165,220+100);
    GPIOA->brr|=1<<11;
    delay_ms(1000);
    st7796_clear(0,16*5,LCD_X_LENGTH,LCD_Y_LENGTH-16*8);    /* 清屏，显示全黑 */
    
    /*画矩形*/
    GPIOA->bsrr|=1<<11;

    lcd_set_text_color(WHITE);
    st7796_draw_rectangle(50,200,120,120,0);
    st7796_draw_rectangle(50,200,170,170,0);
    st7796_draw_rectangle(50,200,220,220,0);
    GPIOA->brr|=1<<11;

    delay_ms(1000);
    st7796_clear(0,16*5,LCD_X_LENGTH,LCD_Y_LENGTH-16*8);    /* 清屏，显示全黑 */

    /* 画圆 */

    GPIOA->bsrr|=1<<11;
    lcd_set_text_color(RED);
    st7796_draw_circle(120,120+100,25,1);
    st7796_draw_circle(120,120+100,50,0);
    st7796_draw_circle(120,120+100,75,0);
    st7796_draw_circle(120,120+100,100,0);

    GPIOA->brr|=1<<11;

    delay_ms(1000);
    st7796_clear(0,16*5,LCD_X_LENGTH,LCD_Y_LENGTH-16*8);    /* 清屏，显示全黑 */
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
    
    gpio_cfg.pins = GPIO_PIN_11;
    gpio_cfg.mode = GPIO_MODE_OUT_PP;
    gpio_cfg.speed=GPIO_SPEED_50MHZ;
    gpio_init(GPIOA, &gpio_cfg);
    gpio_pin_set(GPIOA,GPIO_PIN_11);

    usart_cfg.baudrate = 115200;
    usart_cfg.word_len = USART_WORD_LEN_8B;
    usart_cfg.stop_bits = USART_STOP_BITS_1;
    usart_cfg.parity = USART_PARITY_NONE;
    usart_cfg.flow_ctrl = USART_FLOW_NONE;
    usart_cfg.mode = USART_MODE_TX_RX;    

    usart_init(USART1, &usart_cfg);     
    usart_dma_enable(USART1,USART_DMA_RX);
    usart_enable(USART1);      
    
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

