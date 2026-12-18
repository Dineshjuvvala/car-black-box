/* 
 * File:   eeprom.h
 * Author: dinesh
 *
 * Created on 18 April, 2026, 12:17 PM
 */

#ifndef EEPROM_H
#define	EEPROM_H

#include <xc.h>
//
//extern unsigned char index;
//extern unsigned char count;
//
//void EEPROM_Write(unsigned char address, unsigned char data);
//unsigned char EEPROM_Read(unsigned char address);

#define SLAVE_READ_E		0xA1
#define SLAVE_WRITE_E		0xA0


void write_external_eeprom(unsigned char address1,  unsigned char data);
unsigned char read_external_eeprom(unsigned char address1);
void store_event_string(unsigned char hrs, unsigned char min, unsigned char sec, 
                        unsigned char gear, unsigned char spd);

#endif	/* EEPROM_H */

