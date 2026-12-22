#ifndef DW4_ATTRS_IGPARTICLEATTR_H
#define DW4_ATTRS_IGPARTICLEATTR_H

#include "dw4/attrs/igVisualAttribute.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igParticleArray.h"

namespace Gap {
namespace Attrs {
/* Draws a range of a particle array, at a time of its own or at the current one. 48 bytes. */
class igParticleAttr : public igVisualAttribute {
public:
    bool _bUseCurrentTime;                         /* +12 */
    char _pad13[3];
    igSmartPointer<igParticleArray> _particleArray; /* +16 */
    unsigned int _particleNum;                     /* +20 */
    unsigned int _particleOffset;                  /* +24 */
    char _pad28[4];
    long long _startTime;                          /* +32 */
    float _time;                                   /* +40 */
    float _offset;                                 /* +44 */
    IG_OBJECT_DEFINE(igParticleAttr)
private:
    static igMetaField *k_bUseCurrentTime;
public:
    static igMetaField *k_particleArray;
    static igMetaField *k_particleNum;
    static igMetaField *k_particleOffset;
    static igMetaField *k_startTime;
    static igMetaField *k_time;
    static igMetaField *k_offset;
    virtual void apply(igVisualContext *vc);
    virtual void synchronizeDefault(igVisualContext *vc);
    inline virtual void reset() {
        if (_particleArray != 0) {
            _particleArray->releaseContext();
        }
    }
    virtual void setParticleArray(igParticleArray *particleArray, int particleNum, int particleOffset);
    virtual bool isAlive();
};
}
}

#endif
