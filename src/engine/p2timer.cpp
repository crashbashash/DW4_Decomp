#include "dw4/support/eekernel.h"
#include "dw4/sony/libkernl.h"
#include "dw4/p2/p2core.h"
#include "dw4/p2/p2timer.h"
#include <stdio.h>

#define T0_COUNT ((unsigned int *)0x10000000)
#define T0_MODE ((unsigned int *)0x10000010)
#define T0_COMP ((unsigned int *)0x10000020)
#define T1_COUNT ((unsigned int *)0x10000800)
#define T1_MODE ((unsigned int *)0x10000810)
#define T1_COMP ((unsigned int *)0x10000820)

#define P2_ALARM_COUNT 20

/* Timer 0 counts 576 ticks a millisecond. */
#define P2_TICKS_PER_MILLISECOND 576
/* Timer 1 counts 9.216 million ticks a second and overflows after 65536; the time is kept in units of 100 ns. */
#define P2_TIMER1_RATE 9216000
#define P2_TIME_UNITS_PER_SECOND 10000000
#define P2_NANOSECONDS_PER_TIME_UNIT 100
#define P2_TIME_UNITS_PER_WRAP (int)(65536LL * P2_TIME_UNITS_PER_SECOND / P2_TIMER1_RATE)
/* The compare register holds at most this many ticks; a longer delay wraps through it. */
#define P2_TIMER_SPAN 0xffff

/* A sleeping thread's alarm: its delay counts from the alarm before it in the pending list. */
typedef struct p2Alarm {
    int sema;
    int delay;
    struct p2Alarm *next;
} p2Alarm;

/* A timer's mode register (Tn_MODE), and what it counts: the bus clock, or every 16th or 256th tick of it. */
enum p2TimerClock {
    P2_CLOCK_BUS,
    P2_CLOCK_BUS_16,
    P2_CLOCK_BUS_256
};
typedef union p2TimerMode {
    unsigned int word;
    struct {
        unsigned int clock : 2;
        unsigned int gate : 1;
        unsigned int gateSource : 1;
        unsigned int gateMode : 2;
        unsigned int zeroReturn : 1;
        unsigned int countUp : 1;
        unsigned int compareInterrupt : 1;
        unsigned int overflowInterrupt : 1;
        unsigned int equalFlag : 1;
        unsigned int overflowFlag : 1;
        unsigned int pad : 20;
    } bits;
} p2TimerMode;

/* A timer's count or compare register (Tn_COUNT, Tn_COMP). */
typedef union p2TimerCount {
    unsigned int word;
    unsigned short value;
} p2TimerCount;

extern "C" {
void p2StartTimers(void);
void p2StopTimers(void);
int p2Timer1Handler(int cause);
int p2Timer0Handler(int cause);
void p2ArmAlarmTimer(void);
void p2InsertAlarm(p2Alarm *alarm, int milliseconds);
void p2AddAlarm(int sema, int milliseconds);
}

int p2WaitTimes[P2_WAIT_KINDS];
int p2AlarmWraps;
p2TimerMode p2Timer0Mode;
long long p2ClockOverflows;
long long p2NanosecondsBase;
p2TimerMode p2Timer1Mode;
p2Alarm p2Alarms[P2_ALARM_COUNT];
p2Alarm *p2PendingAlarms;
int p2AlarmSema;
int p2TimerUsers;
p2Alarm *p2FreeAlarms = p2Alarms;

/* The bit of a timer's mode register that says it wrapped (p2TimerMode.bits.overflowFlag). */
#define P2_TIMER_OVERFLOW_FLAG 11

void p2InitTimer(void) {
    if (p2TimerUsers++ == 0) {
        p2StartTimers();
    }
}

/* Stops both timer interrupts and wakes every thread still asleep. */
void p2StopTimers(void) {
    DisableIntc(P2_INTC_TIMER0);
    DisableIntc(P2_INTC_TIMER1);
    RemoveIntcHandler(P2_INTC_TIMER0, p2IntcHandlerIds[P2_INTC_TIMER0]);
    RemoveIntcHandler(P2_INTC_TIMER1, p2IntcHandlerIds[P2_INTC_TIMER1]);
    while (p2PendingAlarms != 0) {
        SignalSema(p2PendingAlarms->sema);
        p2PendingAlarms = p2PendingAlarms->next;
    }
    DeleteSema(p2AlarmSema);
}

void p2ShutdownTimer(void) {
    if (--p2TimerUsers == 0) {
        p2StopTimers();
    }
}

/* Links the alarm pool into the free list, installs both handlers and starts timer 1 counting
 * BUSCLK/16 with its overflow interrupt. */
