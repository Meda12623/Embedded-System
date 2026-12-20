/* ------------------------------------------------------------------
 * security_test_main.c  -  (NOT for the final build)
 * ------------------------------------------------------------------ */
#include <p18f6722.h>
#include "timer.h"
#include "display.h"
#include "devices.h"
#include "keypad.h"
#include "security.h"

#pragma config OSC = HS, WDT = OFF, LVP = OFF, XINST = OFF, MCLRE = ON

void main(void)
{
    /* Devices_Init() and EmergencyStop_Check() are NOT called on purpose:
     * in MPLAB SIM, RB0 reads 0 (no button wired), which devices.c treats
     * as "emergency pressed" and security would ignore the keypad. */
    LCD_Init();
    Timer0_Init();
    Keypad_Init();
    Security_Init();

    while (1)
    {
        Security_Update();
    }
}
