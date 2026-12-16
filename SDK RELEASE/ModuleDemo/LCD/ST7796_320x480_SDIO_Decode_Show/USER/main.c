#include "mh22xx.h"
#include "bsp_sdcard.h"
#include "sdio_test.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"

#include "malloc.h"
#include "ff.h"
#include "exfuns.h"
#include "piclib.h"
#include "math.h"

#define PICTUREAUTO            0

void uart_config(uint32_t bound);
uint8_t cmd_get(void);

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

//得到path路径下,目标文件的总个数
//path:路径
//返回值:总有效文件数
uint16_t pic_get_tnum(uint8_t *path)
{
    uint8_t res;
    uint16_t rval=0;
    DIR tdir;             //临时目录
    FILINFO tfileinfo;    //临时文件信息
    uint8_t *fn;
    res=f_opendir(&tdir,(const TCHAR*)path);     //打开目录
    tfileinfo.lfsize=_MAX_LFN*2+1;                //长文件名最大长度
    tfileinfo.lfname=mymalloc(SRAMIN,tfileinfo.lfsize);//为长文件缓存区分配内存
    if(res==FR_OK&&tfileinfo.lfname!=NULL)
    {
        while(1)//查询总的有效文件数
        {
            res=f_readdir(&tdir,&tfileinfo);               //读取目录下的一个文件
            if(res!=FR_OK||tfileinfo.fname[0]==0)break;    //错误了/到末尾了,退出
            fn=(uint8_t*)(*tfileinfo.lfname?tfileinfo.lfname:tfileinfo.fname);
            res=f_typetell(fn);
            if((res&0XF0)==0X50)//取高四位,看看是不是图片文件
            {
                rval++;//有效文件数增加1
            }
        }
    }
    return rval;
}

