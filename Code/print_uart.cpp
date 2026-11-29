/*
 * print_uart.cpp
 *
 *  Created on: November 26, 2026
 *      Author: Kitebuilder
 */

#include <stdarg.h>
#include "usbd_cdc_if.h"
#include "print_uart.h"

 /**
  * @brief Outputs string with parameters like printf does
  * @param 
  *        format, ... : string with a variable number of parameters
  * @retval None
  */
void Print_UART::print_uart(const char *__restrict format, ...)
{
    va_list args;
    va_start(args, format);
    vsprintf(uart_tx_buf, format, args);
    uint32_t timeout = 10;
    while (CDC_Transmit_FS((uint8_t *)uart_tx_buf, strlen(uart_tx_buf)) == USBD_BUSY && timeout != 0)
    {
        // Wait for USB IN transfer to complete
        HAL_Delay(1);
        --timeout;
    }    
    va_end(args);
}