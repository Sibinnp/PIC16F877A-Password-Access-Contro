#define _XTAL_FREQ 20000000
#include <xc.h>
#include "clcd.h"

// Write 4-bit nibble
static void clcd_nibble_write(unsigned char nibble)
{
    CLCD_DATA_PORT = (CLCD_DATA_PORT & 0x0F) | (nibble & 0xF0);

    CLCD_EN = HI;
    __delay_us(2);
    CLCD_EN = LOW;
}

// Write byte (command/data)
void clcd_write(unsigned char byte, unsigned char mode)
{
    CLCD_RS = mode;

    // Upper nibble
    clcd_nibble_write(byte & 0xF0);

    // Lower nibble
    clcd_nibble_write(byte << 4);

    __delay_ms(2);
}

// ? FIXED initialization (matches your working code)
static void init_display_controller(void)
{
    __delay_ms(20);

    clcd_write(0x02, INST_MODE);  // 4-bit mode
    clcd_write(0x28, INST_MODE);  // 2 line, 5x8
    clcd_write(0x0C, INST_MODE);  // Display ON
    clcd_write(0x06, INST_MODE);  // Entry mode
    clcd_write(0x01, INST_MODE);  // Clear display

    __delay_ms(2);
}

// Initialize LCD
void init_clcd(void)
{
    ADCON1 = 0x06;   // ? Make PORTE digital

    CLCD_DATA_PORT_DDR = 0x00; // PORTD output
    CLCD_RS_DDR = 0;
    CLCD_EN_DDR = 0;

    CLCD_RS = LOW;
    CLCD_EN = LOW;

    init_display_controller();
}

// Print single character at address
void clcd_putch(const char data, unsigned char addr)
{
    clcd_write(addr, INST_MODE);
    clcd_write(data, DATA_MODE);
}

// Print string
void clcd_print(const char *str, unsigned char addr)
{
    clcd_write(addr, INST_MODE);

    while (*str)
    {
        clcd_write(*str++, DATA_MODE);
    }
}