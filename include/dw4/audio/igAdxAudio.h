#ifndef DW4_AUDIO_IGADXAUDIO_H
#define DW4_AUDIO_IGADXAUDIO_H

#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igStringRef.h"

struct AdxtObj;

namespace Gap {
/* Plays one ADX sound. 48 bytes. */
class igAdxAudio : public igObject {
public:
    char *_pWorkArea;                              /* +8 */
    int _iWorkSize;                                /* +12 */
    int _iMaxHandles;                              /* +16 */
    int _iMaxChannels;                             /* +20 */
    int _iType;                                    /* +24 */
    int _iMaxStreams;                              /* +28 */
    int _iMaxFrequency;                            /* +32 */
    bool _bIsInitialized;                          /* +36 */
    char _pad37[3];
    igStringRef _filename;                         /* +40 */
    struct AdxtObj *_adxt;                         /* +44 */
    IG_OBJECT_DEFINE(igAdxAudio)
private:
    static igMetaField *k_pWorkArea;
public:
    static igMetaField *k_iWorkSize;
    static igMetaField *k_iMaxHandles;
    static igMetaField *k_iMaxChannels;
    static igMetaField *k_iType;
    static igMetaField *k_iMaxStreams;
    static igMetaField *k_iMaxFrequency;
    static igMetaField *k_bIsInitialized;
    static igMetaField *k_filename;
    virtual void userInstantiate(bool fromPersistentObject);
    virtual void userRelease();
    int initialize(int maxChannels, int type, int maxStreams, int maxFrequency);
    struct AdxtObj *createHandle(int maxChannels, int type, int maxStreams, int maxFrequency, bool initializeNow);
    int startMemory(void *data, int size);
    bool createHandleAndStartFile(const char *name, int maxChannels, int type, int maxStreams, int maxFrequency);
    bool startFile(const char *name);
    void stop();
    void pause(int pause);
    int getPauseState();
    void shutdown();
    void setOutVolume(int volume);
    int getOutVolume();
    int getStatus();
};
}

#endif
