/* 
 * File:   adc.h
 * Author: dinesh
 *
 * Created on 18 April, 2026, 10:12 PM
 */

#ifndef ADC_H
#define	ADC_H


#include <xc.h>

#define CHANNEL0 0
#define CHANNEL1 1
#define CHANNEL2 2
#define CHANNEL3 3
#define CHANNEL4 4
#define CHANNEL5 5
#define CHANNEL6 6
#define CHANNEL7 7
#define CHANNEL8 8
#define CHANNEL9 9
#define CHANNEL10 10



void init_ADC(void);
unsigned int read_ADC(unsigned char channel);

#endif	/* ADC_H */

