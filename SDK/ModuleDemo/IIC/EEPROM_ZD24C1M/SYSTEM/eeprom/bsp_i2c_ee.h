#ifndef __I2C_EE_H
#define	__I2C_EE_H

#include "mh22xx.h"

/**************************I2C参数定义，I2C1或I2C2********************************/
#define             EEPROM_I2Cx                                I2C1
#define             EEPROM_I2C_APBxClock_FUN                   RCC_APB1PeriphClockCmd
#define             EEPROM_I2C_CLK                             RCC_APB1Periph_I2C1
#define             EEPROM_I2C_GPIO_APBxClock_FUN              RCC_APB2PeriphClockCmd
#define             EEPROM_I2C_GPIO_CLK                        RCC_APB2Periph_GPIOB
#define             EEPROM_I2C_SCL_PORT                        GPIOB
#define             EEPROM_I2C_SCL_PIN                         GPIO_Pin_8
#define             EEPROM_I2C_SDA_PORT                        GPIOB
#define             EEPROM_I2C_SDA_PIN                         GPIO_Pin_9



/* STM32 I2C 快速模式 */
#define I2C_Speed              400000  //*

/* 这个地址只要与STM32外挂的I2C器件地址不一样即可 */
#define I2Cx_OWN_ADDRESS7      0X0A


/*******************************************************************************
 * ZD24C1MA（1Mbit = 128K x 8）参数
 * 容量    : 1Mbit = 131072 字节，17 位地址(B16~B0)，地址范围 0x00000~0x1FFFF
 * 页大小  : 256 字节，共 512 页，页写不能跨页(芯片内部页内回卷)
 * 器件地址: 1 0 1 0 A2 A1 B16 R/W
 *           A2/A1 为器件地址引脚(悬空时内部偏置为低)，B16 为字地址最高位，
 *           低 64K 字节区 B16=0，高 64K 字节区 B16=1
 * 写周期  : 字节写/页写 5ms(内部定时，用应答轮询等待)
 ******************************************************************************/
#define I2C_PageSize           256                       /* 每页 256 字节 */
#define EEPROM_SIZE            0x20000                   /* 总容量 128K 字节 */

/* A2/A1 引脚电平：0=接地或悬空，1=接 VCC */
#define EEPROM_A2_PIN          0
#define EEPROM_A1_PIN          0

/* 由字节地址计算器件地址字节(含 B16 块选择位)，读操作时硬件自动将最低位置1 */
#define EEPROM_DEV_ADDR(addr)  ((u8)(0xA0 | (EEPROM_A2_PIN << 3) | (EEPROM_A1_PIN << 2) | (((addr) >> 16) << 1)))

/*等待超时时间*/
#define I2CT_FLAG_TIMEOUT         ((uint32_t)0x1000)
#define I2CT_LONG_TIMEOUT         ((uint32_t)(10 * I2CT_FLAG_TIMEOUT))


/*信息输出*/
#define EEPROM_DEBUG_ON         0

#define EEPROM_INFO(fmt,arg...)           printf("<<-EEPROM-INFO->> "fmt"\n",##arg)
#define EEPROM_ERROR(fmt,arg...)          printf("<<-EEPROM-ERROR->> "fmt"\n",##arg)
#define EEPROM_DEBUG(fmt,arg...)          do{\
                                          if(EEPROM_DEBUG_ON)\
                                          printf("<<-EEPROM-DEBUG->> [%d]"fmt"\n",__LINE__, ##arg);\
                                          }while(0)


/*
 * ZD24C1MA 器件地址(A2=A1=0 时)：
 * 1 0 1 0 0 0 0 0 = 0xA0   低64K区(B16=0) 写
 * 1 0 1 0 0 0 0 1 = 0xA1   低64K区(B16=0) 读
 * 1 0 1 0 0 0 1 0 = 0xA2   高64K区(B16=1) 写
 * 1 0 1 0 0 0 1 1 = 0xA3   高64K区(B16=1) 读
 */


void I2C_EE_Init(void);
void I2C_EE_BufferWrite(u8* pBuffer, u32 WriteAddr, u32 NumByteToWrite);
uint32_t I2C_EE_ByteWrite(u8* pBuffer, u32 WriteAddr);
uint32_t I2C_EE_PageWrite(u8* pBuffer, u32 WriteAddr, u32 NumByteToWrite);
uint32_t I2C_EE_BufferRead(u8* pBuffer, u32 ReadAddr, u32 NumByteToRead);
void I2C_EE_WaitEepromStandbyState(void);


#endif /* __I2C_EE_H */
