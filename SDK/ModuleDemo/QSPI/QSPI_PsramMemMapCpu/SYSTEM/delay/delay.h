#ifndef __DELAY_H
#define __DELAY_H 			   
#include 	"mh22xx.h"

#define TEST_BUFF_SIZE 0x1000

void Delay_Init(void);
void Delay_Ms(uint16_t nms);
void Delay_Us(uint32_t nus);

#endif

