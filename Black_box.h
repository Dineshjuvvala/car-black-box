/* 
 * File:   Black_box.h
 * Author: dinesh
 *
 * Created on 15 April, 2026, 3:51 PM
 */

#ifndef BLACK_BOX_H
#define	BLACK_BOX_H

#include <xc.h>


#define MENU_SIZE 4
#define SW1 '1'
#define SW2 '2'
#define SW11 'B'
#define SW12 'C'
#define MAX_GEAR 6

/* Enum for maintaining the app state */
typedef enum {
    e_dashboard, e_main_menu, e_view_log, e_set_time, e_download_log, e_clear_log
} State_t;

//unsigned char menu_index = 0;
extern unsigned char menu_top;
extern unsigned char index;
extern unsigned char count;
extern unsigned char key;
extern unsigned int event_count;
extern unsigned char menu_index;
extern unsigned char gear;
extern unsigned char prev_gear;
extern unsigned char speed;

extern State_t state; // App state

//Function declarations

//Dashboard function declaration
void view_dashboard(void);

//Storing events function declaration
void event_store(void);

//Password function declaration
void password(void);

//main menu function declaration
void display_main_menu(void);

//View log function declaration
void view_log(void);

//Reading events function declaration
void event_reader(void);

//Change password function declaration
void change_password(void);

//Set time function declaration
void set_time(void);

//Download log function _decleration
void download_log(void);

//Clear log function declaration
void clear_log(void);

unsigned char get_gear_pos(void);

#endif	/* BLACK_BOX_H */

