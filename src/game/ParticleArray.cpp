#include "dw4/support/reflected.h"
#include "dw4/core/igTDataList.h"
#include "dw4/maths/igVec3f.h"
#include "dw4/maths/igMath.h"
#include "dw4/gfx/igComponentEditInfo.h"
#include "dw4/core/igSmartPointer.h"
#include "dw4/scenegraph/igCommonTraversalDispatchView.h"
#include "dw4/scenegraph/igAttrStackManager.h"
#include "dw4/scenegraph/igFrustCullTraversal.h"
#include "dw4/scenegraph/igNode.h"
#include "dw4/core/igObject.h"
#include "dw4/scenegraph/igTObjectPool.h"
#include "dw4/gfx/igParticleArray.h"
#include "dw4/attrs/igTimeAttr.h"
#include "dw4/scenegraph/igTraversal.h"
#include "dw4/gfx/igVertexArray.h"
#include "dw4/gfx/igVisualContext.h"
#include <math.h>
#include "dw4/maths/igVec4f.h"
#include "dw4/scenegraph/igCommonTraversal.h"

#pragma push
#pragma readonly_strings on

namespace Gap {
namespace Bec {

/* One particle: igParticleArray's record with a time offset of its own and moving texture coordinates. */
struct Particle : public igParticleRecord {
    float timeOffset;
    igVec2f textureCoord0Velocity;
    igVec2f textureCoord0Acceleration;
    igVec2f textureCoord1Velocity;
    igVec2f textureCoord1Acceleration;
};

/* Whether an attribute moves over the particle's life rather than keeping its start value. */
static inline bool isAnimated(IG_GFX_PARTICLE_COORD coord) {
    return coord > IG_GFX_PARTICLE_COORD_CONSTANT;
}

/* Finds the visual context, and the point-sprite extension when the format draws sprites. */
static inline void createContext(ParticleArray *self) {
    if (self->_context == 0) {
        self->_context = (igVisualContext *)igVisualContext_FindFirst();
        if (self->_configured && self->_particleFormat->_spriteType != 0 && self->_pointSpriteInterface == 0) {
            self->_pointSpriteInterface = (igPointSpriteExt *)self->_context->getExt("igPointSpriteExt");
        }
    }
}

int ParticleTimer::traversalFunction(igTraversal *traversal, igObject *node) {
    igCommonTraversal *common = igCommonTraversal::dynamicCast(traversal);
    ParticleTimer *timer = dynamicCast(node);
    return (common != 0 && timer != 0) ? timer->traverse(common) : 0;
}

void ParticleTimer::userRegister() {
    igMetaObject *meta = getClassTypeSafe();
    igTraversal::_setFunction(igCommonTraversal::_getTraversalFunctions(), meta, (igTraversalFunction *)traversalFunction);
}

void ParticleTimer::resetFields(int flag)
{
    igNode::resetFields(flag);
}

int ParticleTimer::traverse(igCommonTraversal *traversal)
{
    long long now = traversal->getTime();
    if (_time == -1) {
        _timeBias = now;
    }
    if (_timeRunning == 0) {
        _timeBias = _timeBias + (now - _time);
    }
    _time = now;
    long long elapsed = _time - _timeBias;
    igTimeAttrPool *pool = traversal->_timePool;
    igAttrStackManager *manager = traversal->_attrStack.p;
    igTimeAttr *attr = pool->allocate();
    attr->_time = elapsed;
    traversal->pushTime(elapsed);
    manager->fastPushAttr(attr);
    int result = igCommonTraversal_TraverseGeometry(traversal, this);
    manager->fastPopAttr(attr);
    traversal->popTime();
    return result;
}

void ParticleArray::resetFields(int flag) {
    igParticleArray::resetFields(flag);
    if (_particleDataSize == 0) {
        _particleDataSize = sizeof(Particle);
    }
}

int ParticleArray::usesBaseUpdate() {
    int extended = _hasTextureCoordinates != 0;
    if (!extended) extended = _continuousTime != 0;
    return extended ^ 1;
}

int ParticleArray::update(unsigned int num, unsigned int offset, int *status, float time) {
    if (_loopTime) time = fmod(time, _startOffset + _particleLifeEnd);
    _currentTime = time;
    float start = _startOffset;
    if (!(time <= start + _particleLifeEnd)) {
        *status = 1;
        return 1;
    }
    if (time < start) {
        *status = 2;
        return 1;
    }
    _currentTime -= start;
    if (usesBaseUpdate()) {
        return igParticleArray::update(num, offset, status, _currentTime);
    }
    if (_context == 0) {
        createContext(this);
        if (_context != 0) {
            if (!_configured) {
                configure(_particleFormat, _maxNum, _context, _particleLifeStart, _particleLifeEnd);
            }
        } else {
            *status = 1;
            return 0;
        }
    }
    _particleNum = num;
    _particleOffset = offset;
    _aliveParticleNum = num;
    if (_pointSpriteInterface == 0) {
        _pointSpriteInterface = (igPointSpriteExt *)_context->getExt("igPointSpriteExt");
    }
    if (_vertexArray1 == 0) {
        _vertexArray1 = igVertexArray::_instantiateRefFromPool((igMemoryPoolView *)getMemoryPool());
        _vertexArray2 = igVertexArray::_instantiateRefFromPool((igMemoryPoolView *)getMemoryPool());
        igVertexFormat format;
        format.setHasPositions(true);
        format.setHasVertexColors(true);
        if (_particleFormat->_textureCoord != IG_GFX_PARTICLE_COORD_NONE) format.setTextureCoordCount(1);
        format.setPointSpriteCoordCount(2);
        _pointSpriteInterface->configureVertexArray(_vertexArray1, format, _maxNum, 4);
        _pointSpriteInterface->configureVertexArray(_vertexArray2, format, _maxNum, 4);
        _pointSpriteInterface->setVertexArray(_vertexArray1);
        _internalVertexArray = _vertexArray1;
    }
    igComponentEditInfo lock;
    lock._componentType.setType(IG_GFX_POSITION);
    _internalVertexArray->getEditableComponent(&lock, 1);
    _internalVertexArray->commitComponentEdits(lock, 2);
    _whichVertexArray = !_whichVertexArray;
    _internalVertexArray = _whichVertexArray ? _vertexArray2 : _vertexArray1;
    unsigned char *constantsWritten = _whichVertexArray ? &_setConstant2 : &_setConstant1;
    _pointSpriteInterface->setVertexArray(_internalVertexArray);
    _pointSpriteInterface->setSpriteSizeSpace(getParticleFormat()->getSpriteSpace());
    for (unsigned int i = offset; i < offset + num; i++) {
        Particle *particle = (Particle *)getParticle(i);
        igVec3f position;
        igVec4f color;
        igVec2f size;
        igVec2f texCoord0;
        igVec2f texCoord1;
        float age = particle->timeOffset ? (float)fmod(_currentTime + particle->timeOffset, _particleLifeEnd) : _currentTime;
        float age2 = age * age;
        position = particle->position + particle->velocity * age + particle->acceleration * age2;
        _pointSpriteInterface->setPosition(i, position);
        if (*constantsWritten == 0 || isAnimated(_particleFormat->getColor())) {
            color = particle->color + particle->colorVelocity * age + particle->colorAcceleration * age2;
            _pointSpriteInterface->setColor(i, color.packColor());
        }
        if (*constantsWritten == 0 || isAnimated(_particleFormat->getWidth()) || isAnimated(_particleFormat->getHeight())) {
            size = particle->size + particle->sizeVelocity * age + particle->sizeAcceleration * age2;
            _pointSpriteInterface->setPointSpriteSize(i, size);
        }
        if (*constantsWritten == 0 || isAnimated(_particleFormat->getTextureCoord())) {
            texCoord0 = particle->textureCoord0 + particle->textureCoord0Velocity * age + particle->textureCoord0Acceleration * age2;
            float count = _xImageCount;
            if (!(count <= 1.0f)) texCoord0[0] -= fmod(texCoord0[0], 1.0f / count);
            count = _yImageCount;
            if (!(count <= 1.0f)) texCoord0[1] -= fmod(texCoord0[1], 1.0f / count);
            _pointSpriteInterface->setTextureCoord(0, i, texCoord0);
            texCoord1 = particle->textureCoord1 + particle->textureCoord1Velocity * age + particle->textureCoord1Acceleration * age2;
            count = _xImageCount;
            if (!(count <= 1.0f)) texCoord1[0] -= fmod(texCoord1[0], 1.0f / count);
            count = _yImageCount;
            if (!(count <= 1.0f)) texCoord1[1] -= fmod(texCoord1[1], 1.0f / count);
            _pointSpriteInterface->setTextureCoord(1, i, texCoord1);
        }
    }
    _pointSpriteInterface->setVertexArray(0);
    *constantsWritten = 1;
    *status = 0;
    return 1;
}
}
}

#pragma pop
