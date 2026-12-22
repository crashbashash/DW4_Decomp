#include "dw4/support/reflected.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/maths/igMatrix44f.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igMathConstants.h"

/* The size of an MPEG macroblock: a tile this wide holds one column of the decoded picture. */
enum { kMacroblockSize = 16 };

#include "dw4/core/igMetaObject.h"

extern "C" {

#include "dw4/core/igObject.h"
#include "dw4/core/igMemoryPoolContext.h"
#include <string.h>
#include "dw4/core/igDataLists.h"
#include "dw4/core/igReport.h"
#include "dw4/movie/igMovieCodecList.h"
#include "dw4/movie/igMovieInfoList.h"
#include "dw4/insight/igInsightCore.h"
#include "dw4/scenegraph/igAttrSet.h"
#include "dw4/scenegraph/igGeometry.h"
#include "dw4/scenegraph/igCamera.h"
#include "dw4/scenegraph/igTransform.h"
#include "dw4/scenegraph/igSceneInfo.h"
#include "dw4/gfx/igImage.h"
#include "dw4/attrs/igTextureAttr.h"
#include "dw4/attrs/igTextureBindAttr.h"
#include "dw4/attrs/igTextureList.h"
#include "dw4/movie/igTextureBindAttrList.h"
#include "dw4/attrs/igBlendStateAttr.h"
#include "dw4/attrs/igTextureStateAttr.h"
#include "dw4/attrs/igGeometryAttr.h"
#include "dw4/gfx/igVertexArray.h"
#include "dw4/core/igNamedObject.h"
#include "dw4/scenegraph/igGroup.h"
#include <stdio.h>
#include "dw4/cri/cri_adxt.h"

#include "dw4/movie/igMovieManager.h"
#include "dw4/movie/igMovieRenderer.h"
#include "dw4/movie/igMovieCodec.h"
#include "dw4/scenegraph/igPlanarShadowShader.h"
#include "dw4/support/emptyString.h"
extern int g_movieDefaultTileWidth;
extern int g_movieDefaultTileHeight;
extern unsigned char g_movieUnknownCodecMuted;
extern unsigned char g_movieStartFailedMuted;
extern unsigned char g_movieSceneFailedMuted;
extern unsigned char g_moviePlayFailedMuted;
extern unsigned char g_movieSceneRootTypeMuted;
extern unsigned char g_movieSceneNoTextureBindsMuted;
extern unsigned char g_movieSceneNoSizeMuted;
extern unsigned char g_movieRendererNoManagerMuted;
extern char text_Could_not_create_a_codec_of_type[];
extern char text_Failed_to_start_movie_s[];
extern char text_Failed_to_create_the_scene_for_m[];
extern char text_Failed_to_play_movie_info_s[];
extern char text_igMovieRenderer_initializeDrawin[];
extern char Auto_generated_scene_graph_doesn_t_have_the_right_structure_wrong_root_type[];
extern char Auto_generated_scene_graph_doesn_t_have_the_right_structure_no_texture_binds[];
extern char Scene_Root[];
extern char Movie_camera[];
extern char Default_primitive_camera[];
extern char s_Scene[];
extern char Failed_to_build_the_scene_for_a_movie_info[];
}

/* The pool the manager creates objects in: its own, unless the user pool is selected. */
static inline igMemoryPoolView *MovieAllocator(Gap::igMovieManager *self) {
    igMemoryPoolView *pool = self->getMemoryPool();
    return g_useOwnerAllocator ? pool : Memory_GetAllocatorBySelector(kIGMemoryPoolHandleUser1);
}

/* Gives the movie renderer its reference to the manager. */
static inline void SetMovieManager(Gap::igMovieRenderer *renderer, Gap::igMovieManager *manager) {
    renderer->_movieManager = manager;
}

static inline void SetVertexArray(Gap::Attrs::igGeometryAttr *attr, Gap::Gfx::igVertexArray *vertices) {
    attr->_vertexArray = vertices;
}

/* A movie's name for a report: the empty string when it has none. */
static inline const char *MovieName(Gap::igMovieInfo *movie) {
    const char *name = movie->_name.p;
    const char *shown;
    if (name != 0) {
        shown = name;
    } else {
        shown = emptyString;
    }
    return shown;
}

