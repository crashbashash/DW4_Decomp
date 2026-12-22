namespace Gap {
namespace Gfx {

void igPsx2VisualContext::setBlendingMatrices(const unsigned int matrixCount, const igMatrix44f *matrixArray) {
    _blendMatricesCount = matrixCount;
    _blendMatrices = matrixArray;
    _inverseTransposeNeedValidation = 1;
    _blendIndex = _blendIndex + 1;
    p2SetBlendMatrices((int)_blendMatrices, _blendMatricesCount);
}

/* Rebuilds the inverse-transpose of every blend matrix (the inverse with its translation cleared, then
 * transposed), growing the driver-data array first when the matrix count outgrew it. */
void igPsx2VisualContext::computeBlendingInverseTranspose() {
    int zeroTranslation[3];
    float *inverse;
    unsigned int i;
    if (_blendMatrices != 0) {
        if (_inverseTransposeCount_ < (int)_blendMatricesCount) {
            if (_inverseTranspose != 0) {
                ((igMemoryPoolView *)getDriverDataMemoryPool())->Free(_inverseTranspose);
                _inverseTranspose = 0;
            }
            _inverseTranspose = (igMatrix44f *)((igMemoryPoolView *)getDriverDataMemoryPool())->AllocateAligned(_blendMatricesCount << 6, 0x10);
            _inverseTransposeCount_ = _blendMatricesCount;
        }
        for (i = 0; i < (unsigned int)_blendMatricesCount; i++) {
            inverse = _inverseTranspose[i].m;
            igMatrix44f_Invert(inverse, _blendMatrices[i].m);
            zeroTranslation[0] = 0;
            zeroTranslation[1] = 0;
            zeroTranslation[2] = 0;
            igMatrix44f_SetTranslation(inverse, (float *)zeroTranslation);
            igMatrix44f_Transpose(inverse);
        }
    }
    _inverseTransposeNeedValidation = 0;
}

/* The DMA sequence each pair of blended arrays was last drawn with. */
static inline Gap::Core::igTDataList<long long> *waitSequences(igPsx2VertexArray1_1 *vertexArray)
{
    return (Gap::Core::igTDataList<long long> *)vertexArray->_pWaitSeqList.p;
}

/* Blends the array's positions, and its normals when it has any, into memory of their own. While `blendIndex` stays
 * the same the last blend is handed out again. A new one takes the first pair of arrays VIF1 has finished reading,
 * freeing the other finished pairs, or allocates a pair. */
void igPsx2VertexArray1_1::blendVertices(unsigned int blendIndex, const igMatrix44f *blendMatrices, const igMatrix44f *inverseTranspose, void **blendedPositions, void **blendedNormals, unsigned int matrixCount)
{
    int i;
    int found;

    *blendedPositions = 0;
    *blendedNormals = 0;
    const igVertexFormat &format = getVertexFormat();
    if (blendIndex == _blendIndex) {
        *blendedPositions = _pBlendedVertsList->get(_lastArrayUsed);
        if (format.hasNormals()) {
            *blendedNormals = _pBlendedNormsList->get(_lastArrayUsed);
        }
        return;
    }
    _blendIndex = blendIndex;
    found = -1;
    int count = waitSequences(this)->getCount();
    for (i = 0; i < count; i++) {
        long long sequence = waitSequences(this)->get(i);
        if (found > -1 && p2DmaSequenceDone(P2_DMA_VIF1, sequence) > 0) {
            waitSequences(this)->remove(i);
            Memory_FreeBuffer(_pBlendedVertsList->get(i));
            _pBlendedVertsList->remove(i);
            if (format.hasNormals()) {
                Memory_FreeBuffer(_pBlendedNormsList->get(i));
                _pBlendedNormsList->remove(i);
            }
            i--;
            count--;
        } else if (p2DmaSequenceDone(P2_DMA_VIF1, sequence) > 0) {
            *blendedPositions = _pBlendedVertsList->get(i);
            found = i;
            if (format.hasNormals()) {
                *blendedNormals = _pBlendedNormsList->get(i);
            }
        }
    }
    if (found < 0) {
        found = waitSequences(this)->_count;
        waitSequences(this)->append(0);
        *blendedPositions = getMemoryPool()->Allocate(_numVerts * 12);
        _pBlendedVertsList->append(*blendedPositions);
        if (format.hasNormals()) {
            *blendedNormals = getMemoryPool()->Allocate(_numVerts * 12);
            _pBlendedNormsList->append(*blendedNormals);
        }
    }
    _lastArrayUsed = found;
    const float *positions = _vdata[0] != 0 ? (const float *)_vdata[0] : 0;
    const float *normals = _vdata[1] != 0 ? (const float *)_vdata[1] : 0;
    const void *weights = _blendWeights;
    if (_blendIndices != 0) {
        p2SetSoftwareBlendSource(positions, (const float *)blendMatrices, weights, _blendIndices, format.getBlendWeightCount());
        p2SoftwareBlend(_numVerts, format.getBlendWeightCount(), (float *)*blendedPositions, matrixCount);
        if (format.hasNormals() && inverseTranspose != 0) {
            p2SetSoftwareBlendSource(normals, (const float *)inverseTranspose, weights, _blendIndices, format.getBlendWeightCount());
            p2SoftwareBlend(_numVerts, 1, (float *)*blendedNormals, matrixCount);
        }
    }
}
}
}

