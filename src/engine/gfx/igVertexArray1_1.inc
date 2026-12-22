igComponentEditInfo::igComponentEditInfo()
    : _startIndex(0), _numComponents(0), _componentData(0), _stride(0), _reserved(0)
{
}

namespace Gap {
namespace Gfx {

/* Copies vertex `sourceIndex` of the source array to vertex `destIndex` of the other, for the arrays `fieldMask` names. */
void igVertexArray::copyVertex(igVertexArray *destVertexArray, unsigned int destIndex, const igVertexArray *sourceVertexArray, unsigned int sourceIndex, const igVertexFormat &fieldMask) {
    igVec3f position;
    igVec3f normal;
    igVec2f coord;
    igVec2f size;
    igVec3f binormal;
    igVec3f tangent;
    unsigned int i;
    int count;
    float total;
    if (fieldMask.hasPositions()) {
        sourceVertexArray->getPosition(sourceIndex, position);
        destVertexArray->setPosition(destIndex, position);
    }
    if (fieldMask.hasNormals()) {
        sourceVertexArray->getNormal(sourceIndex, normal);
        destVertexArray->setNormal(destIndex, normal);
    }
    if (fieldMask.hasVertexColors()) {
        destVertexArray->setColor(destIndex, sourceVertexArray->getColor(sourceIndex));
    }
    total = 0.0f;
    count = fieldMask.getBlendWeightCount();
    for (i = 0; (int)i < count - 1; i++) {
        float weight = sourceVertexArray->getWeight(i, sourceIndex);
        total += weight;
        destVertexArray->setWeight(i, destIndex, weight);
    }
    if (count > 0) {
        float last = 1.0f - total;
        if (last < 0.0f) {
            last = 0.0f;
        }
        destVertexArray->setWeight(count - 1, destIndex, last);
    }
    count = fieldMask.getBlendIndexCount();
    for (i = 0; i < count; i++) {
        unsigned char matrixIndex = sourceVertexArray->getBlendMatrixIndex(i, sourceIndex);
        destVertexArray->setBlendMatrixIndex(i, destIndex, matrixIndex);
    }
    count = fieldMask.getTextureCoordCount();
    for (i = 0; i < count; i++) {
        sourceVertexArray->getTextureCoord(i, sourceIndex, coord);
        destVertexArray->setTextureCoord(i, destIndex, coord);
    }
    if (fieldMask.getPointSpriteCoordCount() == 1) {
        destVertexArray->setPointSpriteSize(destIndex, sourceVertexArray->getPointSpriteSize(sourceIndex));
    }
    if (fieldMask.getPointSpriteCoordCount() == 2) {
        sourceVertexArray->getPointSpriteSize(sourceIndex, size);
        destVertexArray->setPointSpriteSize(destIndex, size);
    }
    if (fieldMask.hasBinormals()) {
        sourceVertexArray->getBinormal(sourceIndex, binormal);
        destVertexArray->setBinormal(destIndex, binormal);
    }
    if (fieldMask.hasTangents()) {
        sourceVertexArray->getTangent(sourceIndex, tangent);
        destVertexArray->setTangent(destIndex, tangent);
    }
}

void igVertexArray1_1::resetFields(int flag)
{
    igVertexArray::resetFields(flag);
    _memPool = getMemoryPool();
}

void igVertexArray1_1::userRegister()
{
    igIGBResource->addAlignmentPair("VertexArrayData", 0x10);
    ((igMemoryRefMetaField *)k_blendWeights)->setAlignmentType("VertexArrayData");
}

void igVertexArray1_1::checkVDataSize()
{
    unsigned int size;
    int missing;

    if (_vdata != 0) {
        size = ((Gap::igMemoryRef)_vdata)->getSize();
        missing = VERTEX_STREAM_COUNT * sizeof(void *) - size;
        if (missing > 0) {
            _vdata = (void **)realloc(_vdata, VERTEX_STREAM_COUNT * sizeof(void *));
            memset((char *)_vdata + size, 0, missing);
        }
    }
    if (_memPool == 0) {
        _memPool = getMemoryPool();
    }
}

/* Population count. */
int countBits(unsigned int v) {
    int n = 0;
    while (v) {
        if (v & 1)
            n++;
        v >>= 1;
    }
    return n;
}

/* The vertex format a pre-1.1 vertex array's `_vtype` word describes: two bits each for positions and normals,
 * four for colours, and one bit per texture coordinate set, blend weight and blend index. */
igVertexFormat getFormatFromType(unsigned int vtype) {
    unsigned int flags;
    unsigned int count;
    flags = 0;
    if (vtype & 3) {
        flags |= 1;
    } else {
        flags &= ~1;
    }
    if (vtype & 0xC) {
        flags |= 2;
    } else {
        flags &= ~2;
    }
    if (vtype & 0xF0) {
        flags |= 4;
    } else {
        flags &= ~4;
    }
    count = countBits(vtype & 0xF0000);
    count &= 0xFF;
    count <<= 16;
    flags &= 0xFFF0FFFF;
    flags |= count;
    count = countBits(vtype & 0xF00);
    count &= 0xFF;
    count <<= 4;
    flags &= ~0xF0;
    flags |= count;
    count = countBits(vtype & 0xF000);
    count &= 0xFF;
    count <<= 8;
    flags &= ~0xF00;
    flags |= count;
    return igVertexFormat(flags);
}

unsigned int igVertexArray1_1::configure(unsigned int vertexFormatFlags, unsigned int vertexCount, unsigned int usageFlags, igVisualContext *context)
{
    igVertexFormat vertexFormat = getFormatFromType(vertexFormatFlags);
    return configure(vertexFormat, vertexCount, usageFlags, context);
}

/* Moves a pre-1.1 array's per-weight and per-index streams (3-6 and 7-10) into the interleaved _blendWeights and
 * _blendIndices, and its `_vtype` word into _vertexFormat. */
void igVertexArray1_1::userMakeConcrete(igMetaObject *meta)
{
    /* matching construct: the order of the declarations gives retail's registers, and the loops are written with goto:
     * retail takes the stream table's address on every pass, which a for loop moves out of it (24 bytes less, or with a
     * reference to the table 40 more) */
    unsigned int count;
    unsigned int i;
    void *source;
    unsigned int vertexCount;
    void ***streams;
    igVertexFormat vertexFormat = getFormatFromType(_vtype);
    unsigned int j;
    int offset;

    _vertexFormat = vertexFormat;
    _vtype = 0;
    if (_memPool == 0) {
        _memPool = getMemoryPool();
    }
    count = vertexFormat.getBlendWeightCount();
    vertexCount = _numVerts;
    if (count != 0) {
        _blendWeights = (float *)_memPool.p->mallocAligned(vertexCount * (count * 4), 0x10);
        i = 0;
        goto testWeights;
    weights:
        streams = &_vdata;
        offset = (i + VERTEX_STREAM_BLEND_WEIGHT) * sizeof(void *);
        source = *(void **)((char *)_vdata + offset);
        for (j = 0; j < vertexCount; j++) {
            _blendWeights[i + count * j] = ((float *)source)[j];
        }
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)source);
        *(void **)((char *)*streams + offset) = 0;
        i++;
    testWeights:
        if (i < count) goto weights;
    }
    count = vertexFormat.getBlendIndexCount();
    if (count != 0) {
        _blendIndices = (unsigned char *)_memPool.p->mallocAligned(count * vertexCount, 0x10);
        i = 0;
        goto testIndices;
    indices:
        streams = &_vdata;
        offset = (i + VERTEX_STREAM_BLEND_INDEX) * sizeof(void *);
        source = *(void **)((char *)_vdata + offset);
        for (j = 0; j < vertexCount; j++) {
            _blendIndices[i + count * j] = ((unsigned char *)source)[j];
        }
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)source);
        *(void **)((char *)*streams + offset) = 0;
        i++;
    testIndices:
        if (i < count) goto indices;
    }
}