/* The smallest power of two at least n (1 for n below 2): the size of the texture a tile goes in. */
static inline int NextPowerOfTwo(int n) {
    if (n < 2) return 1;
    int rest = n - 1;
    int bits = 0;
    while ((rest >>= 1) != 0) bits++;
    return 1 << (bits + 1);
}

static inline Gap::Sg::igSceneInfo *AsSceneInfo(Gap::Core::igObject *object) {
    if (object != 0 && object->isOfType(Gap::Sg::igSceneInfo::getClassMeta())) {
        return (Gap::Sg::igSceneInfo *)object;
    }
    return 0;
}

static inline Gap::Sg::igAttrSet *AsAttrSet(Gap::Core::igObject *object) {
    if (object != 0 && object->isOfType(Gap::Sg::igAttrSet::getClassMeta())) {
        return (Gap::Sg::igAttrSet *)object;
    }
    return 0;
}

static inline Gap::Attrs::igTextureBindAttr *AsTextureBindAttr(Gap::Core::igObject *object) {
    if (object != 0 && object->isOfType(Gap::Attrs::igTextureBindAttr::getClassMeta())) {
        return (Gap::Attrs::igTextureBindAttr *)object;
    }
    return 0;
}

static inline Gap::igMovieInfo *AsMovieInfo(Gap::Core::igObject *object) {
    if (object != 0 && object->isOfType(Gap::igMovieInfo::getClassMeta())) {
        return (Gap::igMovieInfo *)object;
    }
    return 0;
}

