long long g_particleCount;
long long g_particleUpdateCount;

/* Clears the record; the second corner's texture coordinates become (1, 1). */
void igParticleRecord::reset() {
    position.set(0.0f, 0.0f, 0.0f);
    velocity.set(0.0f, 0.0f, 0.0f);
    acceleration.set(0.0f, 0.0f, 0.0f);
    color.set(0.0f, 0.0f, 0.0f, 0.0f);
    colorVelocity.set(0.0f, 0.0f, 0.0f, 0.0f);
    colorAcceleration.set(0.0f, 0.0f, 0.0f, 0.0f);
    size.set(0.0f, 0.0f);
    sizeVelocity.set(0.0f, 0.0f);
    sizeAcceleration.set(0.0f, 0.0f);
    textureCoord0.set(0.0f, 0.0f);
    textureCoord1.set(1.0f, 1.0f);
    rotation.set(0.0f, 0.0f, 0.0f);
    lifetime.set(0.0f, 0.0f);
}

namespace Gap {
namespace Gfx {

/* Sizes the particle array for `maxNum` particles of `format`, creating the particle storage and, when a
 * context is given, the vertex array that draws them (through a point-sprite interface for sprites). Returns the
 * bytes the arrays take. */
int igParticleArray::configure(igParticleFormat *format, unsigned int maxNum, igVisualContext *context, float lifeStart, float lifeEnd) {
    int size = 0;
    _particleLifeStart = lifeStart;
    _particleLifeEnd = lifeEnd;
    _currentTime = 0.0f;
    _context = context;
    _maxNum = maxNum;
    if (_particleFormat == 0) _particleFormat = igParticleFormat::_instantiateRefFromPool(getMemoryPool());
    _particleFormat->copy(format, kDeepCopy);
    if (_particleDataSize == 0) {
        _particleDataSize = sizeof(igParticleRecord);
    }
    if (_particleArray == 0) {
        _particleArray = malloc(_particleDataSize * maxNum);
    }
    if (_particleArray != 0 && context != 0) {
        size = _particleDataSize * maxNum;
        _internalVertexArray = igSmartPointer<igVertexArray>(igVertexArray::_instantiateRefFromPool(getMemoryPool()));
        igVertexFormat vertexFormat;
        vertexFormat.setHasPositions(true);
        vertexFormat.setHasNormals(false);
        if (_particleFormat->getColor() != IG_GFX_PARTICLE_COORD_NONE) {
            vertexFormat.setHasVertexColors(true);
        }
        if (_particleFormat->getTextureCoord() != IG_GFX_PARTICLE_COORD_NONE) {
            vertexFormat.setTextureCoordCount(1);
        }
        if (_particleFormat->getSpriteType() != IG_GFX_SPRITE_TYPE_NONE) {
            int sizeCount = 0;
            if (_particleFormat->getHeight() != IG_GFX_PARTICLE_COORD_NONE) {
                sizeCount += 2;
            } else if (_particleFormat->getWidth() != IG_GFX_PARTICLE_COORD_NONE) {
                sizeCount += 1;
            }
            vertexFormat.setPointSpriteCoordCount(sizeCount);
            if (_particleFormat->getRotation() != IG_GFX_PARTICLE_COORD_NONE) {
                vertexFormat.setHasSpriteRadians(true);
            }
            if (_pointSpriteInterface == 0) {
                _pointSpriteInterface = (igPointSpriteExt *)_context->getExt("igPointSpriteExt");
            }
            _pointSpriteInterface->setSpriteSizeSpace(_particleFormat->getSpriteSpace());
            size += _pointSpriteInterface->configureVertexArray(_internalVertexArray, vertexFormat, maxNum, IG_GFX_USAGE_UPDATE_AFTER_DRAW);
        } else {
            size += _internalVertexArray->configure(vertexFormat, maxNum, IG_GFX_USAGE_UPDATE_AFTER_DRAW, 0);
        }
        if (_updateFunction == 0) {
            selectUpdateFunction(vertexFormat);
        }
    }
    if (size > 0) {
        _configured = true;
    }
    return size;
}

/* Adds `particle` after the last one; returns its index. */
int igParticleArray::appendParticle(const igParticleRecord *particle) {
    setParticle(particle, _arrayIndex);
    return _arrayIndex - 1;
}

/* Copies `particle` into record `index`, one vector assignment per member. */
void igParticleArray::setParticle(const igParticleRecord *particle, unsigned int index) {
    igParticleRecord *record = (igParticleRecord *)((char *)_particleArray + index * _particleDataSize);
    *record = *particle;
    _setConstant = false;
    if (_arrayIndex <= index) {
        _arrayIndex = index + 1;
    }
}

/* Particle `index`, 0 when the array has none there. */
igParticleRecord *igParticleArray::getParticle(unsigned int index) {
    if (index >= _arrayIndex) {
        return 0;
    }
    return (igParticleRecord *)((char *)_particleArray + index * _particleDataSize);
}

/* Says that the particle getParticle handed out has been changed. That was the particle itself, so nothing is written back; only
 * the attributes that stay constant have to be written to the vertices again. Nothing in the game calls it. */
void igParticleArray::commitParticle(const igParticleRecord *particle) {
    _setConstant = false;
}

/* Writes the attributes that stay constant over a particle's life (colour, texture coordinates, size, rotation) into
 * the internal vertex array or, for sprites, through the point-sprite interface. */
void igParticleArray::writeConstantAttributes() {
    if (_pointSpriteInterface != 0) {
        _pointSpriteInterface->setVertexArray(_internalVertexArray);
        _pointSpriteInterface->setSpriteSizeSpace(_particleFormat->getSpriteSpace());
    }
    for (unsigned int i = _particleOffset; i < _particleOffset + _particleNum; i++) {
        igParticleRecord *particle = (igParticleRecord *)((char *)_particleArray + i * _particleDataSize);
        if (_particleFormat->getColor() == IG_GFX_PARTICLE_COORD_CONSTANT) {
            igVec4f color = particle->color;
            if (_pointSpriteInterface != 0) {
                _pointSpriteInterface->setColor(i, color.packColor());
            } else {
                _internalVertexArray->setColor(i, color.packColor());
            }
        }
        if (_particleFormat->getTextureCoord() == IG_GFX_PARTICLE_COORD_CONSTANT) {
            if (_pointSpriteInterface != 0) {
                _pointSpriteInterface->setTextureCoord(0, i, particle->textureCoord0);
                _pointSpriteInterface->setTextureCoord(1, i, particle->textureCoord1);
            } else {
                _internalVertexArray->setTextureCoord(0, i, particle->textureCoord0);
            }
        }
        if (_particleFormat->getSpriteType() != IG_GFX_SPRITE_TYPE_NONE) {
            if (_particleFormat->getWidth() < IG_GFX_PARTICLE_COORD_LINEAR && _particleFormat->getHeight() == IG_GFX_PARTICLE_COORD_CONSTANT) {
                igVec2f size(particle->size.vec[0], particle->size.vec[1]);
                _pointSpriteInterface->setPointSpriteSize(i, size);
            } else if (_particleFormat->getWidth() == IG_GFX_PARTICLE_COORD_CONSTANT && _particleFormat->getHeight() == IG_GFX_PARTICLE_COORD_NONE) {
                _pointSpriteInterface->setPointSpriteSize(i, particle->size.vec[0]);
            }
            if (_particleFormat->getRotation() == IG_GFX_PARTICLE_COORD_CONSTANT) {
                _pointSpriteInterface->setRadian(i, particle->rotation.vec[2]);
            }
        }
    }
    if (_pointSpriteInterface != 0) {
        _pointSpriteInterface->setVertexArray(0);
    }
}

/* A particle's own time: the array's time scaled and offset by `lifetime` when the format gives particles a lifetime
 * of their own, the offset alone otherwise, wrapped to one cycle for a looping array. Returns whether the particle is
 * alive then. */
bool igParticleArray::computeParticleTime(const igVec2f &lifetime, float *time) {
    bool alive = true;
    if (_particleFormat->getLifetime() > IG_GFX_PARTICLE_COORD_CONSTANT) {
        *time = lifetime.vec[1] + lifetime.vec[0] * _currentTime;
    } else {
        *time = lifetime.vec[1];
    }
    unsigned int control = _timeControlState;
    if (control & IG_GFX_PARTICLE_ARRAY_START_END) {
        float current = *time;
        if (current < _particleLifeStart || !(current <= _particleLifeEnd)) alive = false;
    }
    if (control & IG_GFX_PARTICLE_ARRAY_LOOP) {
        if (alive) *time = fmodf(*time, 1.0f);
    }
    return alive;
}

/* Advances every live particle to the current time and writes its position, and each attribute that moves by more than
 * `written`, into the internal vertex array or, for sprites, through the point-sprite interface. Stores the number of
 * particles written. */
void igParticleArray::writeParticles(int checkLife, int written) {
    unsigned int i;
    bool alive = true;
    unsigned int count = 0;
    float time = _currentTime;
    float timeSquared = _currentTime * _currentTime;
    igVec3f position;
    igVec4f color;
    if (_pointSpriteInterface != 0) {
        _pointSpriteInterface->setVertexArray(_internalVertexArray);
        _pointSpriteInterface->setSpriteSizeSpace(_particleFormat->getSpriteSpace());
        for (i = _particleOffset; i < _particleOffset + _particleNum; i++) {
            igParticleRecord *particle = (igParticleRecord *)((char *)_particleArray + i * _particleDataSize);
            if (checkLife) {
                alive = computeParticleTime(particle->lifetime, &time);
                timeSquared = time * time;
            }
            if (alive) {
                position = particle->position + particle->velocity * time + particle->acceleration * timeSquared;
                _pointSpriteInterface->setPosition(count, position);
                if (_particleFormat->getColor() > written) {
                    color = particle->color + particle->colorVelocity * time + particle->colorAcceleration * timeSquared;
                    _pointSpriteInterface->setColor(count, color.packColor());
                }
                if (_particleFormat->getHeight() == IG_GFX_PARTICLE_COORD_NONE) {
                    if (_particleFormat->getWidth() > written) {
                        _pointSpriteInterface->setPointSpriteSize(count, particle->size.vec[0] + time * particle->sizeVelocity.vec[0] + timeSquared * particle->sizeAcceleration.vec[0]);
                    }
                } else if (_particleFormat->getHeight() > written) {
                    igVec2f size = particle->size + particle->sizeVelocity * time + particle->sizeAcceleration * timeSquared;
                    _pointSpriteInterface->setPointSpriteSize(count, size);
                }
                if (_particleFormat->getRotation() > written) {
                    _pointSpriteInterface->setRadian(count, particle->rotation.vec[2] + particle->rotation.vec[1] * time + particle->rotation.vec[0] * timeSquared);
                }
                count++;
            }
        }
        _pointSpriteInterface->setVertexArray(0);
    } else {
        for (i = _particleOffset; i < _particleOffset + _particleNum; i++) {
            igParticleRecord *particle = (igParticleRecord *)((char *)_particleArray + i * _particleDataSize);
            if (checkLife) {
                alive = computeParticleTime(particle->lifetime, &time);
                timeSquared = time * time;
            }
            if (alive) {
                position = particle->position + particle->velocity * time + particle->acceleration * timeSquared;
                _internalVertexArray->setPosition(count, position);
                if (_particleFormat->getColor() > written) {
                    color = particle->color + particle->colorVelocity * time + particle->colorAcceleration * timeSquared;
                    _internalVertexArray->setColor(count, color.packColor());
                }
                count++;
            }
        }
    }
    _aliveParticleNum = count;
}
}
}

