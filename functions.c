/*
 * File:   BLack_box.c
 * Author: dinesh
 *
 * Created on 15 April, 2026, 4:00 PM
 */


#include "Black_box.h"
#include "clcd.h"
#include "adc.h"
#include "matrix_keypad.h"
#include "adc.h"
#include "rtc.h"
#include "eeprom.h"

unsigned char menu_index = 0;
unsigned char gear = 0;
unsigned char speed = 0;
unsigned char prev_gear = 0;
unsigned int event_count = 0;
unsigned char menu_top = 0;
unsigned char count = 0;
unsigned char index = 0;
unsigned char key = 0;

const char *menu[] = {
    "View Log",
    "Clear Log",
    "Download Log",
    "Set Time"
};

void view_dashboard(void)
{
//    clcd_print("Vasanth", LINE2(0));
    unsigned char h, s, m;

    speed = (read_ADC(CHANNEL4)) / 10.23;
    
    gear = get_gear_pos();
    
    unsigned char am_pm;
    get_time(&h, &m, &s);
//    am_pm = get_am_pm();
//    if(am_pm == 0)
//        clcd_print("AM", LINE2(9));
//    else
//        clcd_print("PM", LINE2(9));
    
    clcd_print("  TIME   EV SPD", LINE1(0));
    
    /*Time*/
    clcd_putch((h / 10) + '0', LINE2(0));
    clcd_putch((h % 10) + '0', LINE2(1));
    
    clcd_putch(':', LINE2(2));
    
    clcd_putch((m / 10) + '0', LINE2(3));
    clcd_putch((m % 10) + '0', LINE2(4));
    
    clcd_putch(':', LINE2(5));
    
    clcd_putch((s / 10) + '0', LINE2(6));
    clcd_putch((s % 10) + '0', LINE2(7));
    
    
    /*Gear*/
    if(gear == 0)
        clcd_putch('N', LINE2(10));
    else
        clcd_putch(gear + '0', LINE2(10));
    
    __delay_ms(100);
    /*Speed (0 - 100)*/
    clcd_putch(((speed / 100)% 10) + '0', LINE2(12));
    clcd_putch(((speed / 10) % 10) + '0', LINE2(13));
    clcd_putch((speed % 10) + '0', LINE2(14));
    __delay_ms(100);

    
    if(gear != prev_gear)
    {
        event_count++;
        store_event_string(h, m, s, gear, speed);
        prev_gear = gear;
    }
    
    if(key == SW11)
    {
        state = e_main_menu;
        CLEAR_DISP_SCREEN;
        menu_index = 0;
    }
    
}

//
//void display_main_menu(void)
//{
//    switch(menu_index)
//    {
//        case 0:
//        {
//            clcd_print("->View Log     ", LINE1(0));
//            clcd_print("  Download Log ", LINE2(0));
//            break;
//        }
//        case 1:
//        {
//            clcd_print("  View Log     ", LINE1(0));
//            clcd_print("->Download Log ", LINE2(0));
//            break;
//        }
//        
//        case 2:
//        {
//            clcd_print("  Download Log ", LINE1(0));
//            clcd_print("->Clear Log    ", LINE2(0));
//            break;
//        }
//        case 3:
//        {
//            clcd_print("  Clear Log    ", LINE1(0));
//            clcd_print("->Set time     ", LINE2(0));
//            break;
//        }
//        
//    }
//    if(key == SW1)
//    {
//        if(menu_index > 0)
//        {
//            menu_index--;
//            CLEAR_DISP_SCREEN;
//        }
//    }
//    else if(key == SW2)
//    {
//        if(menu_index < 3)
//        {
//            menu_index++;
//            CLEAR_DISP_SCREEN;
//        }
//    }
//    
//    if(key == SW11)
//    {
//        switch(menu_index)
//        {
//            case 0 :
//                state = e_view_log; 
//                break;
//            case 1:
//                state = e_download_log;
//                break;
//            case 2 : 
//                state = e_clear_log;
//                break;
//            case 3:
//                state = e_set_time;
//                break;
//            
//        }
//    }
//    if(key == SW12)
//    {
//        state = e_dashboard;
//        CLEAR_DISP_SCREEN;
//    }
//}



unsigned char get_gear_pos(void)
{
    if((key == SW1) && (gear < MAX_GEAR))
    {
        gear++;
    }
    else if((key == SW2) && (gear > 0))
    {
        gear--;
    }
    
    return gear;
}



void display_main_menu(void)
{
    // Display two items
    clcd_print("                ", LINE1(0));
    clcd_print("                ", LINE2(0));

    // Line 1
    if(menu_index == menu_top)
        clcd_print("->", LINE1(0));
//        clcd_putch('*', LINE1(0));
    else
        clcd_print("  ", LINE1(0));
//        clcd_putch(' ', LINE1(0));

    clcd_print(menu[menu_top], LINE1(2));

    // Line 2
    if(menu_index == menu_top + 1)
        clcd_print("->", LINE2(0));
//        clcd_putch('>', LINE2(0));
    else
        clcd_print("  ", LINE2(0));
//        clcd_putch(' ', LINE2(0));

    if(menu_top + 1 < MENU_SIZE)
        clcd_print(menu[menu_top + 1], LINE2(2));

    // ? UP
    if(key == SW1)
    {
        __delay_ms(200);

        if(menu_index > 0)
        {
            menu_index--;

            if(menu_index < menu_top)
                menu_top--;
        }
    }

    // ? DOWN
    else if(key == SW2)
    {
        __delay_ms(200);

        if(menu_index < MENU_SIZE - 1)
        {
            menu_index++;

            if(menu_index > menu_top + 1)
                menu_top++;
        }
    }

    // ? ENTER
    else if(key == SW11)
    {
        CLEAR_DISP_SCREEN;

        switch(menu_index)
        {
            case 0: state = e_view_log; break;
            case 1: state = e_clear_log; break;
            case 2: state = e_download_log; break;
            case 3: state = e_set_time; break;
        }
    }

    // ? BACK ? Dashboard
    else if(key == SW12)
    {
        state = e_dashboard;
        CLEAR_DISP_SCREEN;
    }
}