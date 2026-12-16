#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "tpad.h"
#include "bsp_delay.h"
#include "bsp_log.h"		    

#define TPAD_ARR_MAX_VAL 	0XFFFF	//最大的ARR值

#define TIM_INPUT_CHANNEL 	TIM_CH_1
#define TIM_INPUT_STATE		TIM_IT_CC1

volatile uint16_t tpad_default_val=0;//空载的时候(没有手按下),计数器需要的时间


//初始化触摸按键
//获得空载的时候触摸按键的取值.
//返回值:0,初始化成功;1,初始化失败
uint8_t tpad_init(uint8_t psc)
{
	uint16_t buf[10];
	uint16_t temp;
	uint8_t j,i;
	tim_cap_init(TPAD_ARR_MAX_VAL,psc-1);//以1Mhz的频率计数 
	for(i=0;i<10;i++)//连续读取10次
	{				 
		buf[i]=tpad_val_get();
		delay_ms(10);	    
	}				    
	for(i=0;i<9;i++)//排序
	{
		for(j=i+1;j<10;j++)
		{
			if(buf[i]>buf[j])//升序排列
			{
				temp=buf[i];
				buf[i]=buf[j];
				buf[j]=temp;
			}
		}
	}
	temp=0;
	for(i=2;i<8;i++)temp+=buf[i];//取中间的6个数据进行平均
	tpad_default_val=temp/6;
	bsp_log_info("tpad_default_val:%d\r\n",tpad_default_val);	
	if(tpad_default_val>TPAD_ARR_MAX_VAL/2)return 1;//初始化遇到超过TPAD_ARR_MAX_VAL/2的数值,不正常!
	return 0;		     	    					   
}
//复位一次
void tpad_reset(void)
{
  	gpio_cfg_t  gpio_cfg; 
	rcc_apb2_clock_enable(RCC_APB2_GPIOA);	 //使能PA端口时钟
	
 	gpio_cfg.pins = GPIO_PIN_6;				 
 	gpio_cfg.mode = GPIO_MODE_OUT_PP; 		 
 	gpio_cfg.speed = GPIO_SPEED_50MHZ;
 	gpio_init(GPIOA, &gpio_cfg);
 	gpio_pin_reset(GPIOA,GPIO_PIN_6);
	
	delay_ms(5);

	tim_counter_set(TIM3,0);
	tim_it_flag_clear(TIM3, TIM_INPUT_STATE|TIM_IT_UPDATE); //清除中断标志

	gpio_cfg.mode=GPIO_MODE_IN_FLOATING;	 //浮空输入
	gpio_init(GPIOA, &gpio_cfg);

    
}
//得到定时器捕获值
//如果超时,则直接返回定时器的计数值.
uint16_t tpad_val_get(void)
{				   
	tpad_reset();
	while(tim_flag_get(TIM3, TIM_INPUT_STATE) == false)//等待捕获上升沿
	{
		if(tim_counter_get(TIM3)>TPAD_ARR_MAX_VAL-500)return tim_counter_get(TIM3);//超时了,直接返回CNT的值
	};	
	
	return tim_capture_get(TIM3, TIM_CH_1);	  
} 	 
//读取n次,取最大值
//n：连续获取的次数
//返回值：n次读数里面读到的最大读数值
uint16_t tpad_max_val_get(uint8_t n)
{
	uint16_t temp=0;
	uint16_t res=0;
	while(n--)
	{
		temp=tpad_val_get();//得到一次值
		if(temp>res)res=temp;
	};
	return res;
}  
//扫描触摸按键
//mode:0,不支持连续触发(按下一次必须松开才能按下一次);1,支持连续触发(可以一直按下)
//返回值:0,没有按下;1,有按下;										  
#define TPAD_GATE_VAL 	100	//触摸的门限值,也就是必须大于tpad_default_val+TPAD_GATE_VAL,才认为是有效触摸.
uint8_t tpad_scan(uint8_t mode)
{
	static uint8_t keyen=0;	//0,可以开始检测;>0,还不能开始检测	 
	uint8_t res=0;
	uint8_t sample=3;		//默认采样次数为3次	 
	uint16_t rval;
	if(mode)
	{
		sample=6;		//支持连按的时候，设置采样次数为6次
		keyen=0;		//支持连按	  
	}
	rval=tpad_max_val_get(sample); 
	if(rval>(tpad_default_val+TPAD_GATE_VAL))//大于tpad_default_val+TPAD_GATE_VAL,有效
	{							 
		if(keyen==0)res=1;		//keyen==0,有效 
		printf("r:%d\r\n",rval);		     	    					   
		keyen=3;				//至少要再过3次之后才能按键有效   
	} 
	if(keyen)keyen--;		   							   		     	    					   
	return res;
}	

void tim_cap_init(uint16_t arr,uint16_t psc)
{
	gpio_cfg_t  gpio_cfg; 
   	tim_base_cfg_t  tim_base_cfg;
	tim_ic_cfg_t  tim_ic_cfg;

	rcc_apb1_clock_enable(RCC_APB1_TIM3);	 
	rcc_apb2_clock_enable(RCC_APB2_GPIOA);	 

	gpio_cfg.pins = GPIO_PIN_6;				 
 	gpio_cfg.speed = GPIO_SPEED_50MHZ;	
   	gpio_cfg.mode=GPIO_MODE_IN_FLOATING;	
	gpio_init(GPIOA, &gpio_cfg);	

	tim_base_cfg.period = arr; 
	tim_base_cfg.prescaler =psc; 	  
	tim_base_cfg.clock_div = TIM_CKD_DIV1; 
	tim_base_cfg.counter_mode = TIM_CNT_UP;  
	tim_base_init(TIM3, &tim_base_cfg); 

  	tim_ic_cfg.channel = TIM_INPUT_CHANNEL; 
  	tim_ic_cfg.polarity = TIM_IC_POLARITY_RISING;	
  	tim_ic_cfg.selection = TIM_IC_SEL_DIRECT; 
  	tim_ic_cfg.prescaler = TIM_IC_PSC_DIV1;	
  	tim_ic_cfg.filter = 0x03;
  	tim_ic_init(TIM3, &tim_ic_cfg);

    tim_enable(TIM3);
}