/* Finds the visual context, and the point-sprite interface when a configured array draws sprites. */
static inline void createContext(igParticleArray *self) {
    if (self->_context == 0) {
        self->_context = igVisualContext::findFirst();
        if (self->_configured && self->_particleFormat->getSpriteType() != IG_GFX_SPRITE_TYPE_NONE && self->_pointSpriteInterface == 0) {
            self->_pointSpriteInterface = (igPointSpriteExt *)self->_context->getExt("igPointSpriteExt");
        }
    }
}

namespace Gap {
namespace Gfx {

/* Moves the array to `time` and writes its particles `offset` to `offset + num` for drawing, configuring the array for
 * the first visual context when it has none. `status` is one of IG_GFX_PARTICLE_ARRAY_*. Returns 0 only without a
 * context. */
int igParticleArray::update(unsigned int num, unsigned int offset, int *status, float time) {
    _currentTime = time;
    if (time > _particleLifeEnd + _particleLifetimeEndOffset) {
        *status = IG_GFX_PARTICLE_ARRAY_DEAD;
        return 1;
    }
    if (time < _particleLifeStart) {
        *status = IG_GFX_PARTICLE_ARRAY_NOTACTIVE;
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
            *status = IG_GFX_PARTICLE_ARRAY_DEAD;
            return 0;
        }
    }
    _particleNum = num;
    _aliveParticleNum = num;
    _particleOffset = offset;
    igComponentEditInfo lock;
    lock._componentType.setType(IG_GFX_POSITION);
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
    *status = IG_GFX_PARTICLE_ARRAY_ACTIVE;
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

void igParticleArray::setPrimLengthArray(igPrimLengthArray *lengthArray, int num, int offset) {
    _primLengthArray = lengthArray;
    _primLengthArrayNum = num;
    _primLengthArrayOffset = offset;
}

igParticleFormat *igParticleArray::getParticleFormat() {
    return _particleFormat;
}

unsigned int igParticleArray::getMaxNum() {
    return _maxNum;
}

void igParticleArray::releaseDefaults() {
    if (_particleArray != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_particleArray);
    }
    _particleArray = 0;
    if (_pointSpriteInterface != 0 && _pointSpriteInterface->_vertexArray == _internalVertexArray) {
        _pointSpriteInterface->setVertexArray(0);
    }
}

void igParticleArray::userResetFields(bool resetPersistent) {
    _updateFunction = 0;
}

void igParticleArray::postFileRead() {
    igVisualContext *context = igVisualContext::findFirst();
    if (context != 0) {
        configure(_particleFormat, _maxNum, context, _particleLifeStart, _particleLifeEnd);
    }
}
}
}

