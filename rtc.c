/*
 * File:   rtc.c
 * Author: dinesh
 *
 * Created on 18 April, 2026, 11:39 AM
 */


#include "rtc.h"
#include "DS1307.h"

unsigned char bcd_to_dec(unsigned char data)
{
    return ((data >> 4) * 10) + (data & 0x0F);
}


void get_time(unsigned char *h, unsigned char *m, unsigned char *s)
{
    unsigned char raw_h;

    *s = bcd_to_dec(read_ds1307(SEC_ADDR) & 0x7F);
    *m = bcd_to_dec(read_ds1307(MIN_ADDR));

    raw_h = read_ds1307(HOUR_ADDR);

    if(raw_h & 0x40)   // 12-hour mode
    {
        *h = bcd_to_dec(raw_h & 0x1F);   // only 1?12
    }
    else   // fallback (not really needed)
    {
        *h = bcd_to_dec(raw_h & 0x3F);

        // convert 24 ? 12
        if(*h == 0)
            *h = 12;
        else if(*h > 12)
            *h -= 12;
    }
}

