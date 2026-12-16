#include <string.h>
#include <stdio.h>
#include <stdint.h>
#include <stdarg.h>
#include <stdlib.h>
#include "mh22xx.h"
#include "mh_bignum.h"
#include "mh_rand.h"
#include "mh_bignum_tool.h"
#include "mh_crypt_version.h"
#include "define.h"
#include "debug.h"

#define  CRYPT_INT                       0

#define MH_MAX_RSA_MODULUS_WORDS        ((MH_MAX_RSA_MODULUS_BYTES + 3) / 4)
#define MH_MAX_RSA_PRIME_WORDS          ((MH_MAX_RSA_PRIME_BYTES + 3) / 4)

void spi_config();
void nvic_config(void);
void gpio_config(void);
void sysclk_config(void);

void uart_config(uint32_t bound);

extern void AES_Test(void);
extern void DES_Test(void);
extern void TDES_Test(void);
extern void SM4_Test(void);
extern void SM3_Test(void);
extern void SHA_Test(void);
extern void SM1_Test(void);
extern void SM7_Test(void);


extern SPI_BUF SpiSendBuf, SpiRecvBuf;
extern uint32_t gu32RecvESFlag,gu32SendESFlag;
uint8_t u8RngBuff[0x60] = {0};        //脣忙禄煤脢媒脛脷虏驴脢鹿脫脙驴脮录盲拢卢脪陋脟贸脠芦戮脰脟脪虏禄脪陋脨脼赂脛脛脷虏驴脢媒戮脻

