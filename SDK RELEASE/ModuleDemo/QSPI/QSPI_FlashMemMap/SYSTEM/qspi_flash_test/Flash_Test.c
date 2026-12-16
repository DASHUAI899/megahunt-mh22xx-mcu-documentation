#include "bsp_log.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "Flash_Test.h"

void QSPI_DMA_Send(uint8_t *buf,uint16_t len);
void QSPI_DMA_Recv(uint8_t *buf,uint16_t len);

struct
{
	uint8_t state;
	uint8_t *buf;
	uint32_t buf_pos;
	uint32_t buf_len;
}qspi_trans;

uint32_t Flash_Capcity = 0;//Flash 容量
uint32_t Manufactor = 0;
qspi_cmd_cfg_t  QSPI_ComConfig_InitStructure;
volatile uint32_t QSPI_SR_FLAG;

void qspi_flash_indirect_op(const Flash_CMD_t *cmd, uint32_t addr, uint8_t *buf, uint32_t len,uint8_t Trans_Type)
{
	QSPI_ComConfig_InitStructure.ddr_mode     = cmd->DoubleDataRateMode;//DDR模式使能
	QSPI_ComConfig_InitStructure.instr_mode       = cmd->Instruction_Mode;//指令模式 无/单线/双线/四线传输指令
	QSPI_ComConfig_InitStructure.instruction         = cmd->Instruction ;//具体指令
	QSPI_ComConfig_InitStructure.addr_mode      = cmd->Address_Mode;//地址模式 无/单线/双线/四线传输地址
	QSPI_ComConfig_InitStructure.addr_size      = cmd->Address_Size;//地址长度 8/16/24/32
	QSPI_ComConfig_InitStructure.ab_mode      = cmd->Alternate_Bytes_Mode;//交替字节模式 无/单线/双线/四线传输交替字节
	QSPI_ComConfig_InitStructure.ab_size      = cmd->Alternate_Bytes_Size;//交替字节长度 8/16/24/32 位交替字节
	QSPI_ComConfig_InitStructure.data_mode       = cmd->Data_Mode;//数据模式 无/单线/双线/四线传输数据
	QSPI_ComConfig_InitStructure.fmode       = cmd->Functional_Mode;//功能模式 间接写/间接读/自动轮询/内存映射
	QSPI_ComConfig_InitStructure.dummy_cycles = cmd->Dummy_Cycles;//空指令周期数 0~31
	
	while(qspi_flag_get(QSPI_FLAG_BUSY) == true);

	if(len == 0)
		len = 1;
	
	if(cmd->Data_Mode != QSPI_LINE_NONE)
		qspi_data_length_set(len - 1);
	qspi_cmd_config(&QSPI_ComConfig_InitStructure);
	if(cmd->Address_Mode != QSPI_LINE_NONE)
		qspi_address_set(addr);
	if(cmd->Data_Mode != QSPI_LINE_NONE)
	{
		if(Trans_Type == 1) //DMA
		{
			if(cmd->Functional_Mode == QSPI_FMODE_INDIRECT_WRITE)
				QSPI_DMA_Send(buf,len);
			else
				QSPI_DMA_Recv(buf,len);
			
			while(dma_flag_get(QSPI_DMA_FLAG_TC) == false);
			dma_flag_clear(QSPI_DMA_FLAG_TC);
			dma_disable(QSPI_DMA_CHANNEL);
			qspi_dma_disable();
		}
		else if(Trans_Type == 2)
		{
			qspi_trans.buf = buf;
			qspi_trans.buf_pos = 0;
			qspi_trans.buf_len = len;
			if(cmd->Functional_Mode == QSPI_FMODE_INDIRECT_WRITE)
				qspi_trans.state = 1;
			else
				qspi_trans.state = 2;
				qspi_it_enable(QSPI_IT_FT);
		}
		else
		{
			if(cmd->Functional_Mode == QSPI_FMODE_INDIRECT_WRITE)
			{
				for(uint16_t i = 0; i < len; )
				{
					while(qspi_flag_get(QSPI_FLAG_FT) == false);
					qspi_data32_send(*(uint32_t *)&buf[i]);
					i += 4;
				}
			}
			else
			{
				for(uint16_t i = 0; i < len;)
				{
					while(qspi_flag_get(QSPI_FLAG_FT) == false);
					*(uint32_t *)&buf[i] = qspi_data32_recv();
					i += 4;
				}
			}
		}
	}
}