namespace Gap {

/* The tiles a movie's frame is cut into: the movie's tile size, else the default, capped at the
 * frame; a size of -1 is one tile across the frame. */
int igMovieInfo::getTiles(igMovieInfo *mi, int &tileWidth, int &tileHeight, int &hTiles, int &vTiles) {
    int size;
    size = mi->_tileWidth;
    tileWidth = (size != -1) ? size : g_movieDefaultTileWidth;
    size = mi->_tileHeight;
    tileHeight = (size != -1) ? size : g_movieDefaultTileHeight;
    if (tileWidth == -1) {
        tileWidth = mi->_width;
        hTiles = 1;
    } else {
        if (mi->_width < tileWidth) tileWidth = mi->_width;
        hTiles = mi->_width / tileWidth;
        if (mi->_width % tileWidth != 0) hTiles = hTiles + 1;
    }
    if (tileHeight == -1) {
        tileHeight = mi->_height;
        vTiles = 1;
    } else {
        if (mi->_height < tileHeight) tileHeight = mi->_height;
        vTiles = mi->_height / tileHeight;
        if (mi->_height % tileHeight != 0) vTiles = vTiles + 1;
    }
    return 1;
}

void igMovieManager::registerToInsight()
{
}

void igMovieManager::unRegisterFromInsight() {
    removeAllInfos();
}

/* Hands the visual context to the codec of every playing movie. */
void igMovieManager::initializeDrawing(igSmartPointer<igVisualContext> visualContext) {
    for (int i = 0; i < _movieList->getCount(); i++) {
        igMovieInfo *movie = _movieList->get(i);
        movie->_codec->initializeDrawing(movie, visualContext);
    }
}

/* Has the codec of every playing movie release what it draws with. */
void igMovieManager::releaseDrawing() {
    for (int i = 0; i < _movieList->getCount(); i++) {
        igMovieInfo *movie = _movieList->get(i);
        movie->_codec->releaseDrawing(movie);
    }
}

void igMovieManager::begin()
{
}

void igMovieManager::end()
{
}

/* Starts a movie: finds a reusable codec of the movie's codec type or creates one, opens the movie
 * in it, builds its scene (an ADX stream needs none) and starts it, then schedules the manager and
 * puts the movie renderer in place of the insight's renderers, which it keeps until the last movie
 * stops. Returns false when the movie cannot be played. */
bool igMovieManager::appendInfo(igInfo *info) {
    int i;
    igMovieInfo *movie = AsMovieInfo(info);
    if (movie != 0) {
        const char *codecType = movie->_codecType.p;
        if (codecType != 0) {
            if (_movieList != 0) {
                if (_movieList->find(movie, 0) != -1) return 0;
            }
            igSmartPointer<igMovieCodec> codec(0, kRetainReference);
            if (_codecList != 0) {
                for (i = 0; i < _codecList->getCount(); i++) {
                    igMovieCodec *candidate = _codecList->get(i);
                    if (strcmp((const char *)candidate->getMeta()->_name, codecType) == 0) {
                        codec = candidate;
                        break;
                    }
                }
            }
            if (codec == 0) {
                int meta = igObjectSystem_FindMetaByNameDefault(codecType);
                if (meta == 0) {
                    if (g_movieUnknownCodecMuted == 0) {
                        int answer = igReportError(text_Could_not_create_a_codec_of_type, codecType);
                        if (answer != 1) {
                            if (answer == 2) g_movieUnknownCodecMuted = 1;
                        }
                    }
                    return 0;
                }
                Gap::Core::igObject *created = (Gap::Core::igObject *)igMetaObject_CreateInstance((igMetaObject *)meta, MovieAllocator(this));
                igMovieCodec *createdCodec;
                if (created != 0 && created->isOfType(igMovieCodec::getClassMeta())) {
                    createdCodec = (igMovieCodec *)created;
                } else {
                    createdCodec = 0;
                }
                codec = createdCodec;
                codec->release(); /* the factory's reference */
                if (codec->isReentrant() != 0) {
                    if (_codecList == 0) {
                        _codecList = igMovieCodecList::_instantiateRefFromPool(MovieAllocator(this));
                    }
                    _codecList->append(codec);
                }
            }
            movie->_codec = codec;
            if (!_audioDisabled && _audio == 0) {
                _audio = Gap::Audio::igAudioContext::_instantiateRefFromPool(MovieAllocator(this));
                ((Gap::Audio::igPsx2AudioContext *)_audio.p)->setWindow(_insight->_window);
                ((Gap::Audio::igPsx2AudioContext *)_audio.p)->open();
            }
            codec->setContext(_insight->_window->getVisualContext(), _audio);
            if (codec->loadMovie(movie) != 0) {
                if (movie->_type == igMovieInfo::IG_MOVIE_TYPE_AUDIO || buildScene(movie) != 0) {
                    if (codec->playMovie(movie) == 0) {
                        if (g_movieStartFailedMuted == 0) {
                            int answer = igReportError(text_Failed_to_start_movie_s, MovieName(movie));
                            if (answer != 1) {
                                if (answer == 2) g_movieStartFailedMuted = 1;
                            }
                        }
                        return 0;
                    }
                    if (_movieList == 0) {
                        _movieList = igMovieInfoList::_instantiateRefFromPool(MovieAllocator(this));
                    }
                    _movieList->append(movie);
                    _insight->schedule(this);
                    SetMovieManager(_movieRenderer, this);
                    if (_rendererList == 0) {
                        _rendererList = Gap::Gui::igRendererOrderedList::_instantiateRefFromPool(MovieAllocator(this));
                    }
                    {
                        int n = _insight->_rendererList->getCount();
                        for (i = 0; i < n; i++) {
                            _rendererList->append(_insight->_rendererList->get(i));
                        }
                    }
                    _insight->_rendererList->removeAll();
                    _insight->appendRenderer(_movieRenderer);
                    return 1;
                }
                if (g_movieSceneFailedMuted == 0) {
                    int answer = igReportError(text_Failed_to_create_the_scene_for_m, MovieName(movie));
                    if (answer != 1) {
                        if (answer == 2) g_movieSceneFailedMuted = 1;
                    }
                }
                return 0;
            }
            if (g_moviePlayFailedMuted == 0) {
                int answer = igReportError(text_Failed_to_play_movie_info_s, MovieName(movie));
                if (answer != 1) {
                    if (answer == 2) g_moviePlayFailedMuted = 1;
                }
            }
            return 0;
        }
    }
    return 0;
}

/* Stops a playing movie: pauses and closes it in its codec, drops it from the movie list,
 * unschedules the manager once no movie is left, releases the codec list and gives the insight
 * back the renderers it held before the movie started. */
bool igMovieManager::removeInfo(igInfo *info) {
    int index;
    igMovieInfo *movie = AsMovieInfo(info);
    if (_movieList != 0 && movie != 0) {
        index = _movieList->find(movie, 0);
        if (index != -1) {
            movie->_codec->pauseMovie(movie, igMovieInfo::IG_MOVIE_PAUSE);
            movie->_codec->unloadMovie(movie);
            _movieList->remove(index);
            if (_movieList->getCount() == 0) {
                _insight->unschedule(this);
                _movieList = 0;
            }
            if (_codecList != 0) {
                _codecList = 0;
            }
            _insight->_rendererList->removeAll();
            {
                int n = _rendererList->getCount();
                int i;
                for (i = 0; i < n; i++) {
                    _insight->_rendererList->append(_rendererList->get(i));
                }
            }
            _rendererList->removeAll();
            _rendererList = 0;
            return 1;
        }
    }
    return 0;
}

/* Stops the playing movies one by one until none is left or one will not stop. */
void igMovieManager::removeAllInfos() {
    while ((bool)_movieList.p && _movieList->getCount() != 0) {
        if (!removeInfo(_movieList->get(0))) break;
    }
}

/* Builds what a movie draws into: its texture bind attributes come from the movie info, from the
 * scene the info already has, or from a new scene of one textured quad per tile; then one image
 * and texture per bind, and the image the codec decodes into. Returns 0 when the movie has no size
 * or its scene has the wrong structure. */
int igMovieManager::buildScene(igMovieInfo *mi) {
    if (mi->_width != -1 && mi->_height != -1) {
        igSmartPointer<igTextureBindAttrList> binds(0, kRetainReference);
        igSmartPointer<Gap::Attrs::igTextureList> textures(0, kRetainReference);
        int tileWidth;
        int tileHeight;
        int tilesAcross;
        int tilesDown;
        if (igMovieInfo::getTiles(mi, tileWidth, tileHeight, tilesAcross, tilesDown) == 0) {
            return 0;
        }
        mi->_tileWidth = tileWidth;
        mi->_tileHeight = tileHeight;
        int textureWidth = NextPowerOfTwo(tileWidth);
        int textureHeight = NextPowerOfTwo(tileHeight);

        if (mi->_sceneInfo != 0) {
            bool found = false;
            for (int i = 0; i < _insight->_infoList->getCount(); i++) {
                igSmartPointer<igSceneInfo> info(AsSceneInfo(_insight->_infoList->get(i)), kRetainReference);
                if (info != 0 && info == mi->_sceneInfo) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                mi->_sceneInfo = 0;
            }
        }

        igTextureBindAttrList *videoTextures = mi->_videoTextures;
        if (videoTextures != 0 && videoTextures->getCount() != 0) {
            binds = videoTextures;
        } else if (mi->_sceneInfo != 0) {
            igSmartPointer<igAttrSet> root(AsAttrSet(mi->_sceneInfo->_sceneGraph), kRetainReference);
            igSmartPointer<igTextureBindAttr> bind;
            igSmartPointer<igAttrSet> child;
            if (root == 0) {
                if (g_movieSceneRootTypeMuted == 0) {
                    int answer = igReportError(Auto_generated_scene_graph_doesn_t_have_the_right_structure_wrong_root_type);
                    if (answer != 1 && answer == 2) g_movieSceneRootTypeMuted = 1;
                }
                return 0;
            }
            for (int i = 0; i < root->getChildCount(); i++) {
                child = AsAttrSet(root->getChild(i));
                if (child != 0) {
                    for (int j = 0; j < child->getAttrs()->getCount(); j++) {
                        bind = AsTextureBindAttr(child->getAttrs()->get(j));
                        if (bind != 0 && bind->getTexture() != 0) {
                            if (binds == 0) {
                                binds = igTextureBindAttrList::_instantiateRefFromPool(MovieAllocator(this));
                            }
                            binds->append(bind);
                            if (textures == 0) {
                                textures = Gap::Attrs::igTextureList::_instantiateRefFromPool(MovieAllocator(this));
                            }
                            textures->append(bind->getTexture());
                        }
                    }
                }
            }
            if (binds == 0) {
                if (g_movieSceneNoTextureBindsMuted == 0) {
                    int answer = igReportError(Auto_generated_scene_graph_doesn_t_have_the_right_structure_no_texture_binds);
                    if (answer != 1 && answer == 2) g_movieSceneNoTextureBindsMuted = 1;
                }
                return 0;
            }
        } else {
            igSmartPointer<igSceneInfo> sceneInfo;
            igSmartPointer<igAttrSet> root;
            igSmartPointer<igAttrSet> tile;
            igSmartPointer<igTextureBindAttr> bind;
            root = igAttrSet::_instantiateRefFromPool(MovieAllocator(this));
            root->setName(Scene_Root);
            igSmartPointer<igBlendStateAttr> blend(igBlendStateAttr::_instantiateRefFromPool(MovieAllocator(this)));
            blend->setState(true);
            root->getAttrs()->append(blend);
            igSmartPointer<igTextureStateAttr> textureState(igTextureStateAttr::_instantiateRefFromPool(MovieAllocator(this)));
            textureState->setState(true);
            root->getAttrs()->append(textureState);

            float width;
            int movieHeight = mi->_height;
            int movieWidth = mi->_width;
            float aspect = (float)movieWidth / (float)movieHeight;
            if (aspect >= 1.0f) {
                width = 1.0f;
            } else {
                width = 1.0f / aspect;
            }
            float height;
            if (aspect <= 1.0f) {
                height = 1.0f;
            } else {
                height = 1.0f / aspect;
            }
            float x = -(width / 2.0f);
            float y = height / 2.0f;
            int usedWidth = movieWidth - movieWidth % tilesAcross;
            int texturesWidth = tilesAcross * textureWidth;
            int usedHeight = movieHeight - movieHeight % tilesDown;
            int texturesHeight = tilesDown * textureHeight;
            float minU = 0.0f;
            float minV = 0.0f;
            float tileSizeX = width / (float)tilesAcross;
            float tileSizeY = height / (float)tilesDown;
            float maxU = (float)usedWidth / (float)texturesWidth;
            float maxV = (float)usedHeight / (float)texturesHeight;
            igVertexFormat format;
            format.setHasPositions(true);
            format.setHasNormals(true);
            format.setTextureCoordCount(1);
            binds = igTextureBindAttrList::_instantiateRefFromPool(MovieAllocator(this));
            for (int row = 0; row < tilesDown; row++) {
                for (int column = 0; column < tilesAcross; column++) {
                    tile = igAttrSet::_instantiateRefFromPool(MovieAllocator(this));
                    igSmartPointer<igGeometry> geometry(igGeometry::_instantiateRefFromPool(MovieAllocator(this)));
                    igSmartPointer<igGeometryAttr> geometryAttr(igGeometryAttr::_instantiateRefFromPool(MovieAllocator(this)));
                    igSmartPointer<igVertexArray> vertices(igVertexArray::_instantiateRefFromPool(MovieAllocator(this)));
                    vertices->configure(format, 4, 2, 0);
                    /* the quad's left edge (0) and right edge (1), top vertex then bottom */
                    for (int edge = 0; edge <= 1; edge++) {
                        vertices->setPosition(edge * 2, igVec3f(x + (float)edge * tileSizeX, y, 0.0f));
                        vertices->setNormal(edge * 2, g_vec3ZAxis);
                        vertices->setTextureCoord(0, edge * 2, igVec2f(minU + (float)edge * maxU, minV));
                        vertices->setPosition(edge * 2 + 1, igVec3f(x + (float)edge * tileSizeX, y - tileSizeY, 0.0f));
                        vertices->setNormal(edge * 2 + 1, g_vec3ZAxis);
                        vertices->setTextureCoord(0, edge * 2 + 1, igVec2f(minU + (float)edge * maxU, minV + maxV));
                    }
                    SetVertexArray(geometryAttr, vertices);
                    geometryAttr->configurePrimitive(IG_GFX_DRAW_TRIANGLE_STRIP, 1, 0);
                    geometryAttr->setPrimitiveLength(0, 4);
                    bind = igTextureBindAttr::_instantiateRefFromPool(MovieAllocator(this));
                    binds->append(bind);
                    tile->getAttrs()->append(bind);
                    tile->appendChild(geometry);
                    geometry->getAttrs()->append(geometryAttr);
                    root->appendChild(tile);
                    x += tileSizeX;
                }
                y -= tileSizeY;
                x = -(width / 2.0f);
            }

            igMatrix44f view;
            igMatrix44f_FromTranslation(view.m, igVec3f(0.0f, 0.0f, -1.2f));
            igMatrix44f_Invert(view.m, view.m);
            igSmartPointer<igCamera> camera(igCamera::_instantiateRefFromPool(MovieAllocator(this)));
            camera->setName(Movie_camera);
            camera->_nearPlane = 0.0f;
            camera->_farPlane = 1.2f;
            igSmartPointer<igTransform> transform(igTransform::_instantiateRefFromPool(MovieAllocator(this)));
            transform->setName(Default_primitive_camera);
            transform->setMatrix(&view);
            transform->appendChild(camera);
            root->appendChild(transform);
            char name[256];
            snprintf(name, sizeof(name), s_Scene, mi->_name.p != 0 ? (const char *)mi->_name.p : (const char *)emptyString);
            sceneInfo = igSceneInfo::_instantiateRefFromPool(MovieAllocator(this));
            sceneInfo->setName(name);
            sceneInfo->_sceneGraph = root;
            sceneInfo->updateCameraList();
            _insight->appendInfo(sceneInfo);
            mi->_sceneInfo = sceneInfo;
        }

        if (textures == 0) {
            textures = Gap::Attrs::igTextureList::_instantiateRefFromPool(MovieAllocator(this));
        }
        igSmartPointer<Gap::Gfx::igImage> image;
        igSmartPointer<igTextureAttr> texture;
        for (int i = 0; i < binds->getCount(); i++) {
            image = Gap::Gfx::igImage::_instantiateRefFromPool(MovieAllocator(this));
            image->setWidth(textureWidth);
            image->setHeight(textureHeight);
            image->setPixelFormat(mi->_imageFormat);
            image->setComponentOrder(IG_GFX_IMAGE_ORDER_PSX2);
            image->allocateImageMemory();
            memset(image->_pImage, 0, image->_imageSize);
            texture = igTextureAttr::_instantiateRefFromPool(MovieAllocator(this));
            texture->_source = 2;
            texture->_videoBuffer = (int)image->_pImage;
            texture->setMinificationFilter(mi->_minificationFilter);
            texture->setMagnificationFilter(mi->_magnificationFilter);
            texture->setImage(image, 0);
            binds->get(i)->setTexture(texture);
            textures->append(texture);
        }
        mi->_runtimeTextures = textures;
        if (binds->getCount() == 1) {
            image = binds->get(0)->getTexture()->getImage(0);
        } else {
            image = Gap::Gfx::igImage::_instantiateRefFromPool(MovieAllocator(this));
            image->setWidth(mi->_width);
            image->setHeight(mi->_height);
            image->setPixelFormat(mi->_imageFormat);
            image->setComponentOrder(IG_GFX_IMAGE_ORDER_PSX2);
            if (tileWidth != kMacroblockSize || tileHeight != mi->_height) {
                image->allocateImageMemory();
                memset(image->_pImage, 0, image->_imageSize);
            }
        }
        mi->_runtimeImage = image;
        return 1;
    }
    if (g_movieSceneNoSizeMuted == 0) {
        int answer = igReportError(Failed_to_build_the_scene_for_a_movie_info);
        if (answer != 1 && answer == 2) g_movieSceneNoSizeMuted = 1;
    }
    return 0;
}

void igMovieManager::update()
{
}

/* Runs the codec of every playing movie for the frame: decodes and hands on its picture. */
void igMovieManager::updateMovies() {
    if (_movieList != 0) {
        for (int i = 0; i < _movieList->getCount(); i++) {
            igMovieInfo *movie = _movieList->get(i);
            movie->_codec->nextFrame(movie);
        }
    }
}

/* The state of the playing movie with this path; ended when the manager holds none. */
int igMovieManager::getMovieState(const char *path) {
    if (_movieList == 0) {
        return igMovieInfo::IG_MOVIE_ENDED;
    }
    if (_movieList->getCount() <= 0) {
        return igMovieInfo::IG_MOVIE_ENDED;
    }
    for (int i = 0; i < _movieList->getCount(); i++) {
        igMovieInfo *movie = _movieList->get(i);
        if (strcmp(movie->_path.p, path) == 0) {
            return movie->_state;
        }
    }
    return igMovieInfo::IG_MOVIE_ENDED;
}

void igMovieRenderer::initializeDrawing() {
    if (_movieManager == 0 && g_movieRendererNoManagerMuted == 0) {
        int answer = igReportError(text_igMovieRenderer_initializeDrawin);
        if (answer != 1 && answer == 2) {
            g_movieRendererNoManagerMuted = 1;
        }
    }
    _movieManager->initializeDrawing(_visualContext);
}

void igMovieRenderer::traverse()
{
}

void igMovieRenderer::draw()
{
    _movieManager->updateMovies();
}

void igMovieRenderer::terminateDrawing()
{
    _movieManager->releaseDrawing();
}
}
