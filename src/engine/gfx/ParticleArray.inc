/* Sizes the particle array for `maxNum` particles of `format`, creating the particle storage and, when a
 * context is given, the vertex array that draws them (through a point-sprite interface for sprites). Returns the
 * bytes the arrays take. */
int igParticleArray_Configure(igParticleArrayDispatchView *self, igParticleFormat *format, unsigned int maxNum, Gap::Gfx::igVisualContext *context, float lifeStart, float lifeEnd) {
    int size = 0;
    self->_particleLifeStart = lifeStart;
    self->_particleLifeEnd = lifeEnd;
    self->_currentTime = 0.0f;
    self->_context = context;
    self->_maxNum = maxNum;
    if (self->_particleFormat == 0) {
        igMemoryPoolView *pool = ((Gap::Core::igObject *)self)->getMemoryPool();
        self->_particleFormat.release();
        self->_particleFormat.p = (igParticleFormat *)igParticleFormat_Create((int)pool);
    }
    ((Gap::Core::igObject *)self->_particleFormat.p)->copy((Gap::Core::igObject *)format, 1);
    if (self->_particleDataSize == 0) {
        self->_particleDataSize = sizeof(igParticleRecord);
    }
    if (self->_particleArray == 0) {
        self->_particleArray = ((Gap::Core::igObject *)self)->malloc(self->_particleDataSize * maxNum);
    }
    if (self->_particleArray != 0 && context != 0) {
        size = self->_particleDataSize * maxNum;
        self->_internalVertexArray = igSmartPointer<Gap::Gfx::igVertexArray>(Gap::Gfx::igVertexArray::_instantiateFromPool(((Gap::Core::igObject *)self)->getMemoryPool()));
        igVertexFormat vertexFormat;
        vertexFormat.setHasPositions(true);
        vertexFormat.setHasNormals(false);
        if (self->_particleFormat->getColor() != IG_GFX_PARTICLE_COORD_NONE) {
            vertexFormat.setHasVertexColors(true);
        }
        if (self->_particleFormat->getTextureCoord() != IG_GFX_PARTICLE_COORD_NONE) {
            vertexFormat.setTextureCoordCount(1);
        }
        if (self->_particleFormat->getSpriteType() != IG_GFX_SPRITE_TYPE_NONE) {
            int sizeCount = 0;
            if (self->_particleFormat->getHeight() != IG_GFX_PARTICLE_COORD_NONE) {
                sizeCount += 2;
            } else if (self->_particleFormat->getWidth() != IG_GFX_PARTICLE_COORD_NONE) {
                sizeCount += 1;
            }
            vertexFormat.setPointSpriteCoordCount(sizeCount);
            if (self->_particleFormat->getRotation() != IG_GFX_PARTICLE_COORD_NONE) {
                vertexFormat.setHasSpriteRadians(true);
            }
            if (self->_pointSpriteInterface == 0) {
                self->_pointSpriteInterface = (igPointSpriteExtDispatchView *)self->_context->getExt("igPointSpriteExt");
            }
            self->_pointSpriteInterface->setSpriteSizeSpace(self->_particleFormat->getSpriteSpace());
            size += self->_pointSpriteInterface->configureVertexArray(self->_internalVertexArray, &vertexFormat, maxNum, IG_GFX_USAGE_UPDATE_AFTER_DRAW);
        } else {
            size += self->_internalVertexArray->configure(vertexFormat, maxNum, IG_GFX_USAGE_UPDATE_AFTER_DRAW, 0);
        }
        if (self->_updateFunction == 0) {
            igParticleArray_SelectUpdateFunction(self, vertexFormat);
        }
    }
    if (size > 0) {
        self->_configured = true;
    }
    return size;
}

/* Adds `particle` after the last one; returns its index. */
int igParticleArray_AppendParticle(igParticleArrayDispatchView *self, const igParticleRecord *particle) {
    self->setParticle(particle, self->_arrayIndex);
    return self->_arrayIndex - 1;
}

