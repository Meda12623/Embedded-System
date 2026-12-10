#ifndef TEMPERATURE_H
#define TEMPERATURE_H

void Temperature_Init(void);
unsigned int Temperature_ReadADC(void);
float Temperature_ReadC(void);

#define TEMP_THRESHOLD  30.0

void Fan_PWM_Init(void);
void Fan_SetSpeed(unsigned char duty);
unsigned char Temperature_IsHot(void);
unsigned char Temperature_Warning(void);

#endif