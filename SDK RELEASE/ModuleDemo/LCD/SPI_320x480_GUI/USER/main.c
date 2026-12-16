#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh22xx.h"
#include "bsp_lcd_spi.h"
#include "User_Inc.h"
#include "lv_port_disp_template.h"
#include "lvgl.h"

usart_reg_t* USART_TEST = USART1;
uint16_t DMA_ADC_Value[1];
void uart_config(uint32_t bound);
void rcc_clk_config(void);
void gpio_config(void);
void adc_config(void);
int main(void)
{
    rcc_clocks_t clocks;
    uint16_t bar_Value=0;

    rcc_clk_config();
    delay_init();
    gpio_config();
    rcc_clocks_get(&clocks);
    tim_config();
    st7796_init();
    lv_init();
    lv_port_disp_init();
    adc_config();

    lv_obj_t* arc = lv_arc_create(lv_scr_act());
    lv_arc_set_range(arc, 0, 4095);  /* 设置arc 的范围 */
    lv_arc_set_value(arc, 0);      /* 设置arc 的值 */
    lv_obj_set_size(arc, 100, 100);
    lv_obj_align_to(arc, NULL, LV_ALIGN_CENTER, 0, 0);

    lv_obj_t* label = lv_label_create(lv_scr_act());
    lv_label_set_text_fmt(label, "PB0=%d", 0);  // 显示数字
    lv_obj_center(label);

    lv_obj_t* bar = lv_bar_create(lv_scr_act());
    lv_bar_set_range(bar, 0, 100);
    lv_bar_set_value(bar, 50, LV_ANIM_ON);
    lv_obj_set_size(bar, 200, 20);
    lv_obj_align(bar, NULL, LV_ALIGN_CENTER, 0);

    lv_obj_t* button = lv_btn_create(lv_scr_act());
    lv_obj_set_size(button,100, 50);
    lv_obj_align(button, NULL, 10, 50);

    lv_obj_t* checkbox = lv_checkbox_create(lv_scr_act());
    lv_checkbox_set_text(checkbox, "Check");
    lv_obj_set_size(checkbox, 100, 50);
    lv_obj_align(checkbox, NULL, 10, 120);
    lv_obj_add_state(checkbox, true);

    lv_obj_t* sw = lv_switch_create(lv_scr_act());
    lv_obj_set_size(sw, 100, 50);
    lv_obj_align(sw, NULL, 10, 150);
    lv_obj_add_state(sw, true);


    // 屏幕大小
    const int screen_width = 200;
    const int screen_height = 200;

// 坐标原点 (起点设置为屏幕左下角)
    const int origin_x = 0;  // 原点 X 偏移
    const int origin_y = screen_height - 40;  // 原点 Y 偏移

// 创建主屏幕
    lv_obj_t* scr = lv_scr_act();

// 横轴 X
    static lv_point_t x_axis_points[] = {
        {origin_x, origin_y},
        {screen_width - 10, origin_y}  // 横轴到右边界
    };
    lv_obj_t* x_axis = lv_line_create(scr);
    lv_line_set_points(x_axis, x_axis_points, 2);
    lv_obj_align(x_axis, LV_ALIGN_TOP_LEFT, 30, 280);

// 纵轴 Y
    static lv_point_t y_axis_points[] = {
        {origin_x, 10},
        {origin_x, origin_y}  // 纵轴到顶部
    };
    lv_obj_t* y_axis = lv_line_create(scr);
    lv_line_set_points(y_axis, y_axis_points, 2);
    lv_obj_align(y_axis, LV_ALIGN_TOP_LEFT, 30, 280);

// 设置线条样式
    static lv_style_t axis_style;
    lv_style_init(&axis_style);
    lv_style_set_line_width(&axis_style, 2);           // 轴线宽度
    lv_style_set_line_color(&axis_style, lv_color_black());  // 轴线颜色
    lv_obj_add_style(x_axis, &axis_style, LV_PART_MAIN);
    lv_obj_add_style(y_axis, &axis_style, LV_PART_MAIN);


// 折线图数据点（基于原点的相对坐标）
    lv_point_t line_points[] = {
        {origin_x + 10, origin_y - 10},   // 第1个点 (50, 50)
        {origin_x + 50, origin_y - 30},  // 第2个点 (90, 30)
        {origin_x + 90, origin_y - 70},  // 第3个点 (130, 70)
        {origin_x + 130, origin_y - 50}, // 第4个点 (170, 50)
        {origin_x + 170, origin_y - 90},  // 第5个点 (210, 90)
        {origin_x + 200, origin_y - 90}  // 第6个点 (210, 90)
    };

// 创建线条对象
    lv_obj_t* line1 = lv_line_create(lv_scr_act());
    lv_line_set_points(line1, line_points, 5);  // 设置点的数组和数量

// 设置线条样式
    static lv_style_t line_style;
    lv_style_init(&line_style);
    lv_style_set_line_width(&line_style, 3);              // 线宽
    lv_style_set_line_rounded(&line_style, false);        // 线条端点是否圆角
    lv_obj_add_style(line1, &line_style, LV_PART_MAIN);

// 让折线与坐标系对齐
    lv_obj_align(line1, LV_ALIGN_TOP_LEFT, 30, 280);



    while(1)
    {
        lv_arc_set_value(arc, DMA_ADC_Value[0]);      /* 设置arc 的值 */
        lv_label_set_text_fmt(label, "PB0=%d", DMA_ADC_Value[0]);  // 显示数字
        lv_bar_set_value(bar, bar_Value, LV_ANIM_ON);
        if (bar_Value < 100)
        {
            bar_Value++;

        }
        else {
            bar_Value = 0;
        }
        if(bar_Value>50)
        {
            lv_obj_add_state(sw, LV_STATE_CHECKED);
            lv_obj_add_state(checkbox, LV_STATE_CHECKED);
        } else {
            lv_obj_clear_state(sw, LV_STATE_CHECKED);
            lv_obj_clear_state(checkbox, LV_STATE_CHECKED);

        }

        lv_task_handler();
        delay_ms(10);
    }
}

