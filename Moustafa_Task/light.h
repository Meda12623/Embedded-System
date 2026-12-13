#ifndef LIGHT_H
#define LIGHT_H

void Light_Init(void);
unsigned int Light_ReadLDR(void); 
void Light_SetBrightness(unsigned char duty); 
void SevenSegment_Init(void);
void SevenSegment_Display(unsigned char num);

#endif