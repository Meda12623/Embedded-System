/* ------------------------------------------------------------------
 * ui.c  -  Keypad/LCD User Interface & Menu Controller (Amr)
 * PIC18F6722, MPLAB C18
 * ------------------------------------------------------------------ */
#include <p18f6722.h>
#include "ui.h"
#include "keypad.h"
#include "display.h"
#include "devices.h"
#include "security.h"

static unsigned char g_ui_screen = UI_SCREEN_HOME;

void UI_Init(void)
{
    g_ui_screen = UI_SCREEN_HOME;
}

unsigned char UI_GetScreen(void)
{
    return g_ui_screen;
}

void UI_ShowDeviceScreen(void)
{
    /* Row 0: "D1:ON  D2:OFF   " */
    LCD_SetCursor(0, 0);
    LCD_Write_RomText("D1:");
    LCD_Write_RomText(Device1_GetStatus() ? "ON " : "OFF");
    LCD_Write_RomText("  D2:");
    LCD_Write_RomText(Device2_GetStatus() ? "ON " : "OFF");
    LCD_Write_RomText("  ");

    /* Row 1: "Door: LOCKED    " or "Door: UNLOCKED  " */
    if (Security_IsUnlocked())
        LCD_Write_Line(1, "Door: UNLOCKED  ");
    else
        LCD_Write_Line(1, "Door: LOCKED    ");
}

void UI_Update(void)
{
    unsigned char key;

    if (EmergencyStop_IsActive() || Security_IsBusy())
        return;

    key = Keypad_PopMenuKey();
    if (key == 0)
        return;

    switch (key)
    {
        case 'A':
            if (Device1_GetStatus())
                Device1_Off();
            else
                Device1_On();
            g_ui_screen = UI_SCREEN_DEVICES;
            UI_ShowDeviceScreen();
            break;

        case 'B':
            if (Device2_GetStatus())
                Device2_Off();
            else
                Device2_On();
            g_ui_screen = UI_SCREEN_DEVICES;
            UI_ShowDeviceScreen();
            break;

        case 'C':
            g_ui_screen = (g_ui_screen == UI_SCREEN_HOME)
                          ? UI_SCREEN_DEVICES
                          : UI_SCREEN_HOME;
            LCD_Clear();
            if (g_ui_screen == UI_SCREEN_DEVICES)
                UI_ShowDeviceScreen();
            break;

        case 'D':
            g_ui_screen = UI_SCREEN_HOME;
            LCD_Clear();
            break;

        default:
            break;
    }
}