void qspi_flash_auto_polling(const Flash_CMD_t *cmd, uint32_t QSPI_Match, uint32_t QSPI_Mask , uint32_t QSPI_Match_Mode, uint8_t AutoStop,uint32_t len,uint32_t addr)
{
	QSPI_ComConfig_InitStructure.ddr_mode     = cmd->DoubleDataRateMode;//DDR模式使能
	QSPI_ComConfig_InitStructure.instr_mode       = cmd->Instruction_Mode;//指令模式 无/单线/双线/四线传输指令
	QSPI_ComConfig_InitStructure.instruction         = cmd->Instruction ;//具体指令
	QSPI_ComConfig_InitStructure.addr_mode      = cmd->Address_Mode;//地址模式 无/单线/双线/四线传输地址
	QSPI_ComConfig_InitStructure.addr_size      = cmd->Address_Size;//地址长度 8/16/24/32
	QSPI_ComConfig_InitStructure.ab_mode      = cmd->Alternate_Bytes_Mode;//交替字节模式 无/单线/双线/四线传输交替字节
	QSPI_ComConfig_InitStructure.ab_size      = cmd->Alternate_Bytes_Size;//交替字节长度 8/16/24/32 位交替字节
	QSPI_ComConfig_InitStructure.data_mode       = cmd->Data_Mode;//数据模式 无/单线/双线/四线传输数据
	QSPI_ComConfig_InitStructure.fmode       = QSPI_FMODE_AUTO_POLLING;//功能模式 间接写/间接读/自动轮询/内存映射
	QSPI_ComConfig_InitStructure.dummy_cycles = cmd->Dummy_Cycles;//空指令周期数 0~31
	
	if(len == 0)
		len = 1;
	
	while(qspi_flag_get(QSPI_FLAG_BUSY) == true);
	if(cmd->Data_Mode != QSPI_LINE_NONE)
		qspi_data_length_set(len - 1);
	if(cmd->Address_Mode != QSPI_LINE_NONE)
		qspi_address_set(addr);
	qspi_auto_polling_config(QSPI_Match,QSPI_Mask,QSPI_Match_Mode);
	if(AutoStop)
		qspi_auto_polling_stop_enable();
	else
		qspi_auto_polling_stop_disable();
	qspi_cmd_config(&QSPI_ComConfig_InitStructure);

	while(qspi_flag_get(QSPI_FLAG_SM) != true);
	if(!AutoStop)
		qspi_abort();
    while (qspi_flag_get(QSPI_FLAG_BUSY) == true)
        ;
	
}

void qspi_flash_config(uint8_t Manufactor)
{
	uint8_t State[3];

	switch(Manufactor)
	{
		case MANUFATOR_MXIC:
		{
			Flash_Cmd[FLASH_CMD_ENTER_QUAD_CMD].Instruction = MXIC_ENTER_QUAD_CMD;
			Flash_Cmd[FLASH_CMD_EXIT_QUAD_CMD].Instruction = MXIC_EXIT_QUAD_CMD;
			Flash_Cmd[FLASH_CMD_QUAD_INOUT_FAST_READ_DTR].Dummy_Cycles = 6;
			
			qspi_flash_indirect_op(&Flash_Cmd[FLASH_CMD_READ_STATUS1],0,State,1,0);
			if((State[0] & 0x40) == 0)
			{
				State[0] |= 0x40;
				qspi_flash_indirect_op(&Flash_Cmd[FLASH_CMD_WRITE_ENABLE],0,NULL,0,0);
				qspi_flash_indirect_op(&Flash_Cmd[FLASH_CMD_WRITE_STATUS1],0,State,1,0);
				qspi_flash_auto_polling(&Flash_Cmd[FLASH_CMD_READ_STATUS1],0x00000000,0x00000001,QSPI_PMM_AND,true,1,0);
			}
			break;
		}
		case MANUFATOR_ZBIT:
		{
			Flash_Cmd[FLASH_CMD_ENTER_QUAD_CMD].Instruction = ZBIT_ENTER_QUAD_CMD;
			Flash_Cmd[FLASH_CMD_EXIT_QUAD_CMD].Instruction = ZBIT_EXIT_QUAD_CMD;
			Flash_Cmd[FLASH_CMD_QUAD_INOUT_FAST_READ_DTR].Dummy_Cycles = 8;
			
			qspi_flash_indirect_op(&Flash_Cmd[FLASH_CMD_READ_STATUS2],0,State,1,0);
			if((State[0] & 0x02) == 0)
			{
				State[0] |= 0x02;
				qspi_flash_indirect_op(&Flash_Cmd[FLASH_CMD_WRITE_ENABLE],0,NULL,0,0);
				qspi_flash_indirect_op(&Flash_Cmd[FLASH_CMD_WRITE_STATUS2],0,State,1,0);
				qspi_flash_auto_polling(&Flash_Cmd[FLASH_CMD_READ_STATUS1],0x00000000,0x00000001,QSPI_PMM_AND,true,1,0);
			}
			break;
		}
		default:
			break;
	}
}

char *Get_Flash_Manufature(uint8_t id)
{
	for(uint8_t i = 0; i < sizeof(Flash_Info)/sizeof(Flash_Info_t);i++)
	{
		if(Flash_Info[i].id == id)
			return (char *)Flash_Info[i].manufacture;
	}
	return "Unknown";
}

