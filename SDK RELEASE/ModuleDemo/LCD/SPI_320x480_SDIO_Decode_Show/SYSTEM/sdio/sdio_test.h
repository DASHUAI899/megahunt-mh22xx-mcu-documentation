#ifndef __SDIO_TEST_H
#define __SDIO_TEST_H

#include "mh22xx.h"
#include "bsp_delay.h"
#include "bsp_log.h"
#include <stdio.h>

#define TESTDEBUG 		printf

#define DMA_MODE			2
#define POLLING_MODE		1

#define COUNT_TEST  1000 //测试次数

void sd_erase_test(void);
void sd_single_block_test(uint8_t tradatamode);
void sd_multi_block_test(void);

extern uint32_t CountFail;

typedef struct
{
	uint32_t Addr;//寄存器地址
	uint32_t ResetVal;//寄存器默认值
	uint32_t mask;//寄存器屏蔽位（保留位）
	uint8_t UnlockEn;//私有寄存器是否需要解锁（1级锁  3级锁）  0:不解锁  1：解锁
	uint8_t KeyEn;//某些寄存器需要特定位解锁  0：不需要解锁    1：高16位写0xA55A解锁     2：BIT31写A，同时BIT15写5解锁
}PrivaRegistTypeDef;

#endif


/*****************************END OF FILE**************************/
