#include <p18f6722.h>
#include "temperature.h"

#define LM35_CHANNEL 0      /* AN0 / RA0 */

void Temperature_Init(void)
{
    TRISAbits.TRISA0 = 1;   /* RA0 كمدخل */
    ADCON0 = 0x01;          /* تشغيل الـ ADC، القناة 0 */
    ADCON1 = 0x8E; 
	ADCON2 = 0xAA;         /* ADFM=1 (يمين)، AN0 تناظري، VDD/VSS مرجع */
}

unsigned int Temperature_ReadADC(void)
{
    unsigned int adc;

    ADCON0 &= 0xE3;         /* مسح بتات القناة */
    ADCON0 |= (LM35_CHANNEL << 2);

    ADCON0 |= 0x02;         /* GO = 1: ابدأ التحويل */
    while (ADCON0 & 0x02);  /* انتظر لحد ما GO يرجع 0 */

    adc = ((unsigned int)ADRESH << 8) | ADRESL;
    return adc;
}

float Temperature_ReadC(void)
{
    float adc  = (float)Temperature_ReadADC();
    float volt = adc * (5.0 / 1023.0);   /* ADC 10-bit و مرجع 5V */
    return volt * 100.0;                 /* LM35: 10mV لكل درجة */
}

void Fan_PWM_Init(void)
{
    TRISCbits.TRISC1 = 0;   /* RC1 / CCP2 مخرج */
    CCP2CON = 0x0C;         /* وضع PWM */
    PR2 = 0xFF;
    T2CON = 0x04;           /* تشغيل Timer2 */
}

void Fan_SetSpeed(unsigned char duty)
{
    CCPR2L = duty;          /* duty من 0 لـ 255 */
    CCP2CONbits.DC2B0 = 0;
    CCP2CONbits.DC2B1 = 0;
}

unsigned char Temperature_IsHot(void)
{
    return (Temperature_ReadC() > TEMP_THRESHOLD);
}

unsigned char Temperature_Warning(void)
{
    return Temperature_IsHot();
}
