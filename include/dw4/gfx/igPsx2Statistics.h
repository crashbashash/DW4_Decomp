#ifndef DW4_GFX_IGPSX2STATISTICS_H
#define DW4_GFX_IGPSX2STATISTICS_H

#include "dw4/support/gap_classes.h"
#include "dw4/gfx/igGfx.h"
#include "dw4/p2/p2gs.h"


/* A statistics capture the registry's STATISTICS_CAPTURE_<n> sections configure (numCapture, startCapture,
 * stringCapture); the visual context keeps them in a list and prints each one's report when it completes. */
struct StatisticsCapture {
    int index;                    /* the n of STATISTICS_CAPTURE_<n> */
    int frameCount;               /* numCapture */
    int startCapture;             /* frames left before the capture starts, counted down past -frameCount */
    igStringObj *name;            /* stringCapture */
    bool active;
    p2Statistics start;           /* the counters when the capture started */
    p2Statistics end;             /* the counters when it completed */
    long long time;               /* the context's timer when the counters were last taken */
    char pad944[8];
    StatisticsCapture *next;
};

/* How often each state setter was handed the value the state already had, for the IG_GFX_STATISTIC_REDUNDANT_*
 * statistics from IG_GFX_STATISTIC_REDUNDANT_START on. */
#define redundantCount(statistic) g_redundantCounts[(statistic) - IG_GFX_STATISTIC_REDUNDANT_START]

extern "C" {
extern unsigned int g_redundantCounts[IG_GFX_STATISTIC_REDUNDANT_END + 1 - IG_GFX_STATISTIC_REDUNDANT_START];
/* The same for the states whose statistic is older than that range. */
extern long long g_redundantLightingCount;
extern long long g_redundantColorCount;
extern long long g_redundantVertexBlendingCount;
extern long long g_redundantShadeModeCount;
extern long long g_redundantClippingCount;

/* Particle array updates, and the particles they wrote. */
extern long long g_particleUpdateCount;
extern long long g_particleCount;
extern long long g_textureBytesAllocated;

/* The renderer's counters at the last two getStatistic calls; getStatisticValue reports their difference. */
extern p2Statistics g_statistics;
extern p2Statistics g_previousStatistics;
extern long long g_statisticsTime;
extern long long g_previousStatisticsTime;
extern int g_statisticsNeedReset;
}

#endif
