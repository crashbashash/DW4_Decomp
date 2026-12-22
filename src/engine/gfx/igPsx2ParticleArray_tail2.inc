/* Sizes the array for `maxNum` particles of `format`. The VU1 path takes every format but two: sprites sized in screen
 * coordinates and several triangle strips, which go to igParticleArray's vertex arrays. Returns the bytes the arrays
 * take. */
int igPsx2ParticleArray_Configure(igPsx2ParticleArrayDispatchView *self, igParticleFormat *format, unsigned int maxNum, Gap::Gfx::igVisualContext *context, float lifeStart, float lifeEnd) {
    if (self->_particleFormat == 0) {
        self->_particleFormat = igSmartPointer<igParticleFormat>((igParticleFormat *)igParticleFormat_Create((int)((Gap::Core::igObject *)self)->getMemoryPool()));
    }
    ((Gap::Core::igObject *)self->_particleFormat.p)->copy((Gap::Core::igObject *)format, 1);
    if (self->_particleFormat->getSpriteSpace() == IG_GFX_SPRITE_SIZE_SCREEN_COORDINATE && self->_particleFormat->getSpriteType() != IG_GFX_SPRITE_TYPE_NONE
        || self->_particleFormat->getPrimType() == IG_GFX_DRAW_TRIANGLE_STRIP && self->_particleFormat->getSpriteType() == IG_GFX_SPRITE_TYPE_NONE && self->_primLengthArrayNum > 1) {
        return igParticleArray_Configure(self, format, maxNum, context, lifeStart, lifeEnd);
    }
    self->_particleLifeStart = lifeStart;
    self->_particleLifeEnd = lifeEnd;
    self->_currentTime = 0.0f;
    self->_context = context;
    self->_maxNum = maxNum;
    self->_hardwareSupport = true;
    if (self->_particleDataSize == 0) {
        self->_particleDataSize = sizeof(igParticleRecord);
    }
    return igPsx2ParticleArray_CreateParticleBlock(self);
}

int igPsx2ParticleArray_Update(igPsx2ParticleArrayDispatchView *self, float time, unsigned int num, unsigned int offset, int *status) {
    if (!self->_hardwareSupport) {
        return igParticleArray_Update(self, num, offset, status, time);
    }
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
    self->_particleNum = num;
    self->_particleOffset = offset;
    if (self->_context == 0) {
        Gap::Gfx::igVisualContext *context = (Gap::Gfx::igVisualContext *)igVisualContext_FindFirst();
        if (context != 0) {
            self->configure(self->_particleFormat, self->_maxNum, context, self->_particleLifeStart, self->_particleLifeEnd);
            *status = 0;
        } else {
            *status = 1;
            return 0;
        }
    } else {
        *status = 0;
    }
    if (g_igPsx2DisableExt_ext12Enabled) {
        *status = 1;
        self->_currentTime = 1.0f + self->_particleLifeEnd;
    }
    return 1;
}

void igPsx2ParticleArray_Draw(igPsx2ParticleArrayDispatchView *self) {
    if (!self->_hardwareSupport) {
        igParticleArray_Draw(self);
        return;
    }
    float time = self->_currentTime;
    if (!(time <= self->_particleLifeEnd + self->_particleLifetimeEndOffset) || time < self->_particleLifeStart) return;
    g_particleCount += self->_particleNum;
    if (p2IsCapabilityEnabled(0x17) != 0) {
        p2DisableCapability(0x17);
    }
    p2DrawParticles(self->_ps2ParticleFormat, self->_particleNum, self->_particleOffset, self->_currentTime);
    if (self->_bSynchronize) {
        self->_lSequence = p2GetVif1WaitSequence();
    }
}

int igPsx2ParticleArray_AppendParticle(igPsx2ParticleArrayDispatchView *self, const igParticleRecord *particle) {
    self->setParticle(particle, self->_arrayIndex);
    return self->_arrayIndex - 1;
}

/* Decodes particle `index` out of the PS2 block, 0 when the array has none there; commitParticle writes it back. */
igParticleRecord *igPsx2ParticleArray_GetParticle(igPsx2ParticleArrayDispatchView *self, unsigned int index) {
    self->_currentEditIndex = index;
    if (!self->_hardwareSupport) {
        return igParticleArray_GetParticle(self, index);
    }
    if (index >= self->_arrayIndex) {
        return 0;
    }
    igParticleRecord_Reset(&g_decodedParticle);
    Psx2ParticleFormat *format = self->_ps2ParticleFormat;
    p2GetParticlePosition(format, index, g_decodedParticle.position.vec, g_decodedParticle.velocity.vec, g_decodedParticle.acceleration.vec);
    p2GetParticleColour(format, index, g_decodedParticle.color.vec, g_decodedParticle.colorVelocity.vec, g_decodedParticle.colorAcceleration.vec);
    p2GetParticleSize(format, index, g_decodedParticle.size.vec, g_decodedParticle.sizeVelocity.vec, g_decodedParticle.sizeAcceleration.vec);
    p2GetParticleRotation(format, index, &g_decodedParticle.rotation.vec[2], &g_decodedParticle.rotation.vec[1], &g_decodedParticle.rotation.vec[0]);
    p2GetParticleLifetime(format, index, &g_decodedParticle.lifetime.vec[1], &g_decodedParticle.lifetime.vec[0]);
    p2GetParticleTexCoord(format, index, g_decodedParticle.textureCoord0.vec);
    return &g_decodedParticle;
}

/* Writes `particle` back over the one the last getParticle handed out. */
void igPsx2ParticleArray_CommitParticle(igPsx2ParticleArrayDispatchView *self, const igParticleRecord *particle) {
    igParticleRecord record;
    FUN_00175f20(&record.position, &particle->position);
    FUN_00175f20(&record.velocity, &particle->velocity);
    FUN_00175f20(&record.acceleration, &particle->acceleration);
    FUN_00175ef0(&record.color, &particle->color);
    FUN_00175ef0(&record.colorVelocity, &particle->colorVelocity);
    FUN_00175ef0(&record.colorAcceleration, &particle->colorAcceleration);
    FUN_00175ed0(&record.size, &particle->size);
    FUN_00175ed0(&record.sizeVelocity, &particle->sizeVelocity);
    FUN_00175ed0(&record.sizeAcceleration, &particle->sizeAcceleration);
    FUN_00175ed0(&record.textureCoord0, &particle->textureCoord0);
    FUN_00175ed0(&record.textureCoord1, &particle->textureCoord1);
    FUN_00175f20(&record.rotation, &particle->rotation);
    FUN_00175ed0(&record.lifetime, &particle->lifetime);
    self->setParticle(&record, self->_currentEditIndex);
}

igVec2f *FUN_00175ed0(igVec2f *self, const igVec2f *vector) {
    self->vec[0] = vector->vec[0];
    self->vec[1] = vector->vec[1];
    return self;
}

igVec4f *FUN_00175ef0(igVec4f *self, const igVec4f *vector) {
    self->vec[0] = vector->vec[0];
    self->vec[1] = vector->vec[1];
    self->vec[2] = vector->vec[2];
    self->vec[3] = vector->vec[3];
    return self;
}

igVec3f *FUN_00175f20(igVec3f *self, const igVec3f *vector) {
    self->vec[0] = vector->vec[0];
    self->vec[1] = vector->vec[1];
    self->vec[2] = vector->vec[2];
    return self;
}

/* Writes `particle` into the PS2 particle block as particle `index`, its colour clamped to [0, 1] when it is constant,
 * once the DMA that still reads the block is done. */
void igPsx2ParticleArray_SetParticle(igPsx2ParticleArrayDispatchView *self, const igParticleRecord *particle, unsigned int index) {
    if (!self->_hardwareSupport) {
        igParticleArray_SetParticle(self, particle, index);
        return;
    }
    if (self->_bSynchronize) {
        p2WaitDmaSequence(1, self->_lSequence);
    }
    Psx2ParticleFormat *format = self->_ps2ParticleFormat;
    p2SetParticlePosition(format, index, particle->position.vec, particle->velocity.vec, particle->acceleration.vec);
    if (self->_particleFormat->getColor() != IG_GFX_PARTICLE_COORD_NONE) {
        if (self->_particleFormat->getColor() == IG_GFX_PARTICLE_COORD_CONSTANT) {
            igVec4f color = particle->color;
            color.makeMax(g_vec4Zero);
            color.makeMin(g_vec4One);
            p2SetParticleColour(format, index, color.vec, 0, 0);
        } else {
            p2SetParticleColour(format, index, particle->color.vec, particle->colorVelocity.vec, particle->colorAcceleration.vec);
        }
    }
    if (self->_particleFormat->getHeight() != IG_GFX_PARTICLE_COORD_NONE || self->_particleFormat->getWidth() != IG_GFX_PARTICLE_COORD_NONE) {
        p2SetParticleSize(format, index, particle->size.vec, particle->sizeVelocity.vec, particle->sizeAcceleration.vec);
    }
    if (self->_particleFormat->getTextureCoord() != IG_GFX_PARTICLE_COORD_NONE) {
        p2SetParticleTexCoord(format, index, particle->textureCoord0.vec);
    }
    if (self->_particleFormat->getRotation() != IG_GFX_PARTICLE_COORD_NONE) {
        igVec3f rotation = particle->rotation;
        p2SetParticleRotation(format, index, &rotation.vec[2], &rotation.vec[1], &rotation.vec[0]);
    }
    if (self->_particleFormat->getLifetime() != IG_GFX_PARTICLE_COORD_NONE) {
        igVec2f lifetime = particle->lifetime;
        p2SetParticleLifetime(format, index, &lifetime.vec[1], &lifetime.vec[0]);
    }
    if (self->_arrayIndex <= index) {
        self->_arrayIndex = index + 1;
    }
}

void igPsx2ParticleArray_SetLifeStart(igPsx2ParticleArrayDispatchView *self, float time) {
    self->_particleLifeStart = time;
    if (self->_timeControlState & IG_GFX_PARTICLE_ARRAY_START_END) {
        self->_ps2ParticleFormat->lifeStart = time;
        return;
    }
    *(int *)&self->_ps2ParticleFormat->lifeStart = 0xFF800000; /* minus infinity */
}

void igPsx2ParticleArray_SetLifeEnd(igPsx2ParticleArrayDispatchView *self, float time) {
    self->_particleLifeEnd = time;
    if (self->_timeControlState & IG_GFX_PARTICLE_ARRAY_START_END) {
        self->_ps2ParticleFormat->lifeEnd = time;
        return;
    }
    *(int *)&self->_ps2ParticleFormat->lifeEnd = 0x7F800000; /* infinity */
}

void igPsx2ParticleArray_SetTimeControlState(igPsx2ParticleArrayDispatchView *self, int state) {
    self->_timeControlState = state;
    self->setLifeStart(self->_particleLifeStart);
    self->setLifeEnd(self->_particleLifeEnd);
}

/* Creates the PS2 particle format from the array's own, lays out its packet block and moves the particles already in
 * the array there. Returns the block's size. */
int igPsx2ParticleArray_CreateParticleBlock(igPsx2ParticleArrayDispatchView *self) {
    self->_ps2ParticleFormat = (Psx2ParticleFormat *)((Gap::Core::igObject *)self)->getMemoryPool()->Allocate(sizeof(Psx2ParticleFormat));
    Psx2ParticleFormat *format = self->_ps2ParticleFormat;
    format->positionCount = self->_particleFormat->getPosition();
    format->colourCount = self->_particleFormat->getColor();
    format->widthCount = self->_particleFormat->getWidth();
    format->heightCount = self->_particleFormat->getHeight();
    format->texCoordCount = self->_particleFormat->getTextureCoord();
    format->rotationCount = self->_particleFormat->getRotation();
    format->lifetimeCount = (unsigned char)self->_particleFormat->getLifetime() < IG_GFX_PARTICLE_COORD_LINEAR
        ? (unsigned char)self->_particleFormat->getLifetime() : (unsigned char)IG_GFX_PARTICLE_COORD_LINEAR;
    format->count = self->_maxNum;
    format->timeControlState = self->_timeControlState;
    self->setLifeStart(self->_particleLifeStart);
    self->setLifeEnd(self->_particleLifeEnd);
    if (self->_particleFormat->getSpriteType() != IG_GFX_SPRITE_TYPE_NONE) {
        format->primitive = P2_PRIM_SPRITE;
    } else {
        switch (self->_particleFormat->getPrimType()) {
        case IG_GFX_DRAW_POINTS: format->primitive = P2_PRIM_POINT; break;
        case IG_GFX_DRAW_LINES: format->primitive = P2_PRIM_LINE; break;
        case IG_GFX_DRAW_LINE_STRIP: format->primitive = P2_PRIM_LINE_STRIP; break;
        case IG_GFX_DRAW_TRIANGLES: format->primitive = P2_PRIM_TRIANGLE; break;
        case IG_GFX_DRAW_TRIANGLE_STRIP: format->primitive = P2_PRIM_TRIANGLE_STRIP; break;
        case IG_GFX_DRAW_TRIANGLE_FAN: format->primitive = P2_PRIM_TRIANGLE_FAN; break;
        }
    }
    int size = p2LayoutParticleFormat(format);
    char *data = (char *)((Gap::Core::igObject *)self)->getMemoryPool()->AllocateAligned(size, 16);
    format->data = data;
    p2WriteParticleBlockCodes(format);
    if (self->_particleArray != 0) {
        for (unsigned int i = 0; i < self->_maxNum; i++) {
            igParticleRecord *particle = (igParticleRecord *)((char *)self->_particleArray + i * self->_particleDataSize);
            p2SetParticlePosition(format, i, particle->position.vec, particle->velocity.vec, particle->acceleration.vec);
            if (self->_particleFormat->getColor() != IG_GFX_PARTICLE_COORD_NONE) {
                p2SetParticleColour(format, i, particle->color.vec, particle->colorVelocity.vec, particle->colorAcceleration.vec);
            }
            if (self->_particleFormat->getHeight() != IG_GFX_PARTICLE_COORD_NONE || self->_particleFormat->getWidth() != IG_GFX_PARTICLE_COORD_NONE) {
                p2SetParticleSize(format, i, particle->size.vec, particle->sizeVelocity.vec, particle->sizeAcceleration.vec);
            }
            if (self->_particleFormat->getRotation() != IG_GFX_PARTICLE_COORD_NONE) {
                igVec3f rotation = particle->rotation;
                p2SetParticleRotation(format, i, &rotation.vec[2], &rotation.vec[1], &rotation.vec[0]);
            }
            if (self->_particleFormat->getLifetime() != IG_GFX_PARTICLE_COORD_NONE) {
                igVec2f lifetime = particle->lifetime;
                p2SetParticleLifetime(format, i, &lifetime.vec[1], &lifetime.vec[0]);
            }
            if (self->_particleFormat->getTextureCoord() != IG_GFX_PARTICLE_COORD_NONE) {
                p2SetParticleTexCoord(format, i, particle->textureCoord0.vec);
            }
        }
        Memory_FreeBuffer(self->_particleArray);
    }
    self->_particleArray = data;
    return size;
}

/* Unpacks the particles from the PS2 block into plain records for the file writer. */
void igPsx2ParticleArray_UserApplyWriteProxy(igPsx2ParticleArrayDispatchView *self) {
    if (self->_hardwareSupport) {
        char *records = (char *)((Gap::Core::igObject *)self)->getMemoryPool()->Allocate(self->_particleDataSize * self->_maxNum);
        for (unsigned int i = 0; i < self->_maxNum; i++) {
            igParticleRecord *particle = self->getParticle(i);
            igParticleRecord *record = (igParticleRecord *)(records + i * self->_particleDataSize);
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
        }
        if (self->_particleArray != 0) {
            Memory_FreeBuffer(self->_particleArray);
        }
        self->_particleArray = records;
    }
}

void igPsx2ParticleArray_ReleaseDefaults(igPsx2ParticleArrayDispatchView *self) {
    if (self->_ps2ParticleFormat != 0) {
        if (self->_bSynchronize) {
            long long sequence = self->_lSequence;
            if (sequence != 0) {
                p2WaitDmaSequence(1, sequence);
            }
        }
        Memory_FreeBuffer(self->_ps2ParticleFormat);
    }
    igParticleArray_ReleaseDefaults(self);
}

/* Run the shared slot-57 step, then store the value into the +392 word of the object (past the
 * reflected igPsx2UserUCodeExt fields). */
void igPsx2PointSpriteExt_SetContext(void *self, int value) {
    igPointSpriteExt_SetContext((int)self, value);
    *(int *)((char *)self + 392) = value;
}

void igPsx2PointSpriteExt_Draw(int *arg0, int arg1, int arg2) {
    int *p;
    int *q;
    int s3, a1, a0_3, s3_2;
    if (!(((int *)arg0[6])[5] & 0x10)) {
        igPointSpriteExt_Draw((PointSpriteDraw *)arg0, arg1, arg2);
        return;
    }
    p = ((VA_1767c0 *)arg0[6])->vX();
    s3 = ((unsigned int)(*p & 0xF0000) >> 0x10) & 0xFF;
    q = ((VA_1767c0 *)arg0[6])->vX();
    a1 = *q;
    a0_3 = ((unsigned int)(a1 & 0x300000) >> 0x14) & 0xFF;
    s3_2 = DAT_004df6b0[a0_3 | (((s3 & 0xFF) == 2) * 4)];
    if (s3_2 != p2GetSpriteSizeMode()) {
        p2SetSpriteSizeMode(s3_2);
    }
    ((VB *)arg0[98])->vX(0x1000, arg1, arg2);
}

void igPsx2PointSpriteExt_SetSpriteSize(igPsx2PointSpriteExt *self, float size) {
    self->_spriteSize = size;
    p2SetSpriteHalfSize((0.5f * size));
}

void igPsx2PointSpriteExt_BeginSprites(UCodeState *state) {
    UCodeAttr *attr = state->source->currentAttr();
    UCodeAttr *previous;

    igObject::ref(attr);
    previous = state->attr;
    igObject::release(previous);
    state->attr = attr;
    if (!(state->attr->flags & 0x10)) {
        igPointSpriteExt_BeginSprites((OO *)state);
        return;
    }
    if (state->mode == 1) {
        igPointSpriteExt_BeginSprites((OO *)state);
    }
    state->loaded = 1;
}

void igPsx2PointSpriteExt_EndSprites(igPsx2PointSpriteExt *self) {
    int temp_a1;

    if (!(*(int *)((char *)(self->_vertexArray) + 20) & 0x10)) {
        igPointSpriteExt_EndSprites((Y *)self);
        return;
    }
    temp_a1 = self->_spriteSizeSpace;
    if (temp_a1 == 1) {
        igPointSpriteExt_EndSprites((Y *)self);
    }
    self->_inSpriteMode = 0;
}

void igPsx2PointSpriteExt_ConfigureVertexArray(O176a50 *arg0, V96 *arg1, int *arg2, int arg3, int arg4) {
    int sp6C;
    int temp_v1;
    R_1767c0 *a0;

    if (arg1 != 0) {
        ((R_1767c0 *)arg1)->rc = ((R_1767c0 *)arg1)->rc + 1;
    }
    a0 = (R_1767c0 *)arg0->f24;
    if (a0 != 0) {
        a0->rc = a0->rc - 1;
        if ((a0->rc & 0x7FFFFF) == 0) {
            igObject_Destroy((igObject *)a0);
        }
    }
    arg0->f24 = arg1;
    if (((V188 *)arg0)->v188(arg2) == 0) {
        igPointSpriteExt_ConfigureVertexArray((O_15cb50 *)arg0, (A1 *)arg1, arg2, arg3, (arg4 & ~0x10) | 4);
        return;
    }
    sp6C = *arg2;
    if ((((unsigned int)(*arg2 & 0xF0000) >> 0x10) & 0xFF) == 1) {
        temp_v1 = sp6C & 0xFFF0FFFF;
        sp6C = temp_v1;
        sp6C = sp6C | 0x20000;
    }
    arg1->v96((int *)&sp6C, arg3, arg4 | 0x10, arg0->f392);
}

int FUN_00176ba0(void *arg0) {
    return *(int *)((char *)(arg0) + 36) != 1;
}

void igPsx2PointSpriteExt_SetPosition(igPsx2PointSpriteExt *self, int arg1, void *arg2) {
    void *temp_v1;

    temp_v1 = (void *)(self->_vertexArray);
    if (*(int *)((char *)(temp_v1) + 20) & 0x10) {
        ((DW4VC_116_0 *)(((char *)(temp_v1) + 0)))->vX();
        return;
    }
    igPointSpriteExt_SetPosition(self, arg1, arg2);
}

void igPsx2PointSpriteExt_GetPosition(igPsx2PointSpriteExt *self, int arg1, void *arg2) {
    void *temp_v1;

    temp_v1 = (void *)(self->_vertexArray);
    if (*(int *)((char *)(temp_v1) + 20) & 0x10) {
        ((DW4VC_120_0 *)(((char *)(temp_v1) + 0)))->vX();
        return;
    }
    igPointSpriteExt_GetPosition((igPsx2PointSpriteExt *)self, arg1, arg2);
}

void igPsx2PointSpriteExt_SetColorPacked(igPsx2PointSpriteExt *self, int arg1, int arg2) {
    void *temp_v1;

    temp_v1 = (void *)(self->_vertexArray);
    if (*(int *)((char *)(temp_v1) + 20) & 0x10) {
        ((DW4VC_164_0 *)(((char *)(temp_v1) + 0)))->vX();
        return;
    }
    igPointSpriteExt_SetColorPacked((S740 *)self, arg1, arg2);
}

void igPsx2PointSpriteExt_SetColor(igPsx2PointSpriteExt *self, int arg1, int arg2) {
    void *temp_v1;

    temp_v1 = (void *)(self->_vertexArray);
    if (*(int *)((char *)(temp_v1) + 20) & 0x10) {
        ((DW4VC_168_0 *)(((char *)(temp_v1) + 0)))->vX();
        return;
    }
    igPointSpriteExt_SetColor((S7c0 *)self, arg1, arg2);
}

void igPsx2PointSpriteExt_GetColorPacked(igPsx2PointSpriteExt *self, unsigned int arg1) {
    void *temp_v1;

    temp_v1 = (void *)(self->_vertexArray);
    if (*(int *)((char *)(temp_v1) + 20) & 0x10) {
        ((DW4VC_172_0 *)(((char *)(temp_v1) + 0)))->vX();
        return;
    }
    igPointSpriteExt_GetColorPacked((igPointSpriteExtView *)self, arg1);
}

void igPsx2PointSpriteExt_GetColor(igPsx2PointSpriteExt *self, unsigned int arg1) {
    void *temp_v1;

    temp_v1 = (void *)(self->_vertexArray);
    if (*(int *)((char *)(temp_v1) + 20) & 0x10) {
        ((DW4VC_176_0 *)(((char *)(temp_v1) + 0)))->vX();
        return;
    }
    igPointSpriteExt_GetColor((igPointSpriteExtView *)self, arg1);
}

void igPsx2PointSpriteExt_SetTextureCoord(W_1767c0 *arg0, int arg1, int arg2, float *arg3) {
    /* matching construct: variant search — locals declared in reverse order, which sets their stack slots and registers */
    V2_1767c0 a;
    V2_1767c0 b;
    if (arg0->o->flags & 0x10) {
        arg0->o->get(0, arg2, &a.x);
        arg0->o->get(1, arg2, &b.x);
        if (arg1 == 0) {
            b.y = arg3[1];
            a.x = arg3[0];
            arg0->o->set(0, arg2, &a.x);
            arg0->o->set(1, arg2, &b.x);
            return;
        }
        a.y = arg3[1];
        b.x = arg3[0];
        arg0->o->set(0, arg2, &a.x);
        arg0->o->set(1, arg2, &b.x);
        return;
    }
    igPointSpriteExt_SetTextureCoord((O880 *)arg0, arg1, arg2, arg3);
}

void igPsx2PointSpriteExt_GetTextureCoord(igPsx2PointSpriteExt *self, int arg1, int arg2) {
    void *temp_v1;

    temp_v1 = (void *)(self->_vertexArray);
    if (*(int *)((char *)(temp_v1) + 20) & 0x10) {
        ((DW4VC_204_0 *)(((char *)(temp_v1) + 0)))->vX();
        return;
    }
    igPointSpriteExt_GetTextureCoord((igPointSpriteExt *)self, arg1, arg2);
}

void igPsx2PointSpriteExt_GetTextureCoordPointer(igPsx2PointSpriteExt *self, int arg1, int arg2) {
    void *temp_v1;

    temp_v1 = (void *)(self->_vertexArray);
    if (*(int *)((char *)(temp_v1) + 20) & 0x10) {
        ((DW4VC_208_0 *)(((char *)(temp_v1) + 0)))->vX();
        return;
    }
    igPointSpriteExt_GetTextureCoordPointer((igPointSpriteExt *)self, arg1, arg2);
}

void igPsx2PointSpriteExt_SetRadian(igPsx2PointSpriteExt *self) {
    void *temp_v1;

    temp_v1 = (void *)(self->_vertexArray);
    if (*(int *)((char *)(temp_v1) + 20) & 0x10) {
        ((DW4VC_228_0 *)(((char *)(temp_v1) + 0)))->vX();
        return;
    }
    igPointSpriteExt_SetRadian((igPointSpriteExtView *)self);
}

void igPsx2PointSpriteExt_GetRadian(igPsx2PointSpriteExt *self) {
    void *temp_v1;

    temp_v1 = (void *)(self->_vertexArray);
    if (*(int *)((char *)(temp_v1) + 20) & 0x10) {
        ((DW4VC_232_0 *)(((char *)(temp_v1) + 0)))->vX();
        return;
    }
    igPointSpriteExt_GetRadian((igPointSpriteExtView *)self);
}

