#include "src/engine/audio/AudioLibrary.h"

#pragma push
#pragma readonly_strings on
#include "src/engine/audio/LibraryFront.inc"
#include "src/engine/audio/igAudioContext.inc"
#include "src/engine/audio/igPsx2AudioContext.inc"
#include "src/engine/audio/igPsx2AudioSourceList.inc"
#include "src/engine/audio/igPsx2AudioContext_tail.inc"
#include "src/engine/audio/igPsx2Thread.inc"
#include "src/engine/audio/igPsx2AudioContext_tail2.inc"

/* Constructed by __sinit_AudioLibrary.cpp. */
igSmartPointer<Gap::Audio::igPsx2AudioSourceList> g_audioSources(0, kRetainReference);
#pragma pop
