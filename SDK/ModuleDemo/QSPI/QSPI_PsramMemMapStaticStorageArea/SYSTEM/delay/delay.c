#include "delay.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static uint8_t  UsNumber=0;							   
static uint16_t MsNumber=0;							

/* The PSRAM region is UNINIT because QSPI is not ready while the Arm C
 * runtime performs scatter-loading before main(). */
uint16_t PrnDotPrOp[128*1024] __attribute__((section("PSRAM"), zero_init));
uint16_t PrnLineDots[128*1024] __attribute__((section("PSRAM"), zero_init));

void Test1(void)
{
	uint32_t i = 0;
	
	for(i =0; i<128*1024;i++)
	{
		PrnDotPrOp[i]=i;
	}

	for(i =0; i<128*1024;i++)
	{
		PrnLineDots[i]=PrnDotPrOp[i];
	}
	
}

void Delay_Init()
{
	RCC_ClocksTypeDef clocks;
	
	RCC_GetClocksFreq(&clocks);
	SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8);
	UsNumber=clocks.SYSCLK_Frequency/8000000;				
	MsNumber=(u16)UsNumber*1000;		
}								    

    								   
void Delay_Us(u32 nus)
{		
	u32 temp;	    	 
	SysTick->LOAD=nus*UsNumber; 						 
	SysTick->VAL=0x00;        					
	SysTick->CTRL|=SysTick_CTRL_ENABLE_Msk ;	
	do
	{
		temp=SysTick->CTRL;
	}while((temp&0x01)&&!(temp&(1<<16)));		
	SysTick->CTRL&=~SysTick_CTRL_ENABLE_Msk;	
	SysTick->VAL =0X00;      					
}

void Delay_Ms(u16 nms)
{	 		  	  
	u32 temp;		   
	SysTick->LOAD=(u32)nms*MsNumber;				
	SysTick->VAL =0x00;							
	SysTick->CTRL|=SysTick_CTRL_ENABLE_Msk ;	
	do
	{
		temp=SysTick->CTRL;
	}while((temp&0x01)&&!(temp&(1<<16)));		
	SysTick->CTRL&=~SysTick_CTRL_ENABLE_Msk;	
	SysTick->VAL =0X00;       					
} 

