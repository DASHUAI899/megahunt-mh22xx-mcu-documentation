#include "User_Inc.h"

void tim_config(void)
{
	tim_base_cfg_t  tim_base_cfg;
	rcc_apb1_clock_enable(RCC_APB1_TIM2);	  
	
	tim_base_cfg.period = 999;
	tim_base_cfg.prescaler = 216000000/1000000 - 1; 
	tim_base_cfg.clock_div = TIM_CKD_DIV1; 
	tim_base_cfg.counter_mode = TIM_CNT_UP; 
	tim_base_init(TIM2, &tim_base_cfg);
	tim_arr_preload_enable(TIM2);
    nvic_irq_enable(TIM2_IRQn, 0, 0);
	tim_it_enable(TIM2,TIM_IT_UPDATE);
	tim_enable(TIM2);  

}
void TIM2_IRQHandler(void)
{
	tim_it_flag_clear(TIM2,TIM_IT_UPDATE);
	lv_tick_inc(1);
}
