/*
 * File:   main.c
 */

#include <xc.h>
#include "clcd.h"
#include "matrix_keypad.h"

#pragma config FOSC = HS        // Oscillator Selection bits (HS oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = OFF      // Brown-out Reset Enable bit (BOR disabled)
#pragma config LVP = OFF        // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit (RB3 is digital I/O, HV on MCLR must be used for programming)
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit (Data EEPROM code protection off)
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits (Write protection off; all program memory may be written to by EECON control)
#pragma config CP = OFF  
#pragma config WDTE = OFF        // Watchdog Timer Enable bit (WDT disabled)
#define _XTAL_FREQ 20000000
//Matrix  Keypad 
//key 01 pressed
static char i=0,flagclr=0;
char pas[5]="4210";
char user[5];
static void init_config(void) {  //for clear secod line only
    init_clcd();
    init_matrix_keypad();
    buzzer =buzzer | 0x01;
    led =led |0x02;
    
    clcd_print(" ENTER PASWD ", LINE1(2));
}
unsigned long last_toggle = 0;
unsigned char blink_on = 1;

// Replace with your own millis() or timer-based counter
unsigned long millis(void) {
    static unsigned long ms = 0;
    __delay_ms(1);  // simple approx 1 ms
    ms++;
    return ms;
}

void clcd_clear_line2(void)
{
    clcd_write(0xC0, 0);  // Move cursor to second line

    for(int i = 0; i < 16; i++)
    {
        clcd_write(' ', 1); // Write space
    }
}
char compare_password(void) //compare two string
{
    for(int j = 0; j < 4; j++)
    {
        if(user[j] != pas[j])
            return 0;   // not equal
    }
    return 1; // equal
}

void display(unsigned char key)
{
    static int flag=5;
    if (key != ALL_RELEASED)
    {
       // key 1 pressed
        if(flagclr==1)
        {
        clcd_clear_line2();
        flagclr=0;
        }
        clcd_print("Key  ", LINE2(0)); // Key 
      
        
        
        switch (key) //'*' '#' 
        {
            case '*':
            case '#':
                clcd_putch(key, LINE2(5+i)); //* #
                user[i]=key + '0';
                i++;
                
                break;
            default: // 0 1 2 3 .. 9
                clcd_putch(key + '0', LINE2(5+i)); // 1 + '0' -> '1'
                 user[i]=key + '0';
                i++;
                if (i==4) //no need in comarision use upto null it not include
                {
                     user[i]='\0';
                }
        }
        
        if (i>=4)
        {
            
            i=0;
            clcd_clear_line2();
            if (compare_password()) 
            {
                clcd_print(" PSWD IS CORRECT ", LINE1(0));
                clcd_print(" WELCOME ", LINE2(2));
                flagclr=1;
                
            }
            else
            {
                
                clcd_print(" PSWD IS WRONG ", LINE1(1));
                clcd_putch(flag + '0', LINE2(0));
                clcd_print("ATTEMT LEFT", LINE2(2));
                flagclr=1;
                RA0=1;
                RA1=1;
                 __delay_ms(2000);
                  RA0=0;
                RA1=0;
                flag--;
             
                  clcd_clear_line2();
            clcd_print(" ENTER PASWD AGN", LINE1(0));
                if (flag==0)
                {
                     clcd_print(" TRY AGAIN AFTRR 5MNT ", LINE1(2));
                }
            }
        }
    }
  
}





void main(void) {
    unsigned char key;
    
    init_config();

    while (1) {
        key = read_matrix_keypad(STATE);  // 0 1 2 3 4 5 6 7 8 9 '*' '#'  ALL_RELEASED
        display(key);
        if(i!=0)
        {
            
   if(millis() - last_toggle >= 300) { // toggle every 300 ms
                if(blink_on)
                    clcd_putch('_', LINE2(5+i)); // show
                else
                    clcd_putch(' ', LINE2(5+i)); // hide                 
                blink_on = !blink_on;
                             // turn _ on or off
    last_toggle = millis();           // reset the timer
}
        

        }
    }
    return;
}

// Matrix keypad
// No Key Pressed