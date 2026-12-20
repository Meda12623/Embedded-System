#ifndef SECURITY_H
#define SECURITY_H

/* ------------------------------------------------------------------
 * security.h  
 * Password authentication, servo door lock (RC7), buzzer/LED alarm
 * (RD6 / RD7).  MPLAB C18, PIC18F6722.
 * ------------------------------------------------------------------ */

/* ---- Settings (change here only) ---------------------------------- */

/* Crystal in MHz (HS mode, no PLL, so Fcy = Fosc/4).
 * MUST match the clock set on the PIC in Proteus.
 * Used for the servo pulse width AND to convert Timer0 ticks to ms. */
#ifndef SEC_FOSC_MHZ
#define SEC_FOSC_MHZ          8
#endif

#define SEC_PASSWORD_LEN      4        /* digits (password is in security.c) */
#define SEC_MAX_ATTEMPTS      3        /* wrong tries before the alarm        */
#define SEC_OPEN_MS           5000UL   /* door stays unlocked                 */
#define SEC_LOCKOUT_MS        10000UL  /* alarm / lockout duration            */
#define SEC_MSG_MS            2000UL   /* "Wrong Password" message time       */
#define SEC_ENTRY_TIMEOUT_MS  10000UL  /* idle time while typing -> cancel    */

/* ---- API ---------------------------------------------------------- */

void Security_Init(void);        /* call once at start (after Timer0_Init) */
void Security_Update(void);      /* call every main-loop pass, non-blocking */

unsigned char Security_IsBusy(void);        /* 1 = security is using the LCD  */
unsigned char Security_IsUnlocked(void);    /* 1 = door unlocked              */
unsigned char Security_IsAlarmActive(void); /* 1 = alarm owns RD6/RD7         */

#endif
