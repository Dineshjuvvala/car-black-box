/*
 * File:   eeprom.c
 * Author: dinesh
 *
 * Created on 18 April, 2026, 12:17 PM
 */


#include "eeprom.h"
#include "I2C.h"

unsigned char index = 0;
unsigned char count = 0;

//void EEPROM_Write(unsigned char address, unsigned char data)
//{
//    EEADR = address;     // Load address
//    EEDATA = data;       // Load data
//
//    EEPGD = 0;           // Select data EEPROM
//    CFGS  = 0;
//
//    WREN = 1;            // Enable write
//    GIE  = 0;            // Disable interrupts
//
//    EECON2 = 0x55;       // Unlock sequence
//    EECON2 = 0xAA;
//
//    WR = 1;              // Start write
//
//    while(WR);           // Wait for completion
//
//    GIE = 1;             // Enable interrupts
//    WREN = 0;            // Disable write
//}
//
//unsigned char EEPROM_Read(unsigned char address)
//{
//    EEADR = address;     // Load address
//
//    EEPGD = 0;           // Select data EEPROM
//    CFGS  = 0;
//
//    RD = 1;              // Start read
//
//    return EEDATA;       // Return data
//}


void write_external_eeprom(unsigned char address, unsigned char data)
{
    i2c_start();
    i2c_write(SLAVE_WRITE_E);
    i2c_write(address);
    i2c_write(data);
    i2c_stop();
    for (unsigned int wait = 3000;wait--;);
}

unsigned char read_external_eeprom(unsigned char address)
{
    unsigned char data;

    i2c_start();
    i2c_write(SLAVE_WRITE_E);
    i2c_write(address);
    i2c_rep_start();
    i2c_write(SLAVE_READ_E);
    data = i2c_read();
    i2c_stop();

    return data;
}
