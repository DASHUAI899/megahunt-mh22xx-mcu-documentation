#include <stdio.h>
#include "mh22xx.h"
#include "system_mh22xx.h"
#include "debug.h"


void r_printf(uint32_t b, char *s)
{
    if (0 != b)
    {
        DBG_PRINT("Pass ");DBG_PRINT("%s", s);
    }
    else
    {
        DBG_PRINT("Fail ");DBG_PRINT("%s", s);
        while(1);
    }
}


void ouputRes(char *pcFmt, void *pvbuff, uint32_t u32Len)
{
    int32_t i;
    uint8_t *pu8Buff = pvbuff;
    
    DBG_PRINT("%s", pcFmt);
    for (i = 0; i < u32Len; i++)
    {
        DBG_PRINT("%02X", pu8Buff[i]);
    }
    DBG_PRINT("\n");
}


void ouputArrayHex(char *pcFmt, void *pvbuff, uint32_t u32Len)
{
    int32_t i;
    uint8_t *pu8Buff = pvbuff;
    
    DBG_PRINT("%s", pcFmt);
    for (i = 0; i < u32Len; i++)
    {
        DBG_PRINT("0x%02X, ", pu8Buff[i]);
    }
    DBG_PRINT("\n");
}


volatile uint32_t gu32Tick = 0;

const uint32_t cau32TimRefClk[2] = {48000, 48000};


void timer_config(void)
{
	uint16_t div, cnt;
    tim_base_cfg_t  TIM_TimeBaseStructure_APB1;
	
	rcc_apb1_clock_enable(RCC_APB1_TIM2); //时钟使能

	tim_deinit(TIM2);
	
	//1ms进一次中断
	div = cau32TimRefClk[0]/1000 - 1;
	cnt = 999;

	TIM_TimeBaseStructure_APB1.period = cnt; //设置在下一个更新事件装入活动的自动重装载寄存器周期的值	
	TIM_TimeBaseStructure_APB1.prescaler = div; //设置用来作为TIMx时钟频率除数的预分频值
	TIM_TimeBaseStructure_APB1.clock_div = TIM_CKD_DIV1; //设置时钟分割:TDTS = Tck_tim
	TIM_TimeBaseStructure_APB1.counter_mode = TIM_CNT_UP;  //TIM向上计数模式
	
	tim_base_init(TIM2, &TIM_TimeBaseStructure_APB1);
}

void timer_init_ms(uint32_t ms)
{
//    TIM_InitTypeDef s;

//    //SYSCTRL_APBPeriphClockCmd(SYSCTRL_APBPeriph_TIMM0, true);
//    //SYSCTRL_APBPeriphResetCmd(SYSCTRL_APBPeriph_TIMM0, true);
//    NVIC->ICER[0] |= MH_BIT(TIM0_IRQn);
//    s.TIMx = TIM_0;
//    s.period = cau32TimRefClk[0 != (SYSCFG->CLK_CFG&SYSCTRL_TIM_REF_SEL_Mask)] * ms;

//    tim_deinit(TIMM0);
//    TIM_Cmd(TIMM0, TIM_0, false);
//    TIM_Init(TIMM0, &s);
//    tim_it_enable(TIMM0, TIM_0);
//    gu32Tick = 0;
//    TIM_Cmd(TIMM0, TIM_0, true);
//    NVIC->ICPR[0] |= MH_BIT(TIM0_IRQn);
//    NVIC->ISER[0] |= MH_BIT(TIM0_IRQn);
	
	timer_config();
	
	tim_it_flag_clear(TIM2, TIM_IT_UPDATE);
	tim_it_enable(TIM2,TIM_IT_UPDATE);
    nvic_irq_enable(TIM2_IRQn, 0, 0);  
	
	gu32Tick = 0;
	tim_enable(TIM2);	
}
void time_avg(TIME_MS_US *pTimeTotal, uint32_t u32Count, TIME_MS_US *pTimeAvg)
{
    MH_ASSERT(NULL != pTimeTotal);
    MH_ASSERT(NULL != pTimeAvg);
    MH_ASSERT(0 != u32Count);
    
    pTimeAvg->u32Us = (pTimeTotal->u32Us + (pTimeTotal->u32Ms % u32Count) * 1000) / u32Count;
    pTimeAvg->u32Ms = pTimeTotal->u32Ms / u32Count;
}

