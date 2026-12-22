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
    if (_particleFormat == 0) {
        igMemoryPoolView *pool = getMemoryPool();
        _particleFormat.release();
        _particleFormat.p = (Gap::Gfx::igParticleFormat *)Gap::Gfx::igParticleFormat::_instantiateFromPool(pool);
    }
    ((Gap::Core::igObject *)_particleFormat.p)->copy((Gap::Core::igObject *)format, 1);
    if (_particleDataSize == 0) {
        _particleDataSize = sizeof(igParticleRecord);
    }
    if (_particleArray == 0) {
        _particleArray = malloc(_particleDataSize * maxNum);
    }
    if (_particleArray != 0 && context != 0) {
        size = _particleDataSize * maxNum;
        _internalVertexArray = igSmartPointer<Gap::Gfx::igVertexArray>(Gap::Gfx::igVertexArray::_instantiateFromPool(getMemoryPool()));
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
                _pointSpriteInterface = (Gap::Gfx::igPointSpriteExt *)_context->getExt("igPointSpriteExt");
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
        float t = *time;
        if (t < _particleLifeStart || !(t <= _particleLifeEnd)) alive = false;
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
    float time2 = _currentTime * _currentTime;
    igVec3f position;
    igVec4f color;
    if (_pointSpriteInterface != 0) {
        _pointSpriteInterface->setVertexArray(_internalVertexArray);
        _pointSpriteInterface->setSpriteSizeSpace(_particleFormat->getSpriteSpace());
        for (i = _particleOffset; i < _particleOffset + _particleNum; i++) {
            igParticleRecord *particle = (igParticleRecord *)((char *)_particleArray + i * _particleDataSize);
            if (checkLife) {
                alive = computeParticleTime(particle->lifetime, &time);
                time2 = time * time;
            }
            if (alive) {
                position = particle->position + particle->velocity * time + particle->acceleration * time2;
                _pointSpriteInterface->setPosition(count, position);
                if (_particleFormat->getColor() > written) {
                    color = particle->color + particle->colorVelocity * time + particle->colorAcceleration * time2;
                    _pointSpriteInterface->setColor(count, color.packColor());
                }
                if (_particleFormat->getHeight() == IG_GFX_PARTICLE_COORD_NONE) {
                    if (_particleFormat->getWidth() > written) {
                        _pointSpriteInterface->setPointSpriteSize(count, particle->size.vec[0] + time * particle->sizeVelocity.vec[0] + time2 * particle->sizeAcceleration.vec[0]);
                    }
                } else if (_particleFormat->getHeight() > written) {
                    igVec2f size = particle->size + particle->sizeVelocity * time + particle->sizeAcceleration * time2;
                    _pointSpriteInterface->setPointSpriteSize(count, size);
                }
                if (_particleFormat->getRotation() > written) {
                    _pointSpriteInterface->setRadian(count, particle->rotation.vec[2] + particle->rotation.vec[1] * time + particle->rotation.vec[0] * time2);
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
                time2 = time * time;
            }
            if (alive) {
                position = particle->position + particle->velocity * time + particle->acceleration * time2;
                _internalVertexArray->setPosition(count, position);
                if (_particleFormat->getColor() > written) {
                    color = particle->color + particle->colorVelocity * time + particle->colorAcceleration * time2;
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
