#ifndef __mh22xx_DSP_ALGORITHM_LIB_H
#define __mh22xx_DSP_ALGORITHM_LIB_H

#include "mh22xx_dsp.h"
#include "math.h"

typedef enum {
	RAM1K_MODE = 0,
	RAM32K_MODE   // 1:32K mode; 0:1K mode;
}ram_mode_sel_e;

#define DSP_BASE_ADDR_32K  (0x20008000U)	// DSP 32K base 地址
#define DSP_BASE_ADDR_1K   (0x20018000U)	// DSP 1K  base 地址

/*
	SIN 地址
*/
#define 	INPUT_ADDR   		  (0x0U)	
#define 	OUTPUT_ADDR 		  (INPUT_ADDR		  + 4U)	
#define 	NEG_CONS_CONS_ADDR    (OUTPUT_ADDR		  + 4U)	
#define 	MINI_CONS_ADDR  	  (NEG_CONS_CONS_ADDR + 4U)	
#define 	FRAC_CONS_ADDR    	  (MINI_CONS_ADDR     + 4U)	// Factorial = 1;
#define 	I_CONS_ADDR  		  (FRAC_CONS_ADDR     + 4U)	// i         = 1;
#define 	CONS0_ADDR  		  (I_CONS_ADDR   	  + 4U)	// Negation  = 1;
#define 	CONS1_ADDR  		  (CONS0_ADDR    	  + 4U)	// 阶乘常量1  = 1;
#define 	CONS2_ADDR  		  (CONS1_ADDR    	  + 4U) // 阶乘常量2  = 2;	
#define 	END_ADDR_SIN_MEM	  (CONS2_ADDR    	  + 4U) // 正弦函数所用MEM空间结束地址;	

#define 	START_SIN_FUNC_ADDR	  (END_ADDR_SIN_MEM   + 4U)	// 函数起始地址
#define 	SIZE_SIN_FUNC		  (0X60 + 0X10) // 注意，修改代码之后需要重新计算大小

/*
	DOT 地址
*/
#define INPUT_ADDR_PRT1_DOT    (START_SIN_FUNC_ADDR + SIZE_SIN_FUNC + 4U)   // 数组1首地址
#define INPUT_ADDR_PRT2_DOT    (INPUT_ADDR_PRT1_DOT  +16*4U) // 数组2首地址
#define INPUT_ADDR_NUM_DOT     (INPUT_ADDR_PRT2_DOT  +16*4U) // 数组长度
#define OUTPUT_ADDR_DOT_FUNC   (INPUT_ADDR_NUM_DOT   + 4U)	 // 输出地址
#define CONS_ADDR_VAL_0_DOT    (OUTPUT_ADDR_DOT_FUNC + 4U)   // 常量地址
#define CONS_ADDR_VAL_1_DOT    (CONS_ADDR_VAL_0_DOT  + 4U)   // 常量地址
#define VAR_ADDR_1_DOT     	   (CONS_ADDR_VAL_1_DOT  + 4U)   // 变量地址1,存储的是输入数组1首地址
#define VAR_ADDR_2_DOT     	   (VAR_ADDR_1_DOT       + 4U)   // 变量地址2,存储的是输入数组2首地址
#define END_ADDR_DOT_MEM	   (VAR_ADDR_2_DOT    	 + 4U)   // DOT函数所用MEM空间结束地址;	

#define START_DOT_FUNC_ADDR	   (END_ADDR_DOT_MEM+4U) // DOT函数起始地址
#define SIZE_DOT_FUNC	  		 (0X50 + 0X10) // 注意，修改代码之后需要重新计算大小

/*
	I2F 地址
*/
#define INPUT_ADDR_NUM_I2F     (START_DOT_FUNC_ADDR + SIZE_DOT_FUNC + 4U) // 输入整形数据
#define OUTPUT_ADDR_I2F_FUNC   (INPUT_ADDR_NUM_I2F   + 4U) // 输出地址
#define END_ADDR_I2F_MEM	   (OUTPUT_ADDR_I2F_FUNC + 4U) // I2F函数所用MEM空间结束地址;	

#define START_I2F_FUNC_ADDR	   (END_ADDR_I2F_MEM+4U) // I2F函数起始地址
#define SIZE_I2F_FUNC	  	 	(0XC + 0X10) // 注意，修改代码之后需要重新计算大小

