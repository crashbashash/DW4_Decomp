/* timeralarm.c - one-shot alarms on top of the timer counters: each alarm owns a counter whose
 * handler calls the alarm's callback, and is freed when the callback returns 0. */
#include "dw4/sony/libkernl.h"

typedef unsigned long u_long;

#define TIMER_ALARMS 64

/* An alarm's id is its address shifted up by 4 with the low byte of its counter's id (odd, so never
 * 0) below it; the alarms are 16-byte aligned. */
typedef struct Alarm {
    struct Alarm *next;
    volatile int counter;
    AlarmCallback callback;
    void *arg;
} Alarm;

/* the part of an alarm's id that its counter's id has too */
#define ALARM_KEY_MASK 0xff
#define ALARM_OF(id) ((Alarm *)(((unsigned int)(id) >> 8) << 4))
#define ALARM_ID(a, counter) (((int)(a) << 4) | ((counter) & (ALARM_KEY_MASK & ~1)) | 1)

int SetTimerHandler(int id, u_long schedule, int (*handler)(int, int, int, Alarm *), Alarm *arg);
int iSetTimerHandler(int id, u_long schedule, int (*handler)(int, int, int, Alarm *), Alarm *arg);

static Alarm g_AlarmBuf[TIMER_ALARMS];
static Alarm *g_pFreeAlarm;

int _sceTimerAlarmInit(void)
{
    int i;
    g_pFreeAlarm = g_AlarmBuf;
    for (i = TIMER_ALARMS - 1; i >= 0; i--) g_AlarmBuf[i].next = &g_AlarmBuf[i + 1];
    g_AlarmBuf[TIMER_ALARMS - 1].next = 0;
    return 0;
}

/* The counter's handler: calls the callback with the alarm's id, and frees the alarm (returning -1,
 * which stops the counter's handler) when the callback returns 0. */
static int AlarmHandler(int counter, int schedule, int actual, Alarm *alarm)
{
    int next;
    next = alarm->callback(ALARM_ID(alarm, counter), schedule, actual, alarm->arg);
    if (next == 0) {
        alarm->next = g_pFreeAlarm;
        g_pFreeAlarm = alarm;
        alarm->counter = 0;
        return -1;
    }
    return next;
}

int SetTimerAlarm(u_long clocks, AlarmCallback callback, void *arg)
{
    Alarm *alarm;
    Alarm *head;
    int counter;
    int intr;
    if (callback == 0) return KE_ILLEGAL_HANDLER;
    intr = DIntr();
    head = g_pFreeAlarm;
    if (head) g_pFreeAlarm = head->next;
    alarm = head;
    if (alarm == 0) {
        if (intr) EIntr();
        return KE_NONE_FREE;
    }
    counter = AllocTimerCounter();
    if (counter < 0) {
        alarm->next = g_pFreeAlarm;
        g_pFreeAlarm = alarm;
        alarm->counter = 0;
        if (intr) EIntr();
        return counter;
    }
    alarm->callback = callback;
    alarm->arg = arg;
    alarm->counter = counter;
    SetTimerHandler(counter, clocks, AlarmHandler, alarm);
    StartTimerCounter(counter);
    if (intr) EIntr();
    return ALARM_ID(alarm, counter);
}

int iSetTimerAlarm(u_long clocks, AlarmCallback callback, void *arg)
{
    Alarm *alarm;
    Alarm *head;
    int counter;
    if (callback == 0) return KE_ILLEGAL_HANDLER;
    head = g_pFreeAlarm;
    if (head) g_pFreeAlarm = head->next;
    alarm = head;
    if (alarm == 0) return KE_NONE_FREE;
    counter = iAllocTimerCounter();
    if (counter < 0) {
        alarm->next = g_pFreeAlarm;
        g_pFreeAlarm = alarm;
        alarm->counter = 0;
        return counter;
    }
    alarm->callback = callback;
    alarm->arg = arg;
    alarm->counter = counter;
    iSetTimerHandler(counter, clocks, AlarmHandler, alarm);
    iStartTimerCounter(counter);
    return ALARM_ID(alarm, counter);
}

/* Frees an alarm and its counter. An id that does not fit the counter the alarm has now is refused. */
int ReleaseTimerAlarm(int id)
{
    Alarm *alarm;
    int intr;
    alarm = ALARM_OF(id);
    intr = DIntr();
    if (id < 0 || ((id ^ alarm->counter) & ALARM_KEY_MASK) != 0) {
        if (intr) EIntr();
        return KE_ILLEGAL_ID;
    }
    FreeTimerCounter(alarm->counter);
    alarm->next = g_pFreeAlarm;
    g_pFreeAlarm = alarm;
    alarm->counter = 0;
    if (intr) EIntr();
    return 0;
}

int iReleaseTimerAlarm(int id)
{
    Alarm *alarm;
    int result;
    alarm = ALARM_OF(id);
    if (id < 0 || ((id ^ alarm->counter) & ALARM_KEY_MASK) != 0) return KE_ILLEGAL_ID;
    result = iFreeTimerCounter(alarm->counter);
    if (result == 0) {
        alarm->next = g_pFreeAlarm;
        g_pFreeAlarm = alarm;
        alarm->counter = 0;
    }
    return result;
}
