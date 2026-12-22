igComponentEditInfo::igComponentEditInfo()
    : _startIndex(0), _numComponents(0), _componentData(0), _stride(0), _reserved(0)
{
}

namespace Gap {
namespace Gfx {

/* Copies vertex `sourceIndex` of the source array to vertex `destIndex` of the other, for the arrays `fieldMask` names. */
void igVertexArray::copyVertex(igVertexArray *destVertexArray, unsigned int destIndex, const igVertexArray *sourceVertexArray, unsigned int sourceIndex, const igVertexFormat &fieldMask) {
    unsigned int i;
    if (fieldMask.hasPositions()) {
        igVec3f position;
        sourceVertexArray->getPosition(sourceIndex, position);
        destVertexArray->setPosition(destIndex, position);
    }
    if (fieldMask.hasNormals()) {
        igVec3f normal;
        sourceVertexArray->getNormal(sourceIndex, normal);
        destVertexArray->setNormal(destIndex, normal);
    }
    if (fieldMask.hasVertexColors()) {
        destVertexArray->setColor(destIndex, sourceVertexArray->getColor(sourceIndex));
    }
    float total = 0.0f;
    int count = fieldMask.getBlendWeightCount();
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
        igVec2f coord;
        sourceVertexArray->getTextureCoord(i, sourceIndex, coord);
        destVertexArray->setTextureCoord(i, destIndex, coord);
    }
    if (fieldMask.getPointSpriteCoordCount() == 1) {
        destVertexArray->setPointSpriteSize(destIndex, sourceVertexArray->getPointSpriteSize(sourceIndex));
    }
    if (fieldMask.getPointSpriteCoordCount() == 2) {
        igVec2f size;
        sourceVertexArray->getPointSpriteSize(sourceIndex, size);
        destVertexArray->setPointSpriteSize(destIndex, size);
    }
    if (fieldMask.hasBinormals()) {
        igVec3f binormal;
        sourceVertexArray->getBinormal(sourceIndex, binormal);
        destVertexArray->setBinormal(destIndex, binormal);
    }
    if (fieldMask.hasTangents()) {
        igVec3f tangent;
        sourceVertexArray->getTangent(sourceIndex, tangent);
        destVertexArray->setTangent(destIndex, tangent);
    }
}

void igVertexArray1_1::userResetFields(bool resetPersistent)
{
    igVertexArray::userResetFields(resetPersistent);
    _memPool = getMemoryPool();
}

void igVertexArray1_1::userRegister()
{
    igIGBResource->addAlignmentPair("VertexArrayData", 0x10);
    ((igMemoryRefMetaField *)k_blendWeights)->setAlignmentType("VertexArrayData");
}

void igVertexArray1_1::checkVDataSize()
{
    if (_vdata != 0) {
        unsigned int size = ((Gap::igMemoryRef)_vdata)->getSize();
        int missing = VERTEX_STREAM_COUNT * sizeof(void *) - size;
        if (missing > 0) {
            _vdata = (void **)realloc(_vdata, VERTEX_STREAM_COUNT * sizeof(void *));
            memset((char *)_vdata + size, 0, missing);
        }
    }
    if (_memPool == 0) {
        _memPool = getMemoryPool();
    }
}

/* How many bits of `bits` are set. */
int countBits(unsigned int bits) {
    int count = 0;
    while (bits) {
        if (bits & 1)
            count++;
        bits >>= 1;
    }
    return count;
}

/* The vertex format a pre-1.1 vertex array's `_vtype` word describes: two bits each for positions and normals,
 * four for colours, and one bit per texture coordinate set, blend weight and blend index. */
igVertexFormat getFormatFromType(unsigned int vtype) {
    igVertexFormat format;
    format.setHasPositions(vtype & 3);
    format.setHasNormals(vtype & 0xC);
    format.setHasVertexColors(vtype & 0xF0);
    int count = countBits(vtype & 0xF0000);
    format.setTextureCoordCount(count);
    count = countBits(vtype & 0xF00);
    format.setBlendWeightCount(count);
    count = countBits(vtype & 0xF000);
    format.setBlendIndexCount(count);
    return format;
}

unsigned int igVertexArray1_1::configure(unsigned int vertexFormatFlags, unsigned int vertexCount, unsigned int usageFlags, igVisualContext *context)
{
    igVertexFormat vertexFormat = getFormatFromType(vertexFormatFlags);
    return configure(vertexFormat, vertexCount, usageFlags, context);
}

/* Brings an array of an earlier version up to date after it was read from a file. That version kept one stream for each of
 * a vertex's blend weights and one for each of its blend indices; now all weights of a vertex stand together in
 * _blendWeights, and its indices in _blendIndices. The old streams are freed. The `_vtype` word becomes _vertexFormat. */
void igVertexArray1_1::makeConcrete(igMetaObject *meta)
{
    /* matching construct: the loops are gotos and the streams reached by byte offset. A for loop takes the table's address
     * ahead of itself (48 bytes more); with an index 14 words get other registers */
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
        _blendWeights = (float *)_memPool.p->mallocAligned(vertexCount * (count * sizeof(float)), 0x10);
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

/* igIndexArray has the same function, empty as well. Both are called at the end of reconfigure; what they were for is not known. */
void igVertexArray1_1::cache()
{
}

/* Gives every array the vertex format has its memory and returns how many bytes that is. Blend weights and indices that are
 * there already stay. Where there are binormals or tangents the normals' array gets room for two more vectors a vertex. */
unsigned int igVertexArray1_1::allocateAbstractVertexArrayMemory()
{
    unsigned int total = 0;
    const igVertexFormat &vertexFormat = getVertexFormat();
    if (_memPool == 0) {
        _memPool = getMemoryPool();
    }
    if (vertexFormat.hasPositions()) {
        unsigned int size = _numVerts * sizeof(igVec3f);
        _vdata[VERTEX_STREAM_POSITION] = _memPool.p->malloc(size);
        total += size;
    }
    if (vertexFormat.hasNormals()) {
        unsigned int size = _numVerts * sizeof(igVec3f);
        if (vertexFormat.hasBinormals() || vertexFormat.hasTangents()) {
            size += _numVerts * (2 * sizeof(igVec3f));
        }
        _vdata[VERTEX_STREAM_NORMAL] = _memPool.p->malloc(size);
        total += size;
    }
    if (vertexFormat.hasVertexColors()) {
        unsigned int size = _numVerts * sizeof(unsigned int);     /* r, g, b, a */
        _vdata[VERTEX_STREAM_COLOR] = _memPool.p->malloc(size);
        total += size;
    }
    if (vertexFormat.getBlendWeightCount() != 0) {
        unsigned int size = _numVerts * vertexFormat.getBlendWeightCount() * sizeof(float);
        total += size;
        if (_blendWeights == 0) {
            _blendWeights = (float *)_memPool.p->mallocAligned(size, 0x10);
        }
    }
    if (vertexFormat.getBlendIndexCount() != 0) {
        unsigned int size = _numVerts * vertexFormat.getBlendIndexCount();
        total += size;
        if (_blendIndices == 0) {
            _blendIndices = (unsigned char *)_memPool.p->mallocAligned(size, 0x10);
        }
    }
    for (unsigned int i = 0; i < vertexFormat.getTextureCoordCount(); i++) {
        unsigned int stream = i + VERTEX_STREAM_TEXTURE_COORD;
        unsigned int size = _numVerts * sizeof(igVec2f);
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

/* Frees one stream of a vertex array's table. */
static inline void freeStream(void **&streams, unsigned int index) {
    void *stream = streams[index];
    if (stream != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)stream);
        streams[index] = 0;
    }
}

/* Frees every array and clears its place. */
void igVertexArray1_1::freeAbstractVertexArrayMemory()
{
    unsigned int i;
    const igVertexFormat &vertexFormat = getVertexFormat();

    if (vertexFormat.hasPositions()) {
        void **&streams = _vdata;
        freeStream(streams, VERTEX_STREAM_POSITION);
    }
    if (vertexFormat.hasNormals()) {
        void **&streams = _vdata;
        freeStream(streams, VERTEX_STREAM_NORMAL);
    }
    if (vertexFormat.hasVertexColors()) {
        void **&streams = _vdata;
        freeStream(streams, VERTEX_STREAM_COLOR);
    }
    if (_blendWeights != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_blendWeights);
        _blendWeights = 0;
    }
    if (_blendIndices != 0) {
        Gap::Core::igMemory::igFree((Gap::igMemoryRef)_blendIndices);
        _blendIndices = 0;
    }
    /* matching construct: a for loop takes the table's address once, ahead of itself (40 bytes more) */
    i = 0;
    goto test;
freeCoords: {
        void **&streams = _vdata;
        unsigned int index = i + VERTEX_STREAM_TEXTURE_COORD;
        freeStream(streams, index);
    }
    i++;
test:
    if (i < vertexFormat.getTextureCoordCount()) goto freeCoords;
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

    count = getVertexFormat().getBlendWeightCount();
    if (count != 0) {
        weights = _blendWeights;
        for (i = 0; i < _numVerts; i++) {
            unsigned int first = i * count;
            float sum = 0.0f;
            for (j = 0; j + 1 < count; j++) {
                sum += weights[j + first];
            }
            float last = 1.0f - sum;
            if (last < 0.0f) {
                last = 0.0f;
            }
            weights[count + first - 1] = last;
        }
    }
}

/* A bug of the original: this and the getter step by the number of weights a vertex has, where configure and makeConcrete lay the
 * indices out by the number of indices. The two differ only when a format holds more of one than of the other. */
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

