namespace Gap {
namespace Gfx {

void igPsx2VertexArray1_1::initDefaults()
{
    igVertexArray1_1::initDefaults();
}

void igPsx2VertexArray1_1::releaseDefaults()
{
    if (_usageFlags & IG_GFX_USAGE_UPDATE_AFTER_DRAW) {
        p2WaitDmaSequence(1, _lSequence);
    }
    if (_vdata != 0) {
        freeAbstractVertexArrayMemory();
        free(_vdata);
        _vdata = 0;
        _numVerts = 0;
    }
    freeBlendedVertexLists();
    igVertexArray1_1::releaseDefaults();
}

void igPsx2VertexArray1_1::reset()
{
}

unsigned int igPsx2VertexArray1_1::configure(const igVertexFormat &vertexFormat, unsigned int vertexCount, unsigned int usageFlags, igVisualContext *context)
{
    unsigned int total;

    if (_numVerts != 0) {
        return 0;
    }
    _numVerts = vertexCount;
    total = 0;
    _vertexFormat = vertexFormat;
    _vtype = 0;
    _usageFlags = usageFlags;
    _vdata = (void **)getMemoryPool()->calloc(VERTEX_STREAM_COUNT, sizeof(void *));
    total += 20 * sizeof(void *);
    total += allocateAbstractVertexArrayMemory();
    if (vertexFormat.getBlendWeightCount() > 0) {
        allocateBlendedVertexLists();
    }
    return total;
}

/* The blended-vertex lists a skinned array keeps between frames: the DMA wait sequences, the blended positions
 * and, with normals, the blended normals. */
void igPsx2VertexArray1_1::allocateBlendedVertexLists()
{
    const igVertexFormat &vertexFormat = getVertexFormat();
    if (vertexFormat.getBlendWeightCount() > 0) {
        igMemoryPoolView *pool = getMemoryPool();
        _pWaitSeqList.release();
        _pWaitSeqList.p = (::igPsx2LongList *)Gap::Gfx::igPsx2LongList::_instantiateFromPool(pool);
        pool = getMemoryPool();
        _pBlendedVertsList.release();
        _pBlendedVertsList.p = (igPointerList *)Gap::Core::igPointerList::_instantiateFromPool(pool);
        if (vertexFormat.hasNormals()) {
            pool = getMemoryPool();
            _pBlendedNormsList.release();
            _pBlendedNormsList.p = (igPointerList *)Gap::Core::igPointerList::_instantiateFromPool(pool);
        }
    }
}

void igPsx2VertexArray1_1::freeBlendedVertexLists()
{
    int i;

    _pWaitSeqList.clear();
    i = 0;
    if (_pBlendedVertsList != 0) {
        for (; i < _pBlendedVertsList->getCount(); i++) {
            Memory_FreeBuffer(_pBlendedVertsList->get(i));
        }
    }
    i = 0;
    if (_pBlendedNormsList != 0) {
        for (; i < _pBlendedNormsList->getCount(); i++) {
            Memory_FreeBuffer(_pBlendedNormsList->get(i));
        }
    }
    _pBlendedVertsList.clear();
    _pBlendedNormsList.clear();
}

void igPsx2VertexArray1_1::setPosition(unsigned int idx, const igVec3f &position)
{
    ((igVec3f *)_vdata[VERTEX_STREAM_POSITION])[idx] = position;
}

void igPsx2VertexArray1_1::getPosition(unsigned int idx, igVec3f &position) const
{
    position = ((igVec3f *)_vdata[VERTEX_STREAM_POSITION])[idx];
}

const igVec3f *igPsx2VertexArray1_1::getPosition(unsigned int idx) const
{
    return (igVec3f *)_vdata[VERTEX_STREAM_POSITION] + idx;
}

void igPsx2VertexArray1_1::setNormal(unsigned int idx, const igVec3f &normal)
{
    ((igVec3f *)_vdata[VERTEX_STREAM_NORMAL])[idx] = normal;
}

void igPsx2VertexArray1_1::getNormal(unsigned int idx, igVec3f &normal) const
{
    normal = ((igVec3f *)_vdata[VERTEX_STREAM_NORMAL])[idx];
}

const igVec3f *igPsx2VertexArray1_1::getNormal(unsigned int idx) const
{
    return (igVec3f *)_vdata[VERTEX_STREAM_NORMAL] + idx;
}

/* A PS2 colour keeps alpha in 0-128: setting halves it (rounding 255 up to 128), reading doubles it back. */

void igPsx2VertexArray1_1::setColor(unsigned int idx, unsigned int abgr)
{
    ((unsigned int *)_vdata[VERTEX_STREAM_COLOR])[idx] = (abgr & 0xFFFFFF) | (((abgr >> 1) & 0x7F000000) + (abgr & 0x01000000));
}

void igPsx2VertexArray1_1::setColor(unsigned int idx, const igVec4f &rgba)
{
    float scale;
    float a;
    float b;
    float g;
    float r;
    unsigned int alpha;
    unsigned int blue;
    unsigned int green;
    unsigned int red;

    scale = 128.0f;
    a = rgba.vec[3];
    r = rgba.vec[0];
    g = rgba.vec[1];
    b = rgba.vec[2];
    if (!(a <= 1.0f)) {
        scale = 127.9f;
    }
    alpha = (unsigned int)(scale * a) << 24;
    blue = (unsigned int)(255.0f * b) << 16;
    green = (unsigned int)(255.0f * g) << 8;
    red = (unsigned int)(255.0f * r);
    ((unsigned int *)_vdata[VERTEX_STREAM_COLOR])[idx] = ((alpha | blue) | green) | red;
}

unsigned int igPsx2VertexArray1_1::getColor(unsigned int idx) const
{
    int abgr;
    unsigned int half;

    abgr = ((int *)_vdata[VERTEX_STREAM_COLOR])[idx];
    half = (unsigned int)(abgr & 0x80000000) >> 7;
    return (abgr & 0xFFFFFF) | (half + (((abgr & 0xFF000000) - half) * 2));
}

void igPsx2VertexArray1_1::getColor(unsigned int idx, igVec4f &rgba) const
{
    unsigned int abgr = ((unsigned int *)_vdata[VERTEX_STREAM_COLOR])[idx];
    unsigned int channel;
    float value;
    float scale;

    channel = abgr >> 24;
    scale = (channel > 128) ? 0.007843138f : 0.0078125f;
    value = (float)(channel & 0xFF);
    rgba[3] = value * scale;
    channel = (abgr >> 16) & 0xFF;
    value = (float)channel;
    rgba[2] = 0.003921568f * value;
    channel = (abgr >> 8) & 0xFF;
    value = (float)channel;
    rgba[1] = 0.003921568f * value;
    channel = abgr & 0xFF;
    value = (float)channel;
    rgba[0] = 0.003921568f * value;
}

/* Texture coordinate set `which` is stream 11 + which, one igVec2f per vertex. */

void igPsx2VertexArray1_1::setTextureCoord(unsigned int which, unsigned int idx, const igVec2f &coord)
{
    unsigned int stream = which + VERTEX_STREAM_TEXTURE_COORD;
    ((igVec2f *)_vdata[stream])[idx] = coord;
}

void igPsx2VertexArray1_1::getTextureCoord(unsigned int which, unsigned int idx, igVec2f &coord) const
{
    unsigned int stream = which + VERTEX_STREAM_TEXTURE_COORD;
    coord = ((igVec2f *)_vdata[stream])[idx];
}

const igVec2f *igPsx2VertexArray1_1::getTextureCoord(unsigned int which, unsigned int idx) const
{
    unsigned int stream = which + VERTEX_STREAM_TEXTURE_COORD;
    return (igVec2f *)_vdata[stream] + idx;
}

void igPsx2VertexArray1_1::setPointSpriteRadian(unsigned int idx, float radian)
{
    float angle = fmodf(radian, 6.2831855f);

    if (_dpflt(fptodp(angle), 0.0) != 0) {
        angle += 6.2831855f;
    }
    if (!(radian < 0.0f) && radian <= 1.5707964f) {
        ((float *)_vdata[VERTEX_STREAM_SPRITE_RADIAN])[idx] = angle;
    } else if (!(radian <= 1.5707964f) && radian <= 4.712389f) {
        ((float *)_vdata[VERTEX_STREAM_SPRITE_RADIAN])[idx] = 4.712389f - (angle - 1.5707964f);
    } else {
        ((float *)_vdata[VERTEX_STREAM_SPRITE_RADIAN])[idx] = angle - 6.2831855f;
    }
}

float igPsx2VertexArray1_1::getPointSpriteRadian(unsigned int idx) const
{
    float radian = ((float *)_vdata[VERTEX_STREAM_SPRITE_RADIAN])[idx];

    if (!(radian <= 1.5707964f) && (radian <= 4.712389f)) {
        return 4.712389f - (radian - 1.5707964f);
    }
    if (radian < 0.0f) {
        radian += 6.2831855f;
    }
    return radian;
}

/* matching construct: a read through a const record, which the compiler keeps apart from the local copy below;
 * the field or the local instead gives 32 bytes less */
static inline int startIndex(const igComponentEditInfo *componentInfo)
{
    return componentInfo->_startIndex;
}

/* Points `componentInfo` at its component's stream from its first vertex on (for the blend weights and indices, at the
 * entry its component index names in each vertex). An array updated after drawing first waits for its last DMA upload. */
void igPsx2VertexArray1_1::getEditableComponent(igComponentEditInfo *componentInfo, unsigned int editFlags)
{
    int offset;
    int type;
    int start;
    unsigned char *indices;
    int which;

    if (componentInfo->_numComponents == 0) {
        componentInfo->_numComponents = _numVerts - componentInfo->_startIndex;
    }
    type = componentInfo->_componentType._type;
    which = componentInfo->_componentType._index;
    start = componentInfo->_startIndex;
    switch (type) {
    case IG_GFX_POSITION:
        componentInfo->_componentData = (char *)((igVec3f *)_vdata[VERTEX_STREAM_POSITION] + startIndex(componentInfo));
        componentInfo->_stride = 12;
        break;
    case IG_GFX_NORMAL:
        componentInfo->_componentData = (char *)((igVec3f *)_vdata[VERTEX_STREAM_NORMAL] + startIndex(componentInfo));
        componentInfo->_stride = 12;
        break;
    case IG_GFX_COLOR:
        componentInfo->_componentData = (char *)((unsigned int *)_vdata[VERTEX_STREAM_COLOR] + startIndex(componentInfo));
        componentInfo->_stride = 4;
        break;
    case IG_GFX_BLEND_WEIGHT: {
        int count = getVertexFormat().getBlendWeightCount();
        offset = (which + start * count) * 4;
        componentInfo->_componentData = (char *)_blendWeights + offset;
        componentInfo->_stride = count * 4;
        break;
    }
    case IG_GFX_BLEND_INDEX: {
        int count = getVertexFormat().getBlendIndexCount();
        indices = _blendIndices;
        componentInfo->_componentData = (char *)(indices + (which + start * count));
        componentInfo->_stride = count;
        break;
    }
    case IG_GFX_TEXTURE_COORD: {
        int stream = which + VERTEX_STREAM_TEXTURE_COORD;
        componentInfo->_componentData = (char *)((igVec2f *)_vdata[stream] + startIndex(componentInfo));
        componentInfo->_stride = 8;
        break;
    }
    case IG_GFX_POINT_SPRITE_SIZE:
        componentInfo->_componentData = (char *)((float *)_vdata[VERTEX_STREAM_SPRITE_SIZE] + startIndex(componentInfo));
        componentInfo->_stride = getVertexFormat().getPointSpriteCoordCount() * 4;
        break;
    case IG_GFX_POINT_SPRITE_RADIAN:
        componentInfo->_componentData = (char *)((float *)_vdata[VERTEX_STREAM_SPRITE_SIZE] + startIndex(componentInfo));
        componentInfo->_stride = 4;
        break;
    case IG_GFX_BINORMAL:
        componentInfo->_componentData = (char *)((igVec3f *)_vdata[VERTEX_STREAM_BINORMAL] + startIndex(componentInfo));
        componentInfo->_stride = 12;
        break;
    case IG_GFX_TANGENT:
        componentInfo->_componentData = (char *)((igVec3f *)_vdata[VERTEX_STREAM_TANGENT] + startIndex(componentInfo));
        componentInfo->_stride = 12;
        break;
    }
    componentInfo->_reserved = 0;
    if (_usageFlags & IG_GFX_USAGE_UPDATE_AFTER_DRAW) {
        p2WaitDmaSequence(1, _lSequence);
    }
}

void igPsx2VertexArray1_1::commitComponentEdits(const igComponentEditInfo &componentInfo, unsigned int commitFlags)
{

}

void igPsx2VertexArray1_1::userApplyWriteProxy(int value)
{
    unsigned int i;
    unsigned int *color;
    unsigned int abgr;
    unsigned int half;

    if (_usageFlags & IG_GFX_USAGE_UPDATE_AFTER_DRAW) {
        p2WaitDmaSequence(1, _lSequence);
    }
    freeBlendedVertexLists();
    if (_vertexFormat.hasVertexColors()) {
        color = (unsigned int *)_vdata[VERTEX_STREAM_COLOR];
        for (i = 0; i < _numVerts; i++) {
            abgr = *color;
            half = (abgr & 0x80000000) >> 7;
            *color = (abgr & 0xffffff) | (half + (((abgr & 0xff000000) - half) * 2));
            color++;
        }
    }
}

void igPsx2VertexArray1_1::userMakeConcrete(igMetaObject *meta)
{
    unsigned int i;
    unsigned int *color;
    unsigned int abgr;

    checkVDataSize();
    if (igVertexArray::getClassMeta() == meta) {
        igVertexArray1_1::userMakeConcrete(meta);
    }
    allocateBlendedVertexLists();
    if (_vertexFormat.hasVertexColors()) {
        color = (unsigned int *)_vdata[VERTEX_STREAM_COLOR];
        for (i = 0; i < _numVerts; i++) {
            abgr = *color;
            *color = (abgr & 0xFFFFFF) | (((abgr >> 1) & 0x7F000000) + (abgr & 0x01000000));
            color += 1;
        }
    }
}
}
}