/* A new vertex data, its reference adopted: the old one is released first. */
static inline void createOwned(igSmartPointer<Gap::Gfx::igVertexData> &holder, AdoptReference) {
    holder.release();
    holder.p = Gap::Gfx::igVertexData::_instantiateFromPool(0);
}

/* Makes `list` the component list of `owner`, taking a counted reference to it. */
static inline void setComponentList(const igSmartPointer<Gap::Gfx::igVertexData> &owner, const igSmartPointer<Gap::Math::igVec3fList> &list) {
    Gap::Core::igDataList *held = (Gap::Core::igDataList *)list.p;
    Gap::Gfx::igVertexData *target = owner.p;
    Gap::Core::igDataList::ref(held);
    Gap::Core::igDataList::release(target->_data.p);
    target->_data.p = held;
}

namespace Gap {
namespace Gfx {

/* Blends the stream's vertices on the CPU. The blend writes into position (and, with lighting or texture
 * generation, normal) components carrying the user ID SOFTWARE_BLEND_DATA; the stream gets a vertex data for each when it
 * has none, the inverse-transpose matrices are refreshed for the normals, and the weights and indices go to the
 * blend routine. */
void igPsx2VisualContext::blendVertexStream(igPsx2VertexStream *stream, int count) {
    Gap::Gfx::igVertexData *srcNormals;
    Gap::Gfx::igVertexData *indices;
    Gap::Gfx::igVertexData *srcPositions;
    Gap::Gfx::igVertexDataList *list;
    Gap::Gfx::igVertexData *weights;
    list = (Gap::Gfx::igVertexDataList *)stream->_vertexDataList.p;
    srcNormals = 0;
    igSmartPointer<Gap::Gfx::igVertexData> outPositions((Gap::Gfx::igVertexData *)0, kRetainReference);
    igSmartPointer<Gap::Gfx::igVertexData> outNormals((Gap::Gfx::igVertexData *)0, kRetainReference);
    weights = igVertexDataList_FindVertexData(list, IG_VERTEX_COMPONENT_WEIGHT, 0);
    indices = igVertexDataList_FindVertexData(list, IG_VERTEX_COMPONENT_INDEX, 0);
    if (_bLightingEnabled != 0 || _texCoordSource[0] == 2) {
        if (_inverseTransposeNeedValidation != 0) computeBlendingInverseTranspose();
        outNormals = igVertexDataList_FindVertexDataByUserID(list, IG_VERTEX_COMPONENT_NORMAL, IG_VERTEX_COMPONENT_NONE, SOFTWARE_BLEND_DATA);
        if (outNormals.p == 0) {
            igSmartPointer<igVec3fList> values(Gap::Math::igVec3fList::_instantiateFromPool(0), AdoptReference());
            values->setCount(count);
            createOwned(outNormals, AdoptReference());
            setComponentList(outNormals, values);
            outNormals.p->_componentType = IG_VERTEX_COMPONENT_NORMAL;
            outNormals.p->_userID = SOFTWARE_BLEND_DATA;
            ((Gap::Core::igObjectList *)list)->append((Gap::Core::igObject *)outNormals.p);
            srcNormals = igVertexDataList_FindVertexData(list, IG_VERTEX_COMPONENT_NORMAL, 0);
            srcNormals->_componentIndex = SOFTWARE_BLEND_DATA;
        } else {
            srcNormals = igVertexDataList_FindVertexData(list, IG_VERTEX_COMPONENT_NORMAL, SOFTWARE_BLEND_DATA);
        }
    }
    outPositions = igVertexDataList_FindVertexDataByUserID(list, IG_VERTEX_COMPONENT_POSITION, IG_VERTEX_COMPONENT_NONE, SOFTWARE_BLEND_DATA);
    if (outPositions.p == 0) {
        igSmartPointer<igVec3fList> values(Gap::Math::igVec3fList::_instantiateFromPool(0), AdoptReference());
        values->setCount(count);
        createOwned(outPositions, AdoptReference());
        setComponentList(outPositions, values);
        outPositions.p->_componentType = IG_VERTEX_COMPONENT_POSITION;
        outPositions.p->_userID = SOFTWARE_BLEND_DATA;
        ((Gap::Core::igObjectList *)list)->append((Gap::Core::igObject *)outPositions.p);
        srcPositions = igVertexDataList_FindVertexData(list, IG_VERTEX_COMPONENT_POSITION, 0);
        srcPositions->_componentIndex = SOFTWARE_BLEND_DATA;
    } else {
        srcPositions = igVertexDataList_FindVertexData(list, IG_VERTEX_COMPONENT_POSITION, SOFTWARE_BLEND_DATA);
    }
    stream->waitForSync();
    blendVertexData(srcPositions, outPositions.p, srcNormals, outNormals.p, weights, indices, igVertexArray2Helper::getIndexCount(indices));
}
}
}

