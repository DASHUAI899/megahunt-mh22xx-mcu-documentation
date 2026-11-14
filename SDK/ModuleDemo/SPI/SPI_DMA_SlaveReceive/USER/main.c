#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "delay.h"
#include "mh22xx.h"

#define PRINTF_LOG printf
#define SPI_BUFF_SIZE 256U

USART_TypeDef *USART_TEST = USART1;
static uint8_t SPI_RX_BUFF[SPI_BUFF_SIZE];

static void UART_Configuration(uint32_t bound);
static void RCC_ClkConfiguration(void);
static void SPI_Configuration(void);
static void DMA_Configuration(uint32_t buffer_size);
static uint16_t SPI_DMA_ReceivePacket(void);
static void Dump_RxBuffer(uint16_t length);

int main(void)
{
    RCC_ClocksTypeDef clocks;

    RCC_ClkConfiguration();
    Delay_Init();
    UART_Configuration(115200);
    RCC_GetClocksFreq(&clocks);

    PRINTF_LOG("\n");
    PRINTF_LOG("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n",
               (float)clocks.SYSCLK_Frequency / 1000000.0f,
               (float)clocks.HCLK_Frequency / 1000000.0f,
               (float)clocks.PCLK1_Frequency / 1000000.0f,
               (float)clocks.PCLK2_Frequency / 1000000.0f);
    PRINTF_LOG("SPI DMA Rx Test.\n");

    SPI_Configuration();
    PRINTF_LOG("SPI DMA Rx ready. CS low starts a frame, CS high completes it.\n");

    while (1)
    {
        uint16_t length = SPI_DMA_ReceivePacket();
        if (length != 0U)
        {
            PRINTF_LOG("SPI DMA Rx Complete (%u bytes):\n", length);
            Dump_RxBuffer(length);
        }
    }
}

static uint16_t SPI_DMA_ReceivePacket(void)
{
    uint16_t length;

    /* Prepare DMA before CS goes low so the first clock is captured. */
    memset(SPI_RX_BUFF, 0, sizeof(SPI_RX_BUFF));
    DMA_Configuration(SPI_BUFF_SIZE);
    DMA_ClearFlag(DMA1_FLAG_TC2 | DMA1_FLAG_TE2 | DMA1_FLAG_HT2 | DMA1_FLAG_GL2);
    DMA_Cmd(DMA1_Channel2, ENABLE);

    while (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_4) != RESET)
    {
    }
    while (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_4) == RESET)
    {
        if (DMA_GetFlagStatus(DMA1_FLAG_TC2) != RESET)
        {
            break;
        }
    }
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_BSY) != RESET)
    {
    }

    DMA_Cmd(DMA1_Channel2, DISABLE);
    length = (uint16_t)(SPI_BUFF_SIZE - DMA_GetCurrDataCounter(DMA1_Channel2));
    if (length > SPI_BUFF_SIZE)
    {
        length = SPI_BUFF_SIZE;
    }
    DMA_ClearFlag(DMA1_FLAG_TC2 | DMA1_FLAG_TE2 | DMA1_FLAG_HT2 | DMA1_FLAG_GL2);
    return length;
}

static void DMA_Configuration(uint32_t buffer_size)
{
    DMA_InitTypeDef DMA_InitStructure;

    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);
    DMA_DeInit(DMA1_Channel2);

    DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&SPI1->DR;
    DMA_InitStructure.DMA_MemoryBaseAddr = (uint32_t)SPI_RX_BUFF;
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;
    DMA_InitStructure.DMA_BufferSize = buffer_size;
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
    DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;
    DMA_InitStructure.DMA_Priority = DMA_Priority_VeryHigh;
    DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;
    DMA_Init(DMA1_Channel2, &DMA_InitStructure);

    /* SPI1 RX requests are routed to DMA1 Channel2 on MH22xx. */
    SPI_I2S_DMACmd(SPI1, SPI_I2S_DMAReq_Rx, ENABLE);
    DMA_Cmd(DMA1_Channel2, DISABLE);
}

static void SPI_Configuration(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    SPI_InitTypeDef SPI_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1, ENABLE);

    /* SPI1: PA4=NSS, PA5=SCK, PA6=MISO, PA7=MOSI. */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
    SPI_InitStructure.SPI_Mode = SPI_Mode_Slave;
    SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
    SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;
    SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;
    SPI_InitStructure.SPI_NSS = SPI_NSS_Hard;
    SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_256;
    SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;
    SPI_InitStructure.SPI_CRCPolynomial = 7;
    SPI_Init(SPI1, &SPI_InitStructure);
    SPI_Cmd(SPI1, ENABLE);
}

static void Dump_RxBuffer(uint16_t length)
{
    uint16_t i;
    for (i = 0; i < length; ++i)
    {
        PRINTF_LOG("%02X%c", SPI_RX_BUFF[i], ((i & 0x0FU) == 0x0FU) ? '\n' : ' ');
    }
}

static void RCC_ClkConfiguration(void)
{
    RCC_DeInit();
    RCC_HSEConfig(RCC_HSE_ON);
    while (RCC_GetFlagStatus(RCC_FLAG_HSERDY) == RESET) {}
    RCC_PLLCmd(DISABLE);
    FLASH_SetLatency(FLASH_Latency_2);
    RCC_PLLConfig(RCC_PLLSource_HSE_Div1, RCC_PLLMul_27);
    RCC_PLLCmd(ENABLE);
    while (RCC_GetFlagStatus(RCC_FLAG_PLLRDY) == RESET) {}
    RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);
    RCC_HCLKConfig(RCC_SYSCLK_Div1);
    RCC_PCLK1Config(RCC_HCLK_Div2);
    RCC_PCLK2Config(RCC_HCLK_Div1);
    RCC_LSICmd(ENABLE);
    while (RCC_GetFlagStatus(RCC_FLAG_LSIRDY) == RESET) {}
    RCC_HSICmd(ENABLE);
    while (RCC_GetFlagStatus(RCC_FLAG_HSIRDY) == RESET) {}
}

static void UART_Configuration(uint32_t bound)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    USART_InitStructure.USART_BaudRate = bound;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART_TEST, &USART_InitStructure);
    USART_Cmd(USART_TEST, ENABLE);
}

int SER_PutChar(int ch)
{
    while (USART_GetFlagStatus(USART_TEST, USART_FLAG_TC) == RESET) {}
    USART_SendData(USART_TEST, (uint8_t)ch);
    return ch;
}

int fputc(int c, FILE *f)
{
    (void)f;
    if (c == '\n')
    {
        SER_PutChar('\r');
    }
    return SER_PutChar(c);
}



