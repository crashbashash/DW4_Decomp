namespace Gap {
namespace Gfx {

/* The vertices of a sprite, two triangles, by the corner each is at. */
enum {
    SPRITE_TOP_LEFT,
    SPRITE_BOTTOM_LEFT,
    SPRITE_TOP_RIGHT,
    SPRITE_BOTTOM_RIGHT,
    SPRITE_TOP_RIGHT_AGAIN,
    SPRITE_BOTTOM_LEFT_AGAIN,
    SPRITE_VERTICES
};

void igPointSpriteExt::setContext(igContext *context)
{
    _context = (igVisualContext *)context;
}

/* Makes `vertexArray` hold `maxNum` sprites as quads, six vertices each, and returns its size in bytes. The centres,
 * sizes and angles are needed once for a sprite, not for a vertex, so the arrays the format made for the last two are
 * replaced by smaller ones. Without texture coordinates in the format every sprite shows the whole texture. */
int igPointSpriteExt::configureVertexArray(igVertexArray *vertexArray, const igVertexFormat &format, unsigned int maxNum, int usageFlags)
{
    unsigned int i;

    _vertexArray = vertexArray;
    igVertexFormat quadFormat(format);
    if (format.getTextureCoordCount() == 0) {
        quadFormat.setTextureCoordCount(1);
    }
    unsigned int vertexCount = maxNum * SPRITE_VERTICES;
    int size = _vertexArray->configure(quadFormat, vertexCount, usageFlags, 0);
    int centerSize = maxNum * sizeof(igVec3f);
    void *centers = igGetMemoryPool(kIGMemoryPoolHandleDefault)->malloc(centerSize);
    _vertexArray->_vdata[VERTEX_STREAM_SPRITE_CENTER] = centers;
    size = centerSize + size;
    unsigned int sizeCoordCount = format.getPointSpriteCoordCount();
    if (sizeCoordCount != 0) {
        int quadSize = maxNum * SPRITE_VERTICES * 4;
        void *sizes = _vertexArray->_vdata[VERTEX_STREAM_SPRITE_SIZE];
        int oldSize = quadSize * (unsigned char)sizeCoordCount;

        if (sizes != 0) {
            Gap::Core::igMemory::igFree((Gap::igMemoryRef)sizes);
            size -= oldSize;
            _vertexArray->_vdata[VERTEX_STREAM_SPRITE_SIZE] = 0;
        }
        int newSize = format.getPointSpriteCoordCount() * 4 * maxNum;
        void *buffer = ((igVertexArray1_1 *)vertexArray)->_memPool.get()->malloc(newSize);
        size += newSize;
        _vertexArray->_vdata[VERTEX_STREAM_SPRITE_SIZE] = buffer;
    }
    if (format.hasSpriteRadians()) {
        void *radians = _vertexArray->_vdata[VERTEX_STREAM_SPRITE_RADIAN];
        int oldSize = maxNum * SPRITE_VERTICES * 4;
        void *buffer;

        if (radians != 0) {
            Gap::Core::igMemory::igFree((Gap::igMemoryRef)radians);
            size -= oldSize;
            _vertexArray->_vdata[VERTEX_STREAM_SPRITE_RADIAN] = 0;
        }
        int newSize = maxNum * 4;
        buffer = ((igVertexArray1_1 *)vertexArray)->_memPool.get()->malloc(newSize);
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
    _context->setMatrix(IG_GFX_MATRIX_STACK_MODELVIEW, *&g_matrix44Identity);
    if (_spriteSizeSpace == IG_GFX_SPRITE_SIZE_SCREEN_COORDINATE) {
        _context->getMatrix(IG_GFX_MATRIX_STACK_PROJECTION, _previousProjection);
        updateScreenMatrices();
        _context->setMatrix(IG_GFX_MATRIX_STACK_PROJECTION, _orthoMatrix);
        return;
    }
    _modelviewMatrix = _previousModelview;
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
    igComponentEditInfo lock;
    lock._componentType.setType(IG_GFX_POSITION);
    _vertexArray->getEditableComponent(&lock, 1);
    _vertexArray->commitComponentEdits(lock, 2);
    bool rotate = _vertexArray->getVertexFormat().hasSpriteRadians();
    unsigned int sizeMode = _vertexArray->getVertexFormat().getPointSpriteCoordCount();
    for (int i = 0; i < count; i++) {
        igVec3f center;
        igVec3f corner;
        igVec2f half;
        int vertex;
        unsigned int index;
        /* matching construct: the order of the declarations gives the floats their registers; declared where they are set, in
         * two orders, several swap */
        float cosX;
        float cosY;
        float angle;
        float sinX;
        float topX;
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
            getPosition(first + i, center);
            projected.transformPoint(center, _modelviewMatrix);
            float w = projected.vec[3];
            float inverse = 1.0f / w;
            center.vec[0] = inverse * projected.vec[0];
            center.vec[1] = inverse * projected.vec[1];
            center.vec[2] = -w;
        } else {
            getPosition(first + i, center);
            center.transformPoint(center, _modelviewMatrix);
        }
        vertex = (first + i) * SPRITE_VERTICES;
        if (rotate) {
            angle = getRadian(index);
        } else {
            angle = 0.0f;
        }
        /* the corners: the half extents turned by the angle, once added to the centre and once taken off it */
        float cosine = cosf(angle);
        float sine = sinf(angle);
        cosX = cosine * half.vec[0];
        float sinY = sine * half.vec[1];
        sinX = sine * half.vec[0];
        cosY = cosine * half.vec[1];
        topX = cosX + sinY;
        float topY = cosY - sinX;
        corner.vec[0] = center.vec[0] - topX;
        corner.vec[1] = topY + center.vec[1];
        corner.vec[2] = center.vec[2];
        _vertexArray->setPosition(vertex + SPRITE_TOP_LEFT, corner);
        float bottomX = cosX - sinY;
        float bottomY = sinX + cosY;
        corner.vec[0] = center.vec[0] - bottomX;
        corner.vec[1] = center.vec[1] - bottomY;
        corner.vec[2] = center.vec[2];
        _vertexArray->setPosition(vertex + SPRITE_BOTTOM_LEFT, corner);
        _vertexArray->setPosition(vertex + SPRITE_BOTTOM_LEFT_AGAIN, corner);
        corner.vec[0] = bottomX + center.vec[0];
        corner.vec[1] = bottomY + center.vec[1];
        corner.vec[2] = center.vec[2];
        _vertexArray->setPosition(vertex + SPRITE_TOP_RIGHT, corner);
        _vertexArray->setPosition(vertex + SPRITE_TOP_RIGHT_AGAIN, corner);
        corner.vec[0] = topX + center.vec[0];
        corner.vec[1] = center.vec[1] - topY;
        corner.vec[2] = center.vec[2];
        _vertexArray->setPosition(vertex + SPRITE_BOTTOM_RIGHT, corner);
    }
    _context->draw(IG_GFX_DRAW_TRIANGLES, count * 2, first * SPRITE_VERTICES);
}

void igPointSpriteExt::updateScreenMatrices()
{
    int width;
    int height;
    int destination = _context->getCurrentRenderDestination();

    _context->getRenderDestinationSize(destination, width, height);
    if (_currentWindowWidth != width || _currentWindowHeight != height) {
        float halfWidth;

        _currentWindowWidth = width;
        _currentWindowHeight = height;
        halfWidth = (float)width / 2.0f;
        float halfHeight = (float)height / 2.0f;
        _previousProjection.getFrustumParameters(_frustumLeft, _frustumRight, _frustumBottom, _frustumTop, _frustumNear, _frustumFar);
        _orthoMatrix.makeOrthographicProjection(-halfWidth, halfWidth, -halfHeight, halfHeight, _frustumNear, _frustumFar);
        float inverseWidth = 1.0f / (_frustumRight - _frustumLeft);
        _modelviewMatrixFrustum.mat[0][0] = 2.0f * _frustumNear * inverseWidth;
        _modelviewMatrixFrustum.mat[1][0] = 0;
        _modelviewMatrixFrustum.mat[2][0] = inverseWidth * (_frustumRight + _frustumLeft);
        _modelviewMatrixFrustum.mat[3][0] = 0;
        float inverseHeight = 1.0f / (_frustumTop - _frustumBottom);
        _modelviewMatrixFrustum.mat[0][1] = 0;
        _modelviewMatrixFrustum.mat[1][1] = 2.0f * _frustumNear * inverseHeight;
        _modelviewMatrixFrustum.mat[2][1] = inverseHeight * (_frustumTop + _frustumBottom);
        _modelviewMatrixFrustum.mat[3][1] = 0;
        _modelviewMatrixFrustum.mat[0][2] = 0;
        _modelviewMatrixFrustum.mat[1][2] = 0;
        _modelviewMatrixFrustum.mat[2][2] = 0;
        _modelviewMatrixFrustum.mat[3][2] = -1.0f;
        _modelviewMatrixFrustum.mat[0][3] = 0;
        _modelviewMatrixFrustum.mat[1][3] = 0;
        _modelviewMatrixFrustum.mat[2][3] = -1.0f;
        _modelviewMatrixFrustum.mat[3][3] = 0;
        igVec3f scale;
        scale[2] = 1.0f;
        scale[0] = 0.5f * (float)width;
        scale[1] = 0.5f * (float)height;
        _modelviewMatrixFrustum.postScale(scale);
    }
    _modelviewMatrix.multiply(_previousModelview, _modelviewMatrixFrustum);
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
    for (int i = 0; i < SPRITE_VERTICES; i++) {
        _vertexArray->setColor(i + index * SPRITE_VERTICES, abgr);
    }
}

void igPointSpriteExt::setColor(unsigned int index, const igVec4f &rgba)
{
    for (int i = 0; i < SPRITE_VERTICES; i++) {
        _vertexArray->setColor(i + index * SPRITE_VERTICES, rgba);
    }
}

unsigned int igPointSpriteExt::getColor(unsigned int index) const
{
    return _vertexArray->getColor(index * SPRITE_VERTICES);
}

void igPointSpriteExt::getColor(unsigned int index, igVec4f &rgba) const
{
    _vertexArray->getColor(index * SPRITE_VERTICES, rgba);
}

/* Sets the texture coordinate of a sprite's top left corner (which 0) or bottom right one (which 1). Each of the two other
 * corners shares one component with it: the top right has u of the bottom right and v of the top left, the bottom left the
 * other way round. */
void igPointSpriteExt::setTextureCoord(int which, unsigned int index, const igVec2f &coord)
{
    igVec2f vertexCoord;
    int base;

    if (which == 0) {
        base = index * SPRITE_VERTICES;
        _vertexArray->setTextureCoord(0, base, coord);
    } else {
        base = index * SPRITE_VERTICES;
        _vertexArray->setTextureCoord(0, base + SPRITE_BOTTOM_RIGHT, coord);
    }
    int topRight = base + SPRITE_TOP_RIGHT;
    _vertexArray->getTextureCoord(0, topRight, vertexCoord);
    unsigned char other = !which;    /* 0 is u, 1 is v */
    vertexCoord.vec[other] = coord.vec[other];
    _vertexArray->setTextureCoord(0, topRight, vertexCoord);
    _vertexArray->setTextureCoord(0, base + SPRITE_TOP_RIGHT_AGAIN, vertexCoord);
    int bottomLeft = base + SPRITE_BOTTOM_LEFT;
    _vertexArray->getTextureCoord(0, bottomLeft, vertexCoord);
    vertexCoord.vec[which] = coord.vec[which];
    _vertexArray->setTextureCoord(0, bottomLeft, vertexCoord);
    _vertexArray->setTextureCoord(0, base + SPRITE_BOTTOM_LEFT_AGAIN, vertexCoord);
}

/* The texture coordinate of a sprite's top left corner (which 0) or bottom right one. */
void igPointSpriteExt::getTextureCoord(int which, unsigned int index, igVec2f &coord) const
{
    if (which == 0) {
        _vertexArray->getTextureCoord(0, index * SPRITE_VERTICES, coord);
        return;
    }
    _vertexArray->getTextureCoord(0, index * SPRITE_VERTICES + SPRITE_BOTTOM_RIGHT, coord);
}

const igVec2f *igPointSpriteExt::getTextureCoord(int which, unsigned int index) const
{
    if (which == 0) {
        return _vertexArray->getTextureCoord(0, index * SPRITE_VERTICES);
    }
    return _vertexArray->getTextureCoord(0, index * SPRITE_VERTICES + SPRITE_BOTTOM_RIGHT);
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