void time_add(TIME_MS_US *pTime1, TIME_MS_US *pTime2, TIME_MS_US *pTimeSum)
{
    MH_ASSERT(NULL != pTime1);
    MH_ASSERT(NULL != pTime2);
    MH_ASSERT(NULL != pTimeSum);
    
    pTimeSum->u32Ms = pTime1->u32Ms + pTime2->u32Ms + (pTime1->u32Us + pTime2->u32Us) / 1000;
    pTimeSum->u32Us = (pTime1->u32Us + pTime2->u32Us) % 1000;
}


/**
 * Don't use this function in a interrupt which priority is less than timer tick.
 */

uint32_t get_time(TIME_MS_US *pTime)
{
//    uint32_t u32Ms, u32Left, u32Tick, u32TimMs;
//    
//    MH_ASSERT(NULL != pTime);
//    
//    //TIM_Cmd(TIMM0, TIM_0, false);
//	
//	tim_disable(TIM2);	
//    u32Left = TIMM0->TIM[TIM_0].CurrentValue;
//    u32Tick = gu32Tick;
//    //TIM_Cmd(TIMM0, TIM_0, true);
//    
//    u32TimMs = cau32TimRefClk[0 != (SYSCFG->CLK_CFG&SYSCTRL_TIM_REF_SEL_Mask)];
//    //Left count less than a tick.
//    u32Left = TIMM0->TIM[TIM_0].LoadCount - u32Left;
//    //Get left ms
//    u32Ms = u32Left / u32TimMs;
//    
//    //Get left us
//    pTime->u32Us = (u32Left % u32TimMs)  * 1000 / u32TimMs;

//    //Get total ms(left ms + tick ms).
//    pTime->u32Ms = u32Ms + TIMM0->TIM[TIM_0].LoadCount / u32TimMs * u32Tick;
//    
//    TIM_Cmd(TIMM0, TIM_0, true);
		
    uint32_t u32Tick, u32Left;
    
    MH_ASSERT(NULL != pTime);
	
	u32Left = TIM2->cnt;
	u32Tick = gu32Tick;
	tim_disable(TIM2);
	
	pTime->u32Ms = u32Tick;
	pTime->u32Us = u32Left;
	
    return 0;
}

#define PIN_NUM     (4)
void timer_Verify()
{
//    TIME_MS_US time[3];
//    GPIO_RemapConfig(GPIO_PIN_4, GPIO_Remap_IO);
//    GPIO->CON &= ~(0x03<<8);
//    GPIO->CON |= 0x01<<8; // config gpio to input
//    while(0 == (GPIO->IOD & MH_BIT(PIN_NUM+8)));
//    while(0 != (GPIO->IOD & MH_BIT(PIN_NUM+8)));
//    timer_init_ms(1);
//    while(0 == (GPIO->IOD & MH_BIT(PIN_NUM+8)));
//    get_time(time);    
//    DBG_PRINT("%dms%dus ", time[0].u32Ms, time[0].u32Us);
}



//void TIM0_IRQHandler(void)
//{
//    tim_it_flag_clear(TIMM0, TIM_0);
//    gu32Tick++;
//}

void TIM2_IRQHandler(void)  
{
	if (tim_it_flag_get(TIM2, TIM_IT_UPDATE) != false)
	{
		tim_it_flag_clear(TIM2, TIM_IT_UPDATE);  //清除TIMx更新中断标志 
		gu32Tick++;
	}
}