void p2StartTimers(void) {
    struct SemaParam param = { 0, 1, 1, 0, 0, 0 };
    p2TimerCount count;

    for (int i = 0; i < P2_ALARM_COUNT; i++) {
        p2Alarms[i].next = &p2Alarms[i + 1];
    }
    p2Alarms[P2_ALARM_COUNT - 1].next = 0;
    p2IntcHandlerIds[P2_INTC_TIMER0] = AddIntcHandler(P2_INTC_TIMER0, p2Timer0Handler, 0);
    p2AlarmSema = CreateSema(&param);
    EnableIntc(P2_INTC_TIMER0);
    p2IntcHandlerIds[P2_INTC_TIMER1] = AddIntcHandler(P2_INTC_TIMER1, p2Timer1Handler, 0);
    EnableIntc(P2_INTC_TIMER1);
    p2Timer1Mode.bits.clock = P2_CLOCK_BUS_16;
    p2Timer1Mode.bits.gate = 0;
    p2Timer1Mode.bits.gateSource = 0;
    p2Timer1Mode.bits.gateMode = 0;
    p2Timer1Mode.bits.zeroReturn = 0;
    p2Timer1Mode.bits.compareInterrupt = 0;
    p2Timer1Mode.bits.overflowInterrupt = 1;
    p2Timer1Mode.bits.equalFlag = 1;
    p2Timer1Mode.bits.overflowFlag = 1;
    p2Timer1Mode.bits.countUp = 0;
    *T1_MODE = p2Timer1Mode.word;
    p2TimerCount compare;
    compare.value = 0;
    *T1_COMP = compare.word;
    count.value = P2_TIMER_SPAN;
    *T1_COUNT = count.word;
    p2Timer1Mode.bits.countUp = 1;
    *T1_MODE = p2Timer1Mode.word;
}

/* Timer 1 overflowed: the clock gains a wrap and the nanosecond base one wrap's worth of 100 ns
 * units; writing the flags back acknowledges the interrupt. */
int p2Timer1Handler(int cause) {
    p2TimerMode mode;

    p2ClockOverflows += (*T1_MODE >> P2_TIMER_OVERFLOW_FLAG) & 1;
    p2NanosecondsBase += P2_TIME_UNITS_PER_WRAP;
    mode.word = *T1_MODE;
    mode.bits.overflowFlag = 1;
    mode.bits.equalFlag = 1;
    *T1_MODE = mode.word;
    __asm__ __volatile__("sync\nei\n");
    return 0;
}

/* Timer 0 reached the compare value of the first pending alarm. While the alarm still has whole
 * wraps to wait out, the timer starts another; otherwise the alarms that are due signal their
 * semaphores and return to the pool, and the timer is armed for the next. */
int p2Timer0Handler(int cause) {
    if (p2AlarmWraps != 0) {
        p2Timer0Mode.bits.countUp = 0;
        *T0_MODE = p2Timer0Mode.word;
        p2AlarmWraps--;
        p2Timer0Mode.bits.zeroReturn = 0;
        p2Timer0Mode.bits.compareInterrupt = 0;
        p2Timer0Mode.bits.overflowInterrupt = 1;
        p2Timer0Mode.bits.equalFlag = 1;
        p2Timer0Mode.bits.overflowFlag = 1;
        p2Timer0Mode.bits.countUp = 1;
        *T0_MODE = p2Timer0Mode.word;
    } else {
        p2Timer0Mode.bits.countUp = 0;
        *T0_MODE = p2Timer0Mode.word;
        if (p2PendingAlarms != 0) {
            p2PendingAlarms->delay = 0;
            while (p2PendingAlarms != 0 && p2PendingAlarms->delay == 0) {
                iSignalSema(p2PendingAlarms->sema);
                p2Alarm *alarm = p2PendingAlarms;
                p2PendingAlarms = alarm->next;
                alarm->next = p2FreeAlarms;
                p2FreeAlarms = alarm;
            }
            if (p2PendingAlarms != 0) {
                p2ArmAlarmTimer();
                p2Timer0Mode.bits.countUp = 1;
                *T0_MODE = p2Timer0Mode.word;
            }
        }
    }
    __asm__ __volatile__("sync\nei\n");
    return 0;
}

void p2ReadClock(long long *time) {
    *time = *T1_COUNT | (p2ClockOverflows << 16);
}