void igVertexArray1_1::cache()
{
}

unsigned int igVertexArray1_1::allocateAbstractVertexArrayMemory()
{
    unsigned int total;
    unsigned int size;
    unsigned int i;

    total = 0;
    const igVertexFormat &vertexFormat = getVertexFormat();
    if (_memPool == 0) {
        _memPool = getMemoryPool();
    }
    if (vertexFormat.hasPositions()) {
        size = _numVerts * 12;
        _vdata[VERTEX_STREAM_POSITION] = _memPool.p->malloc(size);
        total += size;
    }
    if (vertexFormat.hasNormals()) {
        size = _numVerts * 12;
        if (vertexFormat.hasBinormals() || vertexFormat.hasTangents()) {
            size += _numVerts * 24;
        }
        _vdata[VERTEX_STREAM_NORMAL] = _memPool.p->malloc(size);
        total += size;
    }
    if (vertexFormat.hasVertexColors()) {
        size = _numVerts * 4;
        _vdata[VERTEX_STREAM_COLOR] = _memPool.p->malloc(size);
        total += size;
    }
    if (vertexFormat.getBlendWeightCount() != 0) {
        size = _numVerts * vertexFormat.getBlendWeightCount() * 4;
        total += size;
        if (_blendWeights == 0) {
            _blendWeights = (float *)_memPool.p->mallocAligned(size, 0x10);
        }
    }
    if (vertexFormat.getBlendIndexCount() != 0) {
        size = _numVerts * vertexFormat.getBlendIndexCount();
        total += size;
        if (_blendIndices == 0) {
            _blendIndices = (unsigned char *)_memPool.p->mallocAligned(size, 0x10);
        }
    }
    for (i = 0; i < vertexFormat.getTextureCoordCount(); i++) {
        unsigned int stream = i + VERTEX_STREAM_TEXTURE_COORD;
        size = _numVerts * 8;
        _vdata[stream] = _memPool.p->malloc(size);
        total += size;
    }
    total += allocatePointSpriteMemory();
    total += allocateAbstractBiNormalsAndTangentsMemory();
    return total;
}

