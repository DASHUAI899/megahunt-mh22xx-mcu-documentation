#include "mh22xx.h"
#include <stdio.h>
#include "bsp_sdcard.h"
#include "sdio_test.h"
#include "bsp_delay.h"
#include "bsp_log.h"
#include "ff.h"

void uart_config(uint32_t bound);
uint8_t cmd_get(void);
void test_list_show(void);
void card_info_show(void);
void sd_info_show(void);
void fatfs_test(void);
void fatfs_big_data_test(void);
void write_file_test(void);
void dir_create_test(void);
void dir_file_delete_test(void);
void root_dir_view(void);

extern uint32_t CSD_Tab[4], CID_Tab[4];

/**
定义FATFS需要的变量
*/
FATFS fs;                       //FATFS文件系统对象
FIL fnew;                       //文件对象
FRESULT res_sd;                //文件操作结果
UINT fnum;                       //文件成功读写数量
BYTE ReadBuffer[1024]={0};     //读缓冲
BYTE WriteBuffer[] =  "MEGAHUNT兆讯恒达微电子，新建文件系统测试文件\n";       //写缓冲区

/**
用于测试读写速度
**/
#define TEST_FILE_LEN    (2*1024*1024)    //用于测试的文件长度
#define    BUF_SIZE            (4*1024)    //每次读写SD的最大数据长度
uint8_t TestBuf[BUF_SIZE];

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "mh22xx.h"

usart_reg_t* USART_TEST = USART1;

void uart_config(uint32_t bound);

void rcc_clk_config(void)
{
    rcc_deinit();

    rcc_hse_enable();
    while(rcc_flag_get(RCC_FLAG_HSERDY) == false);
    
    rcc_pll_disable();
    
    flash_latency_set(FLASH_LATENCY_2);
    
    rcc_pll_config(RCC_PLL_SRC_HSE_DIV1,RCC_PLL_MUL_27);
    
    rcc_pll_enable();
    while(rcc_flag_get(RCC_FLAG_PLLRDY) == false);
    
    rcc_sysclk_select(RCC_SYSCLK_PLL);
    
    rcc_hclk_div_set(RCC_HCLK_DIV1);
    rcc_pclk1_div_set(RCC_PCLK_DIV2);
    rcc_pclk2_div_set(RCC_PCLK_DIV1);
    
    rcc_lsi_enable();
    while(rcc_flag_get(RCC_FLAG_LSIRDY) == false);
    rcc_hsi_enable();
    while(rcc_flag_get(RCC_FLAG_HSIRDY) == false);
}

int main(void)
{    
    uint8_t cmd = 0;
    rcc_clocks_t clocks;
    
    rcc_clk_config();
    rcc_ahb_clock_enable(RCC_AHB_CRC);
    delay_init();
    uart_config(115200);
    rcc_clocks_get(&clocks);
    
    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK1: %3.1fMhz, PCLK2: %3.1fMhz, ADCCLK: %3.1fMhz\n", \
    (float)clocks.sysclk/1000000, (float)clocks.hclk/1000000, \
    (float)clocks.pclk1/1000000, (float)clocks.pclk2 / 1000000, (float)clocks.adcclk / 1000000);
    
    bsp_log_info("SDIO SD Card Fatfs Test.\n");
    test_list_show();

    while(1)
    {
        cmd = cmd_get();
        switch(cmd)
        {
            case '1':
            {
                bsp_log_info("1.--->>>fatfs_test\r\n");
                fatfs_test();
                test_list_show();
                break;
            }
            case '2':
            {
                bsp_log_info("1.--->>>fatfs_big_data_test\r\n");
                fatfs_big_data_test();
                test_list_show();
                break;
            }            
            case '3':
            {
                bsp_log_info("3.--->>>root_dir_view\r\n");
                root_dir_view();
                test_list_show();
                break;
            }
            case '4':
            {
                bsp_log_info("4.--->>>dir_create_test\r\n");
                dir_create_test();
                test_list_show();
                break;
            }
            case '5':
            {
                bsp_log_info("5.--->>>dir_file_delete_test\r\n");
                dir_file_delete_test();
                test_list_show();
                break;
            }
        }
    }
}

