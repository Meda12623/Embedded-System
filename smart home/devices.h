#ifndef DEVICES_H
#define DEVICES_H

void Devices_Init(void);

void Device1_On(void);
void Device1_Off(void);

void Device2_On(void);
void Device2_Off(void);

void Devices_AllOff(void);

void EmergencyStop_Activate(void);
void EmergencyStop_Reset(void);
unsigned char EmergencyStop_IsActive(void);
void EmergencyStop_Check(void);

unsigned char Device1_GetStatus(void);
unsigned char Device2_GetStatus(void);


#endif
