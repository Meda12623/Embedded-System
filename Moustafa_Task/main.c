#include <p18f6722.h>
#include "light.h"

#pragma config OSC = HS, WDT = OFF, LVP = OFF, XINST = OFF, MCLRE = ON

void main(void)
{
    Light_Init();
    SevenSegment_Init();
    
    while(1)
    {
        Light_SetBrightness(200); // ??? ???????
        SevenSegment_Display(5);  // ???? ??? 5 ??? ??????
    }
}