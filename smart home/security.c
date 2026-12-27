/* ------------------------------------------------------------------
 * security.c  
 *
 * Flow:  IDLE -> (digit pressed) -> ENTERING -> '#' ->
 *          correct : GRANTED (servo unlock, welcome then home status,
 *                    auto re-lock after SEC_OPEN_MS)
 *          wrong   : DENIED  (message) -> ENTERING again
 *          3 wrong : ALARM   (buzzer + LED, countdown, keypad ignored) -> IDLE
 *
 * Keys:  '#' (when idle) = show prompt, 0-9 digits,  '#' = enter,  '*' = clear (twice = cancel)
 *
 * Uses : Keypad_GetKey()          (keypad.h  - Amr)
 *        LCD_Clear / LCD_SetCursor / LCD_Data   (display.h - Amr)
 *        Timer_GetTicks()         (timer.h   - Mina, read only)
 *        EmergencyStop_IsActive() (devices.h - Nadia)
 * Does NOT use Timer_StartDeviceTimeout() (that one belongs to the
 * device auto-off in main).
 * ------------------------------------------------------------------ */
#include <p18f6722.h>
#include <delays.h>
#include "security.h"
#include "keypad.h"
#include "display.h"
#include "timer.h"
#include "devices.h"
#include "temperature.h"

/* ---- Pins --------------------------------------------------------- */
#define SERVO_PIN    LATCbits.LATC7
#define SEC_BUZZER   LATDbits.LATD6
#define SEC_LED      LATDbits.LATD7

/* ---- Password ----------------------------------------------------- */
static const rom char g_password[] = "1234";   /* must be SEC_PASSWORD_LEN chars */

/* ---- Servo timing ------------------------------------------------- */
#define SERVO_LOCK_US       1000UL   /* 1.0 ms pulse = locked   */
#define SERVO_UNLOCK_US     2000UL   /* 2.0 ms pulse = unlocked */
#define SERVO_PERIOD_US     20000UL  /* one pulse every 20 ms   */
#define SERVO_BURST_PULSES  25       /* 25 x 20 ms = 0.5 s per move */

/* microseconds -> number of Delay10TCYx units (10 instruction cycles each)
 * cycles = us * Fosc(MHz) / 4   ->   units = cycles / 10                 */
#define SEC_US_TO_UNITS(us) \
    ((unsigned int)(((unsigned long)(us) * SEC_FOSC_MHZ) / 40UL))

/* ---- Timer0 ticks -------------------------------------------------
 * timer.c: T0CON=0x8B (1:16), preload 0x3CB0 -> 50000 counts
 *          = 800000 Fcy per tick  ->  tick = 3200 / Fosc(MHz)  ms     */
#define SEC_TICK_MS         (3200UL / SEC_FOSC_MHZ)
#define SEC_MS_TO_TICKS(ms) \
    ((unsigned int)(((unsigned long)(ms) + SEC_TICK_MS - 1UL) / SEC_TICK_MS))

#define OPEN_TICKS     SEC_MS_TO_TICKS(SEC_OPEN_MS)
#define LOCKOUT_TICKS  SEC_MS_TO_TICKS(SEC_LOCKOUT_MS)
#define MSG_TICKS      SEC_MS_TO_TICKS(SEC_MSG_MS)
#define ENTRY_TICKS    SEC_MS_TO_TICKS(SEC_ENTRY_TIMEOUT_MS)

/* ---- State -------------------------------------------------------- */
#define SEC_IDLE      0
#define SEC_ENTERING  1
#define SEC_GRANTED   2
#define SEC_DENIED    3
#define SEC_ALARM     4

static unsigned char g_state     = SEC_IDLE;
static unsigned char g_len       = 0;
static unsigned char g_tries     = 0;     /* wrong attempts so far */
static unsigned char g_door_open = 0;
static unsigned int  g_t0        = 0;     /* tick stamp of current state */
static char          g_buf[SEC_PASSWORD_LEN];
static unsigned char g_overflow  = 0;     /* more digits than the password */
static unsigned char g_status    = 0;     /* home status already shown     */
static unsigned char g_secs      = 0;     /* countdown value on the LCD    */

/* ---- Time helpers ------------------------------------------------- */
static unsigned int Sec_Now(void)
{
    unsigned int a, b;
    do {                         /* 16-bit read while ISR may update it */
        a = Timer_GetTicks();
        b = Timer_GetTicks();
    } while (a != b);
    return a;
}

