#ifndef DW4_GFX_IGPARTICLEARRAY_H
#define DW4_GFX_IGPARTICLEARRAY_H

#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/igGfx.h"
#include "dw4/maths/igVec4f.h"
#include "dw4/p2/psx2ParticleFormat.h"
#include "dw4/core/igObject.h"
#include "dw4/core/igObjectMacros.h"
#include "dw4/gfx/igParticleFormat.h"
#include "dw4/gfx/igParticleUpdateFunction.h"
#include "dw4/gfx/igPointSpriteExt.h"
#include "dw4/gfx/igPrimLengthArray.h"
#include "dw4/gfx/igVertexArray.h"
#include "dw4/gfx/igVertexFormat.h"
#include "dw4/gfx/igVisualContext.h"
#include "dw4/maths/igVec2f.h"

class igVec2f;
class igVertexFormat;
struct igParticleRecord;
namespace Gap {
namespace Gfx {
/* Particles with their start values, speeds and lifetimes, drawn as sprites. 92 bytes. */
class igParticleArray : public igObject {
public:
    igSmartPointer<igParticleFormat> _particleFormat; /* +8 */
    unsigned int _maxNum;                          /* +12 */
    unsigned int _arrayIndex;                      /* +16 */
    float _particleLifeStart;                      /* +20 */
    float _particleLifeEnd;                        /* +24 */
    float _currentTime;                            /* +28 */
    unsigned int _particleDataSize;                /* +32 */
    void *_particleArray;                          /* +36 */
    igSmartPointer<igVertexArray> _internalVertexArray; /* +40 */
    igSmartPointer<igVisualContext> _context;      /* +44 */
    igSmartPointer<igPointSpriteExt> _pointSpriteInterface; /* +48 */
    unsigned int _particleOffset;                  /* +52 */
    unsigned int _particleNum;                     /* +56 */
    int _primLengthArrayNum;                       /* +60 */
    int _primLengthArrayOffset;                    /* +64 */
    igSmartPointer<igPrimLengthArray> _primLengthArray; /* +68 */
    bool _setConstant;                             /* +72 */
    bool _configured;                              /* +73 */
    char _pad74[2];
    igParticleUpdateFunction _updateFunction;      /* +76 */
    IG_GFX_PARTICLE_ARRAY_LIFE_CONTROL _timeControlState; /* +80 */
    float _particleLifetimeEndOffset;              /* +84 */
    unsigned int _aliveParticleNum;                /* +88 */
    IG_OBJECT_DEFINE(igParticleArray)
protected:
    static igMetaField *k_particleFormat;
    static igMetaField *k_maxNum;
    static igMetaField *k_arrayIndex;
    static igMetaField *k_particleLifeStart;
    static igMetaField *k_particleLifeEnd;
    static igMetaField *k_currentTime;
    static igMetaField *k_particleDataSize;
    static igMetaField *k_particleArray;
    static igMetaField *k_internalVertexArray;
    static igMetaField *k_context;
    static igMetaField *k_pointSpriteInterface;
    static igMetaField *k_particleOffset;
    static igMetaField *k_particleNum;
    static igMetaField *k_primLengthArrayNum;
    static igMetaField *k_primLengthArrayOffset;
    static igMetaField *k_primLengthArray;
    static igMetaField *k_setConstant;
    static igMetaField *k_configured;
    static igMetaField *k_updateFunction;
    static igMetaField *k_timeControlState;
    static igMetaField *k_particleLifetimeEndOffset;
    static igMetaField *k_aliveParticleNum;
public:
    virtual int configure(igParticleFormat *format, unsigned int maxNum, igVisualContext *context, float lifeStart, float lifeEnd);
    virtual int appendParticle(const igParticleRecord *particle);
    virtual void setParticle(const igParticleRecord *particle, unsigned int index);
    virtual igParticleRecord *getParticle(unsigned int index);
    virtual void commitParticle(const igParticleRecord *particle);
    virtual int update(unsigned int num, unsigned int offset, int *status, float time);
    virtual void draw();
    virtual void setPrimLengthArray(igPrimLengthArray *lengthArray, int num, int offset);
    virtual unsigned int getMaxNum();
    virtual igParticleFormat *getParticleFormat();
    virtual float getCurrentTime();
    virtual void setLifeStart(float time);
    virtual void setLifeEnd(float time);
    virtual float getLifeStart();
    virtual float getLifeEnd();
    virtual void releaseContext();
    virtual void setTimeControlState(IG_GFX_PARTICLE_ARRAY_LIFE_CONTROL state);
    virtual void releaseDefaults();
    virtual void userResetFields(bool resetPersistent);
    virtual void postFileRead();
    void writeConstantAttributes();
    bool computeParticleTime(const igVec2f &lifetime, float *time);
    void writeParticles(int checkLife, int written);
    void selectUpdateFunction(const igVertexFormat &format);
};
}
}

/* What igParticleArray::update finds: particles to draw, the end of the array's life past (or no context to draw in), or its
 * start still to come. */
enum {
    PARTICLES_ALIVE,
    PARTICLES_OVER,
    PARTICLES_NOT_STARTED
};

/* One record of igParticleArray::_particleArray (144 bytes): each attribute's start value with its velocity and
 * acceleration, the texture coordinates of the sprite's two corners, and the particle's own time. */
struct igParticleRecord {
    igVec3f position;
    igVec3f velocity;
    igVec3f acceleration;
    igVec4f color;
    igVec4f colorVelocity;
    igVec4f colorAcceleration;
    igVec2f size;
    igVec2f sizeVelocity;
    igVec2f sizeAcceleration;
    igVec2f textureCoord0;
    igVec2f textureCoord1;
    igVec3f rotation;    /* from the highest power of time down: acceleration, velocity, angle */
    igVec2f lifetime;    /* likewise: time scale, time offset */

    void reset();
    const igVec3f &getPosition() const { return position; }
    const igVec3f &getVelocity() const { return velocity; }
    const igVec3f &getAcceleration() const { return acceleration; }
    const igVec4f &getColor() const { return color; }
    const igVec4f &getColorVelocity() const { return colorVelocity; }
    const igVec4f &getColorAcceleration() const { return colorAcceleration; }
    const igVec2f &getSize() const { return size; }
    const igVec2f &getSizeVelocity() const { return sizeVelocity; }
    const igVec2f &getSizeAcceleration() const { return sizeAcceleration; }
};

#endif
