#ifndef UI_H
#define UI_H

/* ------------------------------------------------------------------
 * ui.h  -  Keypad/LCD User Interface & Menu Controller (Amr)
 *
 * Keys handled when Security is idle:
 *   'A' : Toggle Device 1 (Relay 1) ON / OFF
 *   'B' : Toggle Device 2 (Relay 2) ON / OFF
 *   'C' : Switch LCD screen (Home <-> Devices & Door Status)
 *   'D' : Return to Home screen
 * ------------------------------------------------------------------ */

#define UI_SCREEN_HOME     0
#define UI_SCREEN_DEVICES  1

void UI_Init(void);
void UI_Update(void);
unsigned char UI_GetScreen(void);
void UI_ShowDeviceScreen(void);

#endif
