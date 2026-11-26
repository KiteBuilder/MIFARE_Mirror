/*
 * Print_UART.h
 *
 *  Created on: November 26, 2026
 *      Author: Kitebuilder
 */

#ifndef PRINT_UART_H_
#define PRINT_UART_H_

class Print_UART
{
    #define UART_BUF_SIZE   256
    char uart_tx_buf[UART_BUF_SIZE];
public :
    void print_uart(const char *__restrict format, ...);

    Print_UART() = default;
    ~Print_UART() = default;
};

#endif //PRIN_UART_H_