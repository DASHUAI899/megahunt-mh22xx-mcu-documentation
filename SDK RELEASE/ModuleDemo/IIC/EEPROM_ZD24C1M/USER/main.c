#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"
#include "bsp_i2c_eeprom.h"

usart_reg_t* USART_TEST = USART1;

void uart_config(uint32_t bound);
void rcc_clk_config(void);
uint8_t i2c_test(void);
static uint8_t i2c_write_read_test(uint32_t addr, uint32_t len, uint8_t seed);

#define TEST_BUF_SIZE  256
uint8_t I2C_BUF_WRITE[TEST_BUF_SIZE];
uint8_t I2C_BUF_READ[TEST_BUF_SIZE];

int main(void)
{
    rcc_clocks_t clocks;

    rcc_clk_config();
    delay_init();
    uart_config(115200);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n", \
    (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000);

    bsp_log_info("EEPROM ZD24C1MA (1Mbit) Test.\n");

        bsp_eeprom_cfg_t ee_cfg = { I2C1, 400000UL, 0xA0U, 2U, 256U };
    bsp_eeprom_init(&ee_cfg);
    if(i2c_test() == 1)
    {
        bsp_log_info("EEPROM ZD24C1MA Test OK\n");
    }
    else
    {
        bsp_log_info("EEPROM ZD24C1MA Test FAIL\n");
    }

    while(1)
    {

    }
}

/**
  * @brief  单次读写比对测试：向 addr 写 len 字节(数据=seed+i)，读回后逐字节比对
  * @retval 1:成功 0:失败
  */
static uint8_t i2c_write_read_test(uint32_t addr, uint32_t len, uint8_t seed)
{
    uint32_t i;

    for(i = 0; i < len; i++)
    {
        I2C_BUF_WRITE[i] = (uint8_t)(seed + i);
    }

    bsp_eeprom_write(addr, I2C_BUF_WRITE, len);

    memset(I2C_BUF_READ, 0, len);
    bsp_eeprom_read(addr, I2C_BUF_READ, len);

    for(i = 0; i < len; i++)
    {
        if(I2C_BUF_READ[i] != I2C_BUF_WRITE[i])
        {
            bsp_log_info("错误: 地址0x%05X 数据不一致, 写入0x%02X 读出0x%02X\n", addr + i, I2C_BUF_WRITE[i], I2C_BUF_READ[i]);
            return 0;
        }
    }
    return 1;
}

uint8_t i2c_test(void)
{
    uint32_t i;

    /* 测试1: 页对齐，整页写256字节(低64K区, B16=0)，打印数据比对 */
    bsp_log_info("测试1: 地址0x00000 写入256字节(整页)...\n");
    for(i = 0; i < 256; i++)
    {
        I2C_BUF_WRITE[i] = (uint8_t)i;
    }
    bsp_eeprom_write(0x00000, I2C_BUF_WRITE, 256);
    bsp_log_info("写成功\n");

    bsp_log_info("读出的数据:\n");
    bsp_eeprom_read(0x00000, I2C_BUF_READ, 256);
    for(i = 0; i < 256; i++)
    {
        if(I2C_BUF_READ[i] != I2C_BUF_WRITE[i])
        {
            bsp_log_info("错误: 地址0x%05X 数据不一致, 写入0x%02X 读出0x%02X\n", i, I2C_BUF_WRITE[i], I2C_BUF_READ[i]);
            return 0;
        }
        bsp_log_info("0x%02X ", I2C_BUF_READ[i]);
        if(i % 16 == 15)
            bsp_log_info("\n");
    }
    bsp_log_info("测试1 通过\n");

    /* 测试2: 非页对齐跨页写(地址200起100字节, 跨2页, 验证分页) */
    bsp_log_info("测试2: 地址0x000C8 写入100字节(跨页)...\n");
    if(i2c_write_read_test(0x000C8, 100, 0xA0) == 0)
    {
        return 0;
    }
    bsp_log_info("测试2 通过\n");

    /* 测试3: 高64K区整页写(地址0x10000, B16=1) */
    bsp_log_info("测试3: 地址0x10000 写入256字节(高64K区)...\n");
    if(i2c_write_read_test(0x10000, 256, 0x5A) == 0)
    {
        return 0;
    }
    bsp_log_info("测试3 通过\n");

    /* 测试4: 跨64K块边界写(地址0x0FFF0起32字节, 前半在低区B16=0, 后半在高区B16=1) */
    bsp_log_info("测试4: 地址0x0FFF0 写入32字节(跨64K块边界)...\n");
    if(i2c_write_read_test(0x0FFF0, 32, 0x11) == 0)
    {
        return 0;
    }
    bsp_log_info("测试4 通过\n");

    bsp_log_info("I2C(ZD24C1MA)读写测试成功\n");

    return 1;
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