/* Copies `particle` into record `index`, one vector assignment per member. */
void igParticleArray_SetParticle(igParticleArrayDispatchView *self, const igParticleRecord *particle, unsigned int index) {
    igParticleRecord *record = (igParticleRecord *)((char *)self->_particleArray + index * self->_particleDataSize);
    FUN_0015b820(&record->position, &particle->position);
    FUN_0015b820(&record->velocity, &particle->velocity);
    FUN_0015b820(&record->acceleration, &particle->acceleration);
    FUN_0015b7f0(&record->color, &particle->color);
    FUN_0015b7f0(&record->colorVelocity, &particle->colorVelocity);
    FUN_0015b7f0(&record->colorAcceleration, &particle->colorAcceleration);
    FUN_0015b7d0(&record->size, &particle->size);
    FUN_0015b7d0(&record->sizeVelocity, &particle->sizeVelocity);
    FUN_0015b7d0(&record->sizeAcceleration, &particle->sizeAcceleration);
    FUN_0015b7d0(&record->textureCoord0, &particle->textureCoord0);
    FUN_0015b7d0(&record->textureCoord1, &particle->textureCoord1);
    FUN_0015b820(&record->rotation, &particle->rotation);
    FUN_0015b7d0(&record->lifetime, &particle->lifetime);
    self->_setConstant = false;
    if (self->_arrayIndex <= index) {
        self->_arrayIndex = index + 1;
    }
}

igVec2f *FUN_0015b7d0(igVec2f *self, const igVec2f *vector) {
    self->vec[0] = vector->vec[0];
    self->vec[1] = vector->vec[1];
    return self;
}

igVec4f *FUN_0015b7f0(igVec4f *self, const igVec4f *vector) {
    self->vec[0] = vector->vec[0];
    self->vec[1] = vector->vec[1];
    self->vec[2] = vector->vec[2];
    self->vec[3] = vector->vec[3];
    return self;
}

igVec3f *FUN_0015b820(igVec3f *self, const igVec3f *vector) {
    self->vec[0] = vector->vec[0];
    self->vec[1] = vector->vec[1];
    self->vec[2] = vector->vec[2];
    return self;
}

/* Particle `index`, 0 when the array has none there. */
igParticleRecord *igParticleArray_GetParticle(igParticleArrayDispatchView *self, unsigned int index) {
    if (index >= self->_arrayIndex) {
        return 0;
    }
    return (igParticleRecord *)((char *)self->_particleArray + index * self->_particleDataSize);
}

void igParticleArray_CommitParticle(igParticleArrayDispatchView *self) {
    self->_setConstant = false;
}

/* Writes the attributes that stay constant over a particle's life (colour, texture coordinates, size, rotation) into
 * the internal vertex array or, for sprites, through the point-sprite interface. */
void igParticleArray_WriteConstantAttributes(igParticleArrayDispatchView *self) {
    if (self->_pointSpriteInterface != 0) {
        self->_pointSpriteInterface->setVertexArray(self->_internalVertexArray);
        self->_pointSpriteInterface->setSpriteSizeSpace(self->_particleFormat->getSpriteSpace());
    }
    for (unsigned int i = self->_particleOffset; i < self->_particleOffset + self->_particleNum; i++) {
        igParticleRecord *particle = (igParticleRecord *)((char *)self->_particleArray + i * self->_particleDataSize);
        if (self->_particleFormat->getColor() == IG_GFX_PARTICLE_COORD_CONSTANT) {
            igVec4f color = particle->color;
            if (self->_pointSpriteInterface != 0) {
                self->_pointSpriteInterface->setColor(i, igVec4f_PackColor(color.vec, 1));
            } else {
                self->_internalVertexArray->setColor(i, igVec4f_PackColor(color.vec, 1));
            }
        }
        if (self->_particleFormat->getTextureCoord() == IG_GFX_PARTICLE_COORD_CONSTANT) {
            if (self->_pointSpriteInterface != 0) {
                self->_pointSpriteInterface->setTextureCoord(0, i, particle->textureCoord0);
                self->_pointSpriteInterface->setTextureCoord(1, i, particle->textureCoord1);
            } else {
                self->_internalVertexArray->setTextureCoord(0, i, particle->textureCoord0);
            }
        }
        if (self->_particleFormat->getSpriteType() != IG_GFX_SPRITE_TYPE_NONE) {
            if (self->_particleFormat->getWidth() < IG_GFX_PARTICLE_COORD_LINEAR && self->_particleFormat->getHeight() == IG_GFX_PARTICLE_COORD_CONSTANT) {
                igVec2f size(particle->size.vec[0], particle->size.vec[1]);
                self->_pointSpriteInterface->setPointSpriteSize(i, size);
            } else if (self->_particleFormat->getWidth() == IG_GFX_PARTICLE_COORD_CONSTANT && self->_particleFormat->getHeight() == IG_GFX_PARTICLE_COORD_NONE) {
                self->_pointSpriteInterface->setPointSpriteSize(i, particle->size.vec[0]);
            }
            if (self->_particleFormat->getRotation() == IG_GFX_PARTICLE_COORD_CONSTANT) {
                self->_pointSpriteInterface->setRadian(i, particle->rotation.vec[2]);
            }
        }
    }
    if (self->_pointSpriteInterface != 0) {
        self->_pointSpriteInterface->setVertexArray(0);
    }
}

