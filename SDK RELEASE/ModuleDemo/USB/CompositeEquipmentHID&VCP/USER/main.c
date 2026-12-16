#include "usb_app.h"
#include "mh22xx.h"
#include "tusb.h"

#define HID_GPIO_CLOCKS RCC_APB2_GPIOA
#define HID_ADC_PORT             GPIOA
#define HID_ADC_PIN              GPIO_PIN_4
#define HID_ADC_CHANNEL ADC_CH_4
#define HID_KEY1_PORT            GPIOA
#define HID_KEY1_PIN             GPIO_PIN_5
#define HID_KEY2_PORT            GPIOA
#define HID_KEY2_PIN             GPIO_PIN_6
#define HID_LED1_PORT            GPIOA
#define HID_LED1_PIN             GPIO_PIN_0
#define HID_LED2_PORT            GPIOA
#define HID_LED2_PIN             GPIO_PIN_1
#define HID_LED3_PORT            GPIOA
#define HID_LED3_PIN             GPIO_PIN_2
#define HID_LED4_PORT            GPIOA
#define HID_LED4_PIN             GPIO_PIN_3

static volatile uint16_t adc_value;
static uint8_t inputs[3] = { 0xff, 0xff, 0xff };
static uint8_t leds[4];
static const struct {
    gpio_reg_t *port;
    uint16_t pin;
} led_pins[] = {
    { HID_LED1_PORT, HID_LED1_PIN },
    { HID_LED2_PORT, HID_LED2_PIN },
    { HID_LED3_PORT, HID_LED3_PIN },
    { HID_LED4_PORT, HID_LED4_PIN },
};
static uint8_t pending[64];
static uint32_t rx_size;
static uint32_t rx_offset;

static void board_inputs_init(void)
{
    gpio_cfg_t gpio = {
        .pins = HID_ADC_PIN,
        .speed = GPIO_SPEED_50MHZ,
        .mode = GPIO_MODE_AIN,
    };
    rcc_apb2_clock_enable(HID_GPIO_CLOCKS);
    gpio_init(HID_ADC_PORT, &gpio);

    gpio.mode = GPIO_MODE_IN_FLOATING;
    gpio.pins = HID_KEY1_PIN;
    gpio_init(HID_KEY1_PORT, &gpio);
    gpio.pins = HID_KEY2_PIN;
    gpio_init(HID_KEY2_PORT, &gpio);

    gpio.mode = GPIO_MODE_OUT_PP;
    for (unsigned i = 0; i < TU_ARRAY_SIZE(led_pins); ++i) {
        gpio.pins = led_pins[i].pin;
        gpio_init(led_pins[i].port, &gpio);
        gpio_pin_set(led_pins[i].port, led_pins[i].pin);
    }

    rcc_ahb_clock_enable(RCC_AHB_DMA1);
    rcc_apb2_clock_enable(RCC_APB2_ADC1);
    const dma_cfg_t dma = {
        .periph_addr = (uint32_t)&ADC1->dr,
        .mem_addr = (uint32_t)&adc_value,
        .dir = DMA_DIR_PERIPH_TO_MEM,
        .buffer_size = 1,
        .periph_size = DMA_DATA_SIZE_HALF,
        .mem_size = DMA_DATA_SIZE_HALF,
        .mode = DMA_MODE_CIRCULAR,
        .priority = DMA_PRIO_HIGH,
    };
    dma_deinit(DMA1_CHANNEL1);
    dma_init(DMA1_CHANNEL1, &dma);
    dma_enable(DMA1_CHANNEL1);

    const adc_cfg_t adc = {
        .mode = ADC_MODE_INDEPENDENT,
        .continuous_mode = true,
        .ext_trig = ADC_EXT_TRIG_NONE,
        .data_align = ADC_ALIGN_RIGHT,
        .nbr_of_channel = 1,
    };
    adc_init(ADC1, &adc);
    adc_regular_channel_config(ADC1, HID_ADC_CHANNEL, ADC_RANK_1, ADC_SAMPLETIME_55_5);
    adc_dma_enable(ADC1);
    adc_enable(ADC1);
    adc_calibration_reset(ADC1);
    while (adc_calibration_reset_busy(ADC1)) {}
    adc_calibration_start(ADC1);
    while (adc_calibration_busy(ADC1)) {}
    adc_sw_start(ADC1);
}

static void composite_task(void)
{
    if (!tud_mounted()) {
        rx_size = rx_offset = 0;
        memset(inputs, 0xff, sizeof(inputs));
        return;
    }
    if (rx_size == rx_offset) {
        rx_offset = 0;
        rx_size = tud_cdc_read(pending, sizeof(pending));
    }
    if (rx_offset < rx_size) {
        rx_offset += tud_cdc_write(pending + rx_offset, rx_size - rx_offset);
        tud_cdc_write_flush();
    }
    if (tud_hid_ready()) {
        const uint8_t sample[] = {
            gpio_pin_read(HID_KEY1_PORT, HID_KEY1_PIN) == 0,
            gpio_pin_read(HID_KEY2_PORT, HID_KEY2_PIN) == 0,
            (uint8_t)(adc_value >> 4),
        };
        for (uint8_t i = 0; i < TU_ARRAY_SIZE(sample); ++i) {
            const int delta = (int)sample[i] - inputs[i];
            if ((i < 2 && delta != 0) || (i == 2 && (delta > 4 || delta < -4))) {
                if (tud_hid_report(5 + i, &sample[i], 1)) {
                    inputs[i] = sample[i];
                }
                break;
            }
        }
    }
}

uint16_t tud_hid_get_report_cb(uint8_t instance, uint8_t id, hid_report_type_t type,
                               uint8_t *data, uint16_t length)
{
    (void)instance;
    (void)type;
    if (!length || id < 1 || id > 7) {
        return 0;
    }
    *data = id <= 4 ? leds[id - 1] : inputs[id - 5];
    return 1;
}

void tud_hid_set_report_cb(uint8_t instance, uint8_t id, hid_report_type_t type,
                           const uint8_t *data, uint16_t length)
{
    (void)instance;
    (void)type;
    if (id == 0 && length >= 2) {
        id = *data++;
        --length;
    }
    if (id >= 1 && id <= 4 && length) {
        const unsigned index = id - 1;
        leds[index] = *data != 0;
        if (leds[index]) {
            gpio_pin_reset(led_pins[index].port, led_pins[index].pin);
        } else {
            gpio_pin_set(led_pins[index].port, led_pins[index].pin);
        }
    }
}

int main(void)
{
    const tusb_rhport_init_t usb = {
        .role = TUSB_ROLE_DEVICE,
        .speed = USB_HIGH_SPEED ? TUSB_SPEED_HIGH : TUSB_SPEED_FULL,
    };

    if (!usb_board_init() || !tusb_init(USB_RHPORT, &usb)) {
        while (1) {}
    }

    board_inputs_init();

    while (1) {
        tud_task();
        composite_task();
    }
}
