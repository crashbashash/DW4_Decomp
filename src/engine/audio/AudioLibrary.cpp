#include "src/engine/audio/AudioLibrary.h"

#pragma push
#pragma readonly_strings on
#include "src/engine/audio/odl/AudioLibrary.inc"
#include "src/engine/audio/odl/igAudioContext.inc"
#include "src/engine/audio/odl/igPsx2AudioContext.inc"
#include "src/engine/audio/odl/igPsx2AudioSourceList.inc"
#include "src/engine/audio/igPsx2AudioContext.inc"

/* Constructed by __sinit_AudioLibrary.cpp. */
igSmartPointer<Gap::Audio::igPsx2AudioSourceList> g_audioSources(0, kRetainReference);
#pragma pop