int main(void)
{
    uint8_t res;
    DIR picdir;             //图片目录
    FILINFO picfileinfo;//文件信息
    uint8_t *fn;               //长文件名
    uint8_t *pname;            //带路径的文件名
    uint16_t totpicnum;         //图片文件总数
    uint16_t curindex;        //图片当前索引
    uint8_t key;                //键值
    uint8_t pause=0;            //暂停标记
    uint8_t t;
    uint16_t temp;
    uint16_t *picindextbl;    //图片索引表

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

    bsp_log_info("ST7796_320x480 4Inch SDIO Decode Show Test.\n");
    bsp_log_info("+ : 显示下一张素材\n");
    bsp_log_info("- : 显示上一张素材\n");

    st7796_init();

    lcddev.id = st7796_read_id(0xD3);
    bsp_log_info("LCD ID is 0x%x\n",lcddev.id);
    lcddev.width=ST7796_LESS_PIXEL;
    lcddev.height=ST7796_MORE_PIXEL;
    lcddev.dir = 0;
    lcddev.wramcmd = CMD_SetPixel;
    lcddev.setxcmd = CMD_SetCoordinateX;
    lcddev.setycmd = CMD_SetCoordinateY;

    my_mem_init(SRAMIN);        //初始化内部内存池
    exfuns_init();                //为fatfs相关变量申请内存
    f_mount(fs[0],"0:",1);         //挂载SD卡
    f_mount(fs[1],"1:",1);         //挂载FLASH.
    POINT_COLOR=RED;

    while(f_opendir(&picdir,"0:/PICTURE"))//打开图片文件夹
    {
        bsp_log_info("PICTURE文件夹错误!\n");
        delay_ms(200);
        st7796_clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);    /* 清屏，显示全黑 */
        delay_ms(200);
    }

    totpicnum=pic_get_tnum("0:/PICTURE"); //得到总有效文件数
    while(totpicnum==NULL)//图片文件为0
    {
        bsp_log_info("没有图片文件!\n");
        delay_ms(200);
        st7796_clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);    /* 清屏，显示全黑 */
        delay_ms(200);
    }
    picfileinfo.lfsize=_MAX_LFN*2+1;                        //长文件名最大长度
    picfileinfo.lfname=mymalloc(SRAMIN,picfileinfo.lfsize);    //为长文件缓存区分配内存
    pname=mymalloc(SRAMIN,picfileinfo.lfsize);                //为带路径的文件名分配内存
    picindextbl=mymalloc(SRAMIN,2*totpicnum);                //申请2*totpicnum个字节的内存,用于存放图片索引
    while(picfileinfo.lfname==NULL||pname==NULL||picindextbl==NULL)//内存分配出错
    {
        bsp_log_info("内存分配失败!\n");
        delay_ms(200);
        st7796_clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);    /* 清屏，显示全黑 */
        delay_ms(200);
    }
    //记录索引
    res=f_opendir(&picdir,"0:/PICTURE"); //打开目录
    if(res==FR_OK)
    {
        curindex=0;//当前索引为0
        while(1)//全部查询一遍
        {
            temp=picdir.index;                                //记录当前index
            res=f_readdir(&picdir,&picfileinfo);               //读取目录下的一个文件
            if(res!=FR_OK||picfileinfo.fname[0]==0)break;    //错误了/到末尾了,退出
            fn=(uint8_t*)(*picfileinfo.lfname?picfileinfo.lfname:picfileinfo.fname);
            res=f_typetell(fn);
            if((res&0XF0)==0X50)//取高四位,看看是不是图片文件
            {
                picindextbl[curindex]=temp;//记录索引
                curindex++;
            }
        }
    }
    bsp_log_info("开始显示...\n");
    delay_ms(1500);
    piclib_init();                                        //初始化画图
    curindex=0;                                            //从0开始显示
    res=f_opendir(&picdir,(const TCHAR*)"0:/PICTURE");     //打开目录

    while(res==FR_OK)//打开成功
    {
        dir_sdi(&picdir,picindextbl[curindex]);            //改变当前目录索引
        res=f_readdir(&picdir,&picfileinfo);               //读取目录下的一个文件
        if(res!=FR_OK||picfileinfo.fname[0]==0)break;    //错误了/到末尾了,退出
        fn=(uint8_t*)(*picfileinfo.lfname?picfileinfo.lfname:picfileinfo.fname);
        strcpy((char*)pname,"0:/PICTURE/");                //复制路径(目录)
        strcat((char*)pname,(const char*)fn);              //将文件名接在后面
        st7796_clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);    /* 清屏，显示全黑 */
              GPIOA->bsrr|=1<<11;
        ai_load_picfile(pname,0,0,lcddev.width,lcddev.height,1);//显示图片
              GPIOA->brr|=1<<11;
        t=0;
        while(1)
        {
            if(PICTUREAUTO == 1)
            {
                curindex++;
                if(curindex>=totpicnum)curindex=0;//到末尾的时候,自动从头开始
                break;
            }
            else
            {
                cmd = cmd_get();

                if(cmd == '-')//上一张
                {
                    if(curindex)curindex--;
                    else curindex=totpicnum-1;
                    break;
                }
                if(cmd == '+')//下一张
                {
                    curindex++;
                    if(curindex>=totpicnum)curindex=0;//到末尾的时候,自动从头开始
                    break;
                }
            }
        }
        res=0;
    }
    myfree(SRAMIN,picfileinfo.lfname);    //释放内存
    myfree(SRAMIN,pname);                //释放内存
    myfree(SRAMIN,picindextbl);            //释放内存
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
    
    gpio_cfg.pins = GPIO_PIN_11;
    gpio_cfg.mode = GPIO_MODE_OUT_PP;
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_init(GPIOA, &gpio_cfg);
        GPIOA->brr|=1<<11;

    usart_cfg.baudrate = bound;
    usart_cfg.word_len = USART_WORD_LEN_8B;
    usart_cfg.stop_bits = USART_STOP_BITS_1;
    usart_cfg.parity = USART_PARITY_NONE;
    usart_cfg.flow_ctrl = USART_FLOW_NONE;
    usart_cfg.mode = USART_MODE_TX_RX;

    usart_init(USART_TEST, &usart_cfg);
    usart_enable(USART_TEST);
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

