#include "dw4/support/reflected.h"
#ifndef DW4_IGPARTICLEARRAY_H
#define DW4_IGPARTICLEARRAY_H

#include "dw4/core/igObjectDispatchView.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/gfx/GfxMetaEnums.h"
#include "dw4/gfx/igPointSpriteExt.h"
#include "dw4/maths/igVec4f.h"
#include "dw4/p2/psx2ParticleFormat.h"

struct igParticleArray;
struct igMetaObject;
struct CallbackArray;

extern "C" {
void Gap__Gfx__igParticleArray__resetFields(struct igParticleArray *array);
void *igParticleArray_Destroy(struct igParticleArray *self, short flags);
struct CallbackArray *igParticleArray_Register(void);
int igParticleArray_Update(class igParticleArrayDispatchView *self, unsigned int num, unsigned int offset, int *status, float time);
struct igMetaObject *igParticleArray_GetPublishedMetaObject(void);

struct igMetaObject *igParticleArray_GetOrCreateMetaObject(void);
}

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

/* What igParticleArray stores in _updateFunction and igParticleArray_Update calls: the time, how many particles to
 * write and the first one, the particle array and its record size, the internal vertex array and the point-sprite
 * interface. */
typedef void (*igParticleUpdateFunction)(float time, int count, unsigned int first, const void *particles, unsigned int particleSize, Gap::Gfx::igVertexArray *vertexArray, igPointSpriteExtDispatchView *sprites);

/* igParticleArray's virtual functions, and its fields with the types their meta fields give them (reflected.h holds
 * the references as words).
 * ABI view only: never instantiated. */
class igParticleArrayDispatchView : public igObjectDispatchView {
public:
    virtual int configure(igParticleFormat *format, unsigned int maxNum, Gap::Gfx::igVisualContext *context, float lifeStart, float lifeEnd);
    virtual int appendParticle(const igParticleRecord *particle);
    virtual void setParticle(const igParticleRecord *particle, unsigned int index);
    virtual igParticleRecord *getParticle(unsigned int index);
    virtual void commitParticle(const igParticleRecord *particle);
    virtual int update(unsigned int num, unsigned int offset, int *status, float time);
    virtual void draw();
    virtual void setPrimLengthArray(Gap::Gfx::igPrimLengthArray *lengthArray, int num, int offset);
    virtual unsigned int getMaxNum();
    virtual igParticleFormat *getParticleFormat();
    virtual float getCurrentTime();
    virtual void setLifeStart(float time);
    virtual void setLifeEnd(float time);
    virtual float getLifeStart();
    virtual float getLifeEnd();
    virtual void d36();
    virtual void setTimeControlState(int state);
    igSmartPointer<igParticleFormat> _particleFormat;
    unsigned int _maxNum;
    unsigned int _arrayIndex;
    float _particleLifeStart;
    float _particleLifeEnd;
    float _currentTime;
    unsigned int _particleDataSize;
    void *_particleArray;
    igSmartPointer<Gap::Gfx::igVertexArray> _internalVertexArray;
    igSmartPointer<Gap::Gfx::igVisualContext> _context;
    igSmartPointer<igPointSpriteExtDispatchView> _pointSpriteInterface;
    unsigned int _particleOffset;
    unsigned int _particleNum;
    int _primLengthArrayNum;
    int _primLengthArrayOffset;
    igSmartPointer<Gap::Gfx::igPrimLengthArray> _primLengthArray;
    bool _setConstant;
    bool _configured;
    igParticleUpdateFunction _updateFunction;
    int _timeControlState;
    float _particleLifetimeEndOffset;
    unsigned int _aliveParticleNum;
};

/* The PS2 class, whose particles live in the VU1 packets of `_ps2ParticleFormat`.
 * ABI view only: never instantiated. */
class igPsx2ParticleArrayDispatchView : public igParticleArrayDispatchView {
public:
    bool _hardwareSupport;
    unsigned int _currentEditIndex;
    Psx2ParticleFormat *_ps2ParticleFormat;
    bool _bSynchronize;
    long long _lSequence;
};

#endif