void Flash_Init(void)
{
	uint8_t Flash_ID[4];
	uint8_t Temp_Buf[4];
	
	Flash_CMD_t Temp_Flash_Cmd;

	memcpy(&Temp_Flash_Cmd,&Flash_Cmd[FLASH_CMD_EXIT_QUAD_CMD],sizeof(Flash_CMD_t));

	Temp_Flash_Cmd.Instruction = MXIC_EXIT_QUAD_CMD;
	qspi_flash_indirect_op(&Temp_Flash_Cmd,0,NULL,0,0);
	Temp_Flash_Cmd.Instruction = ZBIT_EXIT_QUAD_CMD;
	qspi_flash_indirect_op(&Temp_Flash_Cmd,0,NULL,0,0);

	qspi_flash_indirect_op(&Flash_Cmd[FLASH_CMD_READ_STATUS3],0,Temp_Buf,1,0);
	if(Temp_Buf[0] != 0x70)
	{
		Temp_Buf[0] = 0x70;
		qspi_flash_indirect_op(&Flash_Cmd[FLASH_CMD_WRITE_ENABLE],0,NULL,0,0);
		qspi_flash_indirect_op(&Flash_Cmd[FLASH_CMD_WRITE_STATUS3],0,Temp_Buf,1,0);
		qspi_flash_auto_polling(&Flash_Cmd[FLASH_CMD_READ_STATUS1],0x00000000,0x00000001,QSPI_PMM_AND,true,1,0);
	}
	qspi_flash_indirect_op(&Flash_Cmd[FLASH_CMD_READ_ID],0,Flash_ID,2,0);	
	bsp_log_info("ID : %02X %02X\r\n",Flash_ID[0], Flash_ID[1]);
	qspi_flash_config(Flash_ID[0]);
	Flash_Capcity = 2 << Flash_ID[1];
	while(qspi_flag_get(QSPI_FLAG_BUSY) == true);
	if(Flash_Capcity != 0)
		QUADSPI->dcr = (QUADSPI->dcr & ~(0x1FUL << 16U)) | ((Flash_ID[1]) << 16);
	bsp_log_info("Manufacture : %s\r\nCapcity : %d%s\r\n",Get_Flash_Manufature(Flash_ID[0])
		,Flash_Capcity >= 0x100000?(Flash_Capcity/0x100000):(Flash_Capcity/0x400),Flash_Capcity >= 0x100000?"MB":"KB");
	Manufactor = Flash_ID[0];
}

