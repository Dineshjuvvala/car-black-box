/*
 * File:   log.c
 * Author: dinesh
 *
 * Created on 18 April, 2026, 11:23 PM
 */


#include "clcd.h"
#include "Black_box.h"
#include "eeprom.h"
#include "UART.h"
#include "matrix_keypad.h"
#include "DS1307.h"
#include "rtc.h"

static unsigned char view_index = 0;

void view_log(void)
{
    unsigned char hrs, min, sec;
    unsigned char speed, gear;
    unsigned char addr; 
    unsigned char start;

    if(event_count == 0)
    {
        CLEAR_DISP_SCREEN;
        clcd_print("No Event stored", LINE1(0));

        if(key == SW12)
        {
            state = e_main_menu;
            CLEAR_DISP_SCREEN;
        }
        return;   // ? CRITICAL FIX
    }

    if(count == 0)
        start = 0;
    else
        start = index;

    unsigned char actual = (start + view_index) % 10;
    addr = actual * 5;

    hrs = read_external_eeprom(addr++);
    min = read_external_eeprom(addr++);
    sec = read_external_eeprom(addr++);
    gear = read_external_eeprom(addr++);
    speed = read_external_eeprom(addr++);
    

    CLEAR_DISP_SCREEN;

    clcd_print("  TIME   EV SPD ", LINE1(0));

    clcd_putch((hrs / 10) + '0', LINE2(0));
    clcd_putch((hrs % 10) + '0', LINE2(1));
    clcd_putch(':', LINE2(2));
    clcd_putch((min / 10) + '0', LINE2(3));
    clcd_putch((min % 10) + '0', LINE2(4));
    clcd_putch(':', LINE2(5));
    clcd_putch((sec / 10) + '0', LINE2(6));
    clcd_putch((sec % 10) + '0', LINE2(7));

    if(gear == 0)
        clcd_putch('N', LINE2(10));
    else
        clcd_putch(gear + '0', LINE2(10));

    clcd_putch(((speed / 100)% 10) + '0', LINE2(13));
    clcd_putch(((speed / 10) % 10) + '0', LINE2(14));
    clcd_putch((speed % 10) + '0', LINE2(15));

    if(key == SW1 && view_index > 0)
        view_index--;

    if(key == SW2 && view_index < (count - 1))
        view_index++;

    if(key == SW12)
    {
        view_index = 0;
        state = e_main_menu;
        CLEAR_DISP_SCREEN;
    }
}

void clear_log(void)
{
    index = 0;
    count = 0;
    
    for(unsigned char i = 0; i < 50; i++)
    {
        write_external_eeprom(i, 0);
    }
    
    clcd_print("Events Cleared  ", LINE1(0));
    clcd_print("Switch 12 : menu", LINE2(0));
    
    if(key == SW12)
    {
        state = e_main_menu;
        CLEAR_DISP_SCREEN;
    }
}

void download_log(void)
{
    static unsigned char once = 0;

    clcd_print("Download Log", LINE1(0));
    clcd_print("Exit : SW12", LINE2(0));

    if(once == 0)
    {
        once = 1;

        if(count == 0)
        {
            puts("No Events\r\n");
        }
        else
        {
            puts("TIME     EV SPD\r\n");
            puts("----------------\r\n");

            unsigned char start = (count < 10) ? 0 : index;

            for(unsigned char i = 0; i < count; i++)
            {
                unsigned char addr = ((start + i) % 10) * 5;

                unsigned char hrs = read_external_eeprom(addr++);
                unsigned char min = read_external_eeprom(addr++);
                unsigned char sec = read_external_eeprom(addr++);
                unsigned char gear = read_external_eeprom(addr++);
                unsigned char speed = read_external_eeprom(addr++);

                // print
                putchar((hrs / 10) + '0');
                putchar((hrs % 10) + '0');
                putchar(':');
                putchar((min / 10) + '0');
                putchar((min % 10) + '0');
                putchar(':');
                putchar((sec / 10) + '0');
                putchar((sec % 10) + '0');
                putchar(' ');

                putchar(gear == 0 ? 'N' : gear + '0');
                putchar(' ');

                putchar((speed / 10) + '0');
                putchar((speed % 10) + '0');

                puts("\r\n");
            }
        }
    }

    if(key == SW12)
    {
        once = 0;
        state = e_main_menu;
        CLEAR_DISP_SCREEN;
    }
}



void set_time(void)
{
    static unsigned char h, m, s;
    static unsigned char pos = 0;
    static unsigned char init = 0;
    static unsigned char blink = 0;

    key = read_matrix_keypad(EDGE);   // ? IMPORTANT FIX

    if(init == 0)
    {
        get_time(&h, &m, &s);
        init = 1;
    }

    clcd_print("SET TIME       ", LINE1(0));

    blink++;

    // Hour
    if(pos == 0 && blink < 5)
        clcd_print("  ", LINE2(0));
    else
    {
        clcd_putch((h / 10) + '0', LINE2(0));
        clcd_putch((h % 10) + '0', LINE2(1));
    }

    clcd_putch(':', LINE2(2));

    // Minute
    if(pos == 1 && blink < 5)
        clcd_print("  ", LINE2(3));
    else
    {
        clcd_putch((m / 10) + '0', LINE2(3));
        clcd_putch((m % 10) + '0', LINE2(4));
    }

    clcd_putch(':', LINE2(5));

    // Second
    if(pos == 2 && blink < 5)
        clcd_print("  ", LINE2(6));
    else
    {
        clcd_putch((s / 10) + '0', LINE2(6));
        clcd_putch((s % 10) + '0', LINE2(7));
    }

    if(blink > 10)
        blink = 0;

    if(key == SW1)
    {
        __delay_ms(200);

        if(pos == 0)
        {
            h++;
            if(h == 0 || h > 12)
                h = 1;
        }
        else if(pos == 1)
            m = (m + 1) % 60;
        else if(pos == 2)
            s = (s + 1) % 60;
    }
    else if(key == SW2)
    {
        __delay_ms(200);
        pos = (pos + 1) % 3;
    }
    else if(key == SW11)
    {
        unsigned char hr_bcd;

        hr_bcd = ((h / 10) << 4) | (h % 10);
        hr_bcd |= 0x40;

        write_ds1307(HOUR_ADDR, hr_bcd);
        write_ds1307(MIN_ADDR, ((m / 10) << 4) | (m % 10));
        write_ds1307(SEC_ADDR, ((s / 10) << 4) | (s % 10));

        init = 0;
        pos = 0;

        state = e_main_menu;
        CLEAR_DISP_SCREEN;
    }
    else if(key == SW12)
    {
        init = 0;
        pos = 0;

        state = e_main_menu;
        CLEAR_DISP_SCREEN;
    }
}