/*
	F2I 地址
*/
#define INPUT_ADDR_NUM_F2I     (START_I2F_FUNC_ADDR + SIZE_I2F_FUNC + 4U) // 输入整形数据
#define OUTPUT_ADDR_F2I_FUNC   (INPUT_ADDR_NUM_F2I   + 4U) // 输出地址
#define END_ADDR_F2I_MEM	   (OUTPUT_ADDR_F2I_FUNC + 4U) // F2I函数所用MEM空间结束地址;	

#define START_F2I_FUNC_ADDR	   (END_ADDR_F2I_MEM+4U) // F2I函数起始地址
#define SIZE_F2I_FUNC	  		 (0XC + 0X10) // 注意，修改代码之后需要重新计算大小

/*
	CMP_F 地址
*/
#define INPUT_ADDR_A_CMP_F     (START_F2I_FUNC_ADDR + SIZE_F2I_FUNC + 4U) // 输入整形数据
#define INPUT_ADDR_B_CMP_F     (INPUT_ADDR_A_CMP_F     + 4U) // 输入整形数据
#define OUTPUT_ADDR_CMP_F_FUNC (INPUT_ADDR_B_CMP_F     + 4U) // 输出地址
#define END_ADDR_CMP_F_MEM	   (OUTPUT_ADDR_CMP_F_FUNC + 4U) // CMP_F函数所用MEM空间结束地址;	

#define START_CMP_F_FUNC_ADDR  (END_ADDR_CMP_F_MEM + 4U) // CMP_F函数起始地址
#define SIZE_CMPF_FUNC	   		(0X34 + 0X10) // 注意，修改代码之后需要重新计算大小

/*
	DIV_F 地址
*/
#define INPUT_ADDR_A_DIV_F     (START_CMP_F_FUNC_ADDR + SIZE_CMPF_FUNC     + 4U) // 输入数据
#define INPUT_ADDR_B_DIV_F     (INPUT_ADDR_A_DIV_F     + 4U) // 输入数据
#define OUTPUT_ADDR_DIV_F_FUNC (INPUT_ADDR_B_DIV_F     + 4U) // 输出地址
#define END_ADDR_DIV_F_MEM	   (OUTPUT_ADDR_DIV_F_FUNC + 4U) // DIV_F函数所用MEM空间结束地址;	

#define START_DIV_F_FUNC_ADDR  (END_ADDR_DIV_F_MEM + 4U) // DIV_F函数起始地址
#define SIZE_DIVF_FUNC	   		(0X10 + 0X10) // 注意，修改代码之后需要重新计算大小

/*
	INVSQRT_F 地址
*/
#define INPUT_ADDR_A_INVSQRT_F     (START_DIV_F_FUNC_ADDR + SIZE_DIVF_FUNC + 4U) // 输入数据
#define OUTPUT_ADDR_INVSQRT_F_FUNC (INPUT_ADDR_A_INVSQRT_F     + 4U) // 输出地址
#define CONS_1_INVSQRT_F_FUNC	   (OUTPUT_ADDR_INVSQRT_F_FUNC + 4U) // 常量地址
#define END_ADDR_INVSQRT_F_MEM	   (CONS_1_INVSQRT_F_FUNC + 4U) // INVSQRT_F函数所用MEM空间结束地址;	

#define START_INVSQRT_F_FUNC_ADDR  (END_ADDR_INVSQRT_F_MEM + 4U) // INVSQRT_F函数起始地址
#define SIZE_INVSQRTF_FUNC	   		(0X14 + 0X10) // 注意，修改代码之后需要重新计算大小

/*
	MAC_F 地址
*/
#define INPUT_ADDR_A_MAC_F     (START_INVSQRT_F_FUNC_ADDR + SIZE_INVSQRTF_FUNC + 4U) // 输入数据
#define INPUT_ADDR_B_MAC_F     (INPUT_ADDR_A_MAC_F     + 4U) // 输入数据
#define INPUT_ADDR_C_MAC_F     (INPUT_ADDR_B_MAC_F     + 4U) // 输入数据
#define OUTPUT_ADDR_MAC_F_FUNC (INPUT_ADDR_C_MAC_F     + 4U) // 输出地址
#define END_ADDR_MAC_F_MEM	   (OUTPUT_ADDR_MAC_F_FUNC + 4U) // MAC_F函数所用MEM空间结束地址;	

#define START_MAC_F_FUNC_ADDR  (END_ADDR_MAC_F_MEM + 4U) // MAC_F函数起始地址
#define SIZE_MACF_FUNC	  	 	(0X18 + 0X10) // 注意，修改代码之后需要重新计算大小

