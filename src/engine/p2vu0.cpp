/* VU0 ownership: code that runs a VU0 microcode program holds the VU0 lock around it. */
#include "dw4/support/eekernel.h"
#include "dw4/p2/p2core.h"
#include "dw4/p2/p2semaphore.h"
#include "dw4/p2/p2timer.h"
#include "dw4/p2/p2vu0.h"

#define P2_VU0_REQUESTS 64

/* A VU0 request record; the free ones form a list. */
typedef struct p2Vu0Request {
    struct p2Vu0Request *next;
    int f4;
    int f8;
} p2Vu0Request;

/* The VU0 lock: its semaphore and the tag of the code holding it. */
struct p2Vu0Lock {
    int sema;
    int f4;
    const char *owner;
};

int p2Vu0Program;
p2Vu0Request p2Vu0Requests[P2_VU0_REQUESTS];
p2Vu0Request *p2FreeVu0Requests;
int p2Vu0LoadSema;
p2Vu0Lock p2Vu0LockState;

int p2GetVu0Program(void) {
    return p2Vu0Program;
}

/* Makes the semaphores, the first time the display is opened, and links the requests into the free list. One semaphore lets
 * one user at a time have VU0; for the other, meant for loading programs by its name, nobody waits. The fourth word of a
 * semaphore's description, the number of threads that wait, only means something when the kernel fills it in. */
void p2InitVu0(void) {
    struct SemaParam loadParam = { 0, P2_VU0_REQUESTS, 0, 2, 0, 0 };
    struct SemaParam lockParam = { 0, P2_VU0_REQUESTS, 1, 16, 0, 0 };   /* 1: free from the start */
    p2Vu0Request *request;

    if (p2FirstOpen != 0) {
        p2Vu0LoadSema = CreateSema(&loadParam);
        p2Vu0LockState.sema = CreateSema(&lockParam);
        p2Vu0Request **link = &p2FreeVu0Requests;
        for (request = p2Vu0Requests; request < p2Vu0Requests + P2_VU0_REQUESTS; request++) {
            *link = request;
            request->next = 0;
            link = &request->next;
        }
    }
}

/* Waits for the VU0 lock, takes it for `owner` (a trace tag such as "p2lighting") and adds the time
 * waited to p2WaitTimes. */
void p2LockVu0(const char *owner) {
    long long start;

    p2ReadClock(&start);
    p2BlockOnSema(p2Vu0LockState.sema);
    long long end;
    p2ReadClock(&end);
    p2Vu0LockState.owner = owner;
    p2WaitTimes[P2_WAIT_VU0_LOCK] += (int)(end - start);
}

void p2UnlockVu0(void) {
    p2Vu0LockState.owner = 0;
    SignalSema(p2Vu0LockState.sema);
}
