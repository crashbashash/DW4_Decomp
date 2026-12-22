#ifndef DW4_GAME_SOUNDTYPES_H
#define DW4_GAME_SOUNDTYPES_H

/* beSoundData::_type and beCriHandle::_type: what a cue is, and which cues beCri::stopGroup stops (either effect type stops
 * both). Only the last effect type falls silent while the game is frozen. */
enum SoundType {
    SOUND_NONE = 0,
    SOUND_BGM = 1,
    SOUND_ENV = 2,
    SOUND_EFFECT = 3,
    SOUND_EFFECT_FREEZES = 4,
    SOUND_ALL = 5
};

/* beCri::_dataType: every cue streams from the AFS archives, or the effects sit in sound banks. */
enum CriDataType { CRI_DATA_ADX = 0, CRI_DATA_SFP = 1 };

/* beCriAudio::_audioType: an ADX stream played from a file or from memory, or a sound-bank voice. */
enum CriAudioType { AUDIO_ADX_FILE = 1, AUDIO_ADX_MEMORY = 2, AUDIO_SNDF = 3 };

/* An ADX level, in 0.1 dB, that means silence. */
enum { ADX_SILENT = -999 };

/* beCriVolume::_isExec: whether a fade runs. Nothing uses 1 and 2. */
enum { FADE_OFF = 0, FADE_RUNNING = 3 };

#endif
