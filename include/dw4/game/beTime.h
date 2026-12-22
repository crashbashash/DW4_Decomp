#ifndef DW4_GAME_BETIME_H
#define DW4_GAME_BETIME_H

/* World time counts nanoseconds; the game runs at 60 frames a second. */
#define NANOSECONDS_PER_FRAME (1e9f / 60.0f)

/* The length of `frames` 60 Hz frames in the insight clock's nanoseconds. The parameter is const: b52 binds an
 * inlined function's const parameter to its argument before the body, so the caller's field is loaded ahead
 * of the body's other operands. */
static inline long long FramesToTime(const float frames) { return (long long)(1e9f * frames / 60.0f); }

/* An animation clock counts in ticks of 2^18 nanoseconds, so that a float holds the count. */
#define CLOCK_TICK_SHIFT 18

/* Timers run in nanoseconds; durations arrive in frames at 60 per second. */
static inline long long framesToTime(int frames) { return (long long)frames * 1000000000 / 60; }

#endif