void test_list_show(void)
{
    bsp_log_info("/***************************SD Card Test*******************************/\n");
    bsp_log_info("==========================List==========================\n");
    bsp_log_info("1: 创建一个新文件(FatFs读写测试文件.txt),进行读写测试\n");
    bsp_log_info("2: 大数据量读写(FatFs读写测试文件.txt),进行读写测试\n");
    bsp_log_info("3: 显示SD Card 根目录下的文件测试\n");
    bsp_log_info("4: 创建目录(/Dir1,/Dir1/Die1_1,/Dir2)\n");
    bsp_log_info("5: 删除文件和目录(/Dir1,/Dir1/Dir1_1,/Dir2,FatFs读写测试文件.txt)\n");
    bsp_log_info("****************************************************************************/\n");
}

void sd_info_show(void)
{
    const bsp_sdcard_info_t *info = bsp_sdcard_info_get();
    bsp_log_info("/***************************SD Info Show*******************************/\n");
    bsp_log_info("SD Card Type      : %u\n", (unsigned int)info->type);
    bsp_log_info("SD Card Capacity  : %llu Byte\n", (unsigned long long)info->capacity_bytes);
    bsp_log_info("SD Card BlockSize : %u Byte\n", (unsigned int)info->block_size);
}

uint8_t cmd_get(void)
{
    uint8_t tmp = 0;

    if(usart_flag_get(USART1,USART_FLAG_RXNE))
    {
        tmp = usart_data_recv(USART1);
    }
    return tmp;
}

 void uart_config(uint32_t bound)
{
    gpio_cfg_t gpio_cfg;
    usart_cfg_t usart_cfg;

    rcc_apb2_clock_enable(RCC_APB2_USART1);
    rcc_apb2_clock_enable(RCC_APB2_GPIOA);

    gpio_cfg.pins = GPIO_PIN_9; 
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_cfg.mode = GPIO_MODE_AF_PP;    
    gpio_init(GPIOA, &gpio_cfg);

    gpio_cfg.pins = GPIO_PIN_10;
    gpio_cfg.mode = GPIO_MODE_IN_FLOATING;
    gpio_init(GPIOA, &gpio_cfg);
    
    usart_cfg.baudrate = bound;
    usart_cfg.word_len = USART_WORD_LEN_8B;
    usart_cfg.stop_bits = USART_STOP_BITS_1;
    usart_cfg.parity = USART_PARITY_NONE;
    usart_cfg.flow_ctrl = USART_FLOW_NONE;
    usart_cfg.mode = USART_MODE_TX_RX;

    usart_init(USART_TEST, &usart_cfg);
    usart_enable(USART_TEST);
}

void fatfs_big_data_test(void)
{
    uint32_t i;
    
    res_sd = f_mount(&fs,"0:",1);
    
    /***************************文件系统测试 --->>> 大数据写测试*********************/
    bsp_log_info("\n文件系统测 --->>> 写测试\n");
    res_sd = f_open(&fnew, "0:FatFs读写测试文件.txt",FA_OPEN_ALWAYS | FA_WRITE | FA_READ );
    if ( res_sd == FR_OK )
    {
        bsp_log_info("打开/创建 FatFs读写测试文件.txt 成功, 向文件中写入数据\r\n");
  
        for(i = 0; i < 0xFFFFF; i++)
        {
            res_sd=f_write(&fnew,WriteBuffer,sizeof(WriteBuffer),&fnum);
            if((i%0x8FFF) == 0)
            {
                bsp_log_info("......\n");
            }
        }
        if(res_sd==FR_OK)
        {
            bsp_log_info("文件写入成功\n");
        }
        else
        {
            bsp_log_info("文件写入失败 (%d)\n",res_sd);
        }    
        f_close(&fnew);
    }
    else
    {    
        bsp_log_info("打开/创建 文件失败\r\n");
    }        
}

