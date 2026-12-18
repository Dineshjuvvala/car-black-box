/*
 * File:   matrix_keypad.c
 * Author: dinesh
 *
 * Created on 16 April, 2026, 6:35 PM
 */



#include "matrix_keypad.h"

#define _XTAL_FREQ 20000000



/* Define ROW and COLUMN pins (adjust if needed) */
#define ROW1 RB5
#define ROW2 RB6
#define ROW3 RB7

#define COL1 RB1
#define COL2 RB2
#define COL3 RB3
#define COL4 RB4

static unsigned char once = 1;

/* Initialize keypad */
void init_matrix_keypad(void)
{
    TRISB = 0x1E;   // RB1?RB4 input (columns), RB5?RB7 output (rows)
    RBPU = 0;       // Enable pull-ups
}

/* Scan keypad (returns key or ALL_RELEASED) */
unsigned char scan_key(void)
{
    // ROW1
    ROW1 = 0; ROW2 = 1; ROW3 = 1;

    if(COL1 == 0) return SW1;
    else if(COL2 == 0) return SW4;
    else if(COL3 == 0) return SW7;
    else if(COL4 == 0) return SW10;

    // ROW2
    ROW1 = 1; ROW2 = 0; ROW3 = 1;

    if(COL1 == 0) return SW2;
    else if(COL2 == 0) return SW5;
    else if(COL3 == 0) return SW8;
    else if(COL4 == 0) return SW11;

    // ROW3
    ROW1 = 1; ROW2 = 1; ROW3 = 0;

    if(COL1 == 0) return SW3;
    else if(COL2 == 0) return SW6;
    else if(COL3 == 0) return SW9;
    else if(COL4 == 0) return SW12;

    return ALL_RELEASED;
}

/* Read keypad with LEVEL or EDGE detection */
unsigned char read_matrix_keypad(unsigned char trigger)
{
    unsigned char key = scan_key();

    if(trigger == LEVEL)
    {
        return key;
    }
    else if(trigger == EDGE)
    {
        if((key != ALL_RELEASED) && once)
        {
            __delay_ms(20);   // debounce
            once = 0;
            return key;
        }
        else if(key == ALL_RELEASED)
        {
            once = 1;
        }
    }

    return ALL_RELEASED;
}