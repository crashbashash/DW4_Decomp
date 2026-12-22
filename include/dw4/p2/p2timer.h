/* p2timer.h - the p2 renderer's clock, alarms and wait-time statistics.
 *
 * Timer 1 counts at BUSCLK/16 (9.216 MHz); its overflow interrupt extends the 16-bit count to 64
 * bits, which is the renderer's clock. Timer 0 counts at BUSCLK/256 (576 ticks a millisecond) and
 * drives the alarms: a thread that sleeps takes an alarm, which holds its semaphore and a delay in
 * milliseconds relative to the alarm before it, and the timer 0 compare interrupt signals each alarm
 * as its delay runs out. The waiting code of the renderer adds the clock time it spends blocked to
 * the counters below, which the statistics block reports. */
#ifndef DW4_P2_P2TIMER_H
#define DW4_P2_P2TIMER_H

#ifdef __cplusplus
extern "C" {
#endif

void p2InitTimer(void);
void p2ShutdownTimer(void);
void p2ReadClock(long long *time);
void p2ReadNanoseconds(long long *time);
void p2Sleep(int seconds);
void p2SleepMilliseconds(int milliseconds);

/* What a thread's time was lost to; p2GetStatistics reports all but the last two. */
enum p2WaitKind {
    P2_WAIT_UNUSED_0,
    P2_WAIT_UNUSED_1,
    P2_WAIT_UNUSED_2,
    P2_WAIT_DMA,
    P2_WAIT_SWAP,
    P2_WAIT_FINISH,
    P2_WAIT_UNUSED_3,
    P2_WAIT_SLEEP,
    P2_WAIT_UNUSED_4,
    P2_WAIT_VU0_LOCK,
    P2_WAIT_KINDS
};

/* The time waited so far, in ticks of p2ReadClock, by p2WaitKind. */
extern int p2WaitTimes[P2_WAIT_KINDS];

#ifdef __cplusplus
}
#endif

#endif
