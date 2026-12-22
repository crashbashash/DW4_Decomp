#ifndef DW4_GAME_SOUNDTYPES_H
#define DW4_GAME_SOUNDTYPES_H

/* beCri::_dataType: every cue streams from the AFS archives, or the effects sit in sound banks. */
enum CriDataType { CRI_DATA_ADX = 0, CRI_DATA_SFP = 1 };

/* beCriAudio::_audioType: an ADX stream played from a file or from memory, or a sound-bank voice. */
enum CriAudioType { AUDIO_ADX_FILE = 1, AUDIO_ADX_MEMORY = 2, AUDIO_SNDF = 3 };

/* An ADX level, in 0.1 dB, that means silence. */
enum { ADX_SILENT = -999 };

#endif
