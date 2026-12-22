namespace Gap {
namespace Gfx {

void igParticleArray::userPostLoad() {
    Gap::Gfx::igVisualContext *context = (Gap::Gfx::igVisualContext *)igVisualContext_FindFirst();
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
 * sprites: the position and each attribute whose IG_GFX_PARTICLE_COORD says it moves. */
template <IG_GFX_PARTICLE_COORD positionCoord, IG_GFX_PARTICLE_COORD colorCoord, IG_GFX_PARTICLE_COORD sizeCoord, class Size>
void updateParticles(float time, int count, unsigned int first, const void *particles, unsigned int particleSize, Gap::Gfx::igVertexArray *vertexArray, Gap::Gfx::igPointSpriteExt *sprites)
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

void igPointSpriteExt::setContext(igContext *context)
{
    _context = (igVisualContext *)context;
}

int igPointSpriteExt::configureVertexArray(igVertexArray *vertexArray, const igVertexFormat &format, unsigned int maxNum, int usageFlags)
{
    unsigned int i;
    int size;

    _vertexArray = vertexArray;
    igVertexFormat quadFormat(format);
    if (format.getTextureCoordCount() == 0) {
        quadFormat.setTextureCoordCount(1);
    }
    unsigned int vertexCount = maxNum * 6;
    size = _vertexArray->configure(quadFormat, vertexCount, usageFlags, 0);
    int centerSize = maxNum * 12;
    void *centers = Memory_GetAllocatorBySelector(kIGMemoryPoolHandleDefault)->Allocate(centerSize);
    _vertexArray->_vdata[VERTEX_STREAM_SPRITE_CENTER] = centers;
    size = centerSize + size;
    unsigned int sizeCoordCount = format.getPointSpriteCoordCount();
    if (sizeCoordCount != 0) {
        int quadSize = maxNum * 24;
        void *sizes = _vertexArray->_vdata[VERTEX_STREAM_SPRITE_SIZE];
        int oldSize = quadSize * (unsigned char)sizeCoordCount;
        void *buffer;
        int newSize;

        if (sizes != 0) {
            Memory_FreeBuffer(sizes);
            size -= oldSize;
            _vertexArray->_vdata[VERTEX_STREAM_SPRITE_SIZE] = 0;
        }
        newSize = format.getPointSpriteCoordCount() * 4 * maxNum;
        buffer = ((igMemoryPoolView *)((igVertexArray1_1 *)vertexArray)->_memPool.get())->Allocate(newSize);
        size += newSize;
        _vertexArray->_vdata[VERTEX_STREAM_SPRITE_SIZE] = buffer;
    }
    if (format.hasSpriteRadians()) {
        void *radians = _vertexArray->_vdata[VERTEX_STREAM_SPRITE_RADIAN];
        int oldSize = maxNum * 24;
        void *buffer;
        int newSize;

        if (radians != 0) {
            Memory_FreeBuffer(radians);
            size -= oldSize;
            _vertexArray->_vdata[VERTEX_STREAM_SPRITE_RADIAN] = 0;
        }
        newSize = maxNum * 4;
        buffer = ((igMemoryPoolView *)((igVertexArray1_1 *)vertexArray)->_memPool.get())->Allocate(newSize);
        size += newSize;
        _vertexArray->_vdata[VERTEX_STREAM_SPRITE_RADIAN] = buffer;
    }
    for (i = 0; i < vertexCount; i++) {
        igVec2f coord;

        coord.vec[0] = 0.0f;
        coord.vec[1] = 0.0f;
        _vertexArray->setTextureCoord(0, i, coord);
    }
    if (format.getTextureCoordCount() == 0) {
        for (i = 0; i < maxNum; i++) {
            igVec2f corner0;
            igVec2f corner1;

            corner0.vec[0] = 0.0f;
            corner0.vec[1] = 0.0f;
            setTextureCoord(0, i, corner0);
            corner1.vec[0] = 1.0f;
            corner1.vec[1] = 1.0f;
            setTextureCoord(1, i, corner1);
        }
    }
    return size;
}

void igPointSpriteExt::beginSprites()
{
    _inSpriteMode = true;
    _vertexArray = _context->getVertexArray();
    _context->getMatrix(IG_GFX_MATRIX_STACK_MODELVIEW, _previousModelview);
    _context->setMatrix(IG_GFX_MATRIX_STACK_MODELVIEW, *(const igMatrix44f *)&g_matrix44Identity);
    if (_spriteSizeSpace == IG_GFX_SPRITE_SIZE_SCREEN_COORDINATE) {
        _context->getMatrix(IG_GFX_MATRIX_STACK_PROJECTION, _previousProjection);
        updateScreenMatrices();
        _context->setMatrix(IG_GFX_MATRIX_STACK_PROJECTION, _orthoMatrix);
        return;
    }
    igMatrix44f_Copy(_modelviewMatrix.m, _previousModelview.m);
}

void igPointSpriteExt::endSprites()
{
    _inSpriteMode = false;
    _context->setMatrix(IG_GFX_MATRIX_STACK_MODELVIEW, _previousModelview);
    if (_spriteSizeSpace == IG_GFX_SPRITE_SIZE_SCREEN_COORDINATE) {
        _context->setMatrix(IG_GFX_MATRIX_STACK_PROJECTION, _previousProjection);
    }
    _vertexArray = 0;
}

void igPointSpriteExt::getUniformHalfSize(unsigned int index, igVec2f &half)
{
    float size = 0.5f * _spriteSize;

    half.vec[0] = size;
    half.vec[1] = size;
}

void igPointSpriteExt::getArrayHalfSize(unsigned int index, igVec2f &half)
{
    float size = ((const float *)_vertexArray->_vdata[VERTEX_STREAM_SPRITE_SIZE])[index];

    half.vec[0] = size;
    half.vec[1] = size;
}

void igPointSpriteExt::getArrayHalfExtents(unsigned int index, igVec2f &half)
{
    const igVec2f *sizes = (const igVec2f *)_vertexArray->_vdata[VERTEX_STREAM_SPRITE_SIZE];

    half.vec[0] = sizes[index].vec[0];
    half.vec[1] = sizes[index].vec[1];
}

/* The point sprites drawn as camera-facing quads: each sprite becomes two triangles (six vertices) around its
 * transformed centre, turned by its rotation (when the format carries one) and sized by its size source
 * (uniform, per-sprite float, or per-sprite pair). */
void igPointSpriteExt::draw(int count, int first) {
    bool rotate;
    int sizeMode;  /* matching construct: an int, not the byte the format returns — the register it is kept in */
    int i;
    igComponentEditInfo lock;
    lock._componentType.setType(IG_GFX_POSITION);
    _vertexArray->getEditableComponent(&lock, 1);
    _vertexArray->commitComponentEdits(lock, 2);
    rotate = _vertexArray->getVertexFormat().hasSpriteRadians();
    sizeMode = _vertexArray->getVertexFormat().getPointSpriteCoordCount();
    for (i = 0; i < count; i++) {
        igVec3f center;
        igVec3f corner;
        igVec2f half;
        int vertex;
        unsigned int index;
        /* matching construct: declaration order of the floats — their registers */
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
            getUniformHalfSize(index, half);
        } else if (sizeMode == 1) {
            getArrayHalfSize(index, half);
        } else if (sizeMode == 2) {
            getArrayHalfExtents(index, half);
        }
        if (_spriteSizeSpace == IG_GFX_SPRITE_SIZE_SCREEN_COORDINATE) {
            igVec4f projected;
            float w;
            float inverse;
            getPosition(first + i, center);
            projected.transformPoint(center, _modelviewMatrix);
            w = projected.vec[3];
            inverse = 1.0f / w;
            center.vec[0] = inverse * projected.vec[0];
            center.vec[1] = inverse * projected.vec[1];
            center.vec[2] = -w;
        } else {
            getPosition(first + i, center);
            Vec3f_TransformProjective(center.vec, center.vec, _modelviewMatrix.m);
        }
        vertex = (first + i) * 6;
        if (rotate) {
            angle = getRadian(index);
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
        _vertexArray->setPosition(vertex, corner);
        float a2 = a - b;
        float d2 = d + e;
        corner.vec[0] = center.vec[0] - a2;
        corner.vec[1] = center.vec[1] - d2;
        corner.vec[2] = center.vec[2];
        _vertexArray->setPosition(vertex + 1, corner);
        _vertexArray->setPosition(vertex + 5, corner);
        corner.vec[0] = a2 + center.vec[0];
        corner.vec[1] = d2 + center.vec[1];
        corner.vec[2] = center.vec[2];
        _vertexArray->setPosition(vertex + 2, corner);
        _vertexArray->setPosition(vertex + 4, corner);
        corner.vec[0] = x0 + center.vec[0];
        corner.vec[1] = center.vec[1] - y0;
        corner.vec[2] = center.vec[2];
        _vertexArray->setPosition(vertex + 3, corner);
    }
    _context->draw(IG_GFX_DRAW_TRIANGLES, count * 2, first * 6);
}


void igPointSpriteExt::updateScreenMatrices()
{
    int width;
    int height;
    int destination = _context->getCurrentRenderDestination();

    _context->getRenderDestinationSize(destination, width, height);
    if (_currentWindowWidth != width || _currentWindowHeight != height) {
        float halfWidth;
        float halfHeight;

        _currentWindowWidth = width;
        _currentWindowHeight = height;
        halfWidth = (float)width / 2.0f;
        halfHeight = (float)height / 2.0f;
        _previousProjection.getFrustumParameters(_frustumLeft, _frustumRight, _frustumBottom, _frustumTop, _frustumNear, _frustumFar);
        _orthoMatrix.makeOrthographicProjection(-halfWidth, halfWidth, -halfHeight, halfHeight, _frustumNear, _frustumFar);
        float inverseWidth = 1.0f / (_frustumRight - _frustumLeft);
        _modelviewMatrixFrustum.m[0] = 2.0f * _frustumNear * inverseWidth;
        _modelviewMatrixFrustum.m[4] = 0;
        _modelviewMatrixFrustum.m[8] = inverseWidth * (_frustumRight + _frustumLeft);
        _modelviewMatrixFrustum.m[12] = 0;
        float inverseHeight = 1.0f / (_frustumTop - _frustumBottom);
        _modelviewMatrixFrustum.m[1] = 0;
        _modelviewMatrixFrustum.m[5] = 2.0f * _frustumNear * inverseHeight;
        _modelviewMatrixFrustum.m[9] = inverseHeight * (_frustumTop + _frustumBottom);
        _modelviewMatrixFrustum.m[13] = 0;
        _modelviewMatrixFrustum.m[2] = 0;
        _modelviewMatrixFrustum.m[6] = 0;
        _modelviewMatrixFrustum.m[10] = 0;
        _modelviewMatrixFrustum.m[14] = -1.0f;
        _modelviewMatrixFrustum.m[3] = 0;
        _modelviewMatrixFrustum.m[7] = 0;
        _modelviewMatrixFrustum.m[11] = -1.0f;
        _modelviewMatrixFrustum.m[15] = 0;
        igVec3f scale;
        scale[2] = 1.0f;
        scale[0] = 0.5f * (float)width;
        scale[1] = 0.5f * (float)height;
        _modelviewMatrixFrustum.postScale(scale);
    }
    igMatrix44f_Multiply(_modelviewMatrix.m, _previousModelview.m, _modelviewMatrixFrustum.m);
}

void igPointSpriteExt::setPosition(unsigned int index, const igVec3f &position)
{
    igVec3f *centers = (igVec3f *)_vertexArray->_vdata[VERTEX_STREAM_SPRITE_CENTER];
    igVec3f *center = centers != 0 ? &centers[index] : 0;

    *center = position;
}

void igPointSpriteExt::getPosition(unsigned int index, igVec3f &position) const
{
    const igVec3f *centers = (const igVec3f *)_vertexArray->_vdata[VERTEX_STREAM_SPRITE_CENTER];
    const igVec3f *center = centers != 0 ? &centers[index] : 0;

    position = *center;
}

void igPointSpriteExt::setColor(unsigned int index, unsigned int abgr)
{
    int i;

    for (i = 0; i < 6; i++) {
        _vertexArray->setColor(i + index * 6, abgr);
    }
}

void igPointSpriteExt::setColor(unsigned int index, const igVec4f &rgba)
{
    int i;

    for (i = 0; i < 6; i++) {
        _vertexArray->setColor(i + index * 6, rgba);
    }
}

unsigned int igPointSpriteExt::getColor(unsigned int index) const
{
    return _vertexArray->getColor(index * 6);
}

void igPointSpriteExt::getColor(unsigned int index, igVec4f &rgba) const
{
    _vertexArray->getColor(index * 6, rgba);
}

void igPointSpriteExt::setTextureCoord(int which, unsigned int index, const igVec2f &coord)
{
    igVec2f vertexCoord;
    int base;
    int second;
    int first;
    unsigned char other;

    if (which == 0) {
        base = index * 6;
        _vertexArray->setTextureCoord(0, base, coord);
    } else {
        base = index * 6;
        _vertexArray->setTextureCoord(0, base + 3, coord);
    }
    second = base + 2;
    _vertexArray->getTextureCoord(0, second, vertexCoord);
    other = !which;
    vertexCoord.vec[other] = coord.vec[other];
    _vertexArray->setTextureCoord(0, second, vertexCoord);
    _vertexArray->setTextureCoord(0, base + 4, vertexCoord);
    first = base + 1;
    _vertexArray->getTextureCoord(0, first, vertexCoord);
    vertexCoord.vec[which] = coord.vec[which];
    _vertexArray->setTextureCoord(0, first, vertexCoord);
    _vertexArray->setTextureCoord(0, base + 5, vertexCoord);
}

void igPointSpriteExt::getTextureCoord(int which, unsigned int index, igVec2f &coord) const
{
    if (which == 0) {
        _vertexArray->getTextureCoord(0, index * 6, coord);
        return;
    }
    _vertexArray->getTextureCoord(0, index * 6 + 3, coord);
}

const igVec2f *igPointSpriteExt::getTextureCoord(int which, unsigned int index) const
{
    if (which == 0) {
        return _vertexArray->getTextureCoord(0, index * 6);
    }
    return _vertexArray->getTextureCoord(0, index * 6 + 3);
}

void igPointSpriteExt::setPointSpriteSize(unsigned int index, float size)
{
    _vertexArray->setPointSpriteSize(index, size);
}

void igPointSpriteExt::setPointSpriteSize(unsigned int index, igVec2f size)
{
    _vertexArray->setPointSpriteSize(index, size);
}

void igPointSpriteExt::setRadian(unsigned int index, float radian)
{
    _vertexArray->setPointSpriteRadian(index, radian);
}

float igPointSpriteExt::getRadian(unsigned int index) const
{
    return _vertexArray->getPointSpriteRadian(index);
}
}
}

