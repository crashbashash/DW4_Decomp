void igParticleArray_UserPostLoad(igParticleArrayDispatchView *self) {
    Gap::Gfx::igVisualContext *context = (Gap::Gfx::igVisualContext *)igVisualContext_FindFirst();
    if (context != 0) {
        self->configure(self->_particleFormat, self->_maxNum, context, self->_particleLifeStart, self->_particleLifeEnd);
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
 * sprites: the position and each attribute whose IG_GFX_PARTICLE_COORD says it moves. */
template <IG_GFX_PARTICLE_COORD positionCoord, IG_GFX_PARTICLE_COORD colorCoord, IG_GFX_PARTICLE_COORD sizeCoord, class Size>
void updateParticles(float time, int count, unsigned int first, const void *particles, unsigned int particleSize, Gap::Gfx::igVertexArray *vertexArray, igPointSpriteExtDispatchView *sprites)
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

/* The writers for one motion of position and colour, by the size's motion and its number of floats. */
#define PARTICLE_UPDATE_FUNCTIONS(position, color) \
    { \
        {updateParticles<position, color, IG_GFX_PARTICLE_COORD_CONSTANT, float>, updateParticles<position, color, IG_GFX_PARTICLE_COORD_CONSTANT, float>}, \
        {updateParticles<position, color, IG_GFX_PARTICLE_COORD_LINEAR, float>, updateParticles<position, color, IG_GFX_PARTICLE_COORD_LINEAR, igVec2f>}, \
        {updateParticles<position, color, IG_GFX_PARTICLE_COORD_QUADRATIC, float>, updateParticles<position, color, IG_GFX_PARTICLE_COORD_QUADRATIC, igVec2f>}, \
    }

void igParticleArray_SelectUpdateFunction(igParticleArrayDispatchView *self, const igVertexFormat &format) {
    bool hasLifetime = self->_particleFormat->getLifetime() > IG_GFX_PARTICLE_COORD_NONE;
    bool hasRadians = format.hasSpriteRadians();
    int spriteCoords = format.getPointSpriteCoordCount() - 1;
    int position = self->_particleFormat->getPosition() - IG_GFX_PARTICLE_COORD_LINEAR;
    int color = self->_particleFormat->getColor() - IG_GFX_PARTICLE_COORD_CONSTANT;
    int width = self->_particleFormat->getWidth() - IG_GFX_PARTICLE_COORD_CONSTANT;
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
        self->_updateFunction = functions[position][color][width][spriteCoords];
    }
}

/* Lets go of the context and what was made with it. */
void igParticleArray_ReleaseContext(igParticleArrayDispatchView *self) {
    self->_context.clear();
    if (self->_pointSpriteInterface != 0) {
        if (self->_pointSpriteInterface->_vertexArray == self->_internalVertexArray) {
            self->_pointSpriteInterface->setVertexArray(0);
        }
        self->_pointSpriteInterface.clear();
    }
    if (self->_internalVertexArray != 0) {
        self->_internalVertexArray->reset();
    }
}

void igPointSpriteExt_SetContext(int a0, int a1)
{
    *(int *)((char *)a0 + 20) = a1;
}

int igPointSpriteExt_ConfigureVertexArray(O_15cb50 *arg0, A1 *arg1, int *arg2, unsigned int arg3, int arg4) {
    Rc_15cb50 *a0;
    V2 sp90;
    int sp9C;
    V2 sp88;
    V2 sp80;
    int s5;
    int s3;
    unsigned int s6;
    int m;
    int r1;
    unsigned char t;
    int t2;
    int x;
    unsigned int i;

    if (0 != arg1) {
        arg1->u.w = arg1->u.w + 1;
    }
    a0 = (Rc_15cb50 *)arg0->f24;
    if (a0 != 0) {
        a0->u.w = a0->u.w - 1;
        if (a0->u.b.cnt == 0) {
            igObject_Destroy((igObject *)a0);
        }
    }
    arg0->f24 = (Obj2 *)arg1;
    sp9C = *arg2;
    if ((((unsigned int)(*arg2 & 0xF0000) >> 0x10) & 0xFF) == 0) {
        t2 = sp9C & 0xFFF0FFFF;
        sp9C = t2;
        sp9C = 0x10000 | sp9C;
    }
    s6 = arg3 * 6;
    arg4 = arg0->f24->v96((int *)&sp9C, s6, arg4, 0);
    s5 = arg3 * 12;
    arg0->f24->f8->f64 = ((Al *)Memory_GetAllocatorBySelector(kIGMemoryPoolHandleDefault))->v216(s5);
    t = 0xFF & ((unsigned int)(*arg2 & 0x300000) >> 0x14);
    arg4 = s5 + arg4;
    if (t != 0) {
        m = arg3 * 24;
        x = arg0->f24->f8->f60;
        s5 = m * (t & 0xFF);
        if (x != 0) {
            Memory_FreeBuffer((void *)x);
            arg4 -= s5;
            arg0->f24->f8->f60 = 0;
        }
        s5 = ((((unsigned int)(*arg2 & 0x300000) >> 0x14) & 0xFF) * 4) * arg3;
        r1 = arg1->f24->v216(s5);
        arg4 += s5;
        arg0->f24->f8->f60 = r1;
    }
    if (*arg2 & 0x01000000) {
        x = arg0->f24->f8->f76;
        s5 = arg3 * 24;
        if (0 != x) {
            Memory_FreeBuffer((void *)x);
            arg4 = arg4 - s5;
            arg0->f24->f8->f76 = 0;
        }
        s3 = arg3 * 4;
        arg0->f24->f8->f76 = (arg1->f24->v216(s3));
        arg4 += s3;
    }
    for (i = 0; i < s6; i++) {
        sp90.a = 0;
        sp90.b = 0;
        arg0->f24->v200(0, i, &sp90);
    }
    if ((((unsigned int)(*arg2 & 0xF0000) >> 0x10) & 0xFF) == 0) {
        for (i = 0; i < arg3; i++) {
            sp88.a = 0;
            sp88.b = 0;
            arg0->v168(0, i, &sp88);
            sp80.a = 0x3F800000;
            sp80.b = 0x3F800000;
            arg0->v168(1, i, &sp80);
        }
    }
    return arg4;
}

void igPointSpriteExt_BeginSprites(OO *arg0) {
    RR *temp_v0;
    RR *old;

    arg0->f32 = 1;
    temp_v0 = (RR *)((DW4VC_244_0 *)(arg0->f20))->vX();
    if (temp_v0 != 0) {
        temp_v0->rc = temp_v0->rc + 1;
    }
    old = arg0->f24;
    if (old != 0) {
        old->rc = old->rc - 1;
        if ((old->rc & 0x7FFFFF) == 0) {
            igObject_Destroy((igObject *)old);
        }
    }
    arg0->f24 = temp_v0;
    ((DW4VC_832_2 *)(arg0->f20))->vX(1, (char *)arg0 + 0x28);
    ((DW4VC_812_2 *)(arg0->f20))->vX(1, (char *)&g_matrix44Identity);
    if (arg0->f36 == 1) {
        ((DW4VC_832_2 *)(arg0->f20))->vX(0, (char *)arg0 + 0x68);
        FUN_0015d4d0((S4d0 *)arg0);
        ((DW4VC_812_2 *)(arg0->f20))->vX(0, (char *)arg0 + 0xA8);
        return;
    }
    igMatrix44f_Copy((float *)((int)arg0 + 0xE8), (float *)((int)arg0 + 0x28));
}

void igPointSpriteExt_EndSprites(Y *arg0) {
    R_15cb50 *temp_a0_3;

    arg0->b32 = 0;
    arg0->dev->vX(1, (char *)arg0 + 0x28);
    if (arg0->w36 == 1) {
        arg0->dev->vX(0, (char *)arg0 + 0x68);
    }
    temp_a0_3 = arg0->obj;
    if (temp_a0_3 != 0) {
        temp_a0_3->refs = temp_a0_3->refs - 1;
        if (((unsigned long long)((long long)temp_a0_3->refs << 0x29) >> 0x29) == 0) {
            igObject_Destroy((igObject *)temp_a0_3);
        }
    }
    arg0->obj = 0;
}

void FUN_0015d050(void *arg0, int dummy1, void *arg2) {
    float temp_f0;

    temp_f0 = 0.5f * *(float *)((char *)(arg0) + 28);
    *(float *)((char *)(arg2) + 0) = temp_f0;
    *(float *)((char *)(arg2) + 4) = temp_f0;
}

void FUN_0015d070(igPointSpriteExt *arg0, int arg1, void *arg2) {
    float temp_f0;
    int b, idx, c;
    b = ((igVertexArray1_1 *)arg0->_vertexArray)->_vdata;
    idx = arg1 * 4;
    c = *(int *)(b + 60);
    temp_f0 = *(float *)(c + idx);
    *(float *)((char *)(arg2) + 0) = temp_f0;
    *(float *)((char *)(arg2) + 4) = temp_f0;
}

void FUN_0015d0a0(igPointSpriteExt *arg0, int arg1, void *arg2) {
    void *temp_v1;

    temp_v1 = (void *)(*(int *)((char *)(((igVertexArray *)(arg0->_vertexArray))->_vdata) + 60) + (arg1 * 8));
    *(float *)((char *)(arg2) + 0) = (float) *(float *)((char *)(temp_v1) + 0);
    *(float *)((char *)(arg2) + 4) = (float) *(float *)((char *)(temp_v1) + 4);
}

/* The point sprites drawn as camera-facing quads: each sprite becomes two triangles (six vertices) around its
 * transformed centre, turned by its rotation (when the format carries one) and sized by its size source
 * (uniform, per-sprite float, or per-sprite pair). */
void igPointSpriteExt_Draw(PointSpriteDraw *self, int count, int first) {
    VertexArrayLock lock;
    bool rotate;
    int sizeMode;  /* an int, not the byte the format returns: the byte takes another register */
    int i;
    igVertexArrayLock_Init((igVertexArrayLock *)&lock);
    lock.f4 = 0;
    lock.f0 = 0;
    self->_vertexArray->v27(&lock, 1);
    self->_vertexArray->v28(&lock, 2);
    rotate = self->_vertexArray->v25()->hasSpriteRadians();
    sizeMode = self->_vertexArray->v25()->getPointSpriteCoordCount();
    for (i = 0; i < count; i++) {
        igVec3f center;
        igVec3f corner;
        igVec2f half;
        int vertex;
        unsigned int index;
        /* declaration order of the floats chooses their registers */
        float b;
        float a;
        float e;
        float angle;
        float c;
        float s;
        float d;
        float x0;
        float y0;
        /* the unsigned sum keeps the sprite index apart from the signed `first + i` the position calls and the
         * vertex base recompute (a shared sum would drop two instructions) */
        index = (unsigned int)first + (unsigned int)i;
        if (sizeMode == 0) {
            FUN_0015d050(self, index, &half);
        } else if (sizeMode == 1) {
            FUN_0015d070((igPointSpriteExt *)self, index, &half);
        } else if (sizeMode == 2) {
            FUN_0015d0a0((igPointSpriteExt *)self, index, &half);
        }
        if (self->_space == 1) {
            igVec4f projected;
            float w;
            float inverse;
            self->getPosition(first + i, &center);
            projected.transformPoint(center, *(igMatrix44f *)self->_matrix);
            w = projected.vec[3];
            inverse = 1.0f / w;
            center.vec[0] = inverse * projected.vec[0];
            center.vec[1] = inverse * projected.vec[1];
            center.vec[2] = -w;
        } else {
            self->getPosition(first + i, &center);
            Vec3f_TransformProjective(center.vec, center.vec, self->_matrix);
        }
        vertex = (first + i) * 6;
        if (rotate) {
            angle = self->getRotation(index);
        } else {
            angle = 0.0f;
        }
        c = cosf(angle);
        s = sinf(angle);
        a = c * half.vec[0];
        b = s * half.vec[1];
        d = s * half.vec[0];
        e = c * half.vec[1];
        x0 = a + b;
        y0 = e - d;
        corner.vec[0] = center.vec[0] - x0;
        corner.vec[1] = y0 + center.vec[1];
        corner.vec[2] = center.vec[2];
        self->_vertexArray->setPosition(vertex, &corner);
        float a2 = a - b;
        float d2 = d + e;
        corner.vec[0] = center.vec[0] - a2;
        corner.vec[1] = center.vec[1] - d2;
        corner.vec[2] = center.vec[2];
        self->_vertexArray->setPosition(vertex + 1, &corner);
        self->_vertexArray->setPosition(vertex + 5, &corner);
        corner.vec[0] = a2 + center.vec[0];
        corner.vec[1] = d2 + center.vec[1];
        corner.vec[2] = center.vec[2];
        self->_vertexArray->setPosition(vertex + 2, &corner);
        self->_vertexArray->setPosition(vertex + 4, &corner);
        corner.vec[0] = x0 + center.vec[0];
        corner.vec[1] = center.vec[1] - y0;
        corner.vec[2] = center.vec[2];
        self->_vertexArray->setPosition(vertex + 3, &corner);
    }
    self->_context->draw(IG_GFX_DRAW_TRIANGLES, count * 2, first * 6);
}


void FUN_0015d4d0(S4d0 *s)
{
  int sw, sh;
  int r = s->o->v48();
  s->o->v51(r, &sw, &sh);
  if (s->w == sw) { if (s->h != sh) goto L; } else { L:
    s->w = sw; s->h = sh;
    float hw = (float)sw / 2.0f;
    float hh = (float)sh / 2.0f;
    igMatrix44f_GetFrustumParameters((float *)((char *)s + 0x68), &s->nl, &s->nr, &s->nb, &s->nt, &s->nn, &s->nf);
    igMatrix44f_MakeOrthographic((float *)((char *)s + 0xA8), -hw, hw, -hh, hh, s->nn, s->nf);
    float rw = 1.0f / (s->nr - s->nl);
    s->m[0] = 2.0f * s->nn * rw;
    s->m[4] = 0;
    s->m[8] = rw * (s->nr + s->nl);
    s->m[12] = 0;
    float rh = 1.0f / (s->nt - s->nb);
    s->m[1] = 0;
    s->m[5] = 2.0f * s->nn * rh;
    s->m[9] = rh * (s->nt + s->nb);
    s->m[13] = 0;
    s->m[2] = 0; s->m[6] = 0; s->m[10] = 0; s->m[14] = -1.0f;
    s->m[3] = 0; s->m[7] = 0; s->m[11] = -1.0f; s->m[15] = 0;
    igVec3f v;
    v[2] = 1.0f;
    v[0] = 0.5f * (float)sw;
    v[1] = 0.5f * (float)sh;
    igMatrix44f_PostScale((float *)((char *)s + 0x128), v);
  }
  igMatrix44f_Multiply((float *)((char*)s + 0xE8), (const float *)((char*)s + 0x28), (const float *)((char*)s + 0x128));
}

void igPointSpriteExt_SetPosition(void *arg0, int arg1, void *arg2) {
    int temp_a0;
    float *var_v1;
    float *src = (float *)arg2;
    temp_a0 = *(int *)((char *)(*(int *)((char *)(*(int *)((char *)(arg0) + 24)) + 8)) + 64);
    var_v1 = temp_a0 ? (float *)(temp_a0 + arg1 * 0xC) : 0;
    var_v1[0] = src[0];
    var_v1[1] = src[1];
    var_v1[2] = src[2];
}

/* The pointer is reused across the stride multiply (p = idx*12; p = base + p) with the base as the
 * first addend. */
void igPointSpriteExt_GetPosition(igPsx2PointSpriteExt *arg0, int arg1, void *arg2) {
    int temp_a0;
    char *var_v1;
    temp_a0 = *(int *)((char *)(((igVertexArray *)arg0->_vertexArray)->_vdata) + 64);
    if (temp_a0 != 0) { var_v1 = (char *)(arg1 * 0xC); var_v1 = (char *)(temp_a0 + (int)var_v1); } else { var_v1 = 0; }
    *(float *)((char *)(arg2) + 0) = (float) *(float *)((char *)(var_v1) + 0);
    *(float *)((char *)(arg2) + 4) = (float) *(float *)((char *)(var_v1) + 4);
    *(float *)((char *)(arg2) + 8) = (float) *(float *)((char *)(var_v1) + 8);
}

void igPointSpriteExt_SetColorPacked(S740 *arg0, int arg1, int arg2) {
    int i;

    for (i = 0; i < 6; i++) {
        arg0->f24->vX(i + arg1 * 6, arg2);
    }
}

void igPointSpriteExt_SetColor(S7c0 *arg0, int arg1, int arg2) {
    int i;

    for (i = 0; i < 6; i++) {
        arg0->f24->vX(i + arg1 * 6, arg2);
    }
}

void igPointSpriteExt_GetColorPacked(igPointSpriteExtView *self, unsigned int index)
{
    self->_vertexArray->vfunc_41(index * 6);
}

void igPointSpriteExt_GetColor(igPointSpriteExtView *self, unsigned int index)
{
    self->_vertexArray->vfunc_42(index * 6);
}

void igPointSpriteExt_SetTextureCoord(O880 *arg0, int arg1, int arg2, float *arg3) {
    float v[2];
    int base;
    int i2, i1;
    unsigned char z;
    if (arg1 == 0) {
        base = arg2 * 6;
        arg0->p->m200(0, base);
    } else {
        base = arg2 * 6;
        arg0->p->m200(0, base + 3);
    }
    i2 = base + 2;
    arg0->p->m204(0, i2, v);
    z = !arg1;
    v[z] = arg3[z];
    arg0->p->m200(0, i2, v);
    arg0->p->m200(0, base + 4, v);
    i1 = base + 1;
    arg0->p->m204(0, i1, v);
    v[arg1] = arg3[arg1];
    arg0->p->m200(0, i1, v);
    arg0->p->m200(0, base + 5, v);
}

void igPointSpriteExt_GetTextureCoord(igPointSpriteExt *self, int arg1, int arg2) {
    void **temp_a0;
    void **temp_a0_2;

    if (arg1 == 0) {
        temp_a0 = (void **)(self->_vertexArray);
        ((DW4VC_204_2 *)(temp_a0))->vX((int)(0), (int)(arg2 * 6));
        return;
    }
    temp_a0_2 = (void **)(self->_vertexArray);
    ((DW4VC_204_2 *)(temp_a0_2))->vX((int)(0), (int)((arg2 * 6) + 3));
}

void igPointSpriteExt_GetTextureCoordPointer(igPointSpriteExt *self, int arg1, int arg2) {
    void **temp_a0;
    void **temp_a0_2;

    if (arg1 == 0) {
        temp_a0 = (void **)(self->_vertexArray);
        ((DW4VC_208_2 *)(temp_a0))->vX((int)(0), (int)(arg2 * 6));
        return;
    }
    temp_a0_2 = (void **)(self->_vertexArray);
    ((DW4VC_208_2 *)(temp_a0_2))->vX((int)(0), (int)((arg2 * 6) + 3));
}

void igPointSpriteExtDispatchView::setPointSpriteSize(unsigned int index, float size)
{
    _vertexArray->setPointSpriteSize(index, size);
}

void igPointSpriteExtDispatchView::setPointSpriteSize(unsigned int index, igVec2f size)
{
    _vertexArray->setPointSpriteSize(index, size);
}

void igPointSpriteExt_SetRadian(igPointSpriteExtView *self)
{
    self->_vertexArray->vfunc_55();
}

void igPointSpriteExt_GetRadian(igPointSpriteExtView *self)
{
    self->_vertexArray->vfunc_56();
}

