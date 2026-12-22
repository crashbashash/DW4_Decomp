#ifndef DW4_IGUTILS_H
#define DW4_IGUTILS_H

/* How an animation goes on after its last key. */
enum IG_UTILS_PLAY_MODE {
    IG_UTILS_PLAY_MODE_REPEAT,
    IG_UTILS_PLAY_MODE_CLAMP,
    IG_UTILS_PLAY_MODE_BOUNCE,
    IG_UTILS_PLAY_MODE_LOOP,
    IG_UTILS_PLAY_MODE_BOUNCEONCE
};

/* The bits a nanosecond time loses on its way to a float. */
#define IG_UTILS_LONG_TIME_PRECISION_DROP 18
/* What is left counts units of so many seconds. */
#define IG_UTILS_LONG_TIME_DROPPED_UNIT ((1 << IG_UTILS_LONG_TIME_PRECISION_DROP) * 1e-9f)

#endif
