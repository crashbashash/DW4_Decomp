#ifndef DW4_MOVIE_IGMOVIEMANAGER_H
#define DW4_MOVIE_IGMOVIEMANAGER_H

#include "dw4/insight/igInfoManager.h"
#include "dw4/audio/igAudioContext.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gui/igRendererOrderedList.h"
#include "dw4/movie/igMovieCodecList.h"
#include "dw4/movie/igMovieInfoList.h"
#include "dw4/movie/igMovieRenderer.h"

namespace Gap {
/* Plays the movies: asks their codecs for the next picture and builds the scene that shows it. 40 bytes. */
class igMovieManager : public igInfoManager {
public:
    igSmartPointer<igMovieInfoList> _movieList;    /* +16 */
    bool _audioDisabled;                           /* +20 */
    char _pad21[3];
    igSmartPointer<igAudioContext> _audio;         /* +24 */
    igSmartPointer<igMovieCodecList> _codecList;   /* +28 */
    igSmartPointer<igMovieRenderer> _movieRenderer; /* +32 */
    igSmartPointer<igRendererOrderedList> _rendererList; /* +36 */
    IG_OBJECT_DEFINE(igMovieManager)
private:
    static igMetaField *k_movieList;
public:
    static igMetaField *k_audioDisabled;
    static igMetaField *k_audio;
    static igMetaField *k_codecList;
    static igMetaField *k_movieRenderer;
    static igMetaField *k_rendererList;
    virtual void registerToInsight();
    virtual void unRegisterFromInsight();
    virtual void begin();
    virtual void end();
    virtual bool appendInfo(igInfo *info);
    virtual void removeAllInfos();
    virtual void update();
    virtual bool removeInfo(igInfo *info);
    virtual bool buildScene(igMovieInfo *mi);
    virtual int getMovieState(const char *path); /* our name */
    void initializeDrawing(igSmartPointer<igVisualContext> visualContext);
    void releaseDrawing(); /* our name */
    void updateMovies(); /* our name */
};
}

namespace Gap {
/* A movie manager holds the renderer, so the class that this reads is complete only here. */
inline void igMovieRenderer::setMovieManager(igMovieManager *movieManagerParam) {
    _movieManager = movieManagerParam;
}
}

#endif