void main(int args)
{   
    int i = 0, temp;
    uint32_t ver = 1;
    uint32_t au32BusKey[2] = {0};
    uint32_t au32CramKey[2] = {0};
    uint8_t au8RngBuf[0x60] = {0};
    rcc_clocks_t clocks;

    rcc_deinit();
    rcc_hse_enable();
    (rcc_hse_wait_ready() == MH_OK);

    rcc_pll_disable();
    rcc_pll_config(RCC_PLL_SRC_HSE_DIV1,RCC_PLL_MUL_9);
    rcc_pll_enable();

    while(rcc_flag_get(RCC_FLAG_PLLRDY) == false);
    rcc_sysclk_select(RCC_SYSCLK_PLL);
    rcc_hclk_div_set(RCC_HCLK_DIV1);
    rcc_pclk1_div_set(RCC_PCLK_DIV2);
    rcc_pclk2_div_set(RCC_PCLK_DIV1);

    rcc_apb2_clock_enable(RCC_APB2_USART1|RCC_APB2_GPIOA);    
    SysTick->CTRL |= 0x04;
    
    *(uint32_t *)(0x400210F0) = 0x01;
    *(uint32_t *)(0x40016CCC) = 0x07;

    uart_config(115200);
    
    rcc_clocks_get(&clocks);
    DBG_PRINT("\n");
    DBG_PRINT("****SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz*****\n", (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000);
    DBG_PRINT("***********************************Crypt Test!***********************************\n");
    DBG_PRINT("\n");
    
    MHRAND_Init((uint32_t*)&u8RngBuff, sizeof(u8RngBuff));

    ver = mh_crypt_version();
    DBG_PRINT("MegaHunt CARD Secure Test Demo V1.0, secure lib version is V%02x.%02x.%02x.%02x\n", ver >> 24, (ver >> 16)&0xFF, (ver>>8)&0xFF, ver & 0xFF);
    DBG_PRINT("MegaHunt CARD Crypt Test V1.0 start......\r\n");
    
    while(1)
    { 
        i++;
        DBG_PRINT("______round : %d_____\n", i); 
        
        AES_Test();
        DES_Test();
        TDES_Test();
        SHA_Test();
        SM3_Test();
    }
}

void nvic_config(void)
{
#if USE_SPI_PRINT   
    NVIC_DisableIRQ(SPI_IRQn);
    NVIC_SetPriority(SPI_IRQn, 0);
    NVIC_EnableIRQ(SPI_IRQn);
#endif
}


#if   defined ( __GNUC__ )
int _write(int fd, char *pBuffer, int size)  
{
    int i = 0;

    for (i = 0; i < size; i++)  
    {
        if ('\n' == pBuffer[i])
        {
            uart_putc('\r');  
        }
        uart_putc(pBuffer[i]);  
    } 

    return size;  
}  

int printf_gcc(char *fmt, ...)
{
    int ret;
    va_list varg;

    va_start(varg, fmt);
    ret = vprintf(fmt, varg);
    va_end(varg);
    
    fflush(stdout);
    
    return ret;
}

#elif defined ( __ICCARM__ ) || defined ( __CC_ARM )
#endif

void uart_config(uint32_t bound)
{
    gpio_cfg_t gpio_cfg;
    usart_cfg_t usart_cfg;

    rcc_apb2_clock_enable(RCC_APB2_USART1|RCC_APB2_GPIOA);    //使能USART1，GPIOA时钟

    //USART1_TX   GPIOA.9
    gpio_cfg.pins = GPIO_PIN_9; //PA.9
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_cfg.mode = GPIO_MODE_AF_PP;    //复用推挽输出
    gpio_init(GPIOA, &gpio_cfg);//初始化GPIOA.9

    //USART1_RX      GPIOA.10初始化
    gpio_cfg.pins = GPIO_PIN_10;//PA10
    gpio_cfg.mode = GPIO_MODE_IN_FLOATING;//浮空输入
    gpio_init(GPIOA, &gpio_cfg);//初始化GPIOA.10  

    usart_cfg.baudrate = bound;//串口波特率
    usart_cfg.word_len = USART_WORD_LEN_8B;//字长为8位数据格式
    usart_cfg.stop_bits = USART_STOP_BITS_1;//一个停止位
    usart_cfg.parity = USART_PARITY_NONE;//无奇偶校验位
    usart_cfg.flow_ctrl = USART_FLOW_NONE;//无硬件数据流控制
    usart_cfg.mode = USART_MODE_TX_RX;    //收发模式

    usart_init(USART1, &usart_cfg); //初始化串口1
    usart_enable(USART1);                    //使能串口1 
}


int uart_putc (int ch)
{
    while(!usart_flag_get(USART1,USART_FLAG_TC));
    usart_data_send(USART1, (uint8_t) ch);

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


void printf_monobit(void)
{
    uint32_t i,j;
    uint32_t t;
    int32_t sum;
    for(i = 0; i <= 0xff; i++)
    {
        sum = 0;
        for(j = 0; j < 8; j++)
        {
            t = (i >> j) & 0x01;
            sum += 2*(int)t-1;
        }
        DBG_PRINT("%3d,",sum);
        if(15 == i % 16)
            DBG_PRINT("\n");
    }
    
}

void printf_byte_bit(void)
{
    uint32_t i,j;
    uint32_t t;
    int32_t sum;
    for(i = 0; i <= 0xff; i++)
    {
        sum = 0;
        for(j = 0; j < 8; j++)
        {
            t = (i >> j) & 0x01;
            sum +=t;
        }
        DBG_PRINT("%3d,",sum);
        if(15 == i % 16)
            DBG_PRINT("\n");
    }
    
}


void printf_byte_bit_runs(void)
{
    uint32_t i,j;
    int32_t sum;
    for(i = 0; i <= 0xff; i++)
    {
        sum = 0;
        for(j = 0; j < 7; j++)
        {
            if((i>>j & 0x03) == 0x01 || ((i>>j & 0x03) == 0x02))
            sum ++;
        }
        DBG_PRINT("%3d,",sum);
        if(15 == i % 16)
            DBG_PRINT("\n");
    }
}


void printf_long_runs_max(void)
{
    uint32_t i,j;
    int32_t sum;
    int32_t max;
    for(i = 0; i <= 0xff; i++)
    {
        sum = 0;max = 0;
        for(j = 0; j < 8; j++)
        {
            if(i>>j & 0x01)
            {
                sum ++;
                if( sum > max)
                    max = sum;
            }
            else
                sum = 0;
        }
        DBG_PRINT("%3d,",max);
        if(15 == i % 16)
            DBG_PRINT("\n");
    }
}


#ifdef  USE_FULL_ASSERT

/**
  * @brief  Reports the name of the source file and the source line number
  *         where the MH_ASSERT error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: MH_ASSERT error line source number
  * @retval None
  */
void assert_failed(uint8_t* file, uint32_t line)
{ 
    /* User can add his own implementation to report the file name and line number,
     ex: DBG_PRINT("Wrong parameters value: file %s on line %d\r\n", file, line) */

    /* Infinite loop */
    while (1)
    {
    }
}
#endif

