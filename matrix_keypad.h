/* 
 * File:   matrix_keypad.h
 * Author: dinesh
 *
 * Created on 16 April, 2026, 6:36 PM
 */

#ifndef MATRIX_KEYPAD_H
#define	MATRIX_KEYPAD_H

#include<xc.h>



/* Keypad modes */
#define LEVEL        0
#define EDGE         1

/* Key states */
#define ALL_RELEASED 0xFF

/* Key mapping (as per your project) */
#define SW1   '1'
#define SW2   '2'
#define SW3   '3'
#define SW4   '4'
#define SW5   '5'
#define SW6   '6'
#define SW7   '7'
#define SW8   '8'
#define SW9   '9'
#define SW10  '*'
#define SW11  'B'
#define SW12  'C'

/* Function declarations */
void init_matrix_keypad(void);
unsigned char scan_key(void);
unsigned char read_matrix_keypad(unsigned char trigger);


#endif	/* MATRIX_KEYPAD_H */