void qspi_flash_qpi_mode_config(uint8_t State)
{
	if(State)
	{
		qspi_flash_indirect_op(&Flash_Cmd[FLASH_CMD_ENTER_QUAD_CMD],0,NULL,0,0);
		Flash_Cmd[FLASH_CMD_RESET_ENABLE].Instruction_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_RESET_MEMORY].Instruction_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_WRITE_ENABLE].Instruction_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_WRITE_DISABLE].Instruction_Mode = QSPI_LINE_4;
		
		Flash_Cmd[FLASH_CMD_READ_STATUS1].Instruction_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_READ_STATUS1].Data_Mode = QSPI_LINE_4;
		
		Flash_Cmd[FLASH_CMD_WRITE_STATUS1].Instruction_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_WRITE_STATUS1].Data_Mode = QSPI_LINE_4;
		
		Flash_Cmd[FLASH_CMD_READ_STATUS2].Instruction_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_READ_STATUS2].Data_Mode = QSPI_LINE_4;
		
		Flash_Cmd[FLASH_CMD_WRITE_STATUS2].Instruction_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_WRITE_STATUS2].Data_Mode = QSPI_LINE_4;
		
		Flash_Cmd[FLASH_CMD_READ_STATUS3].Instruction_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_READ_STATUS3].Data_Mode = QSPI_LINE_4;
		
		Flash_Cmd[FLASH_CMD_WRITE_STATUS3].Instruction_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_WRITE_STATUS3].Data_Mode = QSPI_LINE_4;
		
		Flash_Cmd[FLASH_CMD_WAKEUP].Instruction_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_WAKEUP].Data_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_WAKEUP].Dummy_Cycles = 6;
		
		Flash_Cmd[FLASH_CMD_DEEP_SLEEP].Instruction_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_ENTER_4_BYTE_ADDR].Instruction_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_EXIT_4_BYTE_ADDR].Instruction_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_QUAD_INOUT_FAST_READ].Instruction_Mode = QSPI_LINE_4;
		if(Manufactor == MANUFATOR_ZBIT)
			Flash_Cmd[FLASH_CMD_QUAD_INOUT_FAST_READ].Dummy_Cycles = 4;
		Flash_Cmd[FLASH_CMD_QUAD_INOUT_FAST_READ_DTR].Instruction_Mode = QSPI_LINE_4;		
		Flash_Cmd[FLASH_CMD_QUAD_INOUT_FAST_READ_4_BYTE_ADDR_DDR].Instruction_Mode = QSPI_LINE_4;
		
		Flash_Cmd[FLASH_CMD_FAST_READ_DTR].Instruction_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_FAST_READ_DTR].Address_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_FAST_READ_DTR].Data_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_FAST_READ_DTR].Dummy_Cycles = 8;
		
		Flash_Cmd[FLASH_CMD_SECTOR_ERASE].Instruction_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_SECTOR_ERASE].Address_Mode = QSPI_LINE_4;
		
		Flash_Cmd[FLASH_CMD_BLOCK32_ERASE].Instruction_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_BLOCK32_ERASE].Address_Mode = QSPI_LINE_4;
		
		Flash_Cmd[FLASH_CMD_BLOCK_ERASE].Instruction_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_BLOCK_ERASE].Address_Mode = QSPI_LINE_4;
		
		Flash_Cmd[FLASH_CMD_CHIP_ERASE].Instruction_Mode = QSPI_LINE_4;
		
		Flash_Cmd[FLASH_CMD_PAGE_PROG].Instruction_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_PAGE_PROG].Address_Mode = QSPI_LINE_4;
		Flash_Cmd[FLASH_CMD_PAGE_PROG].Data_Mode = QSPI_LINE_4;
	}
	else
	{
		qspi_flash_indirect_op(&Flash_Cmd[FLASH_CMD_EXIT_QUAD_CMD],0,NULL,0,0);
		Flash_Cmd[FLASH_CMD_RESET_ENABLE].Instruction_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_RESET_MEMORY].Instruction_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_WRITE_ENABLE].Instruction_Mode = QSPI_LINE_1;
		
		Flash_Cmd[FLASH_CMD_READ_STATUS1].Instruction_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_READ_STATUS1].Data_Mode = QSPI_LINE_1;
		
		Flash_Cmd[FLASH_CMD_WRITE_STATUS1].Instruction_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_WRITE_STATUS1].Data_Mode = QSPI_LINE_1;
		
		Flash_Cmd[FLASH_CMD_READ_STATUS2].Instruction_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_READ_STATUS2].Data_Mode = QSPI_LINE_1;
		
		Flash_Cmd[FLASH_CMD_WRITE_STATUS2].Instruction_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_WRITE_STATUS2].Data_Mode = QSPI_LINE_1;
		
		Flash_Cmd[FLASH_CMD_READ_STATUS3].Instruction_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_READ_STATUS3].Data_Mode = QSPI_LINE_1;
		
		Flash_Cmd[FLASH_CMD_WRITE_STATUS3].Instruction_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_WRITE_STATUS3].Data_Mode = QSPI_LINE_1;
		
		Flash_Cmd[FLASH_CMD_WAKEUP].Instruction_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_WAKEUP].Data_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_WAKEUP].Dummy_Cycles = 24;
		
		Flash_Cmd[FLASH_CMD_DEEP_SLEEP].Instruction_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_ENTER_4_BYTE_ADDR].Instruction_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_EXIT_4_BYTE_ADDR].Instruction_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_QUAD_INOUT_FAST_READ].Instruction_Mode = QSPI_LINE_1;
		if(Manufactor == MANUFATOR_ZBIT)
			Flash_Cmd[FLASH_CMD_QUAD_INOUT_FAST_READ].Dummy_Cycles = 6;
		Flash_Cmd[FLASH_CMD_QUAD_INOUT_FAST_READ_DTR].Instruction_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_QUAD_INOUT_FAST_READ_4_BYTE_ADDR_DDR].Instruction_Mode = QSPI_LINE_1;
		
		Flash_Cmd[FLASH_CMD_FAST_READ_DTR].Instruction_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_FAST_READ_DTR].Address_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_FAST_READ_DTR].Data_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_FAST_READ_DTR].Dummy_Cycles = 6;
		
		Flash_Cmd[FLASH_CMD_SECTOR_ERASE].Instruction_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_SECTOR_ERASE].Address_Mode = QSPI_LINE_1;
		
		Flash_Cmd[FLASH_CMD_BLOCK32_ERASE].Instruction_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_BLOCK32_ERASE].Address_Mode = QSPI_LINE_1;
		
		Flash_Cmd[FLASH_CMD_BLOCK_ERASE].Instruction_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_BLOCK_ERASE].Address_Mode = QSPI_LINE_1;
		
		Flash_Cmd[FLASH_CMD_CHIP_ERASE].Instruction_Mode = QSPI_LINE_1;
		
		Flash_Cmd[FLASH_CMD_PAGE_PROG].Instruction_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_PAGE_PROG].Address_Mode = QSPI_LINE_1;
		Flash_Cmd[FLASH_CMD_PAGE_PROG].Data_Mode = QSPI_LINE_1;
	}
}

