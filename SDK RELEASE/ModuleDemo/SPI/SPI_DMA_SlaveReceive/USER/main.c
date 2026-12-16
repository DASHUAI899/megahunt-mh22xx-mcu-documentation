#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"

#define SPI_BUFF_SIZE 256U

usart_reg_t *USART_TEST = USART1;
static uint8_t SPI_RX_BUFF[SPI_BUFF_SIZE];

static void uart_config(uint32_t bound);
static void rcc_clk_config(void);
static void spi_config(void);
static void dma_config(uint32_t buffer_size);
static uint16_t spi_dma_recv_packet(void);
static void rx_buffer_dump(uint16_t length);

int main(void)
{
    rcc_clocks_t clocks;

    rcc_clk_config();
    delay_init();
    uart_config(115200);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n",
               (float)clocks.sysclk / 1000000.0f,
               (float)clocks.hclk / 1000000.0f,
               (float)clocks.pclk1 / 1000000.0f,
               (float)clocks.pclk2 / 1000000.0f);
    bsp_log_info("SPI DMA Rx Test.\n");

    spi_config();
    bsp_log_info("SPI DMA Rx ready. CS low starts a frame, CS high completes it.\n");

    while (1)
    {
        uint16_t length = spi_dma_recv_packet();
        if (length != 0U)
        {
            bsp_log_info("SPI DMA Rx Complete (%u bytes):\n", length);
            rx_buffer_dump(length);
        }
    }
}

static uint16_t spi_dma_recv_packet(void)
{
    uint16_t length;

    /* Prepare DMA before CS goes low so the first clock is captured. */
    memset(SPI_RX_BUFF, 0, sizeof(SPI_RX_BUFF));
    dma_config(SPI_BUFF_SIZE);
    dma_flag_clear(DMA1_FLAG_TC2 | DMA1_FLAG_TE2 | DMA1_FLAG_HT2 | DMA1_FLAG_GL2);
    dma_enable(DMA1_CHANNEL2);

    while (gpio_pin_read(GPIOA, GPIO_PIN_4) != false)
    {
    }
    while (gpio_pin_read(GPIOA, GPIO_PIN_4) == false)
    {
        if (dma_flag_get(DMA1_FLAG_TC2) != false)
        {
            break;
        }
    }
    while (spi_flag_get(SPI1, SPI_FLAG_BSY) != false)
    {
    }

    dma_disable(DMA1_CHANNEL2);
    length = (uint16_t)(SPI_BUFF_SIZE - dma_data_counter_get(DMA1_CHANNEL2));
    if (length > SPI_BUFF_SIZE)
    {
        length = SPI_BUFF_SIZE;
    }
    dma_flag_clear(DMA1_FLAG_TC2 | DMA1_FLAG_TE2 | DMA1_FLAG_HT2 | DMA1_FLAG_GL2);
    return length;
}

static void dma_config(uint32_t buffer_size)
{
    dma_cfg_t dma_cfg;

    rcc_ahb_clock_enable(RCC_AHB_DMA1);
    dma_deinit(DMA1_CHANNEL2);

    dma_cfg.periph_addr = (uint32_t)&SPI1->dr;
    dma_cfg.mem_addr = (uint32_t)SPI_RX_BUFF;
    dma_cfg.dir = DMA_DIR_PERIPH_TO_MEM;
    dma_cfg.buffer_size = buffer_size;
    dma_cfg.periph_inc = false;
    dma_cfg.mem_inc = true;
    dma_cfg.periph_size = DMA_DATA_SIZE_BYTE;
    dma_cfg.mem_size = DMA_DATA_SIZE_BYTE;
    dma_cfg.mode = DMA_MODE_NORMAL;
    dma_cfg.priority = DMA_PRIO_VERY_HIGH;
    dma_cfg.mem_to_mem = false;
    dma_init(DMA1_CHANNEL2, &dma_cfg);

    /* SPI1 RX requests are routed to DMA1 Channel2 on MH22xx. */
    spi_dma_enable(SPI1, SPI_DMA_RX);
    dma_disable(DMA1_CHANNEL2);
}

static void spi_config(void)
{
    gpio_cfg_t gpio_cfg;
    spi_cfg_t spi_cfg;

    rcc_apb2_clock_enable(RCC_APB2_GPIOA);
    rcc_apb2_clock_enable(RCC_APB2_SPI1);

    /* SPI1: PA4=NSS, PA5=SCK, PA6=MISO, PA7=MOSI. */
    gpio_cfg.pins = GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_7;
    gpio_cfg.mode = GPIO_MODE_IN_FLOATING;
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_init(GPIOA, &gpio_cfg);

    gpio_cfg.pins = GPIO_PIN_6;
    gpio_cfg.mode = GPIO_MODE_AF_PP;
    gpio_init(GPIOA, &gpio_cfg);

    spi_cfg.dir = SPI_DIR_2LINES_FULL_DUPLEX;
    spi_cfg.mode = SPI_MODE_SLAVE;
    spi_cfg.data_size = SPI_DATA_SIZE_8B;
    spi_cfg.cpol = SPI_CPOL_HIGH;
    spi_cfg.cpha = SPI_CPHA_2EDGE;
    spi_cfg.nss = SPI_NSS_HARD;
    spi_cfg.baud_div = SPI_BAUD_DIV256;
    spi_cfg.first_bit = SPI_FIRST_BIT_MSB;
    spi_cfg.crc_poly = 7;
    spi_init(SPI1, &spi_cfg);
    spi_enable(SPI1);
}

static void rx_buffer_dump(uint16_t length)
{
    uint16_t i;
    for (i = 0; i < length; ++i)
    {
        bsp_log_info("%02X%c", SPI_RX_BUFF[i], ((i & 0x0FU) == 0x0FU) ? '\n' : ' ');
    }
}

static void rcc_clk_config(void)
{
    rcc_deinit();
    rcc_hse_enable();
    while (rcc_flag_get(RCC_FLAG_HSERDY) == false) {}
    rcc_pll_disable();
    flash_latency_set(FLASH_LATENCY_2);
    rcc_pll_config(RCC_PLL_SRC_HSE_DIV1, RCC_PLL_MUL_27);
    rcc_pll_enable();
    while (rcc_flag_get(RCC_FLAG_PLLRDY) == false) {}
    rcc_sysclk_select(RCC_SYSCLK_PLL);
    rcc_hclk_div_set(RCC_HCLK_DIV1);
    rcc_pclk1_div_set(RCC_PCLK_DIV2);
    rcc_pclk2_div_set(RCC_PCLK_DIV1);
    rcc_lsi_enable();
    while (rcc_flag_get(RCC_FLAG_LSIRDY) == false) {}
    rcc_hsi_enable();
    while (rcc_flag_get(RCC_FLAG_HSIRDY) == false) {}
}

static void uart_config(uint32_t bound)
{
    gpio_cfg_t gpio_cfg;
    usart_cfg_t usart_cfg;

    rcc_apb2_clock_enable(RCC_APB2_USART1 | RCC_APB2_GPIOA);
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

int uart_putc(int ch)
{
    while (usart_flag_get(USART_TEST, USART_FLAG_TC) == false) {}
    usart_data_send(USART_TEST, (uint8_t)ch);
    return ch;
}

int fputc(int c, FILE *f)
{
    (void)f;
    if (c == '\n')
    {
        uart_putc('\r');
    }
    return uart_putc(c);
}



