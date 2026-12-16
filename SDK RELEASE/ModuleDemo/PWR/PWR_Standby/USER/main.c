#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"

usart_reg_t* USART_TEST = USART1;

void uart_config(uint32_t bound);
void gpio_config(void);
uint8_t cmd_get(void);
void rcc_clk_config(void);
void wakeup_config(void);

int main(void)
{    
    rcc_clocks_t clocks;
    
    rcc_apb1_clock_enable(RCC_APB1_PWR | RCC_APB1_BKP);
    
    rcc_clk_config();
    delay_init();
    uart_config(115200);

    rcc_clocks_get(&clocks);
    
    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n", \
    (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000);
    
    bsp_log_info("PWR Standby Test.\n");
    
    bsp_log_info("1:Enable WakeUp1 Pin - PA0\n");
    bsp_log_info("2:Enable WakeUp2 Pin - PC13\n");
    bsp_log_info("3:Enable WakeUp3 Pin - PB4\n");
    bsp_log_info("4:Enable WakeUp4 Pin - PB5\n");
    bsp_log_info("5:Enable WakeUp5 Pin - PB6\n");
    bsp_log_info("6:Enable WakeUp6 Pin - PC8\n");
    bsp_log_info("7:Enable WakeUp7 Pin - PC9\n");
    bsp_log_info("8:Enable WakeUp8 Pin - PC11\n");
    bsp_log_info("9:Enable WakeUp9 Pin - PC12\n");
    bsp_log_info("a:Enable WakeUp10 Pin - PD2\n");
    
    wakeup_config();
    
    bsp_log_info("Please Input 's', Come Standby Mode\n");
    while(cmd_get() != 's');
    gpio_config();
    pwr_standby_mode_enter();

    while(1);
}

void wakeup_config(void)
{
    uint8_t cmd;

    pwr_wakeup_pin_disable(PWR_WAKEUP_PIN_1);
    pwr_wakeup_pin_disable(PWR_WAKEUP_PIN_2);
    pwr_wakeup_pin_disable(PWR_WAKEUP_PIN_3);
    pwr_wakeup_pin_disable(PWR_WAKEUP_PIN_4);
    pwr_wakeup_pin_disable(PWR_WAKEUP_PIN_5);
    pwr_wakeup_pin_disable(PWR_WAKEUP_PIN_6);
    pwr_wakeup_pin_disable(PWR_WAKEUP_PIN_7);
    pwr_wakeup_pin_disable(PWR_WAKEUP_PIN_8);
    pwr_wakeup_pin_disable(PWR_WAKEUP_PIN_9);
    pwr_wakeup_pin_disable(PWR_WAKEUP_PIN_10);
    while(1)
    {
        cmd = cmd_get();
        
        switch (cmd)
        {
            case '1':
            {
                pwr_wakeup_pin_enable(PWR_WAKEUP_PIN_1);
                bsp_log_info("Enable WakeUp1 Success\n");
                return;
            }
            
            case '2':
            {
                pwr_wakeup_pin_enable(PWR_WAKEUP_PIN_2);
                bsp_log_info("Enable WakeUp2 Success\n");
                return;
            }
            
            case '3':
            {
                pwr_wakeup_pin_enable(PWR_WAKEUP_PIN_3);
                bsp_log_info("Enable WakeUp3 Success\n");
                return;
            }
            
            case '4':
            {
                pwr_wakeup_pin_enable(PWR_WAKEUP_PIN_4);
                bsp_log_info("Enable WakeUp4 Success\n");
                return;
            }

            case '5':
            {
                pwr_wakeup_pin_enable(PWR_WAKEUP_PIN_5);
                bsp_log_info("Enable WakeUp5 Success\n");
                return;
            }
            
            case '6':
            {
                pwr_wakeup_pin_enable(PWR_WAKEUP_PIN_6);
                bsp_log_info("Enable WakeUp6 Success\n");
                return;
            }

            case '7':
            {
                pwr_wakeup_pin_enable(PWR_WAKEUP_PIN_7);
                bsp_log_info("Enable WakeUp7 Success\n");
                return;
            }
            
            case '8':
            {
                pwr_wakeup_pin_enable(PWR_WAKEUP_PIN_8);
                bsp_log_info("Enable WakeUp8 Success\n");
                return;
            }
            
            case '9':
            {
                pwr_wakeup_pin_enable(PWR_WAKEUP_PIN_9);
                bsp_log_info("Enable WakeUp9 Success\n");
                return;
            }

            case 'a':
            {
                pwr_wakeup_pin_enable(PWR_WAKEUP_PIN_10);
                bsp_log_info("Enable WakeUp10 Success\n");
                return;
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

void gpio_config(void)
{
    uint8_t i;
    
    gpio_cfg_t gpio_cfg;
    
    rcc_apb2_clock_enable(RCC_APB2_GPIOA|RCC_APB2_GPIOB|RCC_APB2_GPIOC|RCC_APB2_GPIOD|\
                            RCC_APB2_GPIOE|RCC_APB2_GPIOF|RCC_APB2_GPIOG);
    
    gpio_cfg.pins = GPIO_PIN_ALL;
    gpio_cfg.mode = GPIO_MODE_AIN;
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    
    for(i = 0; i < (GPIOG_BASE-GPIOA_BASE)/0x400; i++)
    {
        gpio_init((gpio_reg_t *)((APB2_BASE + (i+3)*0x0400)), &gpio_cfg);
        
    }
    
    gpio_cfg.pins = GPIO_PIN_ALL;
    gpio_init(GPIOA, &gpio_cfg);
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

uint8_t cmd_get(void)
{
    uint8_t tmp = 0;

    if(usart_flag_get(USART1,USART_FLAG_RXNE))
    {
        tmp = usart_data_recv(USART1);
    }
    return tmp;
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