/* One attribute of a particle at `time`: its start value moved by its velocity and, in the second form, by its
 * acceleration. */
template <class T>
inline void evaluateAttribute(T &out, const T &value, const T &velocity, const float time)
{
    out = value + velocity * time;
}

template <class T>
inline void evaluateAttribute(T &out, const T &value, const T &velocity, const T &acceleration, const float time, const float timeSquared)
{
    out = value + velocity * time + acceleration * timeSquared;
}

/* The attributes of `particle` that move, at `time`. A particle's size is one float or two. */
template <IG_GFX_PARTICLE_COORD positionCoord, IG_GFX_PARTICLE_COORD colorCoord, IG_GFX_PARTICLE_COORD sizeCoord, class Size>
inline void evaluateParticle(const igParticleRecord *particle, igVec3f &position, igVec4f &color, Size &size, const float time, const float timeSquared)
{
    if (positionCoord == IG_GFX_PARTICLE_COORD_LINEAR) {
        evaluateAttribute(position, particle->getPosition(), particle->getVelocity(), time);
    } else {
        evaluateAttribute(position, particle->getPosition(), particle->getVelocity(), particle->getAcceleration(), time, timeSquared);
    }
    /* A linear colour beside a linear size is evaluated as a quadratic one. */
    if (colorCoord == IG_GFX_PARTICLE_COORD_QUADRATIC || (colorCoord == IG_GFX_PARTICLE_COORD_LINEAR && sizeCoord == IG_GFX_PARTICLE_COORD_LINEAR)) {
        evaluateAttribute(color, particle->getColor(), particle->getColorVelocity(), particle->getColorAcceleration(), time, timeSquared);
    } else if (colorCoord == IG_GFX_PARTICLE_COORD_LINEAR) {
        evaluateAttribute(color, particle->getColor(), particle->getColorVelocity(), time);
    }
    if (sizeCoord == IG_GFX_PARTICLE_COORD_LINEAR) {
        evaluateAttribute(size, (const Size &)particle->getSize(), (const Size &)particle->getSizeVelocity(), time);
    } else if (sizeCoord == IG_GFX_PARTICLE_COORD_QUADRATIC) {
        evaluateAttribute(size, (const Size &)particle->getSize(), (const Size &)particle->getSizeVelocity(), (const Size &)particle->getSizeAcceleration(), time, timeSquared);
    }
}

