#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"

usart_reg_t* USART_TEST = USART1;

void uart_config(uint32_t bound);
void rcc_clk_config(void);
uint8_t cmd_get(void);
void test_list_show(void);

typedef struct
{
    uint8_t(*MH_PCROP_Config)(uint8_t block,uint8_t state,uint32_t saddr,uint32_t eaddr);
}MH_FuncTypeDef;

#define MH_INTERLIB        ((MH_FuncTypeDef*)(0x1FFFD00C))

#define TEST_CODE_NUMBER    (1024)

#pragma arm section code=".ARM.__at_0x8020000"
uint32_t func_test_add(uint32_t a, uint32_t b)
{
    return (a+b);
}
#pragma arm section

#pragma arm section code=".ARM.__at_0x8020100"
uint32_t func_test_sub(uint32_t a, uint32_t b)
{
    return (a-b);
}
#pragma arm section

int main(void)
{    
    uint8_t state;
    uint8_t cmd = 0;
    uint32_t i;
    rcc_clocks_t clocks;
    
    rcc_clk_config();
    delay_init();
    uart_config(115200);
    rcc_clocks_get(&clocks);
    
    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n", \
    (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000);
    
    bsp_log_info("PCROP Test. Protect Test Addr 0x8020000,Size 1KByte\n");
    test_list_show();

    while(1)
    {
        cmd = cmd_get();
        switch(cmd)
        {
            case '1':
            {
                for(i = 0; i < TEST_CODE_NUMBER/4; i++)
                {
                    bsp_log_info("Addr: 0x%x, Value: 0x%x\n",(0x8020000+i*4),*(uint32_t *)(0x8020000+i*4));
                }
                break;
            }
            
            case '2':
            {
                bsp_log_info("func_test_add ！！> %d\n",func_test_add(500,100));
                bsp_log_info("func_test_sub ！！> %d\n",func_test_sub(400,100));
                break;
            }
            
            case '3':
            {
                bsp_log_info("Enable PCROP,Read Addr 0x8020000 ~ 0x8020400\n");
                state = MH_INTERLIB->MH_PCROP_Config(1,0xA5,0x8020000,0x8020400);
                if(state != 0)
                {
                    bsp_log_info("state = 0x%x\n",state);
                    while(1);
                }
                break;
            }
            
            case '4':
            {
                bsp_log_info("Disable PCROP,Read Addr 0x8020000 ~ 0x8020400\n");
                state = MH_INTERLIB->MH_PCROP_Config(1,0x00,0x8020000,0x8020400);
                if(state != 0)
                {
                    bsp_log_info("state = 0x%x\n",state);
                    while(1);
                }
                break;
            }
            
            case 'r':
            {
                test_list_show();
                break;
            }
        }
    }
}

void test_list_show(void)
{
    bsp_log_info("/*********************************************************/\n");
    bsp_log_info("1: Read Addr 0x8020000(1KByte)\n");
    bsp_log_info("2: Execute Addr 0x8020000 ~ 0x8020400 Function\n");
    bsp_log_info("3: Enable PCROP(Addr 0x8020000 ~ 0x8020400)\n");
    bsp_log_info("4: Disable PCROP(Addr 0x8020000 ~ 0x8020400)\n");
    bsp_log_info("r: Show List\n");
    bsp_log_info("/*********************************************************/\n");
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