void Flash_Indirect_Cmd_Set(const Flash_CMD_t *cmd)
{
	QSPI_ComConfig_InitStructure.ddr_mode     = cmd->DoubleDataRateMode;//DDR模式使能
	QSPI_ComConfig_InitStructure.instr_mode       = cmd->Instruction_Mode;//指令模式 无/单线/双线/四线传输指令
	QSPI_ComConfig_InitStructure.instruction         = cmd->Instruction ;//具体指令
	QSPI_ComConfig_InitStructure.addr_mode      = cmd->Address_Mode;//地址模式 无/单线/双线/四线传输地址
	QSPI_ComConfig_InitStructure.addr_size      = cmd->Address_Size;//地址长度 8/16/24/32
	QSPI_ComConfig_InitStructure.ab_mode      = cmd->Alternate_Bytes_Mode;//交替字节模式 无/单线/双线/四线传输交替字节
	QSPI_ComConfig_InitStructure.ab_size      = cmd->Alternate_Bytes_Size;//交替字节长度 8/16/24/32 位交替字节
	QSPI_ComConfig_InitStructure.data_mode       = cmd->Data_Mode;//数据模式 无/单线/双线/四线传输数据
	QSPI_ComConfig_InitStructure.fmode       = cmd->Functional_Mode;//功能模式 间接写/间接读/自动轮询/内存映射
	QSPI_ComConfig_InitStructure.dummy_cycles = cmd->Dummy_Cycles;//空指令周期数 0~31
	
	qspi_cmd_config(&QSPI_ComConfig_InitStructure);
}

void QSPI_M2M_DMA_Read(uint32_t Addr,uint8_t *buf,uint16_t len)
{
	dma_disable(QSPI_M2M_DMA_CHANNEL);
	dma_data_counter_set(QSPI_M2M_DMA_CHANNEL,len);
	QSPI_M2M_DMA_CHANNEL->cpar = Addr;
	QSPI_M2M_DMA_CHANNEL->cmar = (uint32_t)buf;
	dma_enable(QSPI_M2M_DMA_CHANNEL);
}

