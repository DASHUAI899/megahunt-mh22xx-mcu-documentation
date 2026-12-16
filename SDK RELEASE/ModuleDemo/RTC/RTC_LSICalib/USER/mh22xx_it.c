/**
  ******************************************************************************
  * @file    mh22xx_it.c 
  * @author  NONE
  * @version NONE
  * @date    NONE
  * @brief   NONE
  ******************************************************************************/
#include "mh22xx_it.h" 


 
void NMI_Handler(void)
{
}
 
void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  while (1)
  {
  }
}
 
void MemManage_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while (1)
  {
  }
}

 
void BusFault_Handler(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while (1)
  {
  }
}
 
void UsageFault_Handler(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
  while (1)
  {
  }
}
 
void SVC_Handler(void)
{
}
 
void DebugMon_Handler(void)
{
}
 
void PendSV_Handler(void)
{
}
 
void SysTick_Handler(void)
{
}

/******************************************************************************/
/*                 mh22xx Peripherals Interrupt Handlers                   */
/*  Add here the Interrupt Handler for the used peripheral(s) (PPP), for the  */
/*  available peripheral interrupt handler's name please refer to the startup */
/*  file (startup_mh22xx_xx.s).                                            */
/******************************************************************************/

void RTC_IRQHandler(void)
{
  if (rtc_it_flag_get(RTC_IT_SEC) != false)
  {
    /* Clear Interrupt pending bit */
    rtc_it_flag_clear(RTC_FLAG_SEC);
  }
}

uint16_t tmpCC4[2] = {0, 0};
extern uint32_t op_complete_inc(void);
extern uint32_t op_complete_get(void);
extern void period_value_set(uint32_t Value);

void TIM5_IRQHandler(void)
{
	uint32_t tmp = 0; 

	if (tim_it_flag_get(TIM5, TIM_IT_CC4) == true)
	{
		tmpCC4[op_complete_inc()] = (uint16_t)(TIM5->ccr4);

		tim_it_flag_clear(TIM5, TIM_IT_CC4);

	if (op_complete_get() >= 2)
	{
		/* Compute the period length */
		tmp = (uint16_t)(tmpCC4[1] - tmpCC4[0] + 1);
		period_value_set(tmp);

		/* Disable the interrupt */
		tim_it_disable(TIM5, TIM_IT_CC4);
		tim_disable(TIM5);
	}
	}
}

