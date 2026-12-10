#include <p18f6722.h>
#include "timer.h"

#define TMR0_PRELOAD_H   0x3C
#define TMR0_PRELOAD_L   0xB0
#define TICKS_PER_UPDATE 5      /* 5 × 200ms = 1s تقريباً */
volatile unsigned char g_timeout_active = 0;
volatile unsigned int  g_ticks = 0;
volatile unsigned char g_update_flag = 0;
volatile unsigned char g_device_timeout = 0;

void high_isr(void);

#pragma code high_vector = 0x08
void high_interrupt(void)
{
    _asm GOTO high_isr _endasm
}
#pragma code

#pragma interrupt high_isr
void high_isr(void)
{
    if (INTCONbits.TMR0IF)
    {
        INTCONbits.TMR0IF = 0;                 /* مسح علامة المقاطع */
        TMR0H = TMR0_PRELOAD_H;                /* إعادة تحميل المؤقت */
        TMR0L = TMR0_PRELOAD_L;

        g_ticks++;

        if (g_ticks % TICKS_PER_UPDATE == 0)
        {
            g_update_flag = 1;                 /* طلب تحديث دوري */
            if (g_device_timeout > 0)
                g_device_timeout--;            /* عدّاد الإغلاق التلقائي */
        }
    }
}

void Timer0_Init(void)
{
    T0CON = 0x8B;          /* تشغيل، 16-bit، ساعة داخلية، prescaler 1:16 */
    TMR0H = TMR0_PRELOAD_H;
    TMR0L = TMR0_PRELOAD_L;
    INTCONbits.TMR0IE = 1; /* تفعيل مقاطع Timer0 */
    INTCONbits.PEIE   = 1;
    INTCONbits.GIE    = 1; /* تفعيل المقاطعات عموماً */
}

unsigned char Timer_GetUpdateFlag(void)
{
    return g_update_flag;
}

void Timer_ClearUpdateFlag(void)
{
    g_update_flag = 0;
}

unsigned int Timer_GetTicks(void)
{
    return g_ticks;
}

void Timer_StartDeviceTimeout(unsigned char seconds)
{
    g_device_timeout = seconds;
    g_timeout_active = 1;
}

unsigned char Timer_DeviceTimeoutDone(void)
{
    if (g_timeout_active && g_device_timeout == 0)
    {
        g_timeout_active = 0;
        return 1;
    }
    return 0;
}