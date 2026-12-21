#include <p18f6722.h>
#include <delays.h>
#include "display.h"

#define LCD_RS  LATDbits.LATD4
#define LCD_E   LATDbits.LATD5
#define LCD_D4  LATDbits.LATD0
#define LCD_D5  LATDbits.LATD1
#define LCD_D6  LATDbits.LATD2
#define LCD_D7  LATDbits.LATD3

static void LCD_Pulse(void)
{
    LCD_E = 1;
    Delay10TCYx(2);
    LCD_E = 0;
    Delay10TCYx(2);
}

static void LCD_Nibble(unsigned char n)
{
    LCD_D4 = (n & 0x01) ? 1 : 0;
    LCD_D5 = (n & 0x02) ? 1 : 0;
    LCD_D6 = (n & 0x04) ? 1 : 0;
    LCD_D7 = (n & 0x08) ? 1 : 0;
    LCD_Pulse();
}

void LCD_Command(unsigned char cmd)
{
    LCD_RS = 0;
    LCD_Nibble(cmd >> 4);
    LCD_Nibble(cmd & 0x0F);

    /* Clear (0x01) and Return Home (0x02) need ~1.6 ms; others ~40 us */
    if (cmd == 0x01 || cmd == 0x02)
        Delay10KTCYx(1);
    else
        Delay10TCYx(12);
}

void LCD_Data(unsigned char dat)
{
    LCD_RS = 1;
    LCD_Nibble(dat >> 4);
    LCD_Nibble(dat & 0x0F);
    Delay10TCYx(12);
}

void LCD_Init(void)
{
    /* Configure only RD0-RD5 as outputs; preserve RD6 (buzzer) & RD7 (LED) */
    TRISD &= 0xC0;
    LATD  &= 0xC0;

    Delay10KTCYx(20);          /* wait for LCD power-up */
    LCD_Nibble(0x03);
    Delay10KTCYx(6);
    LCD_Nibble(0x03);
    Delay10TCYx(20);
    LCD_Nibble(0x03);
    Delay10TCYx(20);
    LCD_Nibble(0x02);          /* 4-bit mode */
    LCD_Command(0x28);         /* 4-bit, 2 lines, 5x8 */
    LCD_Command(0x0C);         /* display ON, cursor OFF */
    LCD_Command(0x01);         /* clear */
    LCD_Command(0x06);         /* auto-increment cursor */
}

void LCD_Clear(void)
{
    LCD_Command(0x01);
}

void LCD_SetCursor(unsigned char row, unsigned char col)
{
    unsigned char addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    LCD_Command(addr);
}

void LCD_Write_Text(char *s)
{
    while (*s)
        LCD_Data((unsigned char)*s++);
}

void LCD_Write_RomText(const rom char *s)
{
    while (*s)
        LCD_Data((unsigned char)*s++);
}

void LCD_Write_Line(unsigned char row, const rom char *s)
{
    unsigned char i = 0;
    LCD_SetCursor(row, 0);
    while (*s && i < 16)
    {
        LCD_Data((unsigned char)*s++);
        i++;
    }
    while (i < 16)
    {
        LCD_Data(' ');
        i++;
    }
}

void LCD_Write_Number(unsigned int n)
{
    char buf[6];
    unsigned char i = 0;
    if (n == 0) { LCD_Data('0'); return; }
    while (n > 0) { buf[i++] = (char)('0' + (n % 10)); n /= 10; }
    while (i > 0) LCD_Data((unsigned char)buf[--i]);
}