uint8_t Test_Recv_Buf[0x1000];
uint8_t Test_Send_Buf[0x1000];
#define Test_Addr	0x1000
void qspi_flash_memmap_test(void)
{
	uint32_t Test_Len = sizeof(Test_Recv_Buf);
	uint32_t Temp = 0, data1, data2;
	Flash_CMD_t Temp_Flash_Cmd;
	
	uint32_t Prog_Cmd[] = 
	{
		FLASH_CMD_READ,
		FLASH_CMD_DUAL_OUT_FAST_READ,
		FLASH_CMD_QUAD_INOUT_FAST_READ,
		FLASH_CMD_FAST_READ_DTR,
		FLASH_CMD_QUAD_INOUT_FAST_READ_DTR,
		FLASH_CMD_QUAD_INOUT_FAST_READ,
		FLASH_CMD_FAST_READ_DTR,
		FLASH_CMD_QUAD_INOUT_FAST_READ_DTR,
	};
	bsp_log_info("\r\n***qspi mem map test***\r\n");
	
	bsp_log_info("Test Addr = %08X, Test Len = %08X\r\n",Test_Addr, Test_Len);
	bsp_log_info("Earse : ");
	qspi_flash_indirect_op(&Flash_Cmd[FLASH_CMD_WRITE_ENABLE],0,NULL,0,0);
	qspi_flash_indirect_op(&Flash_Cmd[FLASH_CMD_SECTOR_ERASE],Test_Addr,NULL,0,0);
	qspi_flash_auto_polling(&Flash_Cmd[FLASH_CMD_READ_STATUS1],0x00000000,0x00000101,QSPI_PMM_AND,true,1,0);
	bsp_log_info("OK\r\n");
	
	bsp_log_info("Check Erase : ");
	qspi_flash_indirect_op(&Flash_Cmd[FLASH_CMD_READ],Test_Addr,Test_Recv_Buf,Test_Len,0);
	for(uint16_t i = 0; i < Test_Len; i++)
	{
		if(Test_Recv_Buf[i] != 0xFF)
		{
			bsp_log_info("Erase Fail\n");
			bsp_log_info("Test_Recv_Buf[%d] = 0x%x\n",i,Test_Recv_Buf[i]);
			while(1);
		}
	}
	bsp_log_info("OK\r\n");
	
	bsp_log_info("Program : ");
	memset(Test_Send_Buf,0xA5,sizeof(Test_Send_Buf));
	for(uint32_t i = 0; i < Test_Len;i += Temp)
	{
		qspi_flash_indirect_op(&Flash_Cmd[FLASH_CMD_WRITE_ENABLE],0,NULL,0,0);
		Temp = (Test_Len - i) > 0x100 - (Test_Addr & 0xFF)?0x100 - (Test_Addr & 0xFF):Test_Len - i;
		qspi_flash_indirect_op(&Flash_Cmd[FLASH_CMD_PAGE_PROG],Test_Addr + i,&Test_Send_Buf[i],Temp,0);
		qspi_flash_auto_polling(&Flash_Cmd[FLASH_CMD_READ_STATUS1],0x00000000,0x00000101,QSPI_PMM_AND,true,1,0);
	}
	bsp_log_info("OK\r\n");
	
	bsp_log_info("Program Check : ");
	qspi_flash_indirect_op(&Flash_Cmd[FLASH_CMD_READ],Test_Addr,Test_Recv_Buf,Test_Len,0);
	
	for(uint16_t i = 0; i < Test_Len; i++)
	{
		if(Test_Recv_Buf[i] != Test_Send_Buf[i])
		{
			bsp_log_info("Program Fail\n");
			bsp_log_info("Test_Recv_Buf[%d] = 0x%x\n",i,Test_Recv_Buf[i]);
			bsp_log_info("Test_Send_Buf[%d] = 0x%x\n",i,Test_Send_Buf[i]);
			while(1);
		}
	}
	bsp_log_info("OK\r\n");
	
	for(uint32_t j = 0; j < sizeof(Prog_Cmd)/sizeof(uint32_t);j++)
	{
		if(j == 0)
			bsp_log_info("\n\n单线\n");
		else if(j == 1)
			bsp_log_info("\n\n两线\r\n");
		else if(j == 2)
			bsp_log_info("\n\n四线\n");
		else if(j == 3)
			bsp_log_info("\n\nSPI DDR\n");
		else if(j == 4)
			bsp_log_info("\n\nQSPI DDR\n");
		else if(j == 5)
		{
			qspi_flash_qpi_mode_config(true);
			bsp_log_info("\n\nQPI\n");
		}
		else if(j == 6)
			bsp_log_info("\n\nSPI DDR\n");
		else if(j == 7)
			bsp_log_info("\n\nQPI DDR\n");
		
		bsp_log_info("Core Read Data : ");
		memcpy(&Temp_Flash_Cmd,&Flash_Cmd[Prog_Cmd[j]],sizeof(Flash_CMD_t));
		Temp_Flash_Cmd.Functional_Mode = QSPI_FMODE_MEMORY_MAPPED;
		Flash_Indirect_Cmd_Set(&Temp_Flash_Cmd);
		
		for(uint16_t i = 0; i < Test_Len; i++)
		{
			data1 = *(uint8_t *)(QSPI_XIP_ADDR + Test_Addr + i);
			data2 = Test_Send_Buf[i];
			if(data1 != data2)
			{
				bsp_log_info("%08X : %02X != %02X\r\n",Test_Addr + i,data1,data2);
				bsp_log_info("%08X : %02X != %02X\r\n",Test_Addr + i,*(uint8_t *)(QSPI_XIP_ADDR + Test_Addr + i),Test_Send_Buf[i]);
				while(1);
			}
		}
		
		for(uint16_t i = 0; i < Test_Len;)
		{
			if(Test_Len - i >=2)
			{
				data1 = *(uint16_t *)(QSPI_XIP_ADDR + Test_Addr + i);
				data2 = *(uint16_t *)&Test_Send_Buf[i];
				if(data1 != data2)
				{
					bsp_log_info("%08X : %04X != %04X\r\n",Test_Addr + i,data1,data2);
					bsp_log_info("%08X : %04X != %04X\r\n",Test_Addr + i,*(uint16_t *)(QSPI_XIP_ADDR + Test_Addr + i),*(uint16_t *)&Test_Send_Buf[i]);
					while(1);
				}
				i+=2;
			}
			else
			{
				data1 = *(uint8_t *)(QSPI_XIP_ADDR + Test_Addr + i);
				data2 = Test_Send_Buf[i];
				if(data1 != data2)
				{
					bsp_log_info("%08X : %02X != %02X\r\n",Test_Addr + i,data1,data2);
					bsp_log_info("%08X : %02X != %02X\r\n",Test_Addr + i,*(uint8_t *)(QSPI_XIP_ADDR + Test_Addr + i),Test_Send_Buf[i]);
					while(1);
				}
				i+=1;
			}
		}
		
		for(uint16_t i = 0; i < Test_Len; )
		{
			if(Test_Len - i >=4)
			{
				data1 = *(uint32_t *)(QSPI_XIP_ADDR + Test_Addr + i);
				data2 = *(uint32_t *)&Test_Send_Buf[i];
				if(data1 != data2)
				{
					bsp_log_info("%08X : %08X != %08X\r\n",Test_Addr + i,data1,data2);
					bsp_log_info("%08X : %08X != %08X\r\n",Test_Addr + i,*(uint32_t *)(QSPI_XIP_ADDR + Test_Addr + i),*(uint32_t *)&Test_Send_Buf[i]);
					while(1);
				}
				i+=4;
			}
			else if(Test_Len - i >=2)
			{
				data1 = *(uint16_t *)(QSPI_XIP_ADDR + Test_Addr + i);
				data2 = *(uint16_t *)&Test_Send_Buf[i];
				if(data1 != data2)
				{
					bsp_log_info("%08X : %04X != %04X\r\n",Test_Addr + i,data1,data2);
					bsp_log_info("%08X : %04X != %04X\r\n",Test_Addr + i,*(uint16_t *)(QSPI_XIP_ADDR + Test_Addr + i),*(uint16_t *)&Test_Send_Buf[i]);
					while(1);
				}
				i+=2;
			}
			else
			{
				data1 = *(uint8_t *)(QSPI_XIP_ADDR + Test_Addr + i);
				data2 = Test_Send_Buf[i];
				if(data1 != data2)
				{
					bsp_log_info("%08X : %02X != %02X\r\n",Test_Addr + i,data1,data2);
					bsp_log_info("%08X : %02X != %02X\r\n",Test_Addr + i,*(uint8_t *)(QSPI_XIP_ADDR + Test_Addr + i),Test_Send_Buf[i]);
					while(1);
				}
				i+=1;
			}
		}

		bsp_log_info("OK\r\nDMA Read Data: ");
		memset(Test_Recv_Buf,0,sizeof(Test_Recv_Buf));
		QSPI_M2M_DMA_Read(QSPI_XIP_ADDR + Test_Addr,Test_Recv_Buf,Test_Len);
		while(dma_flag_get(QSPI_M2M_DMA_FLAG_TC) == false);
		dma_flag_clear(QSPI_M2M_DMA_FLAG_TC);
		dma_disable(QSPI_M2M_DMA_CHANNEL);
		for(uint16_t i = 0; i < Test_Len; i++)
		{
			if(Test_Recv_Buf[i] != Test_Send_Buf[i])
			{
				bsp_log_info("%d : %02X != %02X\r\n",i,Test_Recv_Buf[i],Test_Send_Buf[i]);
				while(1);
			}
		}

		qspi_abort();
		if(j == 7)
			qspi_flash_qpi_mode_config(false);
		bsp_log_info("OK\r\n");
	}
}