void fatfs_test(void)
{    
    res_sd = f_mount(&fs,"0:",1);
    
    /***************************格式化测试**************************/
    bsp_log_info("\n格式化测试\n");
    if(res_sd == FR_NO_FILESYSTEM)
    {
        bsp_log_info("SD 卡没有文件系统, 即将进行格式化\r\n");
    
        res_sd=f_mkfs("0:",0,0);                            

        if(res_sd == FR_OK)
        {
            bsp_log_info("SD 卡成功挂载文件系统\r\n");
            res_sd = f_mount(NULL,"0:",1);            
            res_sd = f_mount(&fs,"0:",1);
        }
        else
        {
            bsp_log_info("SD 卡格式化失败\r\n");
            while(1);
        }
    }
    else if(res_sd!=FR_OK)
    {
        bsp_log_info("SD 卡挂载失败 (%d), 可能是SD卡初始化失败\r\n",res_sd);
        while(1);
    }
    else
    {
        bsp_log_info("文件系统挂载成, 可以进行读写测试\r\n");
    }
    
    sd_info_show();
    /***************************文件系统测试 --->>> 写测试*********************/
    bsp_log_info("\n文件系统测 --->>> 写测试\n");
    res_sd = f_open(&fnew, "0:FatFs读写测试文件.txt",FA_OPEN_ALWAYS | FA_WRITE | FA_READ );
    if ( res_sd == FR_OK )
    {
        bsp_log_info("打开/创建 FatFs读写测试文件.txt 成功, 向文件中写入数据\r\n");
  
        res_sd=f_write(&fnew,WriteBuffer,sizeof(WriteBuffer),&fnum);

        if(res_sd==FR_OK)
        {
            bsp_log_info("文件写入成功, 写入字节数：%d 写入的数据为: \n%s\r\n",fnum,WriteBuffer);
        }
        else
        {
            bsp_log_info("文件写入失败 (%d)\n",res_sd);
        }    
        f_close(&fnew);
    }
    else
    {    
        bsp_log_info("打开/创建 文件失败\r\n");
    }    
    
    /*************************文件系统测试 --->>> 读测试**************************/
    bsp_log_info("\n文件系统测 --->>> 读测试\n");
    res_sd = f_open(&fnew, "0:FatFs读写测试文件.txt", FA_OPEN_ALWAYS | FA_READ);            
    if(res_sd == FR_OK)
    {
        bsp_log_info("打开文件成功\r\n");
        res_sd = f_read(&fnew, ReadBuffer, sizeof(ReadBuffer), &fnum);
        if(res_sd==FR_OK)
        {
            bsp_log_info("文件读取成功. 读取的字节数:%d 读取的数据为: \n%s\r\n",fnum,ReadBuffer);
        }
        else
        {
            bsp_log_info("文件读取失败 (%d)\n",res_sd);
        }        
    }
    else
    {
        bsp_log_info("文件打开失败\n");
    }

    f_close(&fnew);    
  
    f_mount(NULL,"0:",1);
}


void dir_create_test(void)
{
    res_sd = f_mount(&fs,"0:",1);
    if(res_sd != FR_OK)
    {
        bsp_log_info("挂载文件系统失败 (%d)\r\n",res_sd);
    }    
    
    res_sd = f_mkdir("/Dir1");
    if(res_sd == FR_OK)
    {
        bsp_log_info("f_mkdir Dir1 OK\r\n");
    }
    else if(res_sd == FR_EXIST)
    {
        bsp_log_info("Dir1 目标已存在(%d)\r\n",res_sd);
    }    
    else
    {
        bsp_log_info("f_mkdir Dir1 失败(%d)\r\n",res_sd);
        return;
    }
    
    res_sd = f_mkdir("/Dir2");
    if(res_sd == FR_OK)
    {
        bsp_log_info("f_mkdir Dir2 OK\r\n");
    }
    else if(res_sd == FR_EXIST)
    {
        bsp_log_info("Dir2 目标已存在(%d)\r\n",res_sd);
    }    
    else
    {
        bsp_log_info("f_mkdir Dir2 失败 (%d)\r\n",res_sd);
        return;
    }    
    
    res_sd = f_mkdir("/Dir1/Dir1_1");
    if(res_sd == FR_OK)
    {
        bsp_log_info("f_mkdir Dir1_1 OK\r\n");
    }
    else if(res_sd == FR_EXIST)
    {
        bsp_log_info("Dir1_1 目标已存在(%d)\r\n",res_sd);
    }    
    else
    {
        bsp_log_info("f_mkdir Dir1_1 失败 (%d)\r\n",res_sd);
        return;
    }    
        
    f_mount(NULL,"0:",1);
}

