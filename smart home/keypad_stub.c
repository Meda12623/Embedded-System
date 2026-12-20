/* ------------------------------------------------------------------
 * keypad_stub.c  -  TEMPORARY, until Amr's keypad.c is ready.
 * Add this file to the project now; REMOVE it when keypad.c is added.
 *
 * To fake a key press in MPLAB SIM: in the Watch window write the ASCII
 * code into g_fake_key (e.g. 0x31 = '1', 0x23 = '#', 0x2A = '*').
 * ------------------------------------------------------------------ */
#include "keypad.h"

volatile unsigned char g_fake_key = 0;

void Keypad_Init(void)
{
}

unsigned char Keypad_GetKey(void)
{
    unsigned char k = g_fake_key;
    g_fake_key = 0;
    return k;
}
