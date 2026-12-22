#ifndef DW4_GFX_IGPSX2PARTICLEARRAY_H
#define DW4_GFX_IGPSX2PARTICLEARRAY_H

#include "dw4/gfx/igParticleArray.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igGfx.h"

struct Psx2ParticleFormat;
struct igParticleRecord;

namespace Gap {
namespace Gfx {
/* Particles that a VU1 program moves and draws. 120 bytes. */
class igPsx2ParticleArray : public igParticleArray {
public:
    bool _hardwareSupport;                         /* +92 */
    char _pad93[3];
    unsigned int _currentEditIndex;                /* +96 */
    Psx2ParticleFormat *_ps2ParticleFormat;        /* +100 */
    bool _bSynchronize;                            /* +104 */
    char _pad105[7];
    long long _lSequence;                          /* +112 */
    IG_OBJECT_DEFINE(igPsx2ParticleArray)
protected:
    static igMetaField *k_hardwareSupport;
    static igMetaField *k_currentEditIndex;
    static igMetaField *k_ps2ParticleFormat;
    static igMetaField *k_bSynchronize;
    static igMetaField *k_lSequence;
public:
    virtual int configure(igParticleFormat *format, unsigned int maxNum, igVisualContext *context, float lifeStart, float lifeEnd);
    virtual int appendParticle(const igParticleRecord *particle);
    virtual void setParticle(const igParticleRecord *particle, unsigned int index);
    virtual igParticleRecord *getParticle(unsigned int index);
    virtual void commitParticle(const igParticleRecord *particle);
    virtual int update(unsigned int num, unsigned int offset, int *status, float time);
    virtual void draw();
    virtual void setLifeStart(float time);
    virtual void setLifeEnd(float time);
    virtual void setTimeControlState(IG_GFX_PARTICLE_ARRAY_LIFE_CONTROL state);
    virtual void releaseDefaults();
    virtual void makeAbstract(igMetaObject *meta);
    int createParticleBlock();
};
}
}

#endif