/* The time since the timer was started: what its overflows have added up, and what it counts now. */
void p2ReadNanoseconds(long long *time) {
    unsigned int count = *T1_COUNT;
    float scaled = (float)P2_TIME_UNITS_PER_SECOND / P2_TIMER1_RATE * (float)count;
    unsigned int units = (unsigned int)scaled;
    *time = (p2NanosecondsBase + units) * P2_NANOSECONDS_PER_TIME_UNIT;
}

void p2Sleep(int seconds) {
    p2SleepMilliseconds(seconds * 1000);
}

void p2SleepMilliseconds(int milliseconds) {
    struct SemaParam param = { 0, 1, 0, 0, 0, 0 };

    int sema = CreateSema(&param);
    p2AddAlarm(sema, milliseconds);
    long long start;
    p2ReadClock(&start);
    WaitSema(sema);
    long long end;
    p2ReadClock(&end);
    p2WaitTimes[P2_WAIT_SLEEP] += (int)(end - start);
    DeleteSema(sema);
}

/* Inserts the alarm into the pending list, which keeps each delay relative to the one before. */
void p2InsertAlarm(p2Alarm *alarm, int milliseconds) {
    int elapsed;
    p2Alarm *prev;

    elapsed = 0;
    p2Alarm *cur = p2PendingAlarms;
    prev = 0;
    if (cur == 0) {
        alarm->delay = milliseconds;
        p2PendingAlarms = alarm;
        return;
    }
    while (cur != 0) {
        int delay = cur->delay;
        if (milliseconds < elapsed + delay) {
            alarm->next = cur;
            if (prev == 0) {
                alarm->delay = milliseconds;
                p2PendingAlarms->delay = p2PendingAlarms->delay - alarm->delay;
                p2PendingAlarms = alarm;
            } else {
                prev->next = alarm;
                alarm->delay = milliseconds - elapsed;
                p2Alarm *next = alarm->next;
                next->delay = next->delay - alarm->delay;
            }
            break;
        }
        prev = cur;
        elapsed += delay;
        cur = cur->next;
    }
    if (cur == 0) {
        prev->next = alarm;
        alarm->next = 0;
        alarm->delay = milliseconds - elapsed;
    }
}

/* Arms timer 0 for the first pending alarm: the compare register takes the delay's remainder
 * after its whole wraps, which the compare interrupt counts down first. */
void p2ArmAlarmTimer(void) {
    p2TimerCount count;

    int ticks = p2PendingAlarms->delay * P2_TICKS_PER_MILLISECOND;
    p2AlarmWraps = ticks / P2_TIMER_SPAN;
    p2TimerCount compare;
    compare.value = ticks % P2_TIMER_SPAN;
    *T0_COMP = compare.word;
    count.value = 0;
    *T0_COUNT = count.word;
    p2Timer0Mode.bits.clock = P2_CLOCK_BUS_256;
    p2Timer0Mode.bits.zeroReturn = 1;
    p2Timer0Mode.bits.compareInterrupt = 1;
    p2Timer0Mode.bits.overflowInterrupt = 0;
    p2Timer0Mode.bits.equalFlag = 1;
    p2Timer0Mode.bits.overflowFlag = 1;
}

/* Takes an alarm from the pool for the semaphore. Timer 0 stops while the pending list changes:
 * the first alarm's delay is first reduced by the time that has already run on it. */
void p2AddAlarm(int sema, int milliseconds) {
    int elapsed;

    WaitSema(p2AlarmSema);
    p2Timer0Mode.bits.countUp = 0;
    *T0_MODE = p2Timer0Mode.word;
    p2Alarm *alarm = p2FreeAlarms;
    if (alarm == 0) {
        fprintf(stderr, "TimerCallback resource exhausted.\n");
        return;
    }
    p2FreeAlarms = alarm->next;
    alarm->sema = sema;
    alarm->next = 0;
    int count = *(unsigned short *)T0_COUNT;
    if (p2PendingAlarms != 0) {
        int *delay = &p2PendingAlarms->delay;
        int ticks = *delay * P2_TICKS_PER_MILLISECOND;
        int wraps = ticks / P2_TIMER_SPAN;
        int remainder = ticks % P2_TIMER_SPAN;
        if (wraps == p2AlarmWraps) {
            elapsed = count;
        } else {
            elapsed = count + (remainder + (wraps - p2AlarmWraps) * P2_TIMER_SPAN);
        }
        *delay -= elapsed / P2_TICKS_PER_MILLISECOND;
    }
    p2InsertAlarm(alarm, milliseconds);
    p2ArmAlarmTimer();
    p2Timer0Mode.bits.countUp = 1;
    *T0_MODE = p2Timer0Mode.word;
    SignalSema(p2AlarmSema);
}
