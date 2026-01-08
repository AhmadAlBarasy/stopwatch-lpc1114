#include "displaylib.h"
#include <LPC11xx.h>

void delay_us(int count)
{
    count = count;
    int i = 0;
    for (i = 0; i < count; i++)
        ;
}

void send_cmd(unsigned char cmd)
{
    LCDCMD = 0b0000;
    LCDDATA = cmd;
    LCDCMD = LCD_E;
    delay_us(1);
    LCDCMD = 0b0000;
    delay_us(40);
}

void send_char(unsigned char letter)
{
    LCDCMD = LCD_RS;
    LCDDATA = letter;
    LCDCMD = LCD_E | LCD_RS;
    delay_us(1);
    LCDCMD = LCD_RS;
    delay_us(40);
}

void send_string(char *string)
{
    while (*string != '\0')
    {
        send_char(*string);
        string++;
    }
}

void clear_screen()
{
    send_cmd(0x01);
    delay_us(1600);
}

void cursor_home()
{
    send_cmd(0x02);
    delay_us(1600);
}

void cursor_second_line()
{
    send_cmd(0xC0);
    delay_us(1600);
}

void setup_display()
{
    delay_us(15000); // Wait for more than 15 ms after Vcc rises to 4.5V

    send_cmd(0x38); // Function set: 8-bit, 2 line, 5x8 dots
    delay_us(4100); // Wait for more than 4.1 ms

    send_cmd(0x38); // Repeat function set
    delay_us(100);  // Wait for more than 100 Âµs

    send_cmd(0x38); // One more function set to ensure

    send_cmd(0x0C); // Display ON, Cursor OFF, Blink OFF
    send_cmd(0x01); // Clear display
    delay_us(1600); // Clear display needs >1.52ms

    send_cmd(0x06); // Entry mode set: Increment cursor, no display shift
}