/******************************************************************************************************************/
void QSPI_GPIO_Config(void)
{
	gpio_cfg_t gpio_cfg;
	
	rcc_apb2_clock_enable(QSPIx_CLK_GPIO_CLK | QSPIx_BANK1_CS_GPIO_CLK | QSPIx_BANK1_D0_GPIO_CLK | \
		QSPIx_BANK1_D1_GPIO_CLK | QSPIx_BANK1_D2_GPIO_CLK | QSPIx_BANK1_D3_GPIO_CLK | RCC_APB2_AFIO);
	
	gpio_remap_enable(GPIO_REMAP_SWJ_JTAG_DISABLE);
	
	gpio_remap_enable(GPIO_REMAP_QSPI_AF2);
	
	gpio_cfg.mode = GPIO_MODE_AF_PP;
	gpio_cfg.speed = GPIO_SPEED_50MHZ;

	gpio_cfg.pins = QSPIx_CLK_PIN;
	gpio_init(QSPIx_CLK_GPIO_PORT, &gpio_cfg);

	gpio_cfg.pins = QSPIx_BANK1_D0_PIN;
	gpio_init(QSPIx_BANK1_D0_GPIO_PORT, &gpio_cfg);  

	gpio_cfg.pins = QSPIx_BANK1_D1_PIN;
	gpio_init(QSPIx_BANK1_D1_GPIO_PORT, &gpio_cfg);

	gpio_cfg.pins = QSPIx_BANK1_D2_PIN;
	gpio_init(QSPIx_BANK1_D2_GPIO_PORT, &gpio_cfg);

	gpio_cfg.pins = QSPIx_BANK1_D3_PIN;
	gpio_init(QSPIx_BANK1_D3_GPIO_PORT, &gpio_cfg);

	gpio_cfg.pins = QSPIx_BANK1_CS_PIN;
	gpio_init(QSPIx_BANK1_CS_GPIO_PORT, &gpio_cfg);
}

void QSPI_DMA_Config(void)
{
	dma_cfg_t dma_cfg;
	
	rcc_ahb_clock_enable(RCC_AHB_DMA1);
	
	dma_cfg_default(&dma_cfg);
	
	dma_cfg.periph_addr	= (uint32_t) & QUADSPI->dr ;
	dma_cfg.mem_addr		= 0;	
	dma_cfg.dir					= DMA_DIR_MEM_TO_PERIPH;
	dma_cfg.periph_size	= DMA_DATA_SIZE_BYTE;
	dma_cfg.mem_size		= DMA_DATA_SIZE_BYTE;
	dma_cfg.periph_inc			= false;
	dma_cfg.mem_inc				= true;
	dma_cfg.mode					= DMA_MODE_NORMAL;
	dma_cfg.buffer_size			= 0;
	dma_cfg.priority				= DMA_PRIO_LOW;
	dma_cfg.mem_to_mem                   = false;
	dma_init(QSPI_DMA_CHANNEL, &dma_cfg);
}

void QSPI_DMA_Send(uint8_t *buf,uint16_t len)
{
	dma_disable(QSPI_DMA_CHANNEL);
	dma_data_counter_set(QSPI_DMA_CHANNEL,len);
	QSPI_DMA_CHANNEL->ccr = (QSPI_DMA_CHANNEL->ccr | DMA_CCR_DIR_MASK);
	QSPI_DMA_CHANNEL->cmar = (uint32_t)buf;
	dma_enable(QSPI_DMA_CHANNEL);
	qspi_dma_enable();
}

