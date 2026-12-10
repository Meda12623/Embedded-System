#ifndef TIMER_H
#define TIMER_H

void Timer0_Init(void);
unsigned char Timer_GetUpdateFlag(void);
void Timer_ClearUpdateFlag(void);
unsigned int Timer_GetTicks(void);

/* إغلاق تلقائي للأجهزة (بالتنسيق مع العضو 3) */
void Timer_StartDeviceTimeout(unsigned char seconds);
unsigned char Timer_DeviceTimeoutDone(void);

#endif