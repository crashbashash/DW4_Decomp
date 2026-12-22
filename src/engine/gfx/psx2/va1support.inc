/* 1 / 255 with the last place cut off: two steps below the nearest float. */
#define UNIT_PER_BYTE 0.003921568f

namespace Gap {
namespace Gfx {

void igPsx2VertexArray1_1::initDefaults()
{
    igVertexArray1_1::initDefaults();
}

void igPsx2VertexArray1_1::releaseDefaults()
{
    if (_usageFlags & IG_GFX_USAGE_UPDATE_AFTER_DRAW) {
        p2WaitDmaSequence(P2_DMA_VIF1, _lSequence);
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
    if (_numVerts != 0) {
        return 0;
    }
    _numVerts = vertexCount;
    unsigned int total = 0;
    _vertexFormat = vertexFormat;
    _vtype = 0;
    _usageFlags = usageFlags;
    _vdata = (void **)getMemoryPool()->calloc(VERTEX_STREAM_COUNT, sizeof(void *));
    total += VERTEX_STREAM_COUNT * sizeof(void *);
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
        _pWaitSeqList = igPsx2LongList::_instantiateRefFromPool(getMemoryPool());
        _pBlendedVertsList = igPointerList::_instantiateRefFromPool(getMemoryPool());
        if (vertexFormat.hasNormals()) {
            _pBlendedNormsList = igPointerList::_instantiateRefFromPool(getMemoryPool());
        }
    }
}

void igPsx2VertexArray1_1::freeBlendedVertexLists()
{
    _pWaitSeqList.clear();
    int i = 0;
    if (_pBlendedVertsList != 0) {
        for (; i < _pBlendedVertsList->getCount(); i++) {
            Gap::Core::igMemory::igFree((Gap::igMemoryRef)_pBlendedVertsList->get(i));
        }
    }
    i = 0;
    if (_pBlendedNormsList != 0) {
        for (; i < _pBlendedNormsList->getCount(); i++) {
            Gap::Core::igMemory::igFree((Gap::igMemoryRef)_pBlendedNormsList->get(i));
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
    ((unsigned int *)_vdata[VERTEX_STREAM_COLOR])[idx] = halveColorAlpha(abgr);
}

/* From fractions: a colour of 1 becomes 255, but an alpha of 1 becomes 128, the GS's 1. An alpha above 1 is multiplied by
 * 127.9 instead, so that 2 still fits a byte (255). */
void igPsx2VertexArray1_1::setColor(unsigned int idx, const igVec4f &rgba)
{
    float scale;
    float b;
    float g;

    scale = 128.0f;
    float a = rgba.vec[3];
    float r = rgba.vec[0];
    g = rgba.vec[1];
    b = rgba.vec[2];
    if (a > 1.0f) {
        scale = 127.9f;
    }
    unsigned int alpha = (unsigned int)(scale * a) << 24;
    unsigned int blue = (unsigned int)(255.0f * b) << 16;
    unsigned int green = (unsigned int)(255.0f * g) << 8;
    unsigned int red = (unsigned int)(255.0f * r);
    ((unsigned int *)_vdata[VERTEX_STREAM_COLOR])[idx] = alpha | blue | green | red;
}

unsigned int igPsx2VertexArray1_1::getColor(unsigned int idx) const
{
    return doubleColorAlpha(((unsigned int *)_vdata[VERTEX_STREAM_COLOR])[idx]);
}

/* The colour as fractions. The array has the GS's alpha, where 128 is 1. */
void igPsx2VertexArray1_1::getColor(unsigned int idx, igVec4f &rgba) const
{
    unsigned int abgr = ((unsigned int *)_vdata[VERTEX_STREAM_COLOR])[idx];

    unsigned int channel = abgr >> 24;
    float scale = channel > 128 ? (1.0f / 127.5f) : (1.0f / 128.0f);
    float value = (float)(channel & 0xFF);
    rgba[3] = value * scale;
    channel = (abgr >> 16) & 0xFF;
    value = (float)channel;
    rgba[2] = UNIT_PER_BYTE * value;
    channel = (abgr >> 8) & 0xFF;
    value = (float)channel;
    rgba[1] = UNIT_PER_BYTE * value;
    channel = abgr & 0xFF;
    value = (float)channel;
    rgba[0] = UNIT_PER_BYTE * value;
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

/* Sets a sprite's angle, taken into one turn. What is kept is the angle itself in the first quarter, a turn minus the angle in
 * the two quarters behind it, and the angle minus a turn in the last. */
void igPsx2VertexArray1_1::setPointSpriteRadian(unsigned int idx, float radian)
{
    float angle = fmodf(radian, 2.0f * IGPIf);

    if (angle < 0.0) {
        angle += (2.0f * IGPIf);
    }
    if (radian >= 0.0f && radian <= 0.5f * IGPIf) {
        ((float *)_vdata[VERTEX_STREAM_SPRITE_RADIAN])[idx] = angle;
    } else if (radian > 0.5f * IGPIf && radian <= 1.5f * IGPIf) {
        ((float *)_vdata[VERTEX_STREAM_SPRITE_RADIAN])[idx] = 1.5f * IGPIf - (angle - 0.5f * IGPIf);
    } else {
        ((float *)_vdata[VERTEX_STREAM_SPRITE_RADIAN])[idx] = angle - (2.0f * IGPIf);
    }
}

/* The way back, 0 to one turn: the middle quarters are turned round again, a negative angle gets its turn. */
float igPsx2VertexArray1_1::getPointSpriteRadian(unsigned int idx) const
{
    float radian = ((float *)_vdata[VERTEX_STREAM_SPRITE_RADIAN])[idx];

    if (radian > 0.5f * IGPIf && radian <= 1.5f * IGPIf) {
        return 1.5f * IGPIf - (radian - 0.5f * IGPIf);
    }
    if (radian < 0.0f) {
        radian += (2.0f * IGPIf);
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
    int start;

    if (componentInfo->_numComponents == 0) {
        componentInfo->_numComponents = _numVerts - componentInfo->_startIndex;
    }
    int type = componentInfo->_componentType._type;
    int which = componentInfo->_componentType._index;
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
        int offset = (which + start * count) * 4;
        componentInfo->_componentData = (char *)_blendWeights + offset;
        componentInfo->_stride = count * 4;
        break;
    }
    case IG_GFX_BLEND_INDEX: {
        int count = getVertexFormat().getBlendIndexCount();
        unsigned char *indices = _blendIndices;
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
        /* A bug of the original: this gives out the sizes. */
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
        p2WaitDmaSequence(P2_DMA_VIF1, _lSequence);
    }
}

void igPsx2VertexArray1_1::commitComponentEdits(const igComponentEditInfo &componentInfo, unsigned int commitFlags)
{

}

/* Turns the array from the PS2's form into the one every platform has, before it is written to a file: waits until its last
 * draw has been transferred, drops the lists for blending and gives the colours their full alpha back. */
void igPsx2VertexArray1_1::makeAbstract(igMetaObject *meta)
{
    unsigned int i;

    if (_usageFlags & IG_GFX_USAGE_UPDATE_AFTER_DRAW) {
        p2WaitDmaSequence(P2_DMA_VIF1, _lSequence);
    }
    freeBlendedVertexLists();
    if (_vertexFormat.hasVertexColors()) {
        unsigned int *color = (unsigned int *)_vdata[VERTEX_STREAM_COLOR];
        for (i = 0; i < _numVerts; i++) {
            *color = doubleColorAlpha(*color);
            color++;
        }
    }
}

void igPsx2VertexArray1_1::makeConcrete(igMetaObject *meta)
{
    unsigned int i;
    unsigned int *color;

    checkVDataSize();
    if (igVertexArray::getClassMeta() == meta) {
        igVertexArray1_1::makeConcrete(meta);
    }
    allocateBlendedVertexLists();
    if (_vertexFormat.hasVertexColors()) {
        color = (unsigned int *)_vdata[VERTEX_STREAM_COLOR];
        for (i = 0; i < _numVerts; i++) {
            *color = halveColorAlpha(*color);
            color += 1;
        }
    }
}
}
}