/* A particle's own time: the array's time scaled and offset by `lifetime` when the format gives particles a lifetime
 * of their own, the offset alone otherwise, wrapped to one cycle for a looping array. Returns whether the particle is
 * alive then. */
bool igParticleArray_ComputeParticleTime(igParticleArrayDispatchView *self, const igVec2f &lifetime, float *time) {
    bool alive = true;
    if (self->_particleFormat->getLifetime() > IG_GFX_PARTICLE_COORD_CONSTANT) {
        *time = lifetime.vec[1] + lifetime.vec[0] * self->_currentTime;
    } else {
        *time = lifetime.vec[1];
    }
    unsigned int control = self->_timeControlState;
    if (control & IG_GFX_PARTICLE_ARRAY_START_END) {
        float t = *time;
        if (t < self->_particleLifeStart || !(t <= self->_particleLifeEnd)) alive = false;
    }
    if (control & IG_GFX_PARTICLE_ARRAY_LOOP) {
        if (alive) *time = fmodf(*time, 1.0f);
    }
    return alive;
}

/* Advances every live particle to the current time and writes its position, and each attribute that moves by more than
 * `written`, into the internal vertex array or, for sprites, through the point-sprite interface. Stores the number of
 * particles written. */
void igParticleArray_WriteParticles(igParticleArrayDispatchView *self, int checkLife, int written) {
    unsigned int i;
    bool alive = true;
    unsigned int count = 0;
    float time = self->_currentTime;
    float time2 = self->_currentTime * self->_currentTime;
    igVec3f position;
    igVec4f color;
    if (self->_pointSpriteInterface != 0) {
        self->_pointSpriteInterface->setVertexArray(self->_internalVertexArray);
        self->_pointSpriteInterface->setSpriteSizeSpace(self->_particleFormat->getSpriteSpace());
        for (i = self->_particleOffset; i < self->_particleOffset + self->_particleNum; i++) {
            igParticleRecord *particle = (igParticleRecord *)((char *)self->_particleArray + i * self->_particleDataSize);
            if (checkLife) {
                alive = igParticleArray_ComputeParticleTime(self, particle->lifetime, &time);
                time2 = time * time;
            }
            if (alive) {
                position = particle->position + particle->velocity * time + particle->acceleration * time2;
                self->_pointSpriteInterface->setPosition(count, position);
                if (self->_particleFormat->getColor() > written) {
                    color = particle->color + particle->colorVelocity * time + particle->colorAcceleration * time2;
                    self->_pointSpriteInterface->setColor(count, igVec4f_PackColor(color.vec, 1));
                }
                if (self->_particleFormat->getHeight() == IG_GFX_PARTICLE_COORD_NONE) {
                    if (self->_particleFormat->getWidth() > written) {
                        self->_pointSpriteInterface->setPointSpriteSize(count, particle->size.vec[0] + time * particle->sizeVelocity.vec[0] + time2 * particle->sizeAcceleration.vec[0]);
                    }
                } else if (self->_particleFormat->getHeight() > written) {
                    igVec2f size = particle->size + particle->sizeVelocity * time + particle->sizeAcceleration * time2;
                    self->_pointSpriteInterface->setPointSpriteSize(count, size);
                }
                if (self->_particleFormat->getRotation() > written) {
                    self->_pointSpriteInterface->setRadian(count, particle->rotation.vec[2] + particle->rotation.vec[1] * time + particle->rotation.vec[0] * time2);
                }
                count++;
            }
        }
        self->_pointSpriteInterface->setVertexArray(0);
    } else {
        for (i = self->_particleOffset; i < self->_particleOffset + self->_particleNum; i++) {
            igParticleRecord *particle = (igParticleRecord *)((char *)self->_particleArray + i * self->_particleDataSize);
            if (checkLife) {
                alive = igParticleArray_ComputeParticleTime(self, particle->lifetime, &time);
                time2 = time * time;
            }
            if (alive) {
                position = particle->position + particle->velocity * time + particle->acceleration * time2;
                self->_internalVertexArray->setPosition(count, position);
                if (self->_particleFormat->getColor() > written) {
                    color = particle->color + particle->colorVelocity * time + particle->colorAcceleration * time2;
                    self->_internalVertexArray->setColor(count, igVec4f_PackColor(color.vec, 1));
                }
                count++;
            }
        }
    }
    self->_aliveParticleNum = count;
}