/*
	ASIN_F 地址
*/
#define INPUT_ADDR_ASIN_F    	 (START_MAC_F_FUNC_ADDR + SIZE_MACF_FUNC + 4U)  // 输入数据
#define OUTPUT_ADDR_ASIN_F  	 (INPUT_ADDR_ASIN_F  + 4U)  // 输出地址
#define MINI_CONS_ADDR_ASIN_F  	 (OUTPUT_ADDR_ASIN_F + 4U)	
#define NEG_CONS_ADDR_ASIN_F	 (MINI_CONS_ADDR_ASIN_F + 4U) // 常量-1 = -1;
#define CONS0_ADDR_ASIN_F	  	 (NEG_CONS_ADDR_ASIN_F  + 4U) // 常量0  = 0;
#define CONS1_ADDR_ASIN_F	  	 (CONS0_ADDR_ASIN_F + 4U) 	  // 常量1  = 1;
#define CONS2_ADDR_ASIN_F  		 (CONS1_ADDR_ASIN_F + 4U) // 常量2  = 2;
#define END_ADDR_ASIN_F_MEM	     (CONS2_ADDR_ASIN_F + 4U) // ASIN_F函数所用MEM空间结束地址;	

#define START_ASIN_F_ADDR        (END_ADDR_ASIN_F_MEM + 4U) // ASIN_F函数起始地址
#define SIZE_ASINF_FUNC	   			(0X4C + 0X10) // 注意，修改代码之后需要重新计算大小


/*
	SUM 地址
*/
#define INPUT_ADDR_PRT         (START_ASIN_F_ADDR + SIZE_ASINF_FUNC + 4U)  // 数组首地址
#define INPUT_ADDR_NUM         (INPUT_ADDR_PRT    +255*4U)  // 数组长度
#define OUTPUT_ADDR_SUM_FUNC   (INPUT_ADDR_NUM		 + 4U)	// 输出地址
#define CONS_ADDR_VAL_0  	   (OUTPUT_ADDR_SUM_FUNC + 4U)  // 常量地址
#define CONS_ADDR_VAL_1   	   (CONS_ADDR_VAL_0		 + 4U)  // 常量地址
#define VAR_ADDR_1       	   (CONS_ADDR_VAL_1 	 + 4U)  // 变量地址,存储的是输入数组的地址
#define END_ADDR_SUM_MEM	   (VAR_ADDR_1    	     + 4U)  // SUM函数所用MEM空间结束地址;	

#define START_SUM_FUNC_ADDR	   (END_ADDR_SUM_MEM     + 4U)	// SUM函数起始地址
#define SIZE_SUM_FUNC	       (0X2C + 0X10)// 注意，修改代码之后需要重新计算大小

/*
	SUB 地址
*/
#define INPUT_ADDR_PRT_SUB     (START_SUM_FUNC_ADDR + SIZE_SUM_FUNC +4U)   // 数组首地址
#define INPUT_ADDR_NUM_SUB     (INPUT_ADDR_PRT_SUB+255*4U)   // 数组长度
#define OUTPUT_ADDR_SUB_FUNC   (INPUT_ADDR_NUM_SUB   + 4U)	 // 输出地址
#define CONS_ADDR_VAL_0_SUB    (OUTPUT_ADDR_SUB_FUNC + 4U)   // 常量地址
#define CONS_ADDR_VAL_1_SUB    (CONS_ADDR_VAL_0_SUB  + 4U)   // 常量地址
#define VAR_ADDR_1_SUB     	   (CONS_ADDR_VAL_1_SUB  + 4U)   // 变量地址,存储的是输入数组的地址
#define END_ADDR_SUB_MEM	   (VAR_ADDR_1_SUB    	 + 4U)   // SUB函数所用MEM空间结束地址;	

#define START_SUB_FUNC_ADDR	   (END_ADDR_SUB_MEM     + 4U)	// SUB函数起始地址
#define SIZE_SUB_FUNC			(0X3C + 0X10) // 注意，修改代码之后需要重新计算大小


/*
	Product 地址
*/
#define INPUT_ADDR_PRT_PRO     (START_SUB_FUNC_ADDR + SIZE_SUB_FUNC  +4U)   // 数组首地址
#define INPUT_ADDR_NUM_PRO     (INPUT_ADDR_PRT_PRO+255*4U)   // 数组长度
#define OUTPUT_ADDR_PRO_FUNC   (INPUT_ADDR_NUM_PRO   + 4U)	 // 输出地址
#define CONS_ADDR_VAL_0_PRO    (OUTPUT_ADDR_PRO_FUNC + 4U)   // 常量地址
#define CONS_ADDR_VAL_1_PRO    (CONS_ADDR_VAL_0_PRO  + 4U)   // 常量地址
#define VAR_ADDR_1_PRO     	   (CONS_ADDR_VAL_1_PRO  + 4U)   // 变量地址,存储的是输入数组的地址
#define END_ADDR_RPO_MEM	   (VAR_ADDR_1_PRO    	 + 4U)   // Product函数所用MEM空间结束地址;	