/* Writes `count` particles from `first` on at `time` into `vertexArray`, through `sprites` when the particles are
 * sprites: the position and each attribute whose IG_GFX_PARTICLE_COORD says it moves.
 * A member of a class template, as the place of igTDataList::clean in the original shows: the compiler writes the functions of
 * class templates before those of function templates, and it stands before these. */
template <IG_GFX_PARTICLE_COORD positionCoord, IG_GFX_PARTICLE_COORD colorCoord, IG_GFX_PARTICLE_COORD sizeCoord, class Size>
struct ParticleUpdater {
    static void updateParticles(float time, int count, unsigned int first, const void *particles, unsigned int particleSize, igVertexArray *vertexArray, igPointSpriteExt *sprites)
    {
        igVec3f position;
        igVec4f color;
        Size size;
        float timeSquared = time * time;
        if (sprites != 0) {
            sprites->setVertexArray(vertexArray);
            for (unsigned int i = first; i < first + count; i++) {
                const igParticleRecord *particle = (const igParticleRecord *)((const char *)particles + i * particleSize);
                evaluateParticle<positionCoord, colorCoord, sizeCoord, Size>(particle, position, color, size, time, timeSquared);
                sprites->setPosition(i, position);
                if (colorCoord > IG_GFX_PARTICLE_COORD_CONSTANT) {
                    sprites->setColor(i, color.packColor());
                }
                if (sizeCoord > IG_GFX_PARTICLE_COORD_CONSTANT) {
                    sprites->setPointSpriteSize(i, size);
                }
            }
            sprites->setVertexArray(0);
        } else {
            for (unsigned int i = first; i < first + count; i++) {
                const igParticleRecord *particle = (const igParticleRecord *)((const char *)particles + i * particleSize);
                evaluateParticle<positionCoord, colorCoord, sizeCoord, Size>(particle, position, color, size, time, timeSquared);
                vertexArray->setPosition(i, position);
                if (colorCoord > IG_GFX_PARTICLE_COORD_CONSTANT) {
                    vertexArray->setColor(i, color.packColor());
                }
                if (sizeCoord > IG_GFX_PARTICLE_COORD_CONSTANT) {
                    vertexArray->setPointSpriteSize(i, size);
                }
            }
        }
    }
};

