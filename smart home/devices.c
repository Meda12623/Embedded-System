#include <p18f6722.h>
#include "devices.h"

#define RELAY1 LATCbits.LATC0
#define RELAY2 LATCbits.LATC5

static unsigned char g_emergency = 0;
static unsigned char g_state[2] = {0, 0};

void Devices_Init(void)
{
    TRISCbits.TRISC0 = 0;        /* Relay 1 */
    TRISCbits.TRISC5 = 0;        /* Relay 2 */
    TRISBbits.TRISB0 = 1;        /* زر الطوارئ (داخل) */
    INTCON2bits.RBPU = 0;        /* مقاومات داخلية لـ PORTB */
    RELAY1 = 0;
    RELAY2 = 0;
}

void Device_Set(unsigned char dev, unsigned char on)
{
    if (g_emergency) return;     /* الطوارئ أولوية */
    if (dev == 1) { RELAY1 = on ? 1 : 0; g_state[0] = on; }
    else if (dev == 2) { RELAY2 = on ? 1 : 0; g_state[1] = on; }
}

unsigned char Device_Get(unsigned char dev)
{
    if (dev == 1) return g_state[0];
    if (dev == 2) return g_state[1];
    return 0;
}

void Devices_AllOff(void)
{
    RELAY1 = 0;
    RELAY2 = 0;
    g_state[0] = 0;
    g_state[1] = 0;
}

void Emergency_Stop(void)
{
    g_emergency = 1;
    Devices_AllOff();
}

void Emergency_Clear(void)           { g_emergency = 0; }
unsigned char Emergency_Active(void) { return g_emergency; }

unsigned char Emergency_Read(void)
{
    return (PORTBbits.RB0 == 0) ? 1 : 0;   /* نشط منخفض */
}