#include <p18f6722.h>

#include "temperature.h"
#include "timer.h"
#include "display.h"
#include "devices.h"
#include "keypad.h"
#include "security.h"
#include "ui.h"

#pragma config OSC = HS, WDT = OFF, LVP = OFF, XINST = OFF, MCLRE = ON

#define BUZZER   LATDbits.LATD6
#define WARN_LED LATDbits.LATD7

void main(void)
{
    float temp;
    unsigned int t;
    static unsigned char timeout_started = 0;
    static unsigned char auto_off_msg = 0;

    /* Initialize System Modules */
    Temperature_Init();
    Fan_PWM_Init();
    Timer0_Init();
    LCD_Init();
    Devices_Init();
    Keypad_Init();
    Security_Init();
    UI_Init();

    /* Initialize Warning Outputs */
    BUZZER = 0;
    WARN_LED = 0;

    LCD_Write_Line(0, "Smart Home Ready");
    LCD_Write_Line(1, "Keys: A-D / Pass");

    while (1)
    {
        /* Check Emergency Stop (highest priority) */
        EmergencyStop_Check();

        /* Service Security (non-blocking keypad + servo + alarm) */
        Security_Update();

        if (EmergencyStop_IsActive())
        {
            LCD_Write_Line(1, "EMERGENCY STOP  ");

            BUZZER = 1;
            WARN_LED = 1;
        }
        else
        {
            /* Service UI Menu (A-D keys when Security is idle) */
            UI_Update();

            if (Timer_GetUpdateFlag())
            {
                /* Read Temperature & Control Fan */
                temp = Temperature_ReadC();
                t = (unsigned int)temp;

                if (Temperature_IsHot())
                {
                    Fan_SetSpeed(204);

                    BUZZER = 1;
                    WARN_LED = 1;

                    if (!timeout_started)
                    {
                        Device1_On();
                        Timer_StartDeviceTimeout(10);
                        timeout_started = 1;
                        auto_off_msg = 0;
                    }
                }
                else
                {
                    Fan_SetSpeed(0);

                    if (!Security_IsAlarmActive())
                    {
                        BUZZER = 0;
                        WARN_LED = 0;
                    }

                    timeout_started = 0;
                }

                /* Automatic Device Shutdown */
                if (Timer_DeviceTimeoutDone())
                {
                    Devices_AllOff();
                    auto_off_msg = 1;
                }

                /* Update LCD only when Security is not using it */
                if (!Security_IsBusy())
                {
                    if (UI_GetScreen() == UI_SCREEN_DEVICES)
                    {
                        UI_ShowDeviceScreen();
                    }
                    else
                    {
                        LCD_SetCursor(0, 0);
                        LCD_Write_RomText("Temp: ");
                        LCD_Write_Number(t);
                        LCD_Write_RomText(" C      ");

                        if (auto_off_msg)
                        {
                            LCD_Write_Line(1, "Device Auto OFF ");
                            auto_off_msg = 0;
                        }
                        else if (Temperature_IsHot())
                        {
                            LCD_Write_Line(1, "WARNING: HOT!   ");
                        }
                        else
                        {
                            LCD_Write_Line(1, "Temp OK         ");
                        }
                    }
                }

                Timer_ClearUpdateFlag();
            }
        }
    }
}
