#ifndef __TPAD_H
#define __TPAD_H

#include "mh22xx.h"

extern volatile uint16_t tpad_default_val;
							   	    
void tpad_reset(void);
uint16_t  tpad_val_get(void);
uint16_t tpad_max_val_get(uint8_t n);
uint8_t   tpad_init(uint8_t psc);
uint8_t   tpad_scan(uint8_t mode);
void tim_cap_init(uint16_t arr,uint16_t psc);   
#endif























