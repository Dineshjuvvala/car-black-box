/*
 * File:   main.c
 * Author: dinesh
 *
 * Created on 15 April, 2026, 3:50 PM
 */


#include "Black_box.h"
#include "clcd.h"
#include "matrix_keypad.h"
#include "adc.h"
#include "DS1307.h" 
#include "I2C.h"
#include "UART.h"

#define _XTAL_FREQ 20000000

State_t state;

void init_config()
{
    init_clcd();
    init_matrix_keypad();
    init_ADC();
    init_i2c();
    init_ds1307();
    init_uart();
    state = e_dashboard;
}

void main(void) 
{
    init_config();

    while(1)
    {
//        clcd_print("Vasanth", LINE1(0));
        // Detect key press
        key = key = read_matrix_keypad(EDGE);
//        char prev_key = '\0';
//        if((key != 0xFF))
//        {
//            prev_key = key;
//            if((prev_key != key))
//            { 
//                CLEAR_DISP_SCREEN;
//                clcd_putch(key, LINE1(0))4;
//            }
//            else
//            {
//                CLEAR_DISP_SCREEN;
//                clcd_putch('n', LINE1(0));
//            }
//            
//        }
        
            
        switch (state)
        {
            case e_dashboard:
                // Display dashboard
                view_dashboard();
                break;
            
            case e_main_menu:
                // Display dashboard
                display_main_menu();
                break;
            
            case e_view_log:
                // Display dashboard
                view_log();
                break;
                 
            case e_download_log:
                download_log();
                break;
                
            case e_clear_log:
                clear_log();
                break;
                
                      
            case e_set_time:
                set_time();
                break;
                
        }
        
    }
    
}
