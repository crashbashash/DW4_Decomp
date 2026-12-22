#ifndef DW4_SCENEGRAPH_IGENBAYAANIMATIONSOURCE_H
#define DW4_SCENEGRAPH_IGENBAYAANIMATIONSOURCE_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/enbaya/PgAnimationStream.h"

class PgAnimationStream;
struct igMatrix44f;
namespace Gap {
namespace Sg {
/* An animation in Enbaya's compressed format, shared by the tracks that read from it. 40 bytes. */
class igEnbayaAnimationSource : public igObject {
public:
    enum PLAY_MODE { REPEAT, CLAMP, BOUNCE, LOOP, OFFSET_CLAMP };
    unsigned char _interpolationMethod[3];         /* +8 */
    unsigned char _drivenChannels;                 /* +11 */
    PLAY_MODE _playMode;                           /* +12 */
    float _lastUpdateTimef;                        /* +16 */
    char _pad20[4];
    long long _lastUpdateTime;                     /* +24 */
    PgAnimationStream *_enbayaAnimationStream;     /* +32 */
    char _pad36[4];
    IG_OBJECT_DEFINE(igEnbayaAnimationSource)
private:
    static igMetaField *k_interpolationMethod;
public:
    static igMetaField *k_drivenChannels;
    static igMetaField *k_playMode;
    static igMetaField *k_lastUpdateTimef;
    static igMetaField *k_lastUpdateTime;
protected:
    static igMetaField *k_enbayaAnimationStream;
public:
    inline void setDrivenChannels(unsigned char drivenChannelsParam) { _drivenChannels = drivenChannelsParam; }
    inline unsigned char getDrivenChannels() const { return _drivenChannels; }
    inline void setPlayMode(PLAY_MODE playModeParam) { _playMode = playModeParam; }
    inline PLAY_MODE getPlayMode() const { return _playMode; }
    virtual void userResetFields(bool resetPersistent);
    virtual void postFileRead();
    virtual bool getMatrix(igMatrix44f &matrix, long long time, int trackId);
    virtual bool getMatrix(igMatrix44f &matrix, long long time, int *cachedLastTimeFrame, int flags, int trackId);
    virtual bool evaluateRotation(float *quaternion, long long time, int trackId); /* our name */
    virtual bool evaluateRotation(float *quaternion, long long time, int *cachedLastTimeFrame, int flags, int trackId); /* our name */
    virtual bool evaluateRotationAndTranslation(float *quaternion, float *translation, long long time, int trackId); /* our name */
    virtual bool evaluateRotationAndTranslation(float *quaternion, float *translation, long long time, int *cachedLastTimeFrame, int flags, int trackId); /* our name */
    long long getLastFrameTime();
    static igMetaEnum *getPLAY_MODEMetaEnum();
private:
    static igMetaEnum *PLAY_MODE_Meta;
public:
    static void userRegister();
    static void userUnregister();
    static void arkRegisterUser();
    static void _classDestructor();
};
}
}

extern "C" {

extern float g_enbayaPlayOnceEndOffset;

}

#endif
