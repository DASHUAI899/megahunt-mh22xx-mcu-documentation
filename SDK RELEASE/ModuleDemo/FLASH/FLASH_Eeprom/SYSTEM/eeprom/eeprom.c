#include "eeprom.h"
#include "bsp_delay.h"
#include "bsp_log.h"

//读取指定地址的半字(16位数据)
//faddr:读地址(此地址必须为2的倍数!!)
//返回值:对应数据.
uint16_t eeprom_read_halfword(uint32_t faddr)
{
	return *(volatile uint16_t*)faddr; 
}
#if MH_FLASH_WREN	//如果使能了写   
//不检查的写入
//WriteAddr:起始地址
//pBuffer:数据指针
//NumToWrite:半字(16位)数   
void eeprom_write_no_check(uint32_t WriteAddr,uint16_t *pBuffer,uint16_t NumToWrite)   
{ 			 		 
	uint16_t i;
	for(i=0;i<NumToWrite;i++)
	{
		flash_halfword_program(WriteAddr,pBuffer[i]);
	    WriteAddr+=2;//地址增加2.
	}  
} 
//从指定地址开始写入指定长度的数据
//WriteAddr:起始地址(此地址必须为2的倍数!!)
//pBuffer:数据指针
//NumToWrite:半字(16位)数(就是要写入的16位数据的个数.)

#define MH_SECTOR_SIZE	2048
	 
uint16_t MHFLASH_BUF[MH_SECTOR_SIZE/2];//最多是2K字节
void eeprom_write(uint32_t WriteAddr,uint16_t *pBuffer,uint16_t NumToWrite)	
{
	uint32_t secpos;	   //扇区地址
	uint16_t secoff;	   //扇区内偏移地址(16位字计算)
	uint16_t secremain; //扇区内剩余地址(16位字计算)	   
 	uint16_t i;    
	uint32_t offaddr;   //去掉0X08000000后的地址
	if(WriteAddr<MH_FLASH_BASE||(WriteAddr>=(MH_FLASH_BASE+1024*MH_FLASH_SIZE)))return;//非法地址
	flash_unlock();						//解锁
	offaddr=WriteAddr-MH_FLASH_BASE;		//实际偏移地址.
	secpos=offaddr/MH_SECTOR_SIZE;			//扇区地址  
	secoff=(offaddr%MH_SECTOR_SIZE)/2;		//在扇区内的偏移(2个字节为基本单位.)
	secremain=MH_SECTOR_SIZE/2-secoff;		//扇区剩余空间大小   
	if(NumToWrite<=secremain)secremain=NumToWrite;//不大于该扇区范围
	while(1) 
	{	
		eeprom_read(secpos*MH_SECTOR_SIZE+MH_FLASH_BASE,MHFLASH_BUF,MH_SECTOR_SIZE/2);//读出整个扇区的内容
		for(i=0;i<secremain;i++)//校验数据
		{
			if(MHFLASH_BUF[secoff+i]!=0XFFFF)break;//需要擦除  	  
		}
		if(i<secremain)//需要擦除
		{
			flash_page_erase(secpos*MH_SECTOR_SIZE+MH_FLASH_BASE);//擦除这个扇区
			for(i=0;i<secremain;i++)//复制
			{
				MHFLASH_BUF[i+secoff]=pBuffer[i];	  
			}
			eeprom_write_no_check(secpos*MH_SECTOR_SIZE+MH_FLASH_BASE,MHFLASH_BUF,MH_SECTOR_SIZE/2);//写入整个扇区  
		}else eeprom_write_no_check(WriteAddr,pBuffer,secremain);//写已经擦除了的,直接写入扇区剩余区间. 				   
		if(NumToWrite==secremain)break;//写入结束了
		else//写入未结束
		{
			secpos++;				//扇区地址增1
			secoff=0;				//偏移位置为0 	 
		   	pBuffer+=secremain;  	//指针偏移
			WriteAddr+=secremain*2;	//写地址偏移	   
		   	NumToWrite-=secremain*2;	//字节(16位)数递减
			if(NumToWrite>(MH_SECTOR_SIZE/2))secremain=MH_SECTOR_SIZE/2;//下一个扇区还是写不完
			else secremain=NumToWrite;//下一个扇区可以写完了
		}	 
	};	
	flash_lock();//上锁
}
#endif

//从指定地址开始读出指定长度的数据
//ReadAddr:起始地址
//pBuffer:数据指针
//NumToWrite:半字(16位)数
void eeprom_read(uint32_t ReadAddr,uint16_t *pBuffer,uint16_t NumToRead)   	
{
	uint16_t i;
	for(i=0;i<NumToRead;i++)
	{
		pBuffer[i]=eeprom_read_halfword(ReadAddr);//读取2个字节.
		ReadAddr+=2;//偏移2个字节.	
	}
}

//////////////////////////////////////////////////////////////////////////////////////////////////////
//WriteAddr:起始地址
//WriteData:要写入的数据
void eeprom_test_write(uint32_t WriteAddr,uint16_t WriteData)   	
{
	eeprom_write(WriteAddr,&WriteData,1);//写入一个字 
}
