#define START_PRO_FUNC_ADDR	   (END_ADDR_RPO_MEM	+4U)	 // Product函数起始地址
#define SIZE_PRODUCT_FUNC	   (0X2C + 0X10) // 注意，修改代码之后需要重新计算大小


/*
	SUMSQ 地址
*/
#define INPUT_ADDR_PRT_SUMSQ     (START_PRO_FUNC_ADDR + SIZE_PRODUCT_FUNC     +4U)     // 数组首地址
#define INPUT_ADDR_NUM_SUMSQ     (INPUT_ADDR_PRT_SUMSQ+255*4U)   // 数组长度
#define OUTPUT_ADDR_SUMSQ_FUNC   (INPUT_ADDR_NUM_SUMSQ   + 4U)	 // 输出地址
#define CONS_ADDR_VAL_0_SUMSQ    (OUTPUT_ADDR_SUMSQ_FUNC + 4U)   // 常量地址
#define CONS_ADDR_VAL_1_SUMSQ    (CONS_ADDR_VAL_0_SUMSQ  + 4U)   // 常量地址
#define VAR_ADDR_1_SUMSQ     	 (CONS_ADDR_VAL_1_SUMSQ  + 4U)   // 变量地址,存储的是输入数组的地址
#define END_ADDR_SUMSQ_MEM	   	 (VAR_ADDR_1_SUMSQ    	 + 4U)   // SUMSQ函数所用MEM空间结束地址;	

#define START_SUMSQ_FUNC_ADDR	 (END_ADDR_SUMSQ_MEM	+4U)	 // SUMSQ函数起始地址
#define SIZE_SUMSQ_FUNC	   		(0X3C + 0X10) // 注意，修改代码之后需要重新计算大小



/* Part1: 基础函数 ********************************************************************/
float Software_I2F(int32_t num);
float DSP_I2F(int32_t num);
void DSP_I2F_Process(void);

int32_t Software_F2I(float num);
int32_t DSP_F2I(float num);
void DSP_F2I_Process(void);

uint32_t Software_CMP_F(float a, float b);
uint32_t DSP_CMP_F(float a, float b);
void DSP_CMP_F_Process(void);

float Software_DIV_F(float a, float b);
float DSP_DIV_F(float a, float b);
void DSP_DIV_F_Process(void);

float Software_INVSQRT_F(float a);
float DSP_INVSQRT_F(float a);
void DSP_INVSQRT_F_Process(void);

float Software_MAC_F(float a, float b, float c);
float DSP_MAC_F(float a, float b, float c);
void DSP_MAC_F_Process(void);

/* Part2: 数组操作函数 ****************************************************************/
float Software_SUM(float * ptr, uint8_t num);	
float DSP_SUM(float *ptr, uint8_t num);
void DSP_SUM_Process(void);

float Software_SUB(float * ptr, uint8_t num);
float DSP_SUB(float *ptr, uint8_t num);
void DSP_SUB_Process(void);

float Software_PRDCT(float * ptr, uint8_t num);
float DSP_PRDCT(float *ptr, uint8_t num);
void DSP_PRDCT_Process(void);

float Software_SUMSQ(float * ptr, uint8_t num);
float DSP_SUMSQ(float *ptr, uint8_t num);
void DSP_SUMSQ_Process(void);

float Software_DOT(float * ptr1, float * ptr2, uint8_t num);
float DSP_DOT(float *ptr1, float *ptr2, uint8_t num);
void DSP_DOT_Process(void);

/* Part3: 三角函数 ********************************************************************/
float Software_Sin(float num2);
float DSP_SIN(float a);
void DSP_Taylor_Sin_Process(void);

float Software_Cos(float num2);
float DSP_COS(float a);

float Software_tan(float num2);
float DSP_TAN(float a);

float Software_ASIN(float num2);
float DSP_ASIN(float a);
void DSP_Taylor_ASIN_Process(void);

/* Part4: DSP指令写入函数 ********************************************************************/
void DSP_FUNC_Write(ram_mode_sel_e mod_sel);

#endif


