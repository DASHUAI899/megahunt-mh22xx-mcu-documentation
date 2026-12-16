#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"

#define BKP_DR_NUMBER              42

uint16_t BKPDataReg[BKP_DR_NUMBER] =
  {
    BKP_DR_1, BKP_DR_2, BKP_DR_3, BKP_DR_4, BKP_DR_5, BKP_DR_6, BKP_DR_7, BKP_DR_8,
    BKP_DR_9, BKP_DR_10, BKP_DR_11, BKP_DR_12, BKP_DR_13, BKP_DR_14, BKP_DR_15, BKP_DR_16,
    BKP_DR_17, BKP_DR_18, BKP_DR_19, BKP_DR_20, BKP_DR_21, BKP_DR_22, BKP_DR_23, BKP_DR_24,
    BKP_DR_25, BKP_DR_26, BKP_DR_27, BKP_DR_28, BKP_DR_29, BKP_DR_30, BKP_DR_31, BKP_DR_32,
    BKP_DR_33, BKP_DR_34, BKP_DR_35, BKP_DR_36, BKP_DR_37, BKP_DR_38, BKP_DR_39, BKP_DR_40,
    BKP_DR_41, BKP_DR_42
  };  
  
usart_reg_t* USART_TEST = USART1;

void uart_config(uint32_t bound);
void nvic_config(void);
void bkp_reg_write(uint16_t FirstBackupData);
uint8_t bkp_reg_check(uint16_t FirstBackupData);
uint32_t bkp_reg_is_reset(void);
void rcc_clk_config(void);
  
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
    
    bsp_log_info("Backup Temper Test.\n");

    nvic_config();
    pwr_backup_access_enable();
    bkp_tamper_disable();
    bkp_it_disable();
    bkp_tamper_level_set(BKP_TAMPER_LEVEL_LOW);
    bkp_flag_clear();
    
    bkp_it_enable();
    bkp_tamper_enable();
    
    bkp_reg_write(0xA53C);
    
    if(bkp_reg_check(0xA53C) == 0x00)
    {
        bsp_log_info("Backup Data Write Success\n");
    }
    else
    {
        bsp_log_info("Backup Data Write Fail\n");
    }
        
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

void bkp_reg_write(uint16_t FirstBackupData)
{
    uint32_t index = 0;

    for (index = 0; index < BKP_DR_NUMBER; index++)
    {
        bkp_data_write(BKPDataReg[index], FirstBackupData + (index * 0x5A));
    }  
}

uint8_t bkp_reg_check(uint16_t FirstBackupData)
{
    uint32_t index = 0;

    for (index = 0; index < BKP_DR_NUMBER; index++)
    {
        if (bkp_data_read(BKPDataReg[index]) != (FirstBackupData + (index * 0x5A)))
        {
          return (index + 1);
        }
    }

    return 0;
}

uint32_t bkp_reg_is_reset(void)
{
  uint32_t index = 0;

  for (index = 0; index < BKP_DR_NUMBER; index++)
  {
    if (bkp_data_read(BKPDataReg[index]) != 0x0000)
    {
      return (index + 1);
    }
  }

  return 0;  
}

void nvic_config(void)
{
  nvic_irq_enable(TAMPER_IRQn, 0, 0);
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

void TAMPER_IRQHandler(void)
{
    if(bkp_it_flag_get() != false)
    {
        if(bkp_reg_is_reset() == 0)
        {
            bsp_log_info("Backup Tameper Attack\n");
        }
        else
        {
            bsp_log_info("Backup Tameper No Attack\n");
        }
        bkp_it_flag_clear();
        bkp_flag_clear();
        bkp_tamper_disable();

        bkp_tamper_enable();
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

