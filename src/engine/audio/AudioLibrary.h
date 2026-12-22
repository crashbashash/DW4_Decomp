#ifndef DW4_AUDIO_LIBRARY_H
#define DW4_AUDIO_LIBRARY_H

#include "dw4/audio/igPsx2AudioContext.h"
#include "dw4/audio/igPsx2AudioSourceList.h"
#include "dw4/core/igBoolMetaField.h"
#include "dw4/core/igIntMetaField.h"
#include "dw4/core/igMemoryPool.h"
#include "dw4/core/igMemoryRefMetaField.h"
#include "dw4/core/igObjectRefMetaField.h"
#include "dw4/core/igRawRefMetaField.h"
#include "dw4/core/igUnsignedIntMetaField.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igResult.h"

/* The source flags as the sound module reads them. */
union SourceFlagWord {
    struct {
        unsigned char formatGiven : 1;
        unsigned char stereo : 1;
        unsigned char loop : 1;
        unsigned char option : 1;
        unsigned char takesNoData : 1;
        unsigned char streamed : 1;
        unsigned char voiceGiven : 1;
        unsigned char core : 1;
        unsigned char voice : 5;
    } flags;
    int word;
};

extern igSmartPointer<igPsx2AudioSourceList> g_audioSources;

#include "dw4/audio/igPsx2AudioSource.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igDataLists.h"
#include "dw4/core/igMemoryPoolHandles.h"
#include "dw4/core/igArkCore.h"
#include "dw4/core/igMetaObject.h"
#include "dw4/sony/libkernl.h"
#include <stdio.h>
#include <string.h>
extern "C" {
#include "dw4/sony/sif.h"
}
#include "dw4/support/eekernel.h"
#include <math.h>
#include "dw4/core/igResult.h"
extern "C" {
#include "dw4/core/igPsx2File.h"
#include "dw4/core/igSemaphore.h"
#include "dw4/sony/sifdev.h"

/* The streaming thread's side of the sound module (igPsx2AudioContext::open and startStreamingThread install them). */
void igPsx2AudioContext_OnSourceEnd(void *packet, void *);
void igPsx2AudioContext_OnStreamRequest(void *packet, void *);
void *igPsx2AudioContext_StreamingThread(void *callback);
}

#endif
