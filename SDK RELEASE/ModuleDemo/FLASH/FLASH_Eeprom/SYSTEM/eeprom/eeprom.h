#ifndef __EEPROM_H__
#define __EEPROM_H__
#include "mh22xx.h"

////////////////////////////////////////////////////////////////////////////////////////////////////
//用户根据自己的需要设置
#define MH_FLASH_SIZE 512 	 		//所选mh的FLASH容量大小(单位为K)
#define MH_FLASH_WREN 1              //使能FLASH写入(0，不是能;1，使能)
//////////////////////////////////////////////////////////////////////////////////////////////////////

//FLASH起始地址
#define MH_FLASH_BASE 0x08000000 	//mh FLASH的起始地址
//FLASH解锁键值
 

uint16_t eeprom_read_halfword(uint32_t faddr);		  //读出半字  
void MHFLASH_WriteLenByte(uint32_t WriteAddr,uint32_t DataToWrite,uint16_t Len);	//指定地址开始写入指定长度的数据
uint32_t MHFLASH_ReadLenByte(uint32_t ReadAddr,uint16_t Len);						//指定地址开始读取指定长度数据
void eeprom_write(uint32_t WriteAddr,uint16_t *pBuffer,uint16_t NumToWrite);		//从指定地址开始写入指定长度的数据
void eeprom_read(uint32_t ReadAddr,uint16_t *pBuffer,uint16_t NumToRead);   		//从指定地址开始读出指定长度的数据

//测试写入
void eeprom_test_write(uint32_t WriteAddr,uint16_t WriteData);								   
#endif

