void dir_file_delete_test(void)
{
    res_sd = f_mount(&fs,"0:",1);
    if(res_sd != FR_OK)
    {
        bsp_log_info("挂载文件系统失败 (%d)\r\n",res_sd);
    }        
    
    res_sd = f_unlink("/Dir1/Dir1_1");
    if(res_sd == FR_OK)
    {
        bsp_log_info("删除子目录/Dir1/Dir1_1成功\r\n");
    }
    else if((res_sd == FR_NO_FILE)||(res_sd == FR_NO_PATH))
    {
        bsp_log_info("没有发现文件或目录: %s\r\n","/Dir1/Dir1_1");
    }
    else
    {
        bsp_log_info("删除子目录/Dir1/Dir1_1失败(错误代码 = %d) 文件只读或者目录非空\r\n",res_sd);
    }
    
    res_sd = f_unlink("/Dir1");
    if(res_sd == FR_OK)
    {
        bsp_log_info("删除目录/Dir1成功\r\n");
    }
    else if((res_sd == FR_NO_FILE)||(res_sd == FR_NO_PATH))
    {
        bsp_log_info("没有发现文件或者目录 : %s\r\n","/Dir1");
    }
    else
    {
        bsp_log_info("删除子目录/Dir1/Dir1_1失败(错误代码 = %d) 文件只读或者目录非空\r\n",res_sd);
    }    
    
    res_sd = f_unlink("/Dir2");
    if(res_sd == FR_OK)
    {
        bsp_log_info("删除/Dir2成功\r\n");
    }
    else if((res_sd == FR_NO_FILE)||(res_sd == FR_NO_PATH))
    {
        bsp_log_info("没有发现文件或目录 : %s\r\n","/Dir2");
    }
    else
    {
        bsp_log_info("删除子目录/Dir1/Dir1_1失败(错误代码 = %d) 文件只读或者目录非空\r\n",res_sd);
    }    
    
    res_sd = f_unlink("FatFs读写测试文件.txt");
    if(res_sd == FR_OK)
    {
        bsp_log_info("删除FatFs读写测试文件.txt成功\r\n");
    }
    else if((res_sd == FR_NO_FILE)||(res_sd == FR_NO_PATH))
    {
        bsp_log_info("没有发现文件或目录 : %s\r\n","/FatFs读写测试文件.txt");
    }
    else
    {
        bsp_log_info("删除FatFs读写测试文件.txt失败(错误代码 = %d) 文件只读或者目录非空\r\n",res_sd);
    }    

//    res_sd = f_unlink("write_file_test????.txt");
//    if(res_sd == FR_OK)
//    {
//        DEBUG("??write_file_test????.txt??\r\n");
//    }
//    else if((res_sd == FR_NO_FILE)||(res_sd == FR_NO_PATH))
//    {
//        DEBUG("????????? : %s\r\n","/write_file_test????.txt");
//    }
//    else
//    {
//        DEBUG("??write_file_test??????(???? = %d) ??????????\r\n",res_sd);
//    }    
//    
//    f_mount(NULL,"0:",1);    
}

void root_dir_view(void)
{
    DIR dirinf;
    FILINFO fileinf;
    uint32_t cnt = 0;
    char name[256];
    
    res_sd = f_mount(&fs,"0:",1);
    if(res_sd != FR_OK)
    {
        bsp_log_info("挂载文件系统失败 (%d)\r\n",res_sd);
    }    
    
    res_sd = f_opendir(&dirinf,"/");
    if(res_sd != FR_OK)
    {
        bsp_log_info("打开根目录失败 (%d)\r\n",res_sd);
        return;
    }
    
    fileinf.lfname = name;
    fileinf.lfsize = 256;
    
    bsp_log_info("属性        |    文件大小    |    短文件名    |    长文件名\r\n");
    for(cnt =0; ;cnt++)
    {
        res_sd = f_readdir(&dirinf,&fileinf);
        if(res_sd != FR_OK || fileinf.fname[0] == 0)
        {
            break;
        }
        
        if(fileinf.fname[0] == '.')
        {
            continue;
        }
        
        if(fileinf.fattrib & AM_DIR)
        {
            bsp_log_info("(0x%02d)目录",fileinf.fattrib);
        }
        else
        {
            bsp_log_info("(0x%02d)属性",fileinf.fattrib);
        }
        
        bsp_log_info("%10d    ",fileinf.fsize);
        bsp_log_info("    %s |",fileinf.fname);
        bsp_log_info("    %s\r\n",(char *)fileinf.lfname);
    }
    
    f_mount(NULL,"0:",1);
}

int uart_putc (int ch)
{
    while(!usart_flag_get(USART_TEST,USART_FLAG_TC));
    usart_data_send(USART_TEST, (uint8_t) ch);

    return ch;
}

int fputc(int c, FILE *f)
{
    /* Place your implementation of fputc here */
    /* e.g. write a character to the USART */
    if (c == '\n')
    {
        uart_putc('\r');
    }
    return (uart_putc(c));
}

