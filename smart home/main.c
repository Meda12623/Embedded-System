#include <p18f6722.h>

#include "temperature.h"
#include "timer.h"
#include "display.h"
#include "devices.h"

#define BUZZER   LATDbits.LATD6
#define WARN_LED LATDbits.LATD7

void main(void)
{
    float temp;
    unsigned int t;
    static unsigned char timeout_started = 0;

    /* Initialize System Modules */
    Temperature_Init();
    Fan_PWM_Init();
    Timer0_Init();
    LCD_Init();
    Devices_Init();

    /* Initialize Warning Outputs */
    BUZZER = 0;
    WARN_LED = 0;

    LCD_Write_Text("Smart Home Ready");

    while (1)
    {
        /* Check Emergency Stop */
        EmergencyStop_Check();

        if (EmergencyStop_IsActive())
        {
            LCD_SetCursor(1, 0);
            LCD_Write_Text("EMERGENCY STOP  ");

            BUZZER = 1;
            WARN_LED = 1;
        }
        else
        {
            if (Timer_GetUpdateFlag())
            {
                /* Read Temperature */
                temp = Temperature_ReadC();
                t = (unsigned int)temp;

                LCD_SetCursor(0, 0);
                LCD_Write_Text("Temp: ");
                LCD_Write_Number(t);
                LCD_Write_Text(" C   ");

                /* Temperature Control */
                if (Temperature_IsHot())
                {
                    Fan_SetSpeed(255);

                    BUZZER = 1;
                    WARN_LED = 1;

                    LCD_SetCursor(1, 0);
                    LCD_Write_Text("WARNING: HOT!   ");

                    if (!timeout_started)
                    {
                        Device1_On();

                        Timer_StartDeviceTimeout(10);

                        timeout_started = 1;
                    }
                }
                else
                {
                    Fan_SetSpeed(0);

                    BUZZER = 0;
                    WARN_LED = 0;

                    LCD_SetCursor(1, 0);
                    LCD_Write_Text("Temp OK         ");

                    timeout_started = 0;
                }

                /* Automatic Device Shutdown */
                if (Timer_DeviceTimeoutDone())
                {
                    Devices_AllOff();

                    LCD_SetCursor(1, 0);
                    LCD_Write_Text("Device Auto OFF ");
                }

                Timer_ClearUpdateFlag();
            }
        }
    }
}
