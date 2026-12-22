/* The watchdog thread. Code that waits for the hardware or another thread sets its bit in
 * p2DmaWatchFlags.busy and clears it when the wait ends; every four seconds the watchdog copies
 * busy into seen, and gives up if a bit it copied last time is still set. It also gives up when
 * p2WatchdogTicks, which p2SubmitDmaPacket resets, reaches 60. */
#include <stdio.h>
#include <stdlib.h>
#include "dw4/support/eekernel.h"
#include "dw4/p2/p2core.h"
#include "dw4/p2/p2dma.h"
#include "dw4/p2/p2timer.h"
#include "dw4/p2/p2watchdog.h"
#include "dw4/p2/renderState.h"

extern "C" {
void p2PrintWatchdogReport(void);
void p2RunWatchdog(void *arg);
}

int p2WatchdogThread = -1;
int p2WatchdogDisabled = 1;
char p2WatchdogStack[0x1000];
/* other threads and the DMA handlers write these words while the thread runs */
volatile p2DmaWatch p2DmaWatchFlags;
volatile int p2WatchdogTicks;

void p2StartWatchdog(void) {
    struct ThreadParam param = { 0, p2RunWatchdog, p2WatchdogStack, sizeof(p2WatchdogStack), _gp, 1 };

    int thread = GetThreadId();
    int priority = ChangeThreadPriority(thread, 2);
    if (priority > 2) {
        ChangeThreadPriority(thread, priority);
    }
    p2WatchdogThread = CreateThread(&param);
    _StartThread(p2WatchdogThread, 0);
}

/* Lists the VU programs of the three function tables with their names and whether each is loaded, then the waits that
 * timed out. The tables stand one behind the other in p2FunctionTables. The last name, for a lock
 * of VU0, is not reached; nothing waits for one. */
void p2PrintWatchdogReport(void) {
    static char *watchNames[] = {
        "PacketBuffer", "DMAFinishSequence", "Swapbuffers", "FinishSequence", "TextureUnbind", "DMAVIF0",
        "DMAVIF1", "DMAGIF", "VSync", "VU0UcodeLoad", "VU0Lock", 0
    };
#define P2_LAST_WATCHED_WAIT 9 /* VU0UcodeLoad */
    int *handle0;

    int n = 0;
    printf("Function table 0 (%d)\n", p2FunctionTableSizes[0]);
    char *name0;
    for (int i = 0; i < p2FunctionTableSizes[0]; i++, n++) {
        handle0 = &p2FunctionTables[n];
        name0 = p2GetVuProgramName(*handle0);
        printf("Handle %d (%d) : %s (%d)\n", n, *handle0, name0, p2IsVuProgramLoaded(*handle0));
    }
    printf("Function table 1 (%d)\n", p2FunctionTableSizes[1]);
    int *handle1;
    for (int j = 0; j < p2FunctionTableSizes[1]; j++, n++) {
        handle1 = &p2FunctionTables[n];
        char *name1 = p2GetVuProgramName(*handle1);
        printf("Handle %d (%d) : %s (%d)\n", n, *handle1, name1, p2IsVuProgramLoaded(*handle1));
    }
    printf("Function table 2 (%d)\n", p2FunctionTableSizes[2]);
    int *handle2;
    for (int k = 0; k < p2FunctionTableSizes[2]; k++, n++) {
        handle2 = &p2FunctionTables[n];
        char *name2 = p2GetVuProgramName(*handle2);
        printf("Handle %d (%d) : %s (%d)\n", n, *handle2, name2, p2IsVuProgramLoaded(*handle2));
    }
    printf("\tTimeouts: ");
    int bit = 0;
    do {
        if (p2DmaWatchFlags.seen & (1u << bit)) {
            printf("%s ", watchNames[bit]);
        }
        bit++;
    } while (bit <= P2_LAST_WATCHED_WAIT);
    printf("\n");
}

/* How often the watchdog looks, and how many looks without a packet sent end the program. */
#define P2_WATCHDOG_SECONDS 4
#define P2_WATCHDOG_LOOKS 60

/* The watchdog's thread. A wait that was there at the last look and still is ends the program with a report, and so do
 * four minutes without a packet. */
void p2RunWatchdog(void *arg) {
    printf("watchdog started\n");
    for (;;) {
        do {
            p2Sleep(P2_WATCHDOG_SECONDS);
        } while (p2WatchdogDisabled != 0);
        if (p2DmaWatchFlags.seen != 0) {
            printf("\n *** Timeout 0x%x\n", p2DmaWatchFlags.seen);
            p2PrintWatchdogReport();
            abort();
        }
        p2DmaWatchFlags.seen = p2DmaWatchFlags.busy;
        if (++p2WatchdogTicks < P2_WATCHDOG_LOOKS) {
            continue;
        }
        printf("watchdog timer expired!\n");
        abort();
        exit(1);
    }
}