void dma_config(void)
{
    
    dma_cfg_t dma_cfg;

    rcc_ahb_clock_enable(RCC_AHB_DMA1);
    dma_deinit(DMA1_CHANNEL1);
    dma_cfg.periph_addr = (uint32_t)&ADC1->dr;
    dma_cfg.mem_addr = (uint32_t)DMA_ADC_Value;
    dma_cfg.dir = DMA_DIR_PERIPH_TO_MEM;
    dma_cfg.buffer_size = 1;
    dma_cfg.periph_inc = false;
    dma_cfg.mem_inc = true;
    dma_cfg.periph_size = DMA_DATA_SIZE_HALF;
    dma_cfg.mem_size = DMA_DATA_SIZE_HALF;
    dma_cfg.mode = DMA_MODE_CIRCULAR;
    dma_cfg.priority = DMA_PRIO_HIGH;
    dma_cfg.mem_to_mem = false;
    dma_init(DMA1_CHANNEL1,&dma_cfg);
    dma_enable(DMA1_CHANNEL1);
    adc_dma_enable(ADC1);
}
void adc_config(void)
{
    uint32_t i;
    adc_cfg_t adc_cfg;
    gpio_cfg_t gpio_cfg;

    rcc_apb2_clock_enable(RCC_APB2_GPIOB | RCC_APB2_ADC1);

    gpio_cfg.pins =GPIO_PIN_0;
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_cfg.mode = GPIO_MODE_AIN;
    gpio_init(GPIOB, &gpio_cfg);

    rcc_adcclk_div_set(RCC_ADCCLK_DIV8);
    adc_deinit(ADC1);

    adc_cfg.mode = ADC_MODE_INDEPENDENT;
    adc_cfg.scan_mode = true;
    adc_cfg.continuous_mode = true;
    adc_cfg.ext_trig = ADC_EXT_TRIG_NONE;
    adc_cfg.data_align = ADC_ALIGN_RIGHT;
    adc_cfg.nbr_of_channel = 1;
    adc_init(ADC1, &adc_cfg);

    adc_regular_channel_config(ADC1, ADC_CH_8, ADC_RANK_1, ADC_SAMPLETIME_239_5);

    adc_sw_start(ADC1);

    adc_enable(ADC1);

    adc_calibration_reset(ADC1);
    while(adc_calibration_reset_busy(ADC1));
    adc_calibration_start(ADC1);
    while(adc_calibration_busy(ADC1));

    dma_config();
    adc_sw_start(ADC1);
}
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
void gpio_config(void)
{
    gpio_cfg_t gpio_cfg;
    rcc_apb2_clock_enable(RCC_APB2_GPIOA);

    gpio_cfg.pins = GPIO_PIN_11;
    gpio_cfg.speed = GPIO_SPEED_50MHZ;
    gpio_cfg.mode = GPIO_MODE_OUT_PP;
    gpio_init(GPIOA, &gpio_cfg);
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

