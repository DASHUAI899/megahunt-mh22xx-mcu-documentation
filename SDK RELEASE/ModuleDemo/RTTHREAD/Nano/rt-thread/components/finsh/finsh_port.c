/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 */

#include <rthw.h>
#include <rtconfig.h>

#ifndef RT_USING_FINSH
#error Please uncomment the line <#include "finsh_config.h"> in the rtconfig.h 
#endif

#ifdef RT_USING_FINSH

#include "mh22xx.h"
RT_WEAK char rt_hw_console_getchar(void)
{
    /* Note: the initial value of ch must < 0 */
    int ch = -1;

    if (usart_flag_get(USART1,USART_FLAG_RXNE))
    {
        ch = (int)usart_data_recv(USART1);
		usart_flag_clear(USART1, USART_FLAG_RXNE);
    }
    else
    {
        if(usart_flag_get(USART1, USART_FLAG_ORE))
        {
            usart_flag_clear(USART1, USART_FLAG_ORE);
        }
        rt_thread_mdelay(10);
    }
    return ch;
}

#endif /* RT_USING_FINSH */

