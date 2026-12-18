/*
 * File:   UART.c
 * Author: dinesh
 *
 * Created on 18 April, 2026, 11:22 AM
 */


#include "UART.h"

void init_uart(void)
{
    TRISC6 = 0;
    TRISC7 = 1;
    
    //TXSTA
    TXEN = 1;
    SYNC = 0;
    BRGH = 1;
    
    //RXSTA
    CREN = 1;
    SPEN = 1;
    
    //BAUDCON
    ABDEN = 0;
    WUE = 0; //WAKE-UP ENABLE
    BRG16 = 0;
    
    
    SPBRG = 129; //9600 BAUDRATE 
}

void putchar(unsigned char ch)
{
    while(!TXIF);
    TXREG = ch;
}

void puts(unsigned char *data)
{
    while(!TXIF);
    
    while(*data != '\0')
    {
        putchar(*data);
        data++;
    }
        
}

unsigned char getchar(void)
{
    if (OERR)
    {
        CREN = 0;
        CREN = 1;
    }

    while (!RCIF);

    return RCREG;
}
