#ifndef __MALLOC_H
#define __MALLOC_H
#include "mh22xx.h"
#include "bsp_qspi_psram.h"

 
#ifndef NULL
#define NULL 0
#endif

//定义两个内存�
#define SRAMIN	 0		//内部内存�
#define SRAMEX   1		//外部内存� 

#define SRAMBANK 	2	//定义�持的SRAM块数.	


//mem1内存参数设定.mem1完全处于内部SRAM里面.
#define MEM1_BLOCK_SIZE			32  	  						//内存块大小为32字节
#define MEM1_MAX_SIZE			20*1024  						//�大�理内存 20K
#define MEM1_ALLOC_TABLE_SIZE	MEM1_MAX_SIZE/MEM1_BLOCK_SIZE 	//内存表大�

//mem2内存参数设定.mem2的内存池处于外部SRAM里面
#define MEM2_BLOCK_SIZE			32U
#define MEM2_PHYSICAL_SIZE		(2U * 1024U * 1024U)
/* Keep both the allocation pool and its 16-bit block table inside PSRAM. */
#define MEM2_MAX_SIZE			(1920U * 1024U)
#define MEM2_ALLOC_TABLE_SIZE	(MEM2_MAX_SIZE / MEM2_BLOCK_SIZE)
#define MEM2_ALLOC_TABLE_BYTES	(MEM2_ALLOC_TABLE_SIZE * 2U)
#define MEM2_ALLOC_TABLE_ADDR	(BSP_QSPI_PSRAM_XIP_BASE + MEM2_MAX_SIZE)

#if ((MEM2_MAX_SIZE + MEM2_ALLOC_TABLE_BYTES) > MEM2_PHYSICAL_SIZE)
#error "External allocator layout exceeds physical PSRAM"
#endif
		 
 
//内存管理控制�
struct _m_mallco_dev
{
	void (*init)(uint8_t);					//初�化
	uint8_t (*perused)(uint8_t);		  	    	//内存使用�
	uint8_t 	*membase[SRAMBANK];				//内存� 管理SRAMBANK�区域的内�
	uint16_t *memmap[SRAMBANK]; 				//内存管理状�表
	uint8_t  memrdy[SRAMBANK]; 				//内存管理�否就�
};
extern struct _m_mallco_dev mallco_dev;	 //在mallco.c里面定义

void mymemset(void *s,uint8_t c,uint32_t count);	//设置内存
void mymemcpy(void *des,void *src,uint32_t n);//复制内存     
void my_mem_init(uint8_t memx);				//内存管理初�化函数(�/内部调用)
uint32_t my_mem_malloc(uint8_t memx,uint32_t size);	//内存分配(内部调用)
uint8_t my_mem_free(uint8_t memx,uint32_t offset);		//内存释放(内部调用)
uint8_t my_mem_perused(uint8_t memx);				//获得内存使用�(�/内部调用) 
////////////////////////////////////////////////////////////////////////////////
//用户调用函数
void myfree(uint8_t memx,void *ptr);  			//内存释放(外部调用)
void *mymalloc(uint8_t memx,uint32_t size);			//内存分配(外部调用)
void *myrealloc(uint8_t memx,void *ptr,uint32_t size);//重新分配内存(外部调用)
#endif













