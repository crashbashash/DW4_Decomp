#ifndef DW4_AUDIO_IGPSX2AUDIOCONTEXT_H
#define DW4_AUDIO_IGPSX2AUDIOCONTEXT_H

#include "dw4/audio/igAudioContext.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igPsx2IopRpcConnection.h"
#include "dw4/core/igResult.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igThread.h"
#include "dw4/windowinput/igWindow.h"

struct igPsx2AudioSource;
struct igWaveFormat;

namespace Gap {
namespace Audio {
/* Plays sounds through a server on the IOP. 52 bytes. */
class igPsx2AudioContext : public igAudioContext {
public:
    igSmartPointer<igPsx2IopRpcConnection> _connection; /* +12 */
    igSmartPointer<igThread> _streamingThread;     /* +16 */
    igSmartPointer<igWindow> _window;              /* +20 */
    unsigned int _sdInitValue;                     /* +24 */
    int _callBackForSetSourceDataASync;            /* +28 */
    unsigned int _maxWavCount;                     /* +32 */
    unsigned int _maxVagCount;                     /* +36 */
    int *_batchMemory;                             /* +40 */
    int _batchOffset;                              /* +44 */
    igSmartPointer<igWindow> _lastRequestID;       /* +48 */
    IG_OBJECT_DEFINE(igPsx2AudioContext)
private:
    static igMetaField *k_connection;
public:
    static igMetaField *k_streamingThread;
    static igMetaField *k_window;
    static igMetaField *k_sdInitValue;
    static igMetaField *k_callBackForSetSourceDataASync;
    static igMetaField *k_maxWavCount;
    static igMetaField *k_maxVagCount;
    static igMetaField *k_batchMemory;
    static igMetaField *k_batchOffset;
    static igMetaField *k_lastRequestID;
    virtual void initDefaults();
    virtual void releaseDefaults();
    virtual void setImmediateMode(int mode);
    virtual igResult open();
    virtual void close();
    virtual void setWindow(igWindow *window);
    virtual igWindow *getWindow();
    virtual int createSource();
    virtual igResult destroySource(int index);
    virtual void setSourceFormat(int index, igWaveFormat *format);
    virtual igResult setSourceData(int index, void *data, int parameter, int size);
    virtual igResult loadSoundFile(int index, char *name, igWaveFormat *format);
    virtual unsigned short getSourceDataAlignment();
    virtual igResult setSourceVolume(int index, float volume);
    virtual igResult setSourcePan(int index, float pan);
    virtual igResult setSourcePitch(int index, float pitch);
    virtual igResult setSourcePosition(int index, int position);
    virtual int getSourcePosition(int index);
    virtual bool isSourcePlaying(int index);
    virtual void playSource(int index);
    virtual void updateSource(int index);
    virtual void setSourceLoop(int index, bool loop);
    virtual void stopSource(int index);
    virtual void beginUpdates();
    virtual void endUpdates();
    virtual void flush();
    virtual igResult setSourceDataAsync(int index, void *data, int parameter, int size, int callback);
    virtual igResult isSourceDataLoaded(int index, int request);
    virtual void linkSources(int first, int second);
    virtual void pauseSource(int index);
    virtual void *getModuleInfo();
    virtual void getModuleStatus(int *word0, int *word1, int *word2, int *word3);
    virtual void setSourceBufferSize(int index, int size);
    virtual void startStreamingThread(int (*callback)(int));
    virtual int allocateStreamMemory(int size);
    virtual void freeStreamMemory(int address);
    virtual void setSourceTakesNoData(int index);
    virtual void setSourceStreamed(int index);
    virtual void setSourceCore(int index, int core);
    virtual void setSourceVoice(int index, int core, int voice);
    virtual void setSourceOption(int index, int value);
private:
    unsigned packVolume(const igPsx2AudioSource *source) const;
public:
    int packSourceFlags(const igPsx2AudioSource *source) const;
    igResult uploadSource(int index, void *data, int parameter, int size, bool async, int callback, bool vag);
};
}
}

#endif
