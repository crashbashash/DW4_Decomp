/* CRI SJCRS: the critical section the stream joints take, and the count of server passes running. */
#include "dw4/cri/svm.h"
#include "dw4/cri/sj.h"

static int sjcrs_svr_cnt = 0;
static int sjcrs_reserved = 0; /* no function reads it */
static int sjcrs_word = 0; /* only SJCRS_ClearWord touches it */

void SJCRS_Init(void)
{
    sjcrs_svr_cnt = 0;
}

void SJCRS_Finish(void)
{
    sjcrs_svr_cnt = 0;
}

void SJCRS_BeginSvr(void)
{
    sjcrs_svr_cnt++;
}

void SJCRS_EndSvr(void)
{
    sjcrs_svr_cnt--;
}

/* Nothing calls it, and nothing else uses the word; what it was for is not known. */
int *SJCRS_ClearWord(void)
{
    sjcrs_word = 0;
    return &sjcrs_word;
}

void SJCRS_Lock(void)
{
    SVM_Lock();
}

void SJCRS_Unlock(void)
{
    SVM_Unlock();
}