void QSPI_DMA_Recv(uint8_t *buf,uint16_t len)
{
	dma_disable(QSPI_DMA_CHANNEL);
	dma_data_counter_set(QSPI_DMA_CHANNEL,len);
	QSPI_DMA_CHANNEL->ccr = (QSPI_DMA_CHANNEL->ccr & ~DMA_CCR_DIR_MASK);
	QSPI_DMA_CHANNEL->cmar = (uint32_t)buf;
	dma_enable(QSPI_DMA_CHANNEL);
	qspi_dma_enable();
}

void QSPI_M2M_DMA_Config(void)
{
	dma_cfg_t dma_cfg;
	
	rcc_ahb_clock_enable(RCC_AHB_DMA1);
	
	dma_cfg_default(&dma_cfg);
	dma_deinit(QSPI_M2M_DMA_CHANNEL);	
	
	dma_cfg.periph_addr	= 0;
	dma_cfg.mem_addr		= 0;	
	dma_cfg.dir					= DMA_DIR_PERIPH_TO_MEM;
	dma_cfg.periph_size	= DMA_DATA_SIZE_BYTE;
	dma_cfg.mem_size		= DMA_DATA_SIZE_BYTE;
	dma_cfg.periph_inc			= true;
	dma_cfg.mem_inc				= true;
	dma_cfg.mode					= DMA_MODE_NORMAL;
	dma_cfg.buffer_size			= 0;
	dma_cfg.priority				= DMA_PRIO_LOW;
	dma_cfg.mem_to_mem                   = true;
	dma_init(QSPI_M2M_DMA_CHANNEL, &dma_cfg);
}

void QSPI_Configuration(void)
{
	qspi_cfg_t  qspi_cfg;
	bsp_log_info("QSPI Init\r\n");
	QSPI_GPIO_Config();
	QSPI_DMA_Config();
	QSPI_M2M_DMA_Config();
	
	rcc_ahb_clock_enable(RCC_AHB_QSPI);
	
	qspi_deinit();

	/* Initialize QuadSPI ------------------------------------------------------*/
	qspi_cfg_default(&qspi_cfg);
	qspi_cfg.sample_shift    = QSPI_SSHIFT_NONE;//采样偏移
	qspi_cfg.prescaler = 3;			           		//QSPI 预分频器值
	qspi_cfg.flash_size     = 0x18;  /*1M Byte*/         	//闪存大小
	qspi_cfg.clock_mode    = QSPI_CKMODE_0;         //时钟模式
	qspi_cfg.cs_high_time   = 1U;       //芯片选择高时间
	qspi_init(&qspi_cfg);
	
	qspi_it_enable(QSPI_IT_TO| QSPI_IT_TC | QSPI_IT_TE);
    nvic_irq_enable(QUADSPI_IRQn, 0, 0);

	qspi_fifo_threshold_set(0);
	
	qspi_enable();

	bsp_log_info("Flash Init\r\n");
	
	QSPI_ComConfig_InitStructure.ddr_hold_half        = true;//DDR模式下数据输出延时使能
	QSPI_ComConfig_InitStructure.sioo_only_first    = false;//仅发送一次指令模块使能
}

void QUADSPI_IRQHandler(void)
{
	if(qspi_flag_get(QSPI_FLAG_TO))
	{
		qspi_flag_clear(QSPI_FLAG_TO);
		QSPI_SR_FLAG |= QSPI_FLAG_TO;
	}
	if(qspi_flag_get(QSPI_FLAG_SM))
	{
		qspi_flag_clear(QSPI_FLAG_SM);
		QSPI_SR_FLAG |= QSPI_FLAG_SM;
	}
	if(qspi_flag_get(QSPI_FLAG_FT))
	{
		if(qspi_trans.state == 1)
		{
			qspi_data32_send(*(uint32_t *)&qspi_trans.buf[qspi_trans.buf_pos]);
			qspi_trans.buf_pos += 4;
		}
		else if(qspi_trans.state == 2)
		{
			*(uint32_t *)&(qspi_trans.buf[qspi_trans.buf_pos]) = qspi_data32_recv();
			qspi_trans.buf_pos += 4;
		}
		if(qspi_trans.buf_pos >= qspi_trans.buf_len)
		{
			qspi_it_disable(QSPI_IT_FT);
		}
	}
	if(qspi_flag_get(QSPI_FLAG_TC))
	{
		qspi_flag_clear(QSPI_FLAG_TC);
		QSPI_SR_FLAG |= QSPI_FLAG_TC;
	}
	if(qspi_flag_get(QSPI_FLAG_TE))
	{
		qspi_flag_clear(QSPI_FLAG_TE);
		QSPI_SR_FLAG |= QSPI_FLAG_TE;
	}
}
