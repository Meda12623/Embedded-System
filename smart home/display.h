#ifndef DISPLAY_H
#define DISPLAY_H

void LCD_Init(void);
void LCD_Command(unsigned char cmd);
void LCD_Data(unsigned char dat);
void LCD_Clear(void);
void LCD_SetCursor(unsigned char row, unsigned char col);
void LCD_Write_Text(char *s);
void LCD_Write_RomText(const rom char *s);
void LCD_Write_Line(unsigned char row, const rom char *s);
void LCD_Write_Number(unsigned int n);

#endif