/* The writers for one motion of position and colour, by the size's motion and its number of floats. */
#define PARTICLE_UPDATE_FUNCTIONS(position, color) \
    { \
        {ParticleUpdater<position, color, IG_GFX_PARTICLE_COORD_CONSTANT, float>::updateParticles, ParticleUpdater<position, color, IG_GFX_PARTICLE_COORD_CONSTANT, float>::updateParticles}, \
        {ParticleUpdater<position, color, IG_GFX_PARTICLE_COORD_LINEAR, float>::updateParticles, ParticleUpdater<position, color, IG_GFX_PARTICLE_COORD_LINEAR, igVec2f>::updateParticles}, \
        {ParticleUpdater<position, color, IG_GFX_PARTICLE_COORD_QUADRATIC, float>::updateParticles, ParticleUpdater<position, color, IG_GFX_PARTICLE_COORD_QUADRATIC, igVec2f>::updateParticles}, \
    }

namespace Gap {
namespace Gfx {

void igParticleArray::selectUpdateFunction(const igVertexFormat &format) {
    bool hasLifetime = _particleFormat->getLifetime() > IG_GFX_PARTICLE_COORD_NONE;
    bool hasRadians = format.hasSpriteRadians();
    int spriteCoords = format.getPointSpriteCoordCount() - 1;
    int position = _particleFormat->getPosition() - IG_GFX_PARTICLE_COORD_LINEAR;
    int color = _particleFormat->getColor() - IG_GFX_PARTICLE_COORD_CONSTANT;
    int width = _particleFormat->getWidth() - IG_GFX_PARTICLE_COORD_CONSTANT;
    if (color < 0) {
        color = 0;
    }
    if (width < 0) {
        width = 0;
    }
    if (spriteCoords < 0) {
        spriteCoords = 0;
    }
    igParticleUpdateFunction functions[2][3][3][2] = {
        {
            PARTICLE_UPDATE_FUNCTIONS(IG_GFX_PARTICLE_COORD_LINEAR, IG_GFX_PARTICLE_COORD_CONSTANT),
            PARTICLE_UPDATE_FUNCTIONS(IG_GFX_PARTICLE_COORD_LINEAR, IG_GFX_PARTICLE_COORD_LINEAR),
            PARTICLE_UPDATE_FUNCTIONS(IG_GFX_PARTICLE_COORD_LINEAR, IG_GFX_PARTICLE_COORD_QUADRATIC),
        },
        {
            PARTICLE_UPDATE_FUNCTIONS(IG_GFX_PARTICLE_COORD_QUADRATIC, IG_GFX_PARTICLE_COORD_CONSTANT),
            PARTICLE_UPDATE_FUNCTIONS(IG_GFX_PARTICLE_COORD_QUADRATIC, IG_GFX_PARTICLE_COORD_LINEAR),
            PARTICLE_UPDATE_FUNCTIONS(IG_GFX_PARTICLE_COORD_QUADRATIC, IG_GFX_PARTICLE_COORD_QUADRATIC),
        },
    };
    if (position >= 0 && !hasRadians && !hasLifetime) {
        _updateFunction = functions[position][color][width][spriteCoords];
    }
}

/* Lets go of the context and what was made with it. */
void igParticleArray::releaseContext() {
    _context.clear();
    if (_pointSpriteInterface != 0) {
        if (_pointSpriteInterface->_vertexArray == _internalVertexArray) {
            _pointSpriteInterface->setVertexArray(0);
        }
        _pointSpriteInterface.clear();
    }
    if (_internalVertexArray != 0) {
        _internalVertexArray->reset();
    }
}
}
}