const igVertexFormat &igVertexArray1_1::getVertexFormat() const
{
    return _vertexFormat;
}

void igVertexArray1_1::freeAbstractVertexArrayMemory()
{
    unsigned int i;
    void ***streams;
    void *stream;
    const igVertexFormat &vertexFormat = getVertexFormat();
    void ***coordStreams;
    unsigned int index;

    if (vertexFormat.hasPositions()) {
        streams = &_vdata;
        stream = (*streams)[VERTEX_STREAM_POSITION];
        if (stream != 0) {
            Gap::Core::igMemory::igFree((Gap::igMemoryRef)stream);
            (*streams)[VERTEX_STREAM_POSITION] = 0;
        }
    }
    if (vertexFormat.hasNormals()) {
        streams = &_vdata;
        stream = (*streams)[VERTEX_STREAM_NORMAL];
        if (stream != 0) {
            Gap::Core::igMemory::igFree((Gap::igMemoryRef)stream);
            (*streams)[VERTEX_STREAM_NORMAL] = 0;
        }
    }
    if (vertexFormat.hasVertexColors()) {
        streams = &_vdata;
        stream = (*streams)[VERTEX_STREAM_COLOR];
        if (stream != 0) {
            Gap::Core::igMemory::igFree((Gap::igMemoryRef)stream);
            (*streams)[VERTEX_STREAM_COLOR] = 0;
        }
    }
    if (_blendWeights != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_blendWeights);
        _blendWeights = 0;
    }
    if (_blendIndices != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_blendIndices);
        _blendIndices = 0;
    }
    /* matching construct: retail takes the stream table's address on every pass, which a for loop moves out of it
     * (8 bytes less, or with a reference to the table 40 more) */
    i = 0;
    goto test;
top:
    index = i + VERTEX_STREAM_TEXTURE_COORD;
    coordStreams = &_vdata;
    stream = (*coordStreams)[index];
    if (stream != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)stream);
        (*coordStreams)[index] = 0;
    }
    i++;
test:
    if (i < vertexFormat.getTextureCoordCount()) goto top;
    freePointSpriteMemory();
    freeAbstractBiNormalsAndTangentsMemory();
}

void igVertexArray1_1::setWeight(unsigned int which, unsigned int idx, float weight)
{
    float *weights = _blendWeights;
    weights[which + idx * getVertexFormat().getBlendWeightCount()] = weight;
}

float igVertexArray1_1::getWeight(unsigned int which, unsigned int idx) const
{
    float *weights = _blendWeights;
    return weights[which + idx * getVertexFormat().getBlendWeightCount()];
}

void igVertexArray1_1::validateBlendWeights()
{
    unsigned int count;
    float *weights;
    unsigned int i;
    unsigned int j;
    unsigned int first;
    float sum;
    float last;

    count = getVertexFormat().getBlendWeightCount();
    if (count != 0) {
        weights = _blendWeights;
        for (i = 0; i < _numVerts; i++) {
            first = i * count;
            sum = 0.0f;
            for (j = 0; j + 1 < count; j++) {
                sum += weights[j + first];
            }
            last = 1.0f - sum;
            if (last < 0.0f) {
                last = 0.0f;
            }
            weights[count + first - 1] = last;
        }
    }
}

void igVertexArray1_1::setBlendMatrixIndex(unsigned int which, unsigned int idx, unsigned char matrixIndex)
{
    unsigned char *indices = _blendIndices;
    indices[which + idx * getVertexFormat().getBlendWeightCount()] = matrixIndex;
}

unsigned char igVertexArray1_1::getBlendMatrixIndex(unsigned int which, unsigned int idx) const
{
    unsigned char *indices = _blendIndices;
    return indices[which + idx * getVertexFormat().getBlendWeightCount()];
}

void igVertexArray1_1::setPointSpriteSize(unsigned int idx, float size)
{
    ((float *)_vdata[VERTEX_STREAM_SPRITE_SIZE])[idx] = 0.5f * size;
}

float igVertexArray1_1::getPointSpriteSize(unsigned int idx) const
{
    return 2.0f * ((float *)_vdata[VERTEX_STREAM_SPRITE_SIZE])[idx];
}

void igVertexArray1_1::setPointSpriteSize(unsigned int idx, igVec2f size)
{
    float width = size[0];
    float height = size[1];
    float *half;

    width = width * 0.5f;
    height = height * 0.5f;
    half = (float *)((igVec2f *)_vdata[VERTEX_STREAM_SPRITE_SIZE] + idx);
    half[0] = width;
    half[1] = height;
}

void igVertexArray1_1::getPointSpriteSize(unsigned int idx, igVec2f &size) const
{
    float scale = 2.0f;

    size = ((igVec2f *)_vdata[VERTEX_STREAM_SPRITE_SIZE])[idx];
    size[0] = size[0] * scale;
    size[1] = size[1] * scale;
}

void igVertexArray1_1::setPointSpriteRadian(unsigned int idx, float size)
{
    ((float *)_vdata[VERTEX_STREAM_SPRITE_RADIAN])[idx] = size;
}

float igVertexArray1_1::getPointSpriteRadian(unsigned int idx) const
{
    return ((float *)_vdata[VERTEX_STREAM_SPRITE_RADIAN])[idx];
}

unsigned int igVertexArray1_1::reconfigure(const igVertexFormat &vertexFormat, unsigned int vertexCount, unsigned int usageFlags, igVisualContext *context)
{
    igSmartPointer<igVertexArray1_1> resized = _instantiateRefFromPool(getMemoryPool());
    unsigned int count;
    unsigned int result;
    unsigned int i;

    resized->_memPool = _memPool;
    result = resized->configure(vertexFormat, vertexCount, usageFlags, context);
    count = _numVerts;
    count = (count < vertexCount) ? count : vertexCount;
    igVertexFormat common = vertexFormat & getVertexFormat();
    for (i = 0; i < count; i++) {
        copyVertex(resized, i, this, i, common);
    }
    resized->validateBlendWeights();
    resized->userApplyWriteProxy((int)_Meta);
    userApplyWriteProxy((int)_Meta);
    freeAbstractVertexArrayMemory();
    Gap::Core::igMemory::igFree((Gap::igMemoryRef)_vdata);
    _numVerts = vertexCount;
    _vdata = resized->_vdata;
    _blendWeights = resized->_blendWeights;
    _blendIndices = resized->_blendIndices;
    _blendIndex = resized->_blendIndex;
    _vertexFormat = resized->_vertexFormat;
    _memPool = resized->_memPool;
    resized->_numVerts = 0;
    resized->_vdata = 0;
    resized->_blendWeights = 0;
    resized->_blendIndices = 0;
    resized->_blendIndex = 0;
    resized->_vertexFormat.clear();
    userMakeConcrete(_Meta);
    cache();
    return result;
}

/* Binormals (stream 17) and tangents (stream 18) are kept only when the vertex format holds them. */

void igVertexArray1_1::setBinormal(unsigned int idx, const igVec3f &binormal)
{
    if (_vertexFormat.hasBinormals()) {
        ((igVec3f *)_vdata[VERTEX_STREAM_BINORMAL])[idx] = binormal;
    }
}