    width = width * 0.5f;
    height = height * 0.5f;
    float *half = (float *)((igVec2f *)_vdata[VERTEX_STREAM_SPRITE_SIZE] + idx);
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

void igVertexArray1_1::setPointSpriteRadian(unsigned int idx, float radian)
{
    ((float *)_vdata[VERTEX_STREAM_SPRITE_RADIAN])[idx] = radian;
}

float igVertexArray1_1::getPointSpriteRadian(unsigned int idx) const
{
    return ((float *)_vdata[VERTEX_STREAM_SPRITE_RADIAN])[idx];
}

unsigned int igVertexArray1_1::reconfigure(const igVertexFormat &vertexFormat, unsigned int vertexCount, unsigned int usageFlags, igVisualContext *context)
{
    igSmartPointer<igVertexArray1_1> resized = _instantiateRefFromPool(getMemoryPool());

    resized->_memPool = _memPool;
    unsigned int result = resized->configure(vertexFormat, vertexCount, usageFlags, context);
    unsigned int count = _numVerts;
    count = count < vertexCount ? count : vertexCount;
    igVertexFormat common = vertexFormat & getVertexFormat();
    for (unsigned int i = 0; i < count; i++) {
        copyVertex(resized, i, this, i, common);
    }
    resized->validateBlendWeights();
    resized->makeAbstract(_Meta);
    makeAbstract(_Meta);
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
    makeConcrete(_Meta);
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

    freeStream(streams, VERTEX_STREAM_SPRITE_CENTER);
    freeStream(streams, VERTEX_STREAM_SPRITE_SIZE);
    freeStream(streams, VERTEX_STREAM_SPRITE_RADIAN);
}

/* The arrays only point sprites have: the size, of one or two numbers, and the angle. The centres get none, and
 * their pointer becomes 0; that of a size or an angle the format does not have stays as it was. Returns the bytes. */
unsigned int igVertexArray1_1::allocatePointSpriteMemory()
{
    unsigned int size;
    void **stream;

    igVertexFormat vertexFormat = getVertexFormat();
    unsigned char count = vertexFormat.getPointSpriteCoordCount();
    unsigned int total = 0;
    if (count) {
        size = _numVerts * (count * sizeof(float));
        stream = &_vdata[VERTEX_STREAM_SPRITE_SIZE];
        *stream = _memPool.p->malloc(size);
        total += size;
    }
    void **&streams = _vdata;
    streams[VERTEX_STREAM_SPRITE_CENTER] = 0;
    if (vertexFormat.hasSpriteRadians()) {
        size = _numVerts * sizeof(float);
        stream = &streams[VERTEX_STREAM_SPRITE_RADIAN];
        *stream = _memPool.p->malloc(size);
        total += size;
    }
    return total;
}

void igVertexArray1_1::freeAbstractBiNormalsAndTangentsMemory()
{
    void **&streams = _vdata;

    freeStream(streams, VERTEX_STREAM_BINORMAL);
    freeStream(streams, VERTEX_STREAM_TANGENT);
}

/* The arrays of the binormals and the tangents. Returns the bytes. */
unsigned int igVertexArray1_1::allocateAbstractBiNormalsAndTangentsMemory()
{
    unsigned int total;
    void **stream;
    unsigned int size;

    igVertexFormat vertexFormat = getVertexFormat();
    total = 0;
    if (vertexFormat.hasBinormals()) {
        stream = &_vdata[VERTEX_STREAM_BINORMAL];
        size = _numVerts * sizeof(igVec3f);
        *stream = _memPool.p->malloc(size);
        total += size;
    }
    if (vertexFormat.hasTangents()) {
        stream = &_vdata[VERTEX_STREAM_TANGENT];
        size = _numVerts * sizeof(igVec3f);
        *stream = _memPool.p->malloc(size);
        total += size;
    }
    return total;
}
}
}
