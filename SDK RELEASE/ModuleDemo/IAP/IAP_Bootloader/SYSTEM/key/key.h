#ifndef __KEY_H
#define __KEY_H	 
	
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"

#define KEY1_PIN	GPIO_PIN_1
#define KEY1_GROUP	GPIOB
#define KEY1_PERIPH	RCC_APB2_GPIOB

#define KEY2_PIN	GPIO_PIN_0
#define KEY2_GROUP	GPIOB
#define KEY2_PERIPH	RCC_APB2_GPIOB

#define KEY1  	gpio_pin_read(KEY1_GROUP,KEY1_PIN)
#define KEY2   	gpio_pin_read(KEY2_GROUP,KEY2_PIN)

#define KEY1_PRES	1	//KEY1按下
#define KEY2_PRES	2	//KEY2按下

void key_init(void);
uint8_t key_scan(void);

#endif

