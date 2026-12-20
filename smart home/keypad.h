#ifndef KEYPAD_H
#define KEYPAD_H

/* Interface that security.c expects from keypad module.
  */

void Keypad_Init(void);

/* Non-blocking. Returns the ASCII of a NEW key press:
 *   '0'-'9', '*', '#', 'A'-'D'
 * or 0 when nothing was pressed. A held key must be returned only once
 * (debounce + wait for release inside the function). */
unsigned char Keypad_GetKey(void);

#endif
