#ifndef DEVICES_H
#define DEVICES_H

void Devices_Init(void);
void Device_Set(unsigned char dev, unsigned char on);
unsigned char Device_Get(unsigned char dev);
void Devices_AllOff(void);
void Emergency_Stop(void);
void Emergency_Clear(void);
unsigned char Emergency_Active(void);
unsigned char Emergency_Read(void);

#endif