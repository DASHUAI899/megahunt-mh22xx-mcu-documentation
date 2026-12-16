#include "can.h"
#include "bsp_delay.h"
#include "bsp_log.h"
 
//CAN初始化
//tsjw:重新同步跳跃时间单元.范围:CAN_SJW_1TQ~ CAN_SJW_4TQ
//tbs2:时间段2的时间单元.   范围:0U~7U;
//tbs1:时间段1的时间单元.   范围:0U ~15U
//brp :波特率分频器.范围:1~1024;  tq=(brp)*tpclk1
//波特率=Fpclk1/((tbs1+1+tbs2+1+1)*brp);
//mode:CAN_MODE_NORMAL,普通模式;CAN_MODE_LOOPBACK,回环模式;
//Fpclk1的时钟在初始化的时候设置为36M,如果设置CAN_Mode_Init(CAN_SJW_1TQ,7U,8U,4,CAN_MODE_LOOPBACK);
//则波特率为:36M/((8+9+1)*4)=500Kbps
//返回值:0,初始化OK;
//    其他,初始化失败; 
uint8_t can_mode_init(uint8_t tsjw,uint8_t tbs2,uint8_t tbs1,uint16_t brp,uint8_t mode)
{ 
	gpio_cfg_t 		gpio_cfg; 
	can_cfg_t        	can_cfg;
	can_filter_cfg_t  	can_filter_cfg;
#if CAN_RX0_INT_ENABLE 
	#endif

#if 1
	rcc_apb2_clock_enable(RCC_APB2_GPIOB|RCC_APB2_AFIO);                   											 
	rcc_apb1_clock_enable(RCC_APB1_CAN1);

	gpio_remap_enable(GPIO_REMAP_CAN1_1);
	
	gpio_cfg.pins = GPIO_PIN_9;
	gpio_cfg.speed = GPIO_SPEED_50MHZ;
	gpio_cfg.mode = GPIO_MODE_AF_PP;	//复用推挽
	gpio_init(GPIOB, &gpio_cfg);			//初始化IO

	gpio_cfg.pins = GPIO_PIN_8;
	gpio_cfg.mode = GPIO_MODE_IN_PU;	//上拉输入
	gpio_init(GPIOB, &gpio_cfg);			//初始化IO
#endif

#if 0
	rcc_apb2_clock_enable(RCC_APB2_GPIOA|RCC_APB2_AFIO);                   											 
	rcc_apb1_clock_enable(RCC_APB1_CAN1);
	
	gpio_cfg.pins = GPIO_PIN_12;
	gpio_cfg.speed = GPIO_SPEED_50MHZ;
	gpio_cfg.mode = GPIO_MODE_AF_PP;	//复用推挽
	gpio_init(GPIOA, &gpio_cfg);			//初始化IO

	gpio_cfg.pins = GPIO_PIN_11;
	gpio_cfg.mode = GPIO_MODE_IN_PU;	//上拉输入
	gpio_init(GPIOA, &gpio_cfg);			//初始化IO
#endif

	//CAN单元设置
	can_cfg.ttcm=false;			//非时间触发通信模式  
	can_cfg.abom=false;			//软件自动离线管理	 
	can_cfg.awum=false;			//睡眠模式通过软件唤醒(清除CAN->MCR的SLEEP位)
	can_cfg.nart=false;			//禁止报文自动传送 
	can_cfg.rflm=false;		 	//报文不锁定,新的覆盖旧的  
	can_cfg.txfp=false;			//优先级由报文标识符决定 
	can_cfg.mode= mode;	        //模式设置： mode:0,普通模式;1,回环模式; 
	//设置波特率
	can_cfg.sjw=tsjw;				//重新同步跳跃宽度(Tsjw)为tsjw+1个时间单位  CAN_SJW_1TQ	 CAN_SJW_2TQ CAN_SJW_3TQ CAN_SJW_4TQ
	can_cfg.bs1 = (can_bs1_t)tbs1; 			//Tbs1=tbs1+1个时间单位CAN_BS1_1tq ~15U
	can_cfg.bs2 = (can_bs2_t)tbs2;				//Tbs2=tbs2+1个时间单位CAN_BS2_1tq ~	7U
	can_cfg.prescaler=brp;        //分频系数(Fdiv)为brp+1	
	can_init(CAN1, &can_cfg);        	//初始化CAN1 

	can_filter_cfg.number=0;	//过滤器0
	can_filter_cfg.mode=CAN_FILTER_MODE_MASK; 	//屏蔽位模式
	can_filter_cfg.scale=CAN_FILTER_SCALE_32BIT; 	//32位宽 
	can_filter_cfg.id_high=0x0000;	//32位ID
	can_filter_cfg.id_low=0x0000;
	can_filter_cfg.mask_id_high=0x0000;//32位MASK
	can_filter_cfg.mask_id_low=0x0000;
	can_filter_cfg.fifo=CAN_FIFO_0;//过滤器0关联到FIFO0
	can_filter_cfg.enable=true;//激活过滤器0

	can_filter_init(&can_filter_cfg);			//滤波器初始化
	
#if CAN_RX0_INT_ENABLE 
	can_it_enable(CAN1,CAN_IT_FMP0);				//FIFO0消息挂号中断允许.		    

	
	     // 主优先级为1
	            // 次优先级为0
    nvic_irq_enable(USB_LP_CAN1_RX0_IRQn, 1, 0);
#endif
	return 0;
}   
 
#if CAN_RX0_INT_ENABLE	//使能RX0中断
//中断服务函数			    
void USB_LP_CAN1_RX0_IRQHandler(void)
{
  	can_rx_msg_t RxMessage;
	int i=0;
    can_receive(CAN1, 0, &RxMessage);
	for(i=0;i<8;i++)
	printf("rxbuf[%d]:%x\r\n",i,RxMessage.data[i]);
}
#endif

//can发送一组数据(固定格式:ID为0X12,标准帧,数据帧)	
//len:数据长度(最大为8)				     
//msg:数据指针,最大为8个字节.
//返回值:0,成功;
//		 其他,失败;
uint8_t can_msg_send(uint8_t* msg,uint8_t len)
{	
	uint8_t mbox;
	uint16_t i=0;
	can_tx_msg_t TxMessage;
	TxMessage.std_id=0x12;			// 标准标识符 
	TxMessage.ext_id=0x12;			// 设置扩展标示符 
	TxMessage.ide=CAN_ID_STD; 	// 标准帧
	TxMessage.rtr=CAN_RTR_DATA;		// 数据帧
	TxMessage.dlc=len;				// 要发送的数据长度
	for(i=0;i<len;i++)
	TxMessage.data[i]=msg[i];			          
	mbox= can_transmit(CAN1, &TxMessage);   
	i=0; 
	while((can_transmit_status(CAN1, mbox)==CAN_TX_FAILED)&&(i<0XFFF))i++;	//等待发送结束
	if(i>=0XFFF)return 1;
	return 0;	 
}
//can口接收数据查询
//buf:数据缓存区;	 
//返回值:0,无数据被收到;
//		 其他,接收的数据长度;
uint8_t can_msg_recv(uint8_t *buf)
{		   		   
 	uint32_t i;
	can_rx_msg_t RxMessage;
    if( can_rx_pending_get(CAN1,CAN_FIFO_0)==0)return 0;		//没有接收到数据,直接退出 
    can_receive(CAN1, CAN_FIFO_0, &RxMessage);//读取数据	
    for(i=0;i<8;i++)
    buf[i]=RxMessage.data[i];  
	return RxMessage.dlc;	
}














