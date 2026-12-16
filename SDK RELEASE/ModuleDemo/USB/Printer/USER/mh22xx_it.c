#include "mh22xx_it.h"
#include "usb_board.h"
#include "tusb.h"

void SysTick_Handler(void)
{
    usb_board_tick();
}

void USB_HP_CAN1_TX_IRQHandler(void)
{
    tusb_int_handler(USB_RHPORT, true);
}

void USB_LP_CAN1_RX0_IRQHandler(void)
{
    tusb_int_handler(USB_RHPORT, true);
}
