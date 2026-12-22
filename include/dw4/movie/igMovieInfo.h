#ifndef DW4_MOVIE_IGMOVIEINFO_H
#define DW4_MOVIE_IGMOVIEINFO_H

#include "dw4/core/igInfo.h"
#include "dw4/attrs/igTextureList.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/core/igStringRef.h"
#include "dw4/gfx/igGfx.h"
#include "dw4/gfx/igImage.h"
#include "dw4/movie/igTextureBindAttrList.h"
#include "dw4/scenegraph/igSceneInfo.h"

namespace Gap {
/* A movie to play: its file, size and sound, and the textures it is shown on. 104 bytes. */
class igMovieInfo : public igInfo {
public:
    enum IG_MOVIE_TYPE { IG_MOVIE_TYPE_DEFAULT, IG_MOVIE_TYPE_VIDEO, IG_MOVIE_TYPE_AUDIO, IG_MOVIE_TYPE_BOTH };
    enum IG_MOVIE_STATE { IG_MOVIE_PLAY, IG_MOVIE_PAUSE, IG_MOVIE_ENDED };
    igStringRef _path;                             /* +20 */
    IG_MOVIE_TYPE _type;                           /* +24 */
    bool _loop;                                    /* +28 */
    char _pad29[3];
    int _width;                                    /* +32 */
    int _height;                                   /* +36 */
    int _audioChannel;                             /* +40 */
    int _audioVolume;                              /* +44 */
    igSmartPointer<igTextureBindAttrList> _videoTextures; /* +48 */
    IG_GFX_TEXTURE_FILTER _minificationFilter;     /* +52 */
    IG_GFX_TEXTURE_FILTER _magnificationFilter;    /* +56 */
    int _tileWidth;                                /* +60 */
    int _tileHeight;                               /* +64 */
    igStringRef _codecType;                        /* +68 */
    igSmartPointer<igMovieCodec> _codec;           /* +72 */
    IG_MOVIE_STATE _state;                         /* +76 */
    igSmartPointer<igSceneInfo> _sceneInfo;        /* +80 */
    igSmartPointer<igImage> _runtimeImage;         /* +84 */
    igSmartPointer<igTextureList> _runtimeTextures; /* +88 */
    IG_GFX_TEXTURE_FORMAT _imageFormat;            /* +92 */
    igSmartPointer<igObject> _userdata;            /* +96 */
    int _bitrate;                                  /* +100 */
    IG_OBJECT_DEFINE(igMovieInfo)
private:
    static igMetaField *k_path;
public:
    static igMetaField *k_type;
    static igMetaField *k_loop;
    static igMetaField *k_width;
    static igMetaField *k_height;
    static igMetaField *k_audioChannel;
    static igMetaField *k_audioVolume;
    static igMetaField *k_videoTextures;
    static igMetaField *k_minificationFilter;
    static igMetaField *k_magnificationFilter;
    static igMetaField *k_tileWidth;
    static igMetaField *k_tileHeight;
    static igMetaField *k_codecType;
    static igMetaField *k_codec;
    static igMetaField *k_state;
    static igMetaField *k_sceneInfo;
    static igMetaField *k_runtimeImage;
    static igMetaField *k_runtimeTextures;
    static igMetaField *k_imageFormat;
    static igMetaField *k_userdata;
    static igMetaField *k_bitrate;
    static igMetaEnum *getIG_MOVIE_TYPEMetaEnum();
private:
    static igMetaEnum *IG_MOVIE_TYPE_Meta;
public:
    static igMetaEnum *getIG_MOVIE_STATEMetaEnum();
private:
    static igMetaEnum *IG_MOVIE_STATE_Meta;
public:
    inline const char *getPath() const { return _path.p; }
    inline void setPath(const char *path) { _path = path; }
    inline IG_MOVIE_TYPE getType() const { return _type; }
    inline void setType(IG_MOVIE_TYPE type) { _type = type; }
    inline void setLoop(bool loopParam) { _loop = loopParam; }
    inline bool getLoop() const { return _loop; }
    inline int getWidth() const { return _width; }
    inline void setWidth(int width) { _width = width; }
    inline int getHeight() const { return _height; }
    inline void setHeight(int height) { _height = height; }
    inline void setAudioChannel(int audioChannelParam) { _audioChannel = audioChannelParam; }
    inline int getAudioChannel() const { return _audioChannel; }
    inline void setAudioVolume(int audioVolumeParam) { _audioVolume = audioVolumeParam; }
    inline int getAudioVolume() const { return _audioVolume; }
    inline void setVideoTextures(igTextureBindAttrList *videoTexturesParam) { _videoTextures = videoTexturesParam; }
    inline igTextureBindAttrList *getVideoTextures() const { return _videoTextures; }
    inline void setMinificationFilter(IG_GFX_TEXTURE_FILTER minificationFilterParam) { _minificationFilter = minificationFilterParam; }
    inline IG_GFX_TEXTURE_FILTER getMinificationFilter() const { return _minificationFilter; }
    inline void setMagnificationFilter(IG_GFX_TEXTURE_FILTER magnificationFilterParam) { _magnificationFilter = magnificationFilterParam; }
    inline IG_GFX_TEXTURE_FILTER getMagnificationFilter() const { return _magnificationFilter; }
    inline int getTileWidth() const { return _tileWidth; }
    inline void setTileWidth(int width) { _tileWidth = width; }
    inline int getTileHeight() const { return _tileHeight; }
    inline void setTileHeight(int height) { _tileHeight = height; }
    inline void setCodecType(const char *codecTypeParam) { _codecType = codecTypeParam; }
    inline const char *getCodecType() const { return _codecType.p; }
    inline igMovieCodec *getCodec() const { return _codec; }
    inline IG_MOVIE_STATE getState() const { return _state; }
    inline void setState(IG_MOVIE_STATE state) { _state = state; }
    inline void setSceneInfo(igSceneInfo *sceneInfoParam) { _sceneInfo = sceneInfoParam; }
    inline igSceneInfo *getSceneInfo() const { return _sceneInfo; }
    inline void setRuntimeImage(igImage *runtimeImageParam) { _runtimeImage = runtimeImageParam; }
    inline igImage *getRuntimeImage() const { return _runtimeImage; }
    inline void setRuntimeTextures(igTextureList *runtimeTexturesParam) { _runtimeTextures = runtimeTexturesParam; }
    inline igTextureList *getRuntimeTextures() const { return _runtimeTextures; }
    inline void setImageFormat(IG_GFX_TEXTURE_FORMAT imageFormatParam) { _imageFormat = imageFormatParam; }
    inline IG_GFX_TEXTURE_FORMAT getImageFormat() const { return _imageFormat; }
    inline void setUserdata(igObject *userdataParam) { _userdata = userdataParam; }
    inline igObject *getUserdata() const { return _userdata; }
    inline void setBitrate(int bitrateParam) { _bitrate = bitrateParam; }
    inline int getBitrate() const { return _bitrate; }
    static int IG_MOVIE_DEFAULT_TILE_WIDTH;
    static int IG_MOVIE_DEFAULT_TILE_HEIGHT;
    static bool _useExactPath;
    static inline void setUseExactPath(bool b) { _useExactPath = b; }
    static inline bool getUseExactPath() { return _useExactPath; }
    static bool getTiles(igMovieInfo *mi, int &tileWidth, int &tileHeight, int &hTiles, int &vTiles);
};
}

#endif
