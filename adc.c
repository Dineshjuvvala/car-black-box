/*
 * File:   adc.c
 * Author: dinesh
 *
 * Created on 18 April, 2026, 10:12 PM
 */


#include "adc.h"


void init_ADC(void)
{
    ADON = 1; //turn on ADC
    
//    PCFG3 = 0;
//    PCFG2 = 0;
//    PCFG1 = 0;
//    PCFG0 = 0; //Select channel
    
    ADFM = 1; //Right justified
    
    ACQT2 = 0;
    ACQT1 = 1;
    ACQT0 = 0; // To select  A/D Acquisition Time Select bits
    
    ADCS2 = 0;
    ADCS1 = 1;
    ADCS0 = 0; //To select A/D Conversion Clock Select bits (Focs/32 = 1.6msec)
    
}

unsigned int read_ADC(unsigned char channel)
{
    ADCON0 = (channel << 2) | (ADCON0 & 0xC3);
    
    GO = 1;
    while(GO);
    
    return ((ADRESH << 8) | ADRESL);
        
}