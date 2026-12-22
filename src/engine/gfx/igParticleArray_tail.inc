/* Finds the visual context, and the point-sprite interface when a configured array draws sprites. */
static inline void createContext(igParticleArrayDispatchView *self) {
    if (self->_context == 0) {
        self->_context = (Gap::Gfx::igVisualContext *)igVisualContext_FindFirst();
        if (self->_configured && self->_particleFormat->getSpriteType() != IG_GFX_SPRITE_TYPE_NONE && self->_pointSpriteInterface == 0) {
            self->_pointSpriteInterface = (igPointSpriteExtDispatchView *)self->_context->getExt("igPointSpriteExt");
        }
    }
}

/* Moves the array to `time` and writes its particles `offset` to `offset + num` for drawing, configuring the array for
 * the first visual context when it has none. `status` is 0 when there is something to draw, 1 past the end of the
 * array's life or without a context, 2 before its start. Returns 0 only without a context. */
int igParticleArray_Update(igParticleArrayDispatchView *self, unsigned int num, unsigned int offset, int *status, float time) {
    igVertexArrayLock lock;
    self->_currentTime = time;
    if (!(time <= self->_particleLifeEnd + self->_particleLifetimeEndOffset)) {
        *status = 1;
        return 1;
    }
    if (time < self->_particleLifeStart) {
        *status = 2;
        return 1;
    }
    g_particleUpdateCount++;
    if (self->_context == 0) {
        createContext(self);
        if (self->_context != 0) {
            if (!self->_configured) {
                self->configure(self->_particleFormat, self->_maxNum, self->_context, self->_particleLifeStart, self->_particleLifeEnd);
            }
        } else {
            *status = 1;
            return 0;
        }
    }
    self->_particleNum = num;
    self->_aliveParticleNum = num;
    self->_particleOffset = offset;
    igVertexArrayLock_Init(&lock);
    lock.component = 0;
    lock.firstVertex = 0;
    self->_internalVertexArray->getEditableComponent(&lock, 1);
    self->_internalVertexArray->commitComponentEdits(lock, 2);
    int hasLifetime = self->_particleFormat->getLifetime() > IG_GFX_PARTICLE_COORD_NONE;
    if (!self->_setConstant && !hasLifetime) {
        igParticleArray_WriteConstantAttributes(self);
    }
    if (self->_updateFunction != 0) {
        if (self->_pointSpriteInterface != 0) {
            self->_pointSpriteInterface->setSpriteSizeSpace(self->_particleFormat->getSpriteSpace());
        }
        self->_updateFunction(time, num, offset, self->_particleArray, self->_particleDataSize, self->_internalVertexArray, self->_pointSpriteInterface);
    } else if (!hasLifetime) {
        igParticleArray_WriteParticles(self, hasLifetime, IG_GFX_PARTICLE_COORD_CONSTANT);
    } else {
        igParticleArray_WriteParticles(self, hasLifetime, IG_GFX_PARTICLE_COORD_NONE);
    }
    self->_setConstant = true;
    *status = 0;
    return 1;
}

void igParticleArray_Draw(igParticleArrayDispatchView *self) {
    if (!(self->_currentTime <= self->_particleLifeEnd + self->_particleLifetimeEndOffset) ||
        self->_currentTime < self->_particleLifeStart) {
        return;
    }
    self->_context->setVertexArray(self->_internalVertexArray);
    g_particleCount += self->_aliveParticleNum;
    if (self->_pointSpriteInterface != 0) {
        self->_pointSpriteInterface->beginSprites();
        self->_pointSpriteInterface->draw(self->_aliveParticleNum, self->_particleOffset);
        self->_pointSpriteInterface->endSprites();
    } else {
        int count = 0;
        bool strip = false;
        IG_GFX_DRAW_MULTIPLE stripType = IG_GFX_DRAW_MULTIPLE_LINE_STRIPS;
        switch (self->_particleFormat->getPrimType()) {
        case IG_GFX_DRAW_POINTS:
            count = self->_aliveParticleNum;
            break;
        case IG_GFX_DRAW_LINES:
            count = self->_aliveParticleNum >> 1;
            break;
        case IG_GFX_DRAW_TRIANGLES:
            count = self->_aliveParticleNum / 3;
            break;
        case IG_GFX_DRAW_LINE_STRIP:
            strip = true;
            if (self->_primLengthArray == 0) {
                count = self->_aliveParticleNum - 1;
            } else {
                count = self->_primLengthArray->getPrimLength(0) - 1;
            }
            break;
        case IG_GFX_DRAW_TRIANGLE_STRIP:
            stripType = IG_GFX_DRAW_MULTIPLE_TRIANGLE_STRIPS;
            strip = true;
            if (self->_primLengthArray == 0) {
                count = self->_aliveParticleNum - 2;
            } else {
                count = self->_primLengthArray->getPrimLength(0) - 2;
            }
            break;
        case IG_GFX_DRAW_TRIANGLE_FAN:
            strip = true;
            stripType = IG_GFX_DRAW_MULTIPLE_TRIANGLE_FANS;
            if (self->_primLengthArray == 0) {
                count = self->_aliveParticleNum - 2;
            } else {
                count = self->_primLengthArray->getPrimLength(0) - 2;
            }
            break;
        }
        if (strip && self->_primLengthArrayNum > 1) {
            self->_context->setPrimLengthArray(self->_primLengthArray);
            self->_context->drawMultiple(stripType, self->_primLengthArrayNum, self->_particleOffset, self->_primLengthArrayOffset);
        } else {
            self->_context->draw(self->_particleFormat->getPrimType(), count, self->_particleOffset);
        }
    }
    self->_context->setVertexArray(0);
}
