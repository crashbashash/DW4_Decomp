/* Finds the visual context, and the point-sprite interface when a configured array draws sprites. */
static inline void createContext(Gap::Gfx::igParticleArray *self) {
    if (self->_context == 0) {
        self->_context = (Gap::Gfx::igVisualContext *)igVisualContext_FindFirst();
        if (self->_configured && self->_particleFormat->getSpriteType() != IG_GFX_SPRITE_TYPE_NONE && self->_pointSpriteInterface == 0) {
            self->_pointSpriteInterface = (Gap::Gfx::igPointSpriteExt *)self->_context->getExt("igPointSpriteExt");
        }
    }
}

namespace Gap {
namespace Gfx {

/* Moves the array to `time` and writes its particles `offset` to `offset + num` for drawing, configuring the array for
 * the first visual context when it has none. `status` is 0 when there is something to draw, 1 past the end of the
 * array's life or without a context, 2 before its start. Returns 0 only without a context. */
int igParticleArray::update(unsigned int num, unsigned int offset, int *status, float time) {
    igVertexArrayLock lock;
    _currentTime = time;
    if (!(time <= _particleLifeEnd + _particleLifetimeEndOffset)) {
        *status = 1;
        return 1;
    }
    if (time < _particleLifeStart) {
        *status = 2;
        return 1;
    }
    g_particleUpdateCount++;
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
    _aliveParticleNum = num;
    _particleOffset = offset;
    igVertexArrayLock_Init(&lock);
    lock.component = 0;
    lock.firstVertex = 0;
    _internalVertexArray->getEditableComponent(&lock, 1);
    _internalVertexArray->commitComponentEdits(lock, 2);
    int hasLifetime = _particleFormat->getLifetime() > IG_GFX_PARTICLE_COORD_NONE;
    if (!_setConstant && !hasLifetime) {
        writeConstantAttributes();
    }
    if (_updateFunction != 0) {
        if (_pointSpriteInterface != 0) {
            _pointSpriteInterface->setSpriteSizeSpace(_particleFormat->getSpriteSpace());
        }
        _updateFunction(time, num, offset, _particleArray, _particleDataSize, _internalVertexArray, _pointSpriteInterface);
    } else if (!hasLifetime) {
        writeParticles(hasLifetime, IG_GFX_PARTICLE_COORD_CONSTANT);
    } else {
        writeParticles(hasLifetime, IG_GFX_PARTICLE_COORD_NONE);
    }
    _setConstant = true;
    *status = 0;
    return 1;
}

void igParticleArray::draw() {
    if (!(_currentTime <= _particleLifeEnd + _particleLifetimeEndOffset) ||
        _currentTime < _particleLifeStart) {
        return;
    }
    _context->setVertexArray(_internalVertexArray);
    g_particleCount += _aliveParticleNum;
    if (_pointSpriteInterface != 0) {
        _pointSpriteInterface->beginSprites();
        _pointSpriteInterface->draw(_aliveParticleNum, _particleOffset);
        _pointSpriteInterface->endSprites();
    } else {
        int count = 0;
        bool strip = false;
        IG_GFX_DRAW_MULTIPLE stripType = IG_GFX_DRAW_MULTIPLE_LINE_STRIPS;
        switch (_particleFormat->getPrimType()) {
        case IG_GFX_DRAW_POINTS:
            count = _aliveParticleNum;
            break;
        case IG_GFX_DRAW_LINES:
            count = _aliveParticleNum >> 1;
            break;
        case IG_GFX_DRAW_TRIANGLES:
            count = _aliveParticleNum / 3;
            break;
        case IG_GFX_DRAW_LINE_STRIP:
            strip = true;
            if (_primLengthArray == 0) {
                count = _aliveParticleNum - 1;
            } else {
                count = _primLengthArray->getPrimLength(0) - 1;
            }
            break;
        case IG_GFX_DRAW_TRIANGLE_STRIP:
            stripType = IG_GFX_DRAW_MULTIPLE_TRIANGLE_STRIPS;
            strip = true;
            if (_primLengthArray == 0) {
                count = _aliveParticleNum - 2;
            } else {
                count = _primLengthArray->getPrimLength(0) - 2;
            }
            break;
        case IG_GFX_DRAW_TRIANGLE_FAN:
            strip = true;
            stripType = IG_GFX_DRAW_MULTIPLE_TRIANGLE_FANS;
            if (_primLengthArray == 0) {
                count = _aliveParticleNum - 2;
            } else {
                count = _primLengthArray->getPrimLength(0) - 2;
            }
            break;
        }
        if (strip && _primLengthArrayNum > 1) {
            _context->setPrimLengthArray(_primLengthArray);
            _context->drawMultiple(stripType, _primLengthArrayNum, _particleOffset, _primLengthArrayOffset);
        } else {
            _context->draw(_particleFormat->getPrimType(), count, _particleOffset);
        }
    }
    _context->setVertexArray(0);
}
}
}