/* The elements of the list a vertex data component holds. */
static inline Gap::Core::igDataList *componentElements(Gap::Gfx::igVertexData *data) { return (Gap::Core::igDataList *)data->_data; }

namespace Gap {
namespace Gfx {

/* Blends the positions, and the normals when there are any, of a stream's components into the lists of the output
 * components, with `weightCount` matrices to a vertex. */
void igPsx2VisualContext::blendVertexData(Gap::Gfx::igVertexData *srcPositions, Gap::Gfx::igVertexData *outPositions, Gap::Gfx::igVertexData *srcNormals, Gap::Gfx::igVertexData *outNormals, Gap::Gfx::igVertexData *weights, Gap::Gfx::igVertexData *indices, unsigned int weightCount) {
    const float *positions = (const float *)componentElements(srcPositions)->_data;
    float *blendedPositions = (float *)componentElements(outPositions)->_data;
    int count;
    const void *weightData;
    if (weights != 0) {
        weightData = componentElements(weights)->_data;
    } else {
        weightData = 0;
    }
    const unsigned char *indexData = (const unsigned char *)componentElements(indices)->_data;
    count = componentElements(srcPositions)->_count;
    p2SetSoftwareBlendSource(positions, (const float *)_blendMatrices, weightData, indexData, weightCount);
    p2SoftwareBlend(count, weightCount, blendedPositions, _blendMatricesCount);
    if (srcNormals != 0) {
        const float *normals = (const float *)componentElements(srcNormals)->_data;
        float *blendedNormals = (float *)componentElements(outNormals)->_data;
        p2SetSoftwareBlendSource(normals, (const float *)_inverseTranspose, weightData, indexData, weightCount);
        p2SoftwareBlend(count, 1, blendedNormals, _blendMatricesCount);
    }
}
}
}
