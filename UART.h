/* 
 * File:   UART.h
 * Author: dinesh
 *
 * Created on 18 April, 2026, 11:21 AM
 */

#ifndef UART_H
#define	UART_H

#include <xc.h>

void init_uart(void);


void putchar(unsigned char ch);
void puts(unsigned char *data);

unsigned char getchar(void);


#endif	/* UART_H */