void igVertexArray1_1::getBinormal(unsigned int idx, igVec3f &binormal) const
{
    if (_vertexFormat.hasBinormals()) {
        binormal = ((igVec3f *)_vdata[VERTEX_STREAM_BINORMAL])[idx];
    }
}

const igVec3f *igVertexArray1_1::getBinormal(unsigned int idx) const
{
    if (_vertexFormat.hasBinormals()) {
        return (igVec3f *)_vdata[VERTEX_STREAM_BINORMAL] + idx;
    }
    return 0;
}

void igVertexArray1_1::setTangent(unsigned int idx, const igVec3f &tangent)
{
    if (_vertexFormat.hasTangents()) {
        ((igVec3f *)_vdata[VERTEX_STREAM_TANGENT])[idx] = tangent;
    }
}

void igVertexArray1_1::getTangent(unsigned int idx, igVec3f &tangent) const
{
    if (_vertexFormat.hasTangents()) {
        tangent = ((igVec3f *)_vdata[VERTEX_STREAM_TANGENT])[idx];
    }
}

const igVec3f *igVertexArray1_1::getTangent(unsigned int idx) const
{
    if (_vertexFormat.hasTangents()) {
        return (igVec3f *)_vdata[VERTEX_STREAM_TANGENT] + idx;
    }
    return 0;
}

void igVertexArray1_1::freePointSpriteMemory()
{
    void **&streams = _vdata;

    if (streams[VERTEX_STREAM_SPRITE_CENTER] != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)streams[VERTEX_STREAM_SPRITE_CENTER]);
        streams[VERTEX_STREAM_SPRITE_CENTER] = 0;
    }
    if (streams[VERTEX_STREAM_SPRITE_SIZE] != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)streams[VERTEX_STREAM_SPRITE_SIZE]);
        streams[VERTEX_STREAM_SPRITE_SIZE] = 0;
    }
    if (streams[VERTEX_STREAM_SPRITE_RADIAN] != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)streams[VERTEX_STREAM_SPRITE_RADIAN]);
        streams[VERTEX_STREAM_SPRITE_RADIAN] = 0;
    }
}

unsigned int igVertexArray1_1::allocatePointSpriteMemory()
{
    unsigned int total;
    unsigned int size;
    unsigned char count;
    void **stream;

    igVertexFormat vertexFormat = getVertexFormat();
    count = vertexFormat.getPointSpriteCoordCount();
    total = 0;
    if (count) {
        size = _numVerts * (count * sizeof(float));
        stream = &_vdata[VERTEX_STREAM_SPRITE_SIZE];
        *stream = _memPool.p->malloc(size);
        total += size;
    }
    void **&streams = _vdata;
    streams[VERTEX_STREAM_SPRITE_CENTER] = 0;
    if (vertexFormat.hasSpriteRadians()) {
        size = _numVerts * 4;
        stream = &streams[VERTEX_STREAM_SPRITE_RADIAN];
        *stream = _memPool.p->malloc(size);
        total += size;
    }
    return total;
}

void igVertexArray1_1::freeAbstractBiNormalsAndTangentsMemory()
{
    void **&streams = _vdata;

    if (streams[VERTEX_STREAM_BINORMAL] != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)streams[VERTEX_STREAM_BINORMAL]);
        streams[VERTEX_STREAM_BINORMAL] = 0;
    }
    if (streams[VERTEX_STREAM_TANGENT] != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)streams[VERTEX_STREAM_TANGENT]);
        streams[VERTEX_STREAM_TANGENT] = 0;
    }
}

unsigned int igVertexArray1_1::allocateAbstractBiNormalsAndTangentsMemory()
{
    unsigned int total;
    void **stream;
    unsigned int size;

    igVertexFormat vertexFormat = getVertexFormat();
    total = 0;
    if (vertexFormat.hasBinormals()) {
        stream = &_vdata[VERTEX_STREAM_BINORMAL];
        size = _numVerts * 12;
        *stream = _memPool.p->malloc(size);
        total += size;
    }
    if (vertexFormat.hasTangents()) {
        stream = &_vdata[VERTEX_STREAM_TANGENT];
        size = _numVerts * 12;
        *stream = _memPool.p->malloc(size);
        total += size;
    }
    return total;
}
}
}
