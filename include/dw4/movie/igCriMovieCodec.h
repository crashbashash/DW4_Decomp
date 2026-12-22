#ifndef DW4_MOVIE_IGCRIMOVIECODEC_H
#define DW4_MOVIE_IGCRIMOVIECODEC_H

#include "dw4/movie/igMovieCodec.h"
#include "dw4/audio/igAudioContext.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igVisualContext.h"
#include "dw4/movie/igMovieInfo.h"

namespace Gap {
/* Plays CRI Sofdec movies. 24 bytes. */
class igCriMovieCodec : public igMovieCodec {
public:
    bool _initialized;                             /* +12 */
    char _pad13[3];
    igSmartPointer<igVisualContext> _visualContext; /* +16 */
    igSmartPointer<igAudioContext> _audioContext;  /* +20 */
    IG_OBJECT_DEFINE(igCriMovieCodec)
private:
    static igMetaField *k_initialized;
public:
    static igMetaField *k_visualContext;
    static igMetaField *k_audioContext;
    virtual void userAllocateFields(bool allocatePersistentFields);
    virtual void userDeallocateFields();
    virtual bool isReentrant();
    virtual void setContext(igVisualContext *visualContext, igAudioContext *audioContext);
    virtual bool loadMovie(igMovieInfo *mi);
    virtual bool unloadMovie(igMovieInfo *mi);
    virtual bool playMovie(igMovieInfo *mi);
    virtual bool pauseMovie(igMovieInfo *mi, igMovieInfo::IG_MOVIE_STATE state = igMovieInfo::IG_MOVIE_PAUSE);
    virtual bool nextFrame(igMovieInfo *mi);
    virtual bool initializeDrawing(igMovieInfo *mi, igSmartPointer<igVisualContext> visualContext);
    virtual bool releaseDrawing(igMovieInfo *mi);
    virtual bool checkState(igMovieInfo *mi);
    static void *criMalloc(void *userObj, unsigned int size);
    static void *criMallocAligned(void *userObj, unsigned int size, unsigned char align);
    static void criFree(void *userObj, void *memory);
};
}

#endif
