#ifndef DW4_AUDIO_LIBRARY_H
#define DW4_AUDIO_LIBRARY_H

#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igResult.h"

/* igPsx2Thread's virtual functions this unit calls (the class is not converted). ABI view only: never instantiated. */
class igPsx2ThreadCalls {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9();
    virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27();
    virtual igResult start();
    virtual void d29();
    virtual int isRunning();
    virtual igResult setFunction(void *function);
    virtual void d32();
    virtual igResult setArg(void *arg);
};

/* The source flags as the sound module reads them. */
union SourceFlagWord {
    struct {
        unsigned char startPlaying : 1;
        unsigned char stereo : 1;
        unsigned char loop : 1;
        unsigned char flag3 : 1;
        unsigned char takesNoData : 1;
        unsigned char flag5 : 1;
        unsigned char flag6 : 1;
        unsigned char flag7 : 1;
        unsigned char value8 : 5;
    } flags;
    int word;
};

extern igSmartPointer<Gap::Audio::igPsx2AudioSourceList> g_audioSources;

#include "dw4/audio/igPsx2AudioSource.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igMemoryPoolContext.h"
#include "dw4/core/igObjectSystem.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/core/igThread.h"
#include "dw4/sony/libkernl.h"
#include <stdio.h>
#include <string.h>
extern "C" {
#include "dw4/sony/sif.h"
}
#include <math.h>
#include "dw4/core/igResult.h"
#include "dw4/core/igMemoryPoolView.h"
extern "C" {
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igRawRefMetaField.h"
#include "dw4/core/igUnsignedIntMetaField.h"
#include "dw4/core/igPsx2File.h"
#include "dw4/core/igSemaphore.h"
#include "dw4/sony/sifdev.h"
#include "dw4/core/igPsx2IopRpcConnection.h"

/* The streaming thread's side of the sound module (igPsx2AudioContext::open and startStreamingThread install them). */
void igPsx2AudioContext_OnSourceEnd(void *packet);
void igPsx2AudioContext_OnStreamRequest(void *packet);
void igPsx2AudioContext_StreamingThread(int (*callback)(int));
igResult Gap__Core__igPsx2Thread__vfunc_35(igPsx2Thread *self, void *arg);
igResult Gap__Core__igPsx2Thread__vfunc_33(igPsx2Thread *self, void *function);
}

#endif
