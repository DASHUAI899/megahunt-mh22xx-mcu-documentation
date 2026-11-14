#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "delay.h"
#include "mh22xx.h"
#include "bsp_i2c_ee.h"

#define PRINTF_LOG 	printf

USART_TypeDef* USART_TEST = USART1;

void UART_Configuration(uint32_t bound);
void RCC_ClkConfiguration(void);
uint8_t I2C_Test(void);
static uint8_t I2C_Test_WriteRead(uint32_t addr, uint32_t len, uint8_t seed);

#define TEST_BUF_SIZE  256
uint8_t I2C_BUF_WRITE[TEST_BUF_SIZE];
uint8_t I2C_BUF_READ[TEST_BUF_SIZE];

int main(void)
{
	RCC_ClocksTypeDef clocks;

	RCC_ClkConfiguration();
	Delay_Init();
	UART_Configuration(115200);
	RCC_GetClocksFreq(&clocks);

	PRINTF_LOG("\n");
	PRINTF_LOG("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz\n", \
	(float)clocks.SYSCLK_Frequency/1000000, (float)clocks.HCLK_Frequency/1000000, \
	(float)clocks.PCLK1_Frequency/1000000, (float)clocks.PCLK2_Frequency / 1000000);

	PRINTF_LOG("EEPROM ZD24C1MA (1Mbit) Test.\n");

	I2C_EE_Init();
	if(I2C_Test() == 1)
	{
		PRINTF_LOG("EEPROM ZD24C1MA Test OK\n");
	}
	else
	{
		PRINTF_LOG("EEPROM ZD24C1MA Test FAIL\n");
	}

	while(1)
	{

	}
}

/**
  * @brief  单次读写比对测试：向 addr 写 len 字节(数据=seed+i)，读回后逐字节比对
  * @retval 1:成功 0:失败
  */
static uint8_t I2C_Test_WriteRead(uint32_t addr, uint32_t len, uint8_t seed)
{
	uint32_t i;

	for(i = 0; i < len; i++)
	{
		I2C_BUF_WRITE[i] = (uint8_t)(seed + i);
	}

	I2C_EE_BufferWrite(I2C_BUF_WRITE, addr, len);

	memset(I2C_BUF_READ, 0, len);
	I2C_EE_BufferRead(I2C_BUF_READ, addr, len);

	for(i = 0; i < len; i++)
	{
		if(I2C_BUF_READ[i] != I2C_BUF_WRITE[i])
		{
			PRINTF_LOG("错误: 地址0x%05X 数据不一致, 写入0x%02X 读出0x%02X\n", addr + i, I2C_BUF_WRITE[i], I2C_BUF_READ[i]);
			return 0;
		}
	}
	return 1;
}

uint8_t I2C_Test(void)
{
	uint32_t i;

	/* 测试1: 页对齐，整页写256字节(低64K区, B16=0)，打印数据比对 */
	PRINTF_LOG("测试1: 地址0x00000 写入256字节(整页)...\n");
	for(i = 0; i < 256; i++)
	{
		I2C_BUF_WRITE[i] = (uint8_t)i;
	}
	I2C_EE_BufferWrite(I2C_BUF_WRITE, 0x00000, 256);
	PRINTF_LOG("写成功\n");

	PRINTF_LOG("读出的数据:\n");
	I2C_EE_BufferRead(I2C_BUF_READ, 0x00000, 256);
	for(i = 0; i < 256; i++)
	{
		if(I2C_BUF_READ[i] != I2C_BUF_WRITE[i])
		{
			PRINTF_LOG("错误: 地址0x%05X 数据不一致, 写入0x%02X 读出0x%02X\n", i, I2C_BUF_WRITE[i], I2C_BUF_READ[i]);
			return 0;
		}
		PRINTF_LOG("0x%02X ", I2C_BUF_READ[i]);
		if(i % 16 == 15)
			PRINTF_LOG("\n");
	}
	PRINTF_LOG("测试1 通过\n");

	/* 测试2: 非页对齐跨页写(地址200起100字节, 跨2页, 验证分页) */
	PRINTF_LOG("测试2: 地址0x000C8 写入100字节(跨页)...\n");
	if(I2C_Test_WriteRead(0x000C8, 100, 0xA0) == 0)
	{
		return 0;
	}
	PRINTF_LOG("测试2 通过\n");

	/* 测试3: 高64K区整页写(地址0x10000, B16=1) */
	PRINTF_LOG("测试3: 地址0x10000 写入256字节(高64K区)...\n");
	if(I2C_Test_WriteRead(0x10000, 256, 0x5A) == 0)
	{
		return 0;
	}
	PRINTF_LOG("测试3 通过\n");

	/* 测试4: 跨64K块边界写(地址0x0FFF0起32字节, 前半在低区B16=0, 后半在高区B16=1) */
	PRINTF_LOG("测试4: 地址0x0FFF0 写入32字节(跨64K块边界)...\n");
	if(I2C_Test_WriteRead(0x0FFF0, 32, 0x11) == 0)
	{
		return 0;
	}
	PRINTF_LOG("测试4 通过\n");

	PRINTF_LOG("I2C(ZD24C1MA)读写测试成功\n");

	return 1;
}

void RCC_ClkConfiguration(void)
{
	RCC_DeInit();

	RCC_HSEConfig(RCC_HSE_ON);
	while(RCC_GetFlagStatus(RCC_FLAG_HSERDY) == RESET);

	RCC_PLLCmd(DISABLE);

	FLASH_SetLatency(FLASH_Latency_2);

	RCC_PLLConfig(RCC_PLLSource_HSE_Div1,RCC_PLLMul_27);

	RCC_PLLCmd(ENABLE);
	while(RCC_GetFlagStatus(RCC_FLAG_PLLRDY) == RESET);

	RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);

	RCC_HCLKConfig(RCC_SYSCLK_Div1);
	RCC_PCLK1Config(RCC_HCLK_Div2);
	RCC_PCLK2Config(RCC_HCLK_Div1);

	RCC_LSICmd(ENABLE);
	while(RCC_GetFlagStatus(RCC_FLAG_LSIRDY) == RESET);
	RCC_HSICmd(ENABLE);
	while(RCC_GetFlagStatus(RCC_FLAG_HSIRDY) == RESET);
}

void UART_Configuration(uint32_t bound)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);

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

int SER_PutChar (int ch)
{
	while(!USART_GetFlagStatus(USART_TEST,USART_FLAG_TC));
	USART_SendData(USART_TEST, (uint8_t) ch);

	return ch;
}

int fputc(int c, FILE *f)
{
	/* Place your implementation of fputc here */
	/* e.g. write a character to the USART */
	if (c == '\n')
	{
		SER_PutChar('\r');
	}
	return (SER_PutChar(c));
}
