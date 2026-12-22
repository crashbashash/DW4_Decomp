#ifndef DW4_GAME_PARTICLEINFO_H
#define DW4_GAME_PARTICLEINFO_H

#include "dw4/scenegraph/igSceneInfo.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igImage.h"
#include "dw4/scenegraph/igGeometry.h"

namespace Gap {
namespace Bec {
/* 1024 bytes */
class ParticleInfo : public igSceneInfo {
public:
    enum IG_PARTICLE_TIME_TYPE { IG_PARTICLE_TIME_NORMAL, IG_PARTICLE_TIME_LOOP, IG_PARTICLE_TIME_CONTINUOUS };
    enum IG_PARTICLE_ALPHA_FUNCTION { IG_PARTICLE_ALPHA_BLEND, IG_PARTICLE_ALPHA_ADDITIVE };
    enum IG_PARTICLE_ALPHA_TYPE { IG_PARTICLE_ALPHA_NONE, IG_PARTICLE_ALPHA_1BIT, IG_PARTICLE_ALPHA_FULL };
    enum IG_PARTICLE_EMITTER_TYPE { IG_PARTICLE_EMITTER_RECTANGLE, IG_PARTICLE_EMITTER_SPHERE, IG_PARTICLE_EMITTER_XY_CYLINDER, IG_PARTICLE_EMITTER_XZ_CYLINDER, IG_PARTICLE_EMITTER_YZ_CYLINDER };
    float _points[192];                            /* +64 */
    int _numControls[32];                          /* +832 */
    float _lifetime;                               /* +960 */
    int _count;                                    /* +964 */
    igSmartPointer<igImage> _texture;              /* +968 */
    IG_PARTICLE_ALPHA_TYPE _alphaType;             /* +972 */
    IG_PARTICLE_ALPHA_FUNCTION _alphaFunction;     /* +976 */
    bool _sizeLock;                                /* +980 */
    bool _sizeWorld;                               /* +981 */
    char _pad982[2];
    IG_PARTICLE_TIME_TYPE _timeType;               /* +984 */
    bool _particleScene;                           /* +988 */
    char _pad989[3];
    IG_PARTICLE_EMITTER_TYPE _shape;               /* +992 */
    bool _maximize;                                /* +996 */
    char _pad997[3];
    int _xImageCount;                              /* +1000 */
    int _yImageCount;                              /* +1004 */
    bool _resizeCurves;                            /* +1008 */
    char _pad1009[3];
    float _startOffset;                            /* +1012 */
    igSmartPointer<igGeometry> _geometry;          /* +1016 */
    char _pad1020[4];
    IG_OBJECT_DEFINE(ParticleInfo)
    static igMetaField *k_points;
    static igMetaField *k_numControls;
    static igMetaField *k_lifetime;
    static igMetaField *k_count;
    static igMetaField *k_texture;
    static igMetaField *k_alphaType;
    static igMetaField *k_alphaFunction;
    static igMetaField *k_sizeLock;
    static igMetaField *k_sizeWorld;
    static igMetaField *k_timeType;
    static igMetaField *k_particleScene;
    static igMetaField *k_shape;
    static igMetaField *k_maximize;
    static igMetaField *k_xImageCount;
    static igMetaField *k_yImageCount;
    static igMetaField *k_resizeCurves;
    static igMetaField *k_startOffset;
    static igMetaField *k_geometry;
    virtual void userResetFields(bool resetPersistent);
    static igMetaEnum *getIG_PARTICLE_TIME_TYPEMetaEnum();
    static igMetaEnum *getIG_PARTICLE_ALPHA_FUNCTIONMetaEnum();
    static igMetaEnum *getIG_PARTICLE_ALPHA_TYPEMetaEnum();
    static igMetaEnum *getIG_PARTICLE_EMITTER_TYPEMetaEnum();
private:
    static igMetaEnum *IG_PARTICLE_TIME_TYPE_Meta;
public:
    static igMetaEnum *IG_PARTICLE_ALPHA_FUNCTION_Meta;
    static igMetaEnum *IG_PARTICLE_ALPHA_TYPE_Meta;
    static igMetaEnum *IG_PARTICLE_EMITTER_TYPE_Meta;
};
}
}

#endif
