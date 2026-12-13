#include <p18f6722.h>
#include "light.h"

#define LDR_CHANNEL 1  /* RA1 */

void Light_Init(void)
{
    TRISAbits.TRISA1 = 1;   /* RA1 ????? ??? LDR */
    TRISCbits.TRISC2 = 0;   /* RC2 ???? ??????? */
    CCP1CON = 0x0C;         /* ????? PWM */
}

unsigned int Light_ReadLDR(void)
{
    unsigned int adc;
    
    ADCON0 &= 0xE3;               
    ADCON0 |= (LDR_CHANNEL << 2); 
    ADCON0 |= 0x02;               
    while (ADCON0 & 0x02);        
    
    adc = ((unsigned int)ADRESH << 8) | ADRESL; 
    return adc;
}

void Light_SetBrightness(unsigned char duty)
{
    CCPR1L = duty;          
    CCP1CONbits.DC1B0 = 0;
    CCP1CONbits.DC1B1 = 0;
}

void SevenSegment_Init(void)
{
    TRISAbits.TRISA2 = 0; 
    TRISAbits.TRISA3 = 0;
    TRISAbits.TRISA4 = 0; 
    TRISAbits.TRISA5 = 0;
    TRISEbits.TRISE0 = 0; 
    TRISEbits.TRISE1 = 0; 
    TRISEbits.TRISE2 = 0;
}

void SevenSegment_Display(unsigned char num)
{
    /* ????? ????????? ?? ????? ???? ??????? ?????? */
    unsigned char seg_code[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};
    unsigned char code; 
    
    if (num > 9) 
    {
        num = 0;
    }
    
    code = seg_code[num]; /* ????? ?????? ??? ??? if */
    
    LATAbits.LATA2 = (code & 0x01) ? 1 : 0; 
    LATAbits.LATA3 = (code & 0x02) ? 1 : 0; 
    LATAbits.LATA4 = (code & 0x04) ? 1 : 0; 
    LATAbits.LATA5 = (code & 0x08) ? 1 : 0; 
    LATEbits.LATE0 = (code & 0x10) ? 1 : 0; 
    LATEbits.LATE1 = (code & 0x20) ? 1 : 0; 
    LATEbits.LATE2 = (code & 0x40) ? 1 : 0; 
}