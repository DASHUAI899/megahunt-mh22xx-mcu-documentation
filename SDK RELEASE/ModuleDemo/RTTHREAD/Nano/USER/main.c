#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"
#include <rtthread.h>

int main(void)
{
    while(1);
}

//add rtt usart1 auto init
int uart_config(void)
{
    gpio_cfg_t GPIO_InitStructure;
    usart_cfg_t USART_InitStructure;

    rcc_apb2_clock_enable(RCC_APB2_USART1);
    rcc_apb2_clock_enable(RCC_APB2_GPIOA);

    GPIO_InitStructure.pins = GPIO_PIN_9; 
    GPIO_InitStructure.speed = GPIO_SPEED_50MHZ;
    GPIO_InitStructure.mode = GPIO_MODE_AF_PP;    
    gpio_init(GPIOA, &GPIO_InitStructure);

    GPIO_InitStructure.pins = GPIO_PIN_10;
    GPIO_InitStructure.mode = GPIO_MODE_IN_FLOATING;
    gpio_init(GPIOA, &GPIO_InitStructure);
    
    USART_InitStructure.baudrate = 115200;
    USART_InitStructure.word_len = USART_WORD_LEN_8B;
    USART_InitStructure.stop_bits = USART_STOP_BITS_1;
    USART_InitStructure.parity = USART_PARITY_NONE;
    USART_InitStructure.flow_ctrl = USART_FLOW_NONE;
    USART_InitStructure.mode = USART_MODE_TX_RX;

    usart_init(USART1, &USART_InitStructure);
    usart_enable(USART1);
    
    return 0;
}
INIT_BOARD_EXPORT(uart_config);    

//add cmd
//add get_chipid cmd
uint32_t ChipUniqueID[3];
#define get_chipid    get_chip_id
void get_chip_id(void)
{
    ChipUniqueID[0]=*(volatile uint32_t *)(0x1FFFF7F0);
    ChipUniqueID[1]=*(volatile uint32_t *)(0x1FFFF7EC);
    ChipUniqueID[2]=*(volatile uint32_t *)(0x1FFFF7E8);
    rt_kprintf("\nChip ID is:0x%08X-%08X-%08X\n\n",ChipUniqueID[0],ChipUniqueID[1],ChipUniqueID[2]);
    
}
MSH_CMD_EXPORT(get_chipid, get 96_bit unique chip id);

//add get_clk cmd
uint32_t ChipUniqueID[3];
#define get_clk    get_clk
void get_clk(void)
{
    rcc_clocks_t clocks;

    rcc_clocks_get(&clocks);
    rt_kprintf("SYSCLK: %dHz, \nHCLK: %dHz, \nPCLK1: %dHz, \nPCLK2: %dHz \nADCCLK: %dHz\n", \
    clocks.sysclk, clocks.hclk, \
    clocks.pclk1, clocks.pclk2 , clocks.adcclk);
    
}
MSH_CMD_EXPORT(get_clk, get sysclk);

