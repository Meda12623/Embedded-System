#ifndef KEYPAD_H
#define KEYPAD_H

/* Interface for 4x4 Matrix Keypad (Amr)
 * Rows (inputs):     RB1 - RB4
 * Columns (outputs): RB5 - RB7, RC6
 */

void Keypad_Init(void);

/* Non-blocking. Returns the ASCII of a NEW key press:
 *   '0'-'9', '*', '#', 'A'-'D'
 * or 0 when nothing was pressed. A held key is returned only once. */
unsigned char Keypad_GetKey(void);

/* Returns and clears the last 'A'-'D' menu key seen by Keypad_GetKey().
 * Allows UI_Update() to handle menu keys without modifying security.c. */
unsigned char Keypad_PopMenuKey(void);

#endif