static unsigned char Sec_Elapsed(unsigned int start, unsigned int ticks)
{
    return ((unsigned int)(Sec_Now() - start) >= ticks) ? 1 : 0;
}

static void Sec_Delay10(unsigned int units)
{
    while (units > 250)
    {
        Delay10TCYx(250);
        units -= 250;
    }
    if (units)
        Delay10TCYx((unsigned char)units);
}

/* ---- Servo (software PWM on RC7) ---------------------------------- */
static void Servo_Move(unsigned int pulse_units, unsigned int low_units)
{
    unsigned char i;
    for (i = 0; i < SERVO_BURST_PULSES; i++)
    {
        SERVO_PIN = 1;
        Sec_Delay10(pulse_units);
        SERVO_PIN = 0;
        Sec_Delay10(low_units);
    }
}

static void Servo_Lock(void)
{
    Servo_Move(SEC_US_TO_UNITS(SERVO_LOCK_US),
               SEC_US_TO_UNITS(SERVO_PERIOD_US - SERVO_LOCK_US));
}

static void Servo_Unlock(void)
{
    Servo_Move(SEC_US_TO_UNITS(SERVO_UNLOCK_US),
               SEC_US_TO_UNITS(SERVO_PERIOD_US - SERVO_UNLOCK_US));
}

/* ---- LCD helpers (ROM strings, always 16 chars wide) --------------- */
static void Sec_Print(const rom char *s)
{
    while (*s)
    {
        LCD_Data((unsigned char)*s);
        s++;
    }
}

static void Sec_Line(unsigned char row, const rom char *s)
{
    LCD_SetCursor(row, 0);
    Sec_Print(s);
}

static void Sec_ShowPrompt(void)
{
    Sec_Line(0, "Enter Password  ");
    Sec_Line(1, "                ");
}

/* Room temperature and device status, shown after access is granted */
static void Sec_ShowStatus(void)
{
    unsigned int temp;

    temp = (unsigned int)Temperature_ReadC();

    Sec_Line(0, "Temp: ");
    LCD_Write_Number(temp);
    Sec_Print(" C      ");

    Sec_Line(1, "D1:");
    Sec_Print(Device1_GetStatus() ? "ON " : "OFF");
    Sec_Print("  D2:");
    Sec_Print(Device2_GetStatus() ? "ON " : "OFF");
    Sec_Print("  ");
}

/* Lockout countdown on row 1, redrawn only when the second changes */
static void Sec_ShowCountdown(void)
{
    unsigned int  passed;
    unsigned char secs;

    passed = (unsigned int)(Sec_Now() - g_t0);
    if (passed >= LOCKOUT_TICKS)
        return;

    secs = (unsigned char)(((unsigned long)(LOCKOUT_TICKS - passed)
                            * SEC_TICK_MS + 999UL) / 1000UL);
    if (secs == g_secs)
        return;
    g_secs = secs;

    Sec_Line(1, "Locked: ");
    LCD_Write_Number(secs);
    Sec_Print(" s     ");
}

/* ---- State changes ------------------------------------------------ */
static void Sec_ToIdle(void)
{
    g_state = SEC_IDLE;
    g_len = 0;
    LCD_Clear();                 /* main redraws on its next update */
}

static void Sec_StartEntry(void)
{
    g_state = SEC_ENTERING;
    g_len = 0;
    g_overflow = 0;
    Sec_ShowPrompt();
    g_t0 = Sec_Now();
}

static void Sec_StartAlarm(void)
{
    g_state = SEC_ALARM;
    SEC_BUZZER = 1;
    SEC_LED = 1;
    Sec_Line(0, "Access Denied   ");
    g_t0 = Sec_Now();
    g_secs = 0;
    Sec_ShowCountdown();
}

static void Sec_Submit(void)
{
    unsigned char i;
    unsigned char match = 1;

    if (g_overflow || g_len != SEC_PASSWORD_LEN)
        match = 0;

    for (i = 0; i < SEC_PASSWORD_LEN; i++)
    {
        if (g_buf[i] != g_password[i])
            match = 0;
    }

    g_len = 0;

    if (match)
    {
        g_tries = 0;
        Sec_Line(0, "Access Granted  ");
        Sec_Line(1, "Welcome         ");
        Servo_Unlock();
        g_door_open = 1;
        g_state = SEC_GRANTED;
        g_status = 0;
        g_t0 = Sec_Now();        /* open time counts after the move */
    }
    else
    {
        g_tries++;
        if (g_tries >= SEC_MAX_ATTEMPTS)
        {
            Sec_StartAlarm();
        }
        else
        {
            Sec_Line(0, "Access Denied   ");
            LCD_SetCursor(1, 0);
            Sec_Print("Tries left: ");
            LCD_Data((unsigned char)('0' + (SEC_MAX_ATTEMPTS - g_tries)));
            Sec_Print("   ");
            g_state = SEC_DENIED;
            g_t0 = Sec_Now();
        }
    }
}

