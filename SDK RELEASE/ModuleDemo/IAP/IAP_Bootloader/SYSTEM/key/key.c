#include "key.h"

void key_init(void)
{ 
 	gpio_cfg_t gpio_cfg;
 
 	rcc_apb2_clock_enable(KEY1_PERIPH|KEY2_PERIPH);

	gpio_cfg.pins  = KEY1_PIN;
	gpio_cfg.mode = GPIO_MODE_IN_PU; 
 	gpio_init(KEY1_GROUP, &gpio_cfg);

	gpio_cfg.pins  = KEY2_PIN;
	gpio_cfg.mode = GPIO_MODE_IN_PU; 
	gpio_init(KEY2_GROUP, &gpio_cfg);
}

uint8_t key_scan(void)
{
	if(KEY1==0||KEY2==0)
	{
		delay_ms(10);//È¥¶¶¶¯ 
		if(KEY1==0)return KEY1_PRES;
		else if(KEY2==0)return KEY2_PRES;	
	}
	return 0;
}
