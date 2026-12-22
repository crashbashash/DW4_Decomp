#ifndef DW4_GAME_PARTICLEARRAY_H
#define DW4_GAME_PARTICLEARRAY_H

#include "dw4/gfx/igParticleArray.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igVertexArray.h"

namespace Gap {
namespace Bec {
/* Particles with moving texture coordinates and a time offset of their own. 124 bytes. */
class ParticleArray : public igParticleArray {
public:
    float _xImageCount;                            /* +92 */
    float _yImageCount;                            /* +96 */
    bool _loopTime;                                /* +100 */
    bool _continuousTime;                          /* +101 */
    char _pad102[2];
    float _startOffset;                            /* +104 */
    bool _hasTextureCoordinates;                   /* +108 */
    char _pad109[3];
    igSmartPointer<igVertexArray> _vertexArray1;   /* +112 */
    igSmartPointer<igVertexArray> _vertexArray2;   /* +116 */
    bool _whichVertexArray;                        /* +120 */
    bool _setConstant1;                            /* +121 */
    bool _setConstant2;                            /* +122 */
    char _pad123[1];
    IG_OBJECT_DEFINE(ParticleArray)
    static igMetaField *k_xImageCount;
    static igMetaField *k_yImageCount;
    static igMetaField *k_loopTime;
    static igMetaField *k_continuousTime;
    static igMetaField *k_startOffset;
    static igMetaField *k_hasTextureCoordinates;
    static igMetaField *k_vertexArray1;
    static igMetaField *k_vertexArray2;
    static igMetaField *k_whichVertexArray;
    static igMetaField *k_setConstant1;
    static igMetaField *k_setConstant2;
    virtual void userResetFields(bool resetPersistent);
    virtual int update(unsigned int num, unsigned int offset, int *status, float time);
    virtual int usesBaseUpdate();
};
}
}

#endif
