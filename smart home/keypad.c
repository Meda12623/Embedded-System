/* ------------------------------------------------------------------
 * keypad.c  -  4x4 Matrix Keypad Driver (Amr)
 * PIC18F6722, MPLAB C18
 *
 * Pinout (per system pin map):
 *   Rows    (Inputs,  active-low with pull-up): RB1, RB2, RB3, RB4
 *   Columns (Outputs, active-low scan):         RB5, RB6, RB7, RC6
 * ------------------------------------------------------------------ */
#include <p18f6722.h>
#include <delays.h>
#include "keypad.h"

/* Column output latches */
#define KP_COL0  LATBbits.LATB5
#define KP_COL1  LATBbits.LATB6
#define KP_COL2  LATBbits.LATB7
#define KP_COL3  LATCbits.LATC6

/* Row input pins */
#define KP_ROW0  PORTBbits.RB1
#define KP_ROW1  PORTBbits.RB2
#define KP_ROW2  PORTBbits.RB3
#define KP_ROW3  PORTBbits.RB4

static const rom unsigned char g_keymap[4][4] = {
    { '1', '2', '3', 'A' },
    { '4', '5', '6', 'B' },
    { '7', '8', '9', 'C' },
    { '*', '0', '#', 'D' }
};

static unsigned char g_last_key = 0;
static unsigned char g_reported = 0;
static unsigned char g_menu_key = 0;

static void Keypad_SetAllColsHigh(void)
{
    KP_COL0 = 1;
    KP_COL1 = 1;
    KP_COL2 = 1;
    KP_COL3 = 1;
}

static void Keypad_DriveColLow(unsigned char col)
{
    Keypad_SetAllColsHigh();
    switch (col)
    {
        case 0: KP_COL0 = 0; break;
        case 1: KP_COL1 = 0; break;
        case 2: KP_COL2 = 0; break;
        case 3: KP_COL3 = 0; break;
        default: break;
    }
}

static unsigned char Keypad_ReadRow(void)
{
    if (KP_ROW0 == 0) return 0;
    if (KP_ROW1 == 0) return 1;
    if (KP_ROW2 == 0) return 2;
    if (KP_ROW3 == 0) return 3;
    return 0xFF;
}

static unsigned char Keypad_ScanRaw(void)
{
    unsigned char col;
    unsigned char row;

    for (col = 0; col < 4; col++)
    {
        Keypad_DriveColLow(col);
        Delay10TCYx(2); /* allow column/row lines to settle */
        row = Keypad_ReadRow();
        if (row != 0xFF)
        {
            Keypad_SetAllColsHigh();
            return g_keymap[row][col];
        }
    }

    Keypad_SetAllColsHigh();
    return 0;
}

void Keypad_Init(void)
{
    /* Rows: RB1-RB4 as digital inputs (do not touch RB0 Emergency Stop) */
    TRISBbits.TRISB1 = 1;
    TRISBbits.TRISB2 = 1;
    TRISBbits.TRISB3 = 1;
    TRISBbits.TRISB4 = 1;

    /* Columns: RB5-RB7, RC6 as digital outputs */
    TRISBbits.TRISB5 = 0;
    TRISBbits.TRISB6 = 0;
    TRISBbits.TRISB7 = 0;
    TRISCbits.TRISC6 = 0;

    /* Enable PORTB weak pull-ups for row inputs */
    INTCON2bits.RBPU = 0;

    Keypad_SetAllColsHigh();

    g_last_key = 0;
    g_reported = 0;
    g_menu_key = 0;
}

unsigned char Keypad_GetKey(void)
{
    unsigned char raw = Keypad_ScanRaw();

    if (raw == 0)
    {
        g_last_key = 0;
        g_reported = 0;
        return 0;
    }

    if (raw == g_last_key && g_reported)
    {
        /* Key is still held down; do not repeat */
        return 0;
    }

    /* Simple debounce confirmation (~10 ms at 8 MHz) */
    Delay10KTCYx(2);
    if (Keypad_ScanRaw() != raw)
    {
        return 0;
    }

    g_last_key = raw;
    g_reported = 1;

    if (raw >= 'A' && raw <= 'D')
    {
        g_menu_key = raw;
    }

    return raw;
}

unsigned char Keypad_PopMenuKey(void)
{
    unsigned char k = g_menu_key;
    g_menu_key = 0;
    return k;
}
