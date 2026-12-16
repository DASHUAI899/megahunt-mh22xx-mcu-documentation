#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"

#define CRC_MODE_16_IBM_RESULT             0xFA25
#define CRC_MODE_16_MAXIM_RESULT         0x05DA
#define CRC_MODE_16_USB_RESULT             0x21DA
#define CRC_MODE_16_MODBUS_RESULT         0xDE25
#define CRC_MODE_16_CCITT_RESULT         0x7399
#define CRC_MODE_16_CCITT_FALSE_RESULT     0x51AA
#define CRC_MODE_16_X25_RESULT             0x8F47
#define CRC_MODE_16_XMODEM_RESULT         0xD56A
#define CRC_32_RESULT                 0xAF3A8209
#define CRC_32_MPEG_2_RESULT         0x8FDA23EB

typedef struct
{
    char *Str;
    uint32_t CRCResultData;
}CRC_ResultInfo;

uint32_t Buff[1] = {0x806DD1B5};
CRC_ResultInfo CRCResult[10] = 
{
    {"CRC_MODE_16_IBM Calc", CRC_MODE_16_IBM_RESULT},
    {"CRC_MODE_16_MAXIM Calc", CRC_MODE_16_MAXIM_RESULT},
    {"CRC_MODE_16_USB Calc", CRC_MODE_16_USB_RESULT},
    {"CRC_MODE_16_MODBUS Calc", CRC_MODE_16_MODBUS_RESULT},
    {"CRC_MODE_16_CCITT Calc", CRC_MODE_16_CCITT_RESULT},
    {"CRC_MODE_16_CCITT_FALSE Calc", CRC_MODE_16_CCITT_FALSE_RESULT},
    {"CRC_MODE_16_X25 Calc", CRC_MODE_16_X25_RESULT},
    {"CRC_MODE_16_XMODEM Calc", CRC_MODE_16_XMODEM_RESULT},
    {"CRC_MODE_32 Calc", CRC_32_RESULT},
    {"CRC_MODE_32_MPEG2 Calc", CRC_32_MPEG_2_RESULT},
};

usart_reg_t* USART_TEST = USART1;

void uart_config(uint32_t bound);
void crc_mode_test(void);
void rcc_clk_config(void);

int main(void)
{    
    rcc_clocks_t clocks;
    
    rcc_ahb_clock_enable(RCC_AHB_CRC);
    
    rcc_clk_config();
    delay_init();
    uart_config(115200);

    rcc_clocks_get(&clocks);
    
    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n", \
    (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000);
    
    bsp_log_info("CRC Different Mode Test.\n");
    crc_mode_test();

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

void crc_mode_test(void)
{
    uint32_t crcresult = 0;
    uint8_t i;
    
    for(i = 0; i < sizeof(CRCResult)/sizeof(CRC_ResultInfo); i++)
    {
        crc_reset();
        crcresult = crc_block_calc(CRC_MODE_16_IBM+i, Buff,sizeof(Buff)/4);
        if(CRCResult[i].CRCResultData == crcresult)
        {
            bsp_log_info("%s Right.\n",CRCResult[i].Str);
        }
        else
        {
            bsp_log_info("%s Error.\n",CRCResult[i].Str);
            bsp_log_info("%s Error Result is 0x%x\n",CRCResult[i].Str,CRCResult[i].CRCResultData);
        }
    }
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

