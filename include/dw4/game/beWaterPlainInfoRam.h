#ifndef DW4_GAME_BEWATERPLAININFORAM_H
#define DW4_GAME_BEWATERPLAININFORAM_H

#include "dw4/game/beBaseInfoRam.h"
#include "dw4/core/igFloatList.h"
#include "dw4/core/igFloatListList.h"
#include "dw4/core/igIntList.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/game/beWaterMove.h"
#include "dw4/gfx/igVertexArray.h"
#include "dw4/maths/igVec3f.h"

namespace Gap {
namespace Bec {
/* One piece of water: the heights of its waves, and how they spread and calm down. 184 bytes. */
class beWaterPlainInfoRam : public beBaseInfoRam {
public:
    float _dampeningCoefficient;                   /* +44 */
    float _A;                                      /* +48 */
    float _B;                                      /* +52 */
    float _waveSpeed;                              /* +56 */
    float _shallmin;                               /* +60 */
    float _shallmax;                               /* +64 */
    float _shalldamp;                              /* +68 */
    float _deepmin;                                /* +72 */
    float _deepmax;                                /* +76 */
    float _deepdamp;                               /* +80 */
    igSmartPointer<igVertexArray> _vertexArray;    /* +84 */
    igSmartPointer<igFloatList> _dampeningGrid;    /* +88 */
    igSmartPointer<igIntList> _dplist2VertexNO;    /* +92 */
    unsigned int _mapWidth;                        /* +96 */
    unsigned int _mapHeight;                       /* +100 */
    igVec3f _pos;                                  /* +104 */
    igVec3f _areaMax;                              /* +116 */
    igVec3f _areaMin;                              /* +128 */
    float _xsize;                                  /* +140 */
    float _zsize;                                  /* +144 */
    float _cellSize;                               /* +148 */
    igSmartPointer<igFloatListList> _gridLists;    /* +152 */
    float _maxY;                                   /* +156 */
    float _minY;                                   /* +160 */
    float _defaultY;                               /* +164 */
    long long _updateTime;                         /* +168 */
    igSmartPointer<beWaterMove> _waterMove;        /* +176 */
    char _pad180[4];
    IG_OBJECT_DEFINE(beWaterPlainInfoRam)
    static igMetaField *k_dampeningCoefficient;
    static igMetaField *k_A;
    static igMetaField *k_B;
    static igMetaField *k_waveSpeed;
    static igMetaField *k_shallmin;
    static igMetaField *k_shallmax;
    static igMetaField *k_shalldamp;
    static igMetaField *k_deepmin;
    static igMetaField *k_deepmax;
    static igMetaField *k_deepdamp;
    static igMetaField *k_vertexArray;
    static igMetaField *k_dampeningGrid;
    static igMetaField *k_dplist2VertexNO;
    static igMetaField *k_mapWidth;
    static igMetaField *k_mapHeight;
    static igMetaField *k_pos;
    static igMetaField *k_areaMax;
    static igMetaField *k_areaMin;
    static igMetaField *k_xsize;
    static igMetaField *k_zsize;
    static igMetaField *k_cellSize;
    static igMetaField *k_gridLists;
    static igMetaField *k_maxY;
    static igMetaField *k_minY;
    static igMetaField *k_defaultY;
    static igMetaField *k_updateTime;
    static igMetaField *k_waterMove;
};
}
}

#endif