/* ---- Public API --------------------------------------------------- */
void Security_Init(void)
{
    TRISCbits.TRISC7 = 0;        /* servo  */
    TRISDbits.TRISD6 = 0;        /* buzzer */
    TRISDbits.TRISD7 = 0;        /* LED    */

    SERVO_PIN  = 0;
    SEC_BUZZER = 0;
    SEC_LED    = 0;

    g_state = SEC_IDLE;
    g_len = 0;
    g_tries = 0;

    Servo_Lock();                /* start with the door locked */
    g_door_open = 0;
}

void Security_Update(void)
{
    unsigned char key;

    /* Emergency stop overrides everything: drop any typing session,
     * leave the door / alarm as they are, ignore the keypad. */
    if (EmergencyStop_IsActive())
    {
        if (g_state == SEC_ENTERING || g_state == SEC_DENIED)
        {
            g_state = SEC_IDLE;
            g_len = 0;
        }
        if (g_state == SEC_GRANTED && Sec_Elapsed(g_t0, OPEN_TICKS))
        {
            Servo_Lock();            /* still re-lock on time */
            g_door_open = 0;
            g_state = SEC_IDLE;      /* LCD keeps the emergency message */
        }
        return;
    }

    key = Keypad_GetKey();       /* always read, so keys never pile up */

    if (g_state != SEC_IDLE)
        (void)Keypad_PopMenuKey();   /* A-D do nothing while busy */

    switch (g_state)
    {
    case SEC_IDLE:
        if (key >= '0' && key <= '9')
        {
            Sec_StartEntry();
            g_buf[0] = (char)key;
            LCD_SetCursor(1, 0);
            LCD_Data('*');
            g_len = 1;
        }
        else if (key == '#')
        {
            Sec_StartEntry();            /* show the prompt before typing */
        }
        break;

    case SEC_ENTERING:
        if (key >= '0' && key <= '9')
        {
            if (g_len < SEC_PASSWORD_LEN)
            {
                g_buf[g_len] = (char)key;
                LCD_SetCursor(1, g_len);
                LCD_Data('*');
                g_len++;
            }
            else
            {
                g_overflow = 1;          /* extra digit = wrong password */
            }
            g_t0 = Sec_Now();
        }
        else if (key == '*')
        {
            if (g_len == 0)
            {
                Sec_ToIdle();            /* second '*' = cancel */
            }
            else
            {
                g_len = 0;
                g_overflow = 0;
                Sec_Line(1, "                ");
                g_t0 = Sec_Now();
            }
        }
        else if (key == '#')
        {
            if (g_len > 0)
                Sec_Submit();            /* too short also = denied */
            else
                g_t0 = Sec_Now();
        }
        else if (Sec_Elapsed(g_t0, ENTRY_TICKS))
        {
            Sec_ToIdle();                /* nobody is typing: give LCD back */
        }
        break;

    case SEC_GRANTED:
        if (Sec_Elapsed(g_t0, OPEN_TICKS))
        {
            Servo_Lock();
            g_door_open = 0;
            Sec_ToIdle();
        }
        else if (!g_status && Sec_Elapsed(g_t0, MSG_TICKS))
        {
            Sec_ShowStatus();
            g_status = 1;
        }
        break;

    case SEC_DENIED:
        if (Sec_Elapsed(g_t0, MSG_TICKS))
            Sec_StartEntry();            /* back to a fresh prompt */
        break;

    case SEC_ALARM:
        SEC_BUZZER = 1;                  /* keep outputs on */
        SEC_LED = 1;
        if (Sec_Elapsed(g_t0, LOCKOUT_TICKS))
        {
            SEC_BUZZER = 0;
            SEC_LED = 0;
            g_tries = 0;
            Sec_ToIdle();
        }
        else
        {
            Sec_ShowCountdown();
        }
        break;

    default:
        Sec_ToIdle();
        break;
    }
}

unsigned char Security_IsBusy(void)
{
    return (g_state != SEC_IDLE) ? 1 : 0;
}

unsigned char Security_IsUnlocked(void)
{
    return g_door_open;
}

unsigned char Security_IsAlarmActive(void)
{
    return (g_state == SEC_ALARM) ? 1 : 0;
}
