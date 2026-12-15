#include <p18f6722.h>
#include "devices.h"

/* Relay Connections */
#define RELAY1 LATCbits.LATC0
#define RELAY2 LATCbits.LATC5

/* Emergency Stop Connection */
#define EMERGENCY_STOP PORTBbits.RB0

/* Relay Logic */
#define RELAY_ON  1
#define RELAY_OFF 0

/* Emergency Stop Logic */
#define EMERGENCY_PRESSED 0

/* System Status */
static unsigned char emergency_active = 0;
static unsigned char device1_status = 0;
static unsigned char device2_status = 0;


void Devices_Init(void)
{
    /* Set initial relay output values */
    LATCbits.LATC0 = RELAY_OFF;
    LATCbits.LATC5 = RELAY_OFF;

    /* Configure relay pins as outputs */
    TRISCbits.TRISC0 = 0;
    TRISCbits.TRISC5 = 0;

    /* Configure Emergency Stop as input */
    TRISBbits.TRISB0 = 1;

    /* Initialize device status */
    device1_status = 0;
    device2_status = 0;

    /* Initialize emergency state */
    emergency_active = 0;

    /* Check Emergency Stop at startup */
    EmergencyStop_Check();
}


void Device1_On(void)
{
    if (EMERGENCY_STOP == EMERGENCY_PRESSED)
    {
        EmergencyStop_Activate();
        return;
    }

    if (emergency_active == 0)
    {
        RELAY1 = RELAY_ON;
        device1_status = 1;
    }
}


void Device1_Off(void)
{
    RELAY1 = RELAY_OFF;
    device1_status = 0;
}



void Device2_On(void)
{
    if (EMERGENCY_STOP == EMERGENCY_PRESSED)
    {
        EmergencyStop_Activate();
        return;
    }

    if (emergency_active == 0)
    {
        RELAY2 = RELAY_ON;
        device2_status = 1;
    }
}


void Device2_Off(void)
{
    RELAY2 = RELAY_OFF;
    device2_status = 0;
}



void Devices_AllOff(void)
{
    RELAY1 = RELAY_OFF;
    RELAY2 = RELAY_OFF;

    device1_status = 0;
    device2_status = 0;
}



void EmergencyStop_Activate(void)
{
    emergency_active = 1;

    Devices_AllOff();
}



void EmergencyStop_Reset(void)
{
    if (EMERGENCY_STOP != EMERGENCY_PRESSED)
    {
        emergency_active = 0;
    }
}


unsigned char EmergencyStop_IsActive(void)
{
    return emergency_active;
}


void EmergencyStop_Check(void)
{
    if (EMERGENCY_STOP == EMERGENCY_PRESSED)
    {
        EmergencyStop_Activate();
    }
}


unsigned char Device1_GetStatus(void)
{
    return device1_status;
}


unsigned char Device2_GetStatus(void)
{
    return device2_status;
}
