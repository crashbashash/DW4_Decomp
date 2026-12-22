/* A vertex data holds its list as a counted reference (the kit's igVertexData::setData). */
template <class List> static inline void setVertexDataList(Gap::Gfx::igVertexData *vertexData, const igSmartPointer<List> &list)
{
    vertexData->_data = (Gap::Core::igDataList *)list.p;
}

/* The new vertex data arrives with its reference already counted (an adopted reference): the old one is
 * released and the new one stored without a second count. */
static inline void recreateVertexData(igSmartPointer<Gap::Gfx::igVertexData> &vertexData, igMemoryPoolView *pool)
{
    vertexData.release();
    vertexData.p = Gap::Gfx::igVertexData::_instantiateFromPool(pool);
}

namespace Gap {
namespace Gfx {

unsigned int igVertexArray2Helper::configure(const igVertexFormat &vertexFormat, unsigned int vertexCount)
{
    if (_vertexArray != 0) {
        return 0;
    }
    igSmartPointer<igVertexArray2> array(igVertexArray2::_instantiateFromPool(getMemoryPool()));
    _vertexArray = array;
    igSmartPointer<Gap::Gfx::igVertexData> vertexData;
    if (vertexFormat.hasPositions()) {
        igSmartPointer<igVec3fList> list(Gap::Math::igVec3fList::_instantiateFromPool(getMemoryPool()));
        ((Gap::Core::igTDataList<igVec3f> *)list.p)->setCount(vertexCount);
        recreateVertexData(vertexData, getMemoryPool());
        setVertexDataList(vertexData, list);
        vertexData->_componentType = IG_VERTEX_COMPONENT_POSITION;
        array->getObjectList()->append((igObject *)vertexData.p);
    }
    if (vertexFormat.hasNormals()) {
        igSmartPointer<igVec3fList> list(Gap::Math::igVec3fList::_instantiateFromPool(getMemoryPool()));
        ((Gap::Core::igTDataList<igVec3f> *)list.p)->setCount(vertexCount);
        recreateVertexData(vertexData, getMemoryPool());
        setVertexDataList(vertexData, list);
        vertexData->_componentType = IG_VERTEX_COMPONENT_NORMAL;
        array->getObjectList()->append((igObject *)vertexData.p);
    }
    if (vertexFormat.hasVertexColors()) {
        igSmartPointer<igVec4ucList> list(Gap::Math::igVec4ucList::_instantiateFromPool(getMemoryPool()));
        ((Gap::Core::igTDataList<igVec4uc> *)list.p)->setCount(vertexCount);
        recreateVertexData(vertexData, getMemoryPool());
        setVertexDataList(vertexData, list);
        vertexData->_componentType = IG_VERTEX_COMPONENT_COLOR;
        array->getObjectList()->append((igObject *)vertexData.p);
    }
    if (vertexFormat.getTextureCoordCount() != 0) {
        for (unsigned int index = 0; index < vertexFormat.getTextureCoordCount(); index++) {
            igSmartPointer<igVec2fList> list(Gap::Math::igVec2fList::_instantiateFromPool(getMemoryPool()));
            ((Gap::Core::igTDataList<igVec2f> *)list.p)->setCount(vertexCount);
            recreateVertexData(vertexData, getMemoryPool());
            setVertexDataList(vertexData, list);
            vertexData->_componentType = IG_VERTEX_COMPONENT_TEXCOORD;
            vertexData->_componentIndex = index;
            array->getObjectList()->append((igObject *)vertexData.p);
        }
    }
    if (vertexFormat.getBlendWeightCount() != 0) {
        igSmartPointer<igFloatList> list(igFloatList::_instantiateFromPool(getMemoryPool()));
        list->setCount(vertexCount * vertexFormat.getBlendWeightCount());
        recreateVertexData(vertexData, getMemoryPool());
        setVertexDataList(vertexData, list);
        vertexData->_componentType = IG_VERTEX_COMPONENT_WEIGHT;
        vertexData->_componentSize = vertexFormat.getBlendWeightCount();
        array->getObjectList()->append((igObject *)vertexData.p);
    }
    if (vertexFormat.getBlendIndexCount() != 0) {
        igSmartPointer<igUnsignedCharList> list(igUnsignedCharList::_instantiateFromPool(getMemoryPool()));
        list->setCount(vertexCount * vertexFormat.getBlendIndexCount());
        recreateVertexData(vertexData, getMemoryPool());
        setVertexDataList(vertexData, list);
        vertexData->_componentType = IG_VERTEX_COMPONENT_INDEX;
        vertexData->_componentSize = vertexFormat.getBlendIndexCount();
        array->getObjectList()->append((igObject *)vertexData.p);
    }
    unsigned char coordCount = vertexFormat.getPointSpriteCoordCount();
    if (coordCount != 0) {
        /* matching construct: retail zero-extends the count a second time into the register it compares */
        unsigned int sizeCount = coordCount & 0xFF;
        recreateVertexData(vertexData, getMemoryPool());
        vertexData->_componentType = IG_VERTEX_COMPONENT_SIZE;
        if (sizeCount == 1) {
            igSmartPointer<igFloatList> list(igFloatList::_instantiateFromPool(getMemoryPool()));
            list->setCount(vertexCount);
            setVertexDataList(vertexData, list);
        } else if (sizeCount == 2) {
            igSmartPointer<igVec2fList> list(Gap::Math::igVec2fList::_instantiateFromPool(getMemoryPool()));
            ((Gap::Core::igTDataList<igVec2f> *)list.p)->setCount(vertexCount);
            setVertexDataList(vertexData, list);
        }
        array->getObjectList()->append((igObject *)vertexData.p);
    }
    if (vertexFormat.hasBinormals()) {
        igSmartPointer<igVec3fList> list(Gap::Math::igVec3fList::_instantiateFromPool(getMemoryPool()));
        ((Gap::Core::igTDataList<igVec3f> *)list.p)->setCount(vertexCount);
        recreateVertexData(vertexData, getMemoryPool());
        setVertexDataList(vertexData, list);
        vertexData->_componentType = IG_VERTEX_COMPONENT_BINORMAL;
        array->getObjectList()->append((igObject *)vertexData.p);
    }
    if (vertexFormat.hasTangents()) {
        igSmartPointer<igVec3fList> list(Gap::Math::igVec3fList::_instantiateFromPool(getMemoryPool()));
        ((Gap::Core::igTDataList<igVec3f> *)list.p)->setCount(vertexCount);
        recreateVertexData(vertexData, getMemoryPool());
        setVertexDataList(vertexData, list);
        vertexData->_componentType = IG_VERTEX_COMPONENT_TANGENT;
        array->getObjectList()->append((igObject *)vertexData.p);
    }
    return vertexCount;
}

void igVertexArray2Helper::setUsageFlags(unsigned int flags)
{
    igVertexStream::IG_VERTEX_ACCESS_MODE accessMode = igVertexStream::IG_VERTEX_ACCESS_READ_WRITE;
    if (flags & IG_GFX_USAGE_WRITE_ONLY) {
        accessMode = igVertexStream::IG_VERTEX_ACCESS_WRITE;
    }
    igVertexArray2 *vertexArray = _vertexArray;
    if (vertexArray == 0) {
        return;
    }
    if (vertexArray->_vertexStream != 0) {
        vertexArray->_vertexStream->setAccessMode(accessMode);
        return;
    }
    igSmartPointer<igVertexStream> stream(igVertexStream::_instantiateFromPool(getMemoryPool()));
    if (stream != 0) {
        stream->setAccessMode(accessMode);
        _vertexArray->setVertexStream(stream);
    }
}

unsigned int igVertexArray2Helper::getUsageFlags() const
{
    unsigned int usageFlags = 0;
    igVertexArray2 *vertexArray = _vertexArray;
    if (vertexArray != 0) {
        igVertexStream *stream = vertexArray->_vertexStream;
        if (stream != 0 && stream->getAccessMode() == igVertexStream::IG_VERTEX_ACCESS_WRITE) {
            usageFlags = IG_GFX_USAGE_WRITE_ONLY;
        }
    }
    return usageFlags;
}

void igVertexArray2Helper::setPosition(unsigned int idx, const igVec3f &pos)
{
    Gap::Core::igTDataList<igVec3f> *list = (Gap::Core::igTDataList<igVec3f> *)dw4_cast_or_null((char *)_vertexArray->findVertexData(IG_VERTEX_COMPONENT_POSITION, 0)->_data.p, &g_igVec3fList_metaObject);
    list->set(idx, pos);
}

void igVertexArray2Helper::getPosition(unsigned int idx, igVec3f &pos) const
{
    Gap::Core::igTDataList<igVec3f> *list = (Gap::Core::igTDataList<igVec3f> *)dw4_cast_or_null((char *)_vertexArray->findVertexData(IG_VERTEX_COMPONENT_POSITION, 0)->_data.p, &g_igVec3fList_metaObject);
    pos = list->get(idx);
}

const igVec3f * igVertexArray2Helper::getPosition(unsigned int idx) const
{
    Gap::Core::igTDataList<igVec3f> *list = (Gap::Core::igTDataList<igVec3f> *)dw4_cast_or_null((char *)_vertexArray->findVertexData(IG_VERTEX_COMPONENT_POSITION, 0)->_data.p, &g_igVec3fList_metaObject);
    return &list->get(idx);
}

void igVertexArray2Helper::setNormal(unsigned int idx, const igVec3f &normal)
{
    Gap::Core::igTDataList<igVec3f> *list = (Gap::Core::igTDataList<igVec3f> *)dw4_cast_or_null((char *)_vertexArray->findVertexData(IG_VERTEX_COMPONENT_NORMAL, 0)->_data.p, &g_igVec3fList_metaObject);
    list->set(idx, normal);
}

void igVertexArray2Helper::getNormal(unsigned int idx, igVec3f &normal) const
{
    Gap::Core::igTDataList<igVec3f> *list = (Gap::Core::igTDataList<igVec3f> *)dw4_cast_or_null((char *)_vertexArray->findVertexData(IG_VERTEX_COMPONENT_NORMAL, 0)->_data.p, &g_igVec3fList_metaObject);
    normal = list->get(idx);
}

const igVec3f * igVertexArray2Helper::getNormal(unsigned int idx) const
{
    Gap::Core::igTDataList<igVec3f> *list = (Gap::Core::igTDataList<igVec3f> *)dw4_cast_or_null((char *)_vertexArray->findVertexData(IG_VERTEX_COMPONENT_NORMAL, 0)->_data.p, &g_igVec3fList_metaObject);
    return &list->get(idx);
}

void igVertexArray2Helper::setBinormal(unsigned int idx, const igVec3f &binormal)
{
    Gap::Core::igTDataList<igVec3f> *list = (Gap::Core::igTDataList<igVec3f> *)dw4_cast_or_null((char *)_vertexArray->findVertexData(IG_VERTEX_COMPONENT_BINORMAL, 0)->_data.p, &g_igVec3fList_metaObject);
    list->set(idx, binormal);
}

void igVertexArray2Helper::getBinormal(unsigned int idx, igVec3f &binormal) const
{
    Gap::Core::igTDataList<igVec3f> *list = (Gap::Core::igTDataList<igVec3f> *)dw4_cast_or_null((char *)_vertexArray->findVertexData(IG_VERTEX_COMPONENT_BINORMAL, 0)->_data.p, &g_igVec3fList_metaObject);
    binormal = list->get(idx);
}

const igVec3f * igVertexArray2Helper::getBinormal(unsigned int idx) const
{
    Gap::Core::igTDataList<igVec3f> *list = (Gap::Core::igTDataList<igVec3f> *)dw4_cast_or_null((char *)_vertexArray->findVertexData(IG_VERTEX_COMPONENT_BINORMAL, 0)->_data.p, &g_igVec3fList_metaObject);
    return &list->get(idx);
}

void igVertexArray2Helper::setTangent(unsigned int idx, const igVec3f &tangent)
{
    Gap::Core::igTDataList<igVec3f> *list = (Gap::Core::igTDataList<igVec3f> *)dw4_cast_or_null((char *)_vertexArray->findVertexData(IG_VERTEX_COMPONENT_TANGENT, 0)->_data.p, &g_igVec3fList_metaObject);
    list->set(idx, tangent);
}


void igVertexArray2Helper::getTangent(unsigned int idx, igVec3f &tangent) const
{
    Gap::Core::igTDataList<igVec3f> *list = (Gap::Core::igTDataList<igVec3f> *)dw4_cast_or_null((char *)_vertexArray->findVertexData(IG_VERTEX_COMPONENT_TANGENT, 0)->_data.p, &g_igVec3fList_metaObject);
    tangent = list->get(idx);
}

const igVec3f * igVertexArray2Helper::getTangent(unsigned int idx) const
{
    Gap::Core::igTDataList<igVec3f> *list = (Gap::Core::igTDataList<igVec3f> *)dw4_cast_or_null((char *)_vertexArray->findVertexData(IG_VERTEX_COMPONENT_TANGENT, 0)->_data.p, &g_igVec3fList_metaObject);
    return &list->get(idx);
}

void igVertexArray2Helper::setColor(unsigned int idx, unsigned int abgr)
{
    Gap::Gfx::igVertexData *vertexData = _vertexArray->findVertexData(IG_VERTEX_COMPONENT_COLOR, 0);
    if (Gap::Core::igUnsignedIntList::getClassMeta() == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        ((Gap::Core::igUnsignedIntList *)vertexData->_data.p)->set(idx, abgr);
    } else if (Gap::Math::igVec4ucList::getClassMeta() == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        ((Gap::Core::igTDataList<igVec4uc> *)vertexData->_data.p)->set(idx, *(igVec4uc *)&abgr);
    }
}

void igVertexArray2Helper::setColor(unsigned int idx, const igVec4f &rgba)
{
    Gap::Gfx::igVertexData *vertexData = _vertexArray->findVertexData(IG_VERTEX_COMPONENT_COLOR, 0);
    if (Gap::Core::igUnsignedIntList::getClassMeta() == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        Gap::Core::igUnsignedIntList *list = (Gap::Core::igUnsignedIntList *)vertexData->_data.p;
        list->set(idx, rgba.packColor());
    } else if (Gap::Math::igVec4ucList::getClassMeta() == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        Gap::Core::igTDataList<igVec4uc> *list = (Gap::Core::igTDataList<igVec4uc> *)vertexData->_data.p;
        unsigned int abgr = rgba.packColor();
        list->set(idx, *(igVec4uc *)&abgr);
    }
}

unsigned int igVertexArray2Helper::getColor(unsigned int idx) const
{
    Gap::Gfx::igVertexData *vertexData = _vertexArray->findVertexData(IG_VERTEX_COMPONENT_COLOR, 0);
    if (Gap::Core::igUnsignedIntList::getClassMeta() == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        return ((Gap::Core::igUnsignedIntList *)vertexData->_data.p)->get(idx);
    }
    if (Gap::Math::igVec4ucList::getClassMeta() == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        return *(unsigned int *)&((Gap::Core::igTDataList<igVec4uc> *)vertexData->_data.p)->get(idx);
    }
    return 0;
}

void igVertexArray2Helper::getColor(unsigned int idx, igVec4f &rgba) const
{
    Gap::Gfx::igVertexData *vertexData = _vertexArray->findVertexData(IG_VERTEX_COMPONENT_COLOR, 0);
    if (Gap::Core::igUnsignedIntList::getClassMeta() == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        rgba.unpackColor(IG_MATH_COLORSPACE_FORMAT_RGBA, ((Gap::Core::igUnsignedIntList *)vertexData->_data.p)->get(idx));
        return;
    }
    if (Gap::Math::igVec4ucList::getClassMeta() == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        rgba.unpackColor(IG_MATH_COLORSPACE_FORMAT_RGBA, *(unsigned int *)&((Gap::Core::igTDataList<igVec4uc> *)vertexData->_data.p)->get(idx));
    }
}

void igVertexArray2Helper::setWeight(unsigned int which, unsigned int idx, float weight)
{
    Gap::Gfx::igVertexData *vertexData = _vertexArray->findVertexData(IG_VERTEX_COMPONENT_WEIGHT, 0);
    if (Gap::Core::igFloatList::getClassMeta() == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        Gap::Core::igFloatList *list = (Gap::Core::igFloatList *)vertexData->_data.p;
        list->set(which + idx * vertexData->_componentSize, weight);
    }
    else if (Gap::Math::igVec2fList::getClassMeta() == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        Gap::Core::igTDataList<igVec2f> *list = (Gap::Core::igTDataList<igVec2f> *)vertexData->_data.p;
        igVec2f vec = list->get(idx);
        vec[which] = weight;
        list->set(idx, vec);
    }
    else if (Gap::Math::igVec3fList::getClassMeta() == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        Gap::Core::igTDataList<igVec3f> *list = (Gap::Core::igTDataList<igVec3f> *)vertexData->_data.p;
        igVec3f vec = list->get(idx);
        vec[which] = weight;
        list->set(idx, vec);
    }
    else if (g_igVec4fList_metaObject == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        Gap::Core::igTDataList<igVec4f> *list = (Gap::Core::igTDataList<igVec4f> *)vertexData->_data.p;
        igVec4f vec = list->get(idx);
        vec[which] = weight;
        list->set(idx, vec);
    }
}

float igVertexArray2Helper::getWeight(unsigned int which, unsigned int idx) const
{
    Gap::Gfx::igVertexData *vertexData = _vertexArray->findVertexData(IG_VERTEX_COMPONENT_WEIGHT, 0);
    if (Gap::Core::igFloatList::getClassMeta() == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        return ((Gap::Core::igFloatList *)vertexData->_data.p)->get(which + idx * vertexData->_componentSize);
    }
    if (Gap::Math::igVec2fList::getClassMeta() == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        igVec2f vec = ((Gap::Core::igTDataList<igVec2f> *)vertexData->_data.p)->get(idx);
        return vec[which];
    }
    if (Gap::Math::igVec3fList::getClassMeta() == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        igVec3f vec = ((Gap::Core::igTDataList<igVec3f> *)vertexData->_data.p)->get(idx);
        return vec[which];
    }
    if (g_igVec4fList_metaObject == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        igVec4f vec = ((Gap::Core::igTDataList<igVec4f> *)vertexData->_data.p)->get(idx);
        return vec[which];
    }
    return 0.0f;
}

void igVertexArray2Helper::setBlendMatrixIndex(unsigned int which, unsigned int vertexIndex, unsigned char matrixIndex)
{
    Gap::Gfx::igVertexData *vertexData = _vertexArray->findVertexData(IG_VERTEX_COMPONENT_INDEX, 0);
    if (Gap::Core::igUnsignedCharList::getClassMeta() == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        Gap::Core::igUnsignedCharList *list = (Gap::Core::igUnsignedCharList *)vertexData->_data.p;
        list->set(which + vertexIndex * vertexData->_componentSize, matrixIndex);
    } else if (g_igVec3ucList_metaObject == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        Gap::Core::igTDataList<igVec3uc> *list = (Gap::Core::igTDataList<igVec3uc> *)vertexData->_data.p;
        igVec3uc vec = list->get(vertexIndex);
        vec[which] = matrixIndex;
        list->set(vertexIndex, vec);
    } else if (Gap::Math::igVec4ucList::getClassMeta() == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        Gap::Core::igTDataList<igVec4uc> *list = (Gap::Core::igTDataList<igVec4uc> *)vertexData->_data.p;
        igVec4uc vec = list->get(vertexIndex);
        vec[which] = matrixIndex;
        list->set(vertexIndex, vec);
    }
}

unsigned char igVertexArray2Helper::getBlendMatrixIndex(unsigned int which, unsigned int idx) const
{
    Gap::Gfx::igVertexData *vertexData = _vertexArray->findVertexData(IG_VERTEX_COMPONENT_INDEX, 0);
    if (Gap::Core::igUnsignedCharList::getClassMeta() == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        return ((Gap::Core::igUnsignedCharList *)vertexData->_data.p)->get(which + idx * vertexData->_componentSize);
    }
    if (g_igVec3ucList_metaObject == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        igVec3uc vec = ((Gap::Core::igTDataList<igVec3uc> *)vertexData->_data.p)->get(idx);
        return vec[which];
    }
    if (Gap::Math::igVec4ucList::getClassMeta() == ((Gap::Core::igObject *)vertexData->_data)->getMeta()) {
        igVec4uc vec = ((Gap::Core::igTDataList<igVec4uc> *)vertexData->_data.p)->get(idx);
        return vec[which];
    }
    return 0;
}

void igVertexArray2Helper::setTextureCoord(unsigned int which, unsigned int idx, const igVec2f &coord)
{
    Gap::Core::igTDataList<igVec2f> *list = (Gap::Core::igTDataList<igVec2f> *)dw4_cast_or_null<Gap::Math::igVec2fList>((Gap::Core::igObject *)_vertexArray->findVertexData(IG_VERTEX_COMPONENT_TEXCOORD, which)->_data);
    list->set(idx, coord);
}

void igVertexArray2Helper::getTextureCoord(unsigned int which, unsigned int idx, igVec2f &coord) const
{
    Gap::Core::igTDataList<igVec2f> *list = (Gap::Core::igTDataList<igVec2f> *)dw4_cast_or_null<Gap::Math::igVec2fList>((Gap::Core::igObject *)_vertexArray->findVertexData(IG_VERTEX_COMPONENT_TEXCOORD, which)->_data);
    coord = list->get(idx);
}

const igVec2f * igVertexArray2Helper::getTextureCoord(unsigned int which, unsigned int idx) const
{
    Gap::Core::igTDataList<igVec2f> *list = (Gap::Core::igTDataList<igVec2f> *)dw4_cast_or_null<Gap::Math::igVec2fList>((Gap::Core::igObject *)_vertexArray->findVertexData(IG_VERTEX_COMPONENT_TEXCOORD, which)->_data);
    return &list->get(idx);
}

void igVertexArray2Helper::setPointSpriteSize(unsigned int idx, float size)
{
    Gap::Core::igObject *data = (Gap::Core::igObject *)_vertexArray->findVertexData(IG_VERTEX_COMPONENT_SIZE, 0)->_data;
    Gap::Core::igFloatList *list;
    if (data != 0 && data->isOfType(Gap::Core::igFloatList::getClassMeta()) != 0) {
        list = (Gap::Core::igFloatList *)data;
    } else {
        list = 0;
    }
    list->set(idx, size);
}

float igVertexArray2Helper::getPointSpriteSize(unsigned int idx) const
{
    Gap::Core::igObject *data = (Gap::Core::igObject *)_vertexArray->findVertexData(IG_VERTEX_COMPONENT_SIZE, 0)->_data;
    Gap::Core::igFloatList *list;
    if (data != 0 && data->isOfType(Gap::Core::igFloatList::getClassMeta()) != 0) {
        list = (Gap::Core::igFloatList *)data;
    } else {
        list = 0;
    }
    return list->get(idx);
}

void igVertexArray2Helper::setPointSpriteSize(unsigned int idx, igVec2f &size)
{
    Gap::Core::igTDataList<igVec2f> *list = (Gap::Core::igTDataList<igVec2f> *)dw4_cast_or_null<Gap::Math::igVec2fList>((Gap::Core::igObject *)_vertexArray->findVertexData(IG_VERTEX_COMPONENT_SIZE, 0)->_data);
    list->set(idx, size);
}

void igVertexArray2Helper::getPointSpriteSize(unsigned int idx, igVec2f &size) const
{
    Gap::Core::igTDataList<igVec2f> *list = (Gap::Core::igTDataList<igVec2f> *)dw4_cast_or_null<Gap::Math::igVec2fList>((Gap::Core::igObject *)_vertexArray->findVertexData(IG_VERTEX_COMPONENT_SIZE, 0)->_data);
    size = list->get(idx);
}

unsigned int igVertexArray2Helper::getWeightCount()
{
    return getWeightCount(_vertexArray->findVertexData(IG_VERTEX_COMPONENT_WEIGHT, 0));
}

unsigned int igVertexArray2Helper::getIndexCount()
{
    return getIndexCount(_vertexArray->findVertexData(IG_VERTEX_COMPONENT_INDEX, 0));
}

void igVertexArray2Helper::copyVertex(const unsigned int destIndex, const igVertexArray *sourceVertexArray, const unsigned int sourceIndex, const igVertexFormat &fieldMask)
{
    if (fieldMask.hasPositions()) {
        setPosition(destIndex, *sourceVertexArray->getPosition(sourceIndex));
    }
    if (fieldMask.hasNormals()) {
        setNormal(destIndex, *sourceVertexArray->getNormal(sourceIndex));
    }
    if (fieldMask.hasBinormals()) {
        setBinormal(destIndex, *sourceVertexArray->getBinormal(sourceIndex));
    }
    if (fieldMask.hasTangents()) {
        setTangent(destIndex, *sourceVertexArray->getTangent(sourceIndex));
    }
    if (fieldMask.hasVertexColors()) {
        setColor(destIndex, sourceVertexArray->getColor(sourceIndex));
    }
    /* matching construct: retail zero-extends each count a second time where it uses it (as in
     * igVertexArray2::configure) */
    unsigned int i;
    unsigned char count = fieldMask.getBlendWeightCount();
    if (count != 0) {
        for (i = 0; i < (count & 0xFF); i++) {
            setWeight(i, destIndex, sourceVertexArray->getWeight(i, sourceIndex));
        }
    }
    count = fieldMask.getBlendIndexCount();
    if (count != 0) {
        for (i = 0; i < (count & 0xFF); i++) {
            unsigned char matrixIndex = sourceVertexArray->getBlendMatrixIndex(i, sourceIndex);
            setBlendMatrixIndex(i, destIndex, matrixIndex);
        }
    }
    count = fieldMask.getPointSpriteCoordCount();
    if (count != 0) {
        if ((count & 0xFF) == 1) {
            setPointSpriteSize(destIndex, sourceVertexArray->getPointSpriteSize(sourceIndex));
        } else if ((count & 0xFF) == 2) {
            igVec2f size;
            sourceVertexArray->getPointSpriteSize(sourceIndex, size);
            setPointSpriteSize(destIndex, size);
        }
    }
    count = fieldMask.getTextureCoordCount();
    if (count != 0) {
        for (i = 0; i < (count & 0xFF); i++) {
            setTextureCoord(i, destIndex, *sourceVertexArray->getTextureCoord(i, sourceIndex));
        }
    }
}

unsigned int igVertexArray2Helper::reconfigure(const igVertexFormat &vertexFormat, unsigned int vertexCount, unsigned int usageFlags, igVisualContext *context)
{
    return 0;
}

void igVertexArray2Helper::getVertexFormat(igVertexFormat *vertexFormat)
{
    Gap::Gfx::igVertexData *positions = _vertexArray->findVertexData(IG_VERTEX_COMPONENT_POSITION, 0);
    Gap::Gfx::igVertexData *normals = _vertexArray->findVertexData(IG_VERTEX_COMPONENT_NORMAL, 0);
    Gap::Gfx::igVertexData *colors = _vertexArray->findVertexData(IG_VERTEX_COMPONENT_COLOR, 0);
    Gap::Gfx::igVertexData *weights = _vertexArray->findVertexData(IG_VERTEX_COMPONENT_WEIGHT, 0);
    Gap::Gfx::igVertexData *indices = _vertexArray->findVertexData(IG_VERTEX_COMPONENT_INDEX, 0);
    Gap::Gfx::igVertexData *tangents = _vertexArray->findVertexData(IG_VERTEX_COMPONENT_TANGENT, 0);
    Gap::Gfx::igVertexData *binormals = _vertexArray->findVertexData(IG_VERTEX_COMPONENT_BINORMAL, 0);
    Gap::Gfx::igVertexData *sizes = _vertexArray->findVertexData(IG_VERTEX_COMPONENT_SIZE, 0);
    if (positions != 0) {
        vertexFormat->setHasPositions(true);
    }
    if (normals != 0) {
        vertexFormat->setHasNormals(true);
    }
    if (colors != 0) {
        vertexFormat->setHasVertexColors(true);
    }
    if (weights != 0) {
        vertexFormat->setBlendWeightCount(getWeightCount());
    }
    if (indices != 0) {
        vertexFormat->setBlendIndexCount(getIndexCount());
    }
    if (tangents != 0) {
        vertexFormat->setHasTangents(true);
    }
    if (binormals != 0) {
        vertexFormat->setHasBinormals(true);
    }
    if (sizes != 0) {
        Gap::Core::igObject *data = (Gap::Core::igObject *)sizes->_data;
        Gap::Core::igFloatList *list;
        if (data != 0 && data->isOfType(Gap::Core::igFloatList::getClassMeta()) != 0) {
            list = (Gap::Core::igFloatList *)data;
        } else {
            list = 0;
        }
        vertexFormat->setPointSpriteCoordCount(list != 0 ? 1 : 2);
    }
    unsigned int textureCoordCount = 0;
    while (_vertexArray->findVertexData(IG_VERTEX_COMPONENT_TEXCOORD, textureCoordCount) != 0) {
        textureCoordCount++;
    }
    vertexFormat->setTextureCoordCount(textureCoordCount);
}

unsigned int igVertexArray2Helper::getWeightCount(Gap::Gfx::igVertexData *weightVertexData)
{
    if (Gap::Core::igFloatList::getClassMeta() == ((Gap::Core::igObject *)weightVertexData->_data)->getMeta() ||
        Gap::Core::igCharList::getClassMeta() == ((Gap::Core::igObject *)weightVertexData->_data)->getMeta() ||
        Gap::Core::igUnsignedCharList::getClassMeta() == ((Gap::Core::igObject *)weightVertexData->_data)->getMeta() ||
        Gap::Core::igShortList::getClassMeta() == ((Gap::Core::igObject *)weightVertexData->_data)->getMeta() ||
        Gap::Core::igUnsignedShortList::getClassMeta() == ((Gap::Core::igObject *)weightVertexData->_data)->getMeta()) {
        return weightVertexData->_componentSize;
    }
    if (Gap::Math::igVec2fList::getClassMeta() == ((Gap::Core::igObject *)weightVertexData->_data)->getMeta()) {
        return 2;
    }
    if (Gap::Math::igVec3fList::getClassMeta() == ((Gap::Core::igObject *)weightVertexData->_data)->getMeta()) {
        return 3;
    }
    if (g_igVec4fList_metaObject == ((Gap::Core::igObject *)weightVertexData->_data)->getMeta()) {
        return 4;
    }
    return 0;
}

unsigned int igVertexArray2Helper::getIndexCount(const Gap::Gfx::igVertexData *indexVertexData)
{
    if (Gap::Core::igUnsignedCharList::getClassMeta() == ((Gap::Core::igObject *)indexVertexData->_data)->getMeta()) {
        return indexVertexData->_componentSize;
    }
    if (g_igVec3ucList_metaObject == ((Gap::Core::igObject *)indexVertexData->_data)->getMeta()) {
        return 3;
    }
    if (Gap::Math::igVec4ucList::getClassMeta() == ((Gap::Core::igObject *)indexVertexData->_data)->getMeta()) {
        return 4;
    }
    return 0;
}

void igVertexArray2Helper::getMinValue(IG_VERTEX_COMPONENT_TYPE type, float &minNum, int index)
{
    Gap::Gfx::igVertexData *vertexData = _vertexArray->findVertexData(type, index);
    Gap::Core::igFloatList *scalars;
    Gap::Core::igTDataList<igVec2f> *pairs;
    Gap::Core::igTDataList<igVec3f> *triples;
    Gap::Core::igTDataList<igVec4f> *quads;
    Gap::Core::igObject *list;
    int i;
    int count;
    /* matching construct: hand sweep — function-scope x, y, z here and block-local accumulators in the pair (case 4)
     * and quad blocks set the float register order */
    float x, y, z;

    minNum = 1e23f;
    list = (Gap::Core::igObject *)vertexData->_data;
    if (list != 0 && list->isOfType(Gap::Core::igFloatList::getClassMeta()) != 0) {
        scalars = (Gap::Core::igFloatList *)list;
    } else {
        scalars = 0;
    }
    list = (Gap::Core::igObject *)vertexData->_data;
    if (list != 0 && list->isOfType(Gap::Math::igVec2fList::getClassMeta()) != 0) {
        pairs = (Gap::Core::igTDataList<igVec2f> *)list;
    } else {
        pairs = 0;
    }
    list = (Gap::Core::igObject *)vertexData->_data;
    if (list != 0 && list->isOfType(Gap::Math::igVec3fList::getClassMeta()) != 0) {
        triples = (Gap::Core::igTDataList<igVec3f> *)list;
    } else {
        triples = 0;
    }
    list = (Gap::Core::igObject *)vertexData->_data;
    if (list != 0 && list->isOfType(g_igVec4fList_metaObject) != 0) {
        quads = (Gap::Core::igTDataList<igVec4f> *)list;
    } else {
        quads = 0;
    }
    switch (type) {
    case IG_VERTEX_COMPONENT_POSITION:
    case IG_VERTEX_COMPONENT_NORMAL:
    case IG_VERTEX_COMPONENT_BINORMAL:
    case IG_VERTEX_COMPONENT_TANGENT:
        if (triples != 0) {
            x = 1e23f; y = 1e23f; z = 1e23f;
            count = ((Gap::Core::igDataList *)vertexData->_data)->_count;
            for (i = 0; i < count; i++) {
                igVec3f &vec = triples->get(i);
                if (x > vec[0]) x = vec[0];
                if (y > vec[1]) y = vec[1];
                if (z > vec[2]) z = vec[2];
            }
            minNum = (x < y) ? x : y;
            minNum = (minNum < z) ? minNum : z;
        }
        break;
    case IG_VERTEX_COMPONENT_TEXCOORD:
        if (pairs != 0) {
            float x = 1e23f, y = 1e23f;
            count = ((Gap::Core::igDataList *)vertexData->_data)->_count;
            for (i = 0; i < count; i++) {
                igVec2f &vec = pairs->get(i);
                if (x > vec[0]) x = vec[0];
                if (y > vec[1]) y = vec[1];
            }
            minNum = (x < y) ? x : y;
        }
        break;
    case IG_VERTEX_COMPONENT_WEIGHT:
    case IG_VERTEX_COMPONENT_SIZE:
        if (scalars != 0) {
            float m = 1e23f;
            count = ((Gap::Core::igDataList *)vertexData->_data)->_count;
            for (i = 0; i < count; i++) {
                m = (m < scalars->get(i)) ? m : scalars->get(i);
            }
            minNum = m;
        } else if (pairs != 0) {
            x = 1e23f; y = 1e23f;
            count = ((Gap::Core::igDataList *)vertexData->_data)->_count;
            for (i = 0; i < count; i++) {
                igVec2f &vec = pairs->get(i);
                if (x > vec[0]) x = vec[0];
                if (y > vec[1]) y = vec[1];
            }
            minNum = (x < y) ? x : y;
        } else if (triples != 0) {
            x = 1e23f; y = 1e23f; z = 1e23f;
            count = ((Gap::Core::igDataList *)vertexData->_data)->_count;
            for (i = 0; i < count; i++) {
                igVec3f &vec = triples->get(i);
                if (x > vec[0]) x = vec[0];
                if (y > vec[1]) y = vec[1];
                if (z > vec[2]) z = vec[2];
            }
            minNum = (x < y) ? x : y;
            minNum = (minNum < z) ? minNum : z;
        } else if (quads != 0) {
            float x = 1e23f, y = 1e23f, z = 1e23f, w = 1e23f;
            count = ((Gap::Core::igDataList *)vertexData->_data)->_count;
            for (i = 0; i < count; i++) {
                igVec4f &vec = quads->get(i);
                if (x > vec[0]) x = vec[0];
                if (y > vec[1]) y = vec[1];
                if (z > vec[2]) z = vec[2];
                if (w > vec[3]) w = vec[3];
            }
            minNum = (x < y) ? x : y;
            minNum = (minNum < z) ? minNum : z;
            minNum = (minNum < w) ? minNum : w;
        }
        break;
    }
}

void igVertexArray2Helper::getMaxValue(IG_VERTEX_COMPONENT_TYPE type, float &maxNum, int index)
{
    Gap::Gfx::igVertexData *vertexData = _vertexArray->findVertexData(type, index);
    Gap::Core::igFloatList *scalars;
    Gap::Core::igTDataList<igVec2f> *pairs;
    Gap::Core::igTDataList<igVec3f> *triples;
    Gap::Core::igTDataList<igVec4f> *quads;
    Gap::Core::igObject *list;
    int i;
    int count;
    /* matching construct: hand sweep — function-scope x, y, z here and block-local accumulators in the pair (case 4)
     * and quad blocks set the float register order */
    float x, y, z;

    maxNum = -1e23f;
    list = (Gap::Core::igObject *)vertexData->_data;
    if (list != 0 && list->isOfType(Gap::Core::igFloatList::getClassMeta()) != 0) {
        scalars = (Gap::Core::igFloatList *)list;
    } else {
        scalars = 0;
    }
    list = (Gap::Core::igObject *)vertexData->_data;
    if (list != 0 && list->isOfType(Gap::Math::igVec2fList::getClassMeta()) != 0) {
        pairs = (Gap::Core::igTDataList<igVec2f> *)list;
    } else {
        pairs = 0;
    }
    list = (Gap::Core::igObject *)vertexData->_data;
    if (list != 0 && list->isOfType(Gap::Math::igVec3fList::getClassMeta()) != 0) {
        triples = (Gap::Core::igTDataList<igVec3f> *)list;
    } else {
        triples = 0;
    }
    list = (Gap::Core::igObject *)vertexData->_data;
    if (list != 0 && list->isOfType(g_igVec4fList_metaObject) != 0) {
        quads = (Gap::Core::igTDataList<igVec4f> *)list;
    } else {
        quads = 0;
    }
    switch (type) {
    case IG_VERTEX_COMPONENT_POSITION:
    case IG_VERTEX_COMPONENT_NORMAL:
    case IG_VERTEX_COMPONENT_BINORMAL:
    case IG_VERTEX_COMPONENT_TANGENT:
        if (triples != 0) {
            x = -1e23f; y = -1e23f; z = -1e23f;
            count = ((Gap::Core::igDataList *)vertexData->_data)->_count;
            for (i = 0; i < count; i++) {
                igVec3f &vec = triples->get(i);
                if (x < vec[0]) x = vec[0];
                if (y < vec[1]) y = vec[1];
                if (z < vec[2]) z = vec[2];
            }
            maxNum = (x > y) ? x : y;
            maxNum = (maxNum > z) ? maxNum : z;
        }
        break;
    case IG_VERTEX_COMPONENT_TEXCOORD:
        if (pairs != 0) {
            float x = -1e23f, y = -1e23f;
            count = ((Gap::Core::igDataList *)vertexData->_data)->_count;
            for (i = 0; i < count; i++) {
                igVec2f &vec = pairs->get(i);
                if (x < vec[0]) x = vec[0];
                if (y < vec[1]) y = vec[1];
            }
            maxNum = (x > y) ? x : y;
        }
        break;
    case IG_VERTEX_COMPONENT_WEIGHT:
    case IG_VERTEX_COMPONENT_SIZE:
        if (scalars != 0) {
            float m = -1e23f;
            count = ((Gap::Core::igDataList *)vertexData->_data)->_count;
            for (i = 0; i < count; i++) {
                m = (m > scalars->get(i)) ? m : scalars->get(i);
            }
            maxNum = m;
        } else if (pairs != 0) {
            x = -1e23f; y = -1e23f;
            count = ((Gap::Core::igDataList *)vertexData->_data)->_count;
            for (i = 0; i < count; i++) {
                igVec2f &vec = pairs->get(i);
                if (x < vec[0]) x = vec[0];
                if (y < vec[1]) y = vec[1];
            }
            maxNum = (x > y) ? x : y;
        } else if (triples != 0) {
            x = -1e23f; y = -1e23f; z = -1e23f;
            count = ((Gap::Core::igDataList *)vertexData->_data)->_count;
            for (i = 0; i < count; i++) {
                igVec3f &vec = triples->get(i);
                if (x < vec[0]) x = vec[0];
                if (y < vec[1]) y = vec[1];
                if (z < vec[2]) z = vec[2];
            }
            maxNum = (x > y) ? x : y;
            maxNum = (maxNum > z) ? maxNum : z;
        } else if (quads != 0) {
            float x = -1e23f, y = -1e23f, z = -1e23f, w = -1e23f;
            count = ((Gap::Core::igDataList *)vertexData->_data)->_count;
            for (i = 0; i < count; i++) {
                igVec4f &vec = quads->get(i);
                if (x < vec[0]) x = vec[0];
                if (y < vec[1]) y = vec[1];
                if (z < vec[2]) z = vec[2];
                if (w < vec[3]) w = vec[3];
            }
            maxNum = (x > y) ? x : y;
            maxNum = (maxNum > z) ? maxNum : z;
            maxNum = (maxNum > w) ? maxNum : w;
        }
        break;
    }
}
}
}

/* `value` as a fixed-point word with `fractionBits` fraction bits: the integer part shifted up, joined by the
 * mantissa bits below the binary point, read through the float's bit fields (the union is read back through the
 * stack; the exponent bias is subtracted after the join, not inside the condition). */
int igVertexArray2Helper_FloatToFixedPoint(float value, unsigned int fractionBits) {
    union { float f; unsigned u; struct { unsigned mantissa:23; } bits; } word;
    int exponent, power;
    unsigned int pointShift, fraction, fixedFraction, mantissa;
    int integerPart;
    word.f = value;
    exponent = (word.u >> 23) & 0xFF;
    mantissa = word.bits.mantissa;
    if (mantissa != 0 || exponent != 0) {
        mantissa |= 0x800000;
    }
    power = exponent - 0x7F;
    pointShift = 23;
    if (power != 0) {
        pointShift -= power;
    } else {
        pointShift += power;
    }
    fraction = mantissa & ((1 << pointShift) - 1);
    integerPart = (int)word.f;
    if (fractionBits < pointShift) {
        fixedFraction = fraction >> (pointShift - fractionBits);
    } else {
        fixedFraction = fraction << (fractionBits - pointShift);
    }
    return fixedFraction | (integerPart << fractionBits);
}

/* The integer part of a fixed-point word with `fractionBits` fraction bits, as a float. */
float igVertexArray2Helper_FixedPointToFloat(int value, int fractionBits) {
    return (float)(value >> fractionBits);
}

namespace Gap {
namespace Gfx {

/* A fresh, empty list for the quantised values; its creation reference is adopted. */
template <class List> static inline void createQuantizedList(igSmartPointer<List> &holder, AdoptReference)
{
    holder.release();
    holder.p = List::_instantiateFromPool(0);
}

static inline float quantizeMagnitude(float x) { return x < 0.0f ? -x : x; }

/* One component of a vector list: quantise it, append it to the list being built and keep the largest error
 * that dequantising it back shows. A macro, as an inline function this large keeps its list appends as calls. */
#define QUANTIZE_COMPONENT(value)                                                     \
    {                                                                                 \
        int q;                                                                        \
        float error;                                                                  \
        if (useFixedPoint) {                                                          \
            q = igVertexArray2Helper_FloatToFixedPoint(value, fraction);              \
        } else {                                                                      \
            q = (int)((float)(1 << fraction) * (value + (float)(1 << range)));        \
        }                                                                             \
        if (chars) {                                                                  \
            chars->append(q);                                                         \
        } else if (uchars) {                                                          \
            uchars->append(q);                                                        \
        } else if (shorts) {                                                          \
            shorts->append(q);                                                        \
        } else if (ushorts) {                                                         \
            ushorts->append(q);                                                       \
        }                                                                             \
        if (useFixedPoint) {                                                          \
            error = value - igVertexArray2Helper_FixedPointToFloat(q, fraction);      \
        } else {                                                                      \
            bits.i = q + exponent;                                                    \
            error = value - (bits.f - (float)bias);                                   \
        }                                                                             \
        if (quantizeMagnitude(error) > quantizeMagnitude(maxError)) maxError = error; \
    }

/* Replaces one float vertex-data list (scalar, 2-, 3- or 4-component) by a list of `byteCount`-wide fixed-point
 * values with `fraction` fraction bits, and returns the largest error the quantisation made (-1 when the vertex
 * data does not exist). */
float igVertexArray2Helper::compressVertexData(IG_VERTEX_COMPONENT_TYPE type, int byteCount, bool useFixedPoint, bool isSigned, int fraction, int index)
{
    int i;
    int j;
    Gap::Gfx::igVertexData *vertexData = _vertexArray->findVertexData(type, index);
    Gap::Core::igObject *list;
    Gap::Core::igFloatList *scalars;
    Gap::Core::igTDataList<igVec2f> *pairs;
    Gap::Core::igTDataList<igVec3f> *triples;
    Gap::Core::igTDataList<igVec4f> *quads;
    if (vertexData == 0) {
        return -1.0f;
    }
    list = (Gap::Core::igObject *)vertexData->_data;
    if (list != 0 && list->isOfType(Gap::Core::igFloatList::getClassMeta()) != 0) {
        scalars = (Gap::Core::igFloatList *)list;
    } else {
        scalars = 0;
    }
    list = (Gap::Core::igObject *)vertexData->_data;
    if (list != 0 && list->isOfType(Gap::Math::igVec2fList::getClassMeta()) != 0) {
        pairs = (Gap::Core::igTDataList<igVec2f> *)list;
    } else {
        pairs = 0;
    }
    list = (Gap::Core::igObject *)vertexData->_data;
    if (list != 0 && list->isOfType(Gap::Math::igVec3fList::getClassMeta()) != 0) {
        triples = (Gap::Core::igTDataList<igVec3f> *)list;
    } else {
        triples = 0;
    }
    list = (Gap::Core::igObject *)vertexData->_data;
    if (list != 0 && list->isOfType(g_igVec4fList_metaObject) != 0) {
        quads = (Gap::Core::igTDataList<igVec4f> *)list;
    } else {
        quads = 0;
    }

    /* The float a quantised value stands for: its bits go into a float with a fixed exponent, and the bias that
     * exponent adds is taken off again. */
    union { int i; float f; } bits;
    float maxError = 0.0f;
    igSmartPointer<Gap::Core::igCharList> chars(0, kRetainReference);
    igSmartPointer<Gap::Core::igUnsignedCharList> uchars(0, kRetainReference);
    igSmartPointer<Gap::Core::igShortList> shorts(0, kRetainReference);
    igSmartPointer<Gap::Core::igUnsignedShortList> ushorts(0, kRetainReference);
    if (byteCount == 1 && isSigned) {
        createQuantizedList(chars, AdoptReference());
    } else if (byteCount == 1 && !isSigned) {
        createQuantizedList(uchars, AdoptReference());
    } else if (byteCount == 2 && isSigned) {
        createQuantizedList(shorts, AdoptReference());
    } else if (byteCount == 2 && !isSigned) {
        createQuantizedList(ushorts, AdoptReference());
    }
    if (byteCount * 8 < fraction + isSigned) {
        fraction = 2;
    }
    int range = byteCount * 8 - (int)isSigned - fraction;
    int exponent = (150 - fraction) << 23;
    unsigned int bias = (1 << (23 - fraction)) + (isSigned ? 1 << range : 0);

    if (scalars) {
        for (i = 0; i < scalars->getCount(); i++) {
            float value = scalars->get(i);
            int q;
            float error;
            if (useFixedPoint) {
                q = igVertexArray2Helper_FloatToFixedPoint(value, fraction);
            } else {
                q = (int)((float)(1 << fraction) * (value + (float)(1 << range)));
            }
            if (chars) {
                chars->append(q);
            } else if (uchars) {
                uchars->append(q);
                q &= 0xFF;
            } else if (shorts) {
                shorts->append(q);
            } else if (ushorts) {
                ushorts->append(q);
                q &= 0xFFFF;
            }
            if (useFixedPoint) {
                error = value - igVertexArray2Helper_FixedPointToFloat(q, fraction);
            } else {
                bits.i = q + exponent;
                error = value - (bits.f - (float)bias);
            }
            if (quantizeMagnitude(error) > quantizeMagnitude(maxError)) maxError = error;
        }
    } else if (pairs) {
        for (i = 0; i < pairs->getCount(); i++) {
            for (j = 0; j < 2; j++) {
                float value = pairs->get(i)[j];
                QUANTIZE_COMPONENT(value)
            }
        }
        vertexData->_componentSize = 2;
    } else if (triples) {
        for (i = 0; i < triples->getCount(); i++) {
            for (j = 0; j < 3; j++) {
                float value = triples->get(i)[j];
                QUANTIZE_COMPONENT(value)
            }
        }
        vertexData->_componentSize = 3;
    } else if (quads) {
        for (i = 0; i < quads->getCount(); i++) {
            for (j = 0; j < 4; j++) {
                float value = quads->get(i)[j];
                QUANTIZE_COMPONENT(value)
            }
        }
        vertexData->_componentSize = 4;
    }

    if (chars) {
        setVertexDataList(vertexData, chars);
    } else if (uchars) {
        setVertexDataList(vertexData, uchars);
    } else if (shorts) {
        setVertexDataList(vertexData, shorts);
    } else if (ushorts) {
        setVertexDataList(vertexData, ushorts);
    }
    vertexData->_componentFraction = fraction;
    return maxError;
}
}
}

int *igVertexArray2_GetPositionListMetas(void) {
    static int listMetaObjects[5] = { (int)Gap::Math::igVec3fList::getClassMeta(), (int)Gap::Core::igCharList::getClassMeta(), (int)Gap::Core::igUnsignedCharList::getClassMeta(), (int)Gap::Core::igShortList::getClassMeta(), (int)Gap::Core::igUnsignedShortList::getClassMeta() };
    return listMetaObjects;
}

int *igVertexArray2_GetColorListMetas(void) {
    static int listMetaObjects[2] = { (int)Gap::Core::igUnsignedIntList::getClassMeta(), (int)Gap::Math::igVec4ucList::getClassMeta() };
    return listMetaObjects;
}

int *igVertexArray2_GetNormalListMetas(void) {
    static int listMetaObjects[5] = { (int)Gap::Math::igVec3fList::getClassMeta(), (int)Gap::Core::igCharList::getClassMeta(), (int)Gap::Core::igUnsignedCharList::getClassMeta(), (int)Gap::Core::igShortList::getClassMeta(), (int)Gap::Core::igUnsignedShortList::getClassMeta() };
    return listMetaObjects;
}

int *igVertexArray2_GetTexCoordListMetas(void) {
    static int listMetaObjects[5] = { (int)Gap::Math::igVec2fList::getClassMeta(), (int)Gap::Core::igCharList::getClassMeta(), (int)Gap::Core::igUnsignedCharList::getClassMeta(), (int)Gap::Core::igShortList::getClassMeta(), (int)Gap::Core::igUnsignedShortList::getClassMeta() };
    return listMetaObjects;
}

int *igVertexArray2_GetWeightListMetas(void) {
    static int listMetaObjects[8] = { (int)Gap::Core::igFloatList::getClassMeta(), (int)Gap::Math::igVec2fList::getClassMeta(), (int)Gap::Math::igVec3fList::getClassMeta(), (int)g_igVec4fList_metaObject, (int)Gap::Core::igCharList::getClassMeta(), (int)Gap::Core::igUnsignedCharList::getClassMeta(), (int)Gap::Core::igShortList::getClassMeta(), (int)Gap::Core::igUnsignedShortList::getClassMeta() };
    return listMetaObjects;
}

int *igVertexArray2_GetIndexListMetas(void) {
    static int listMetaObjects[3] = { (int)Gap::Core::igUnsignedCharList::getClassMeta(), (int)g_igVec3ucList_metaObject, (int)Gap::Math::igVec4ucList::getClassMeta() };
    return listMetaObjects;
}

int *igVertexArray2_GetBinormalListMetas(void) {
    static int listMetaObjects[1] = { (int)Gap::Math::igVec3fList::getClassMeta() };
    return listMetaObjects;
}

int *igVertexArray2_GetTangentListMetas(void) {
    static int listMetaObjects[1] = { (int)Gap::Math::igVec3fList::getClassMeta() };
    return listMetaObjects;
}

int *igVertexArray2_GetSizeListMetas(void) {
    static int listMetaObjects[6] = { (int)Gap::Core::igFloatList::getClassMeta(), (int)Gap::Math::igVec2fList::getClassMeta(), (int)Gap::Core::igCharList::getClassMeta(), (int)Gap::Core::igUnsignedCharList::getClassMeta(), (int)Gap::Core::igShortList::getClassMeta(), (int)Gap::Core::igUnsignedShortList::getClassMeta() };
    return listMetaObjects;
}

int *igVertexArray2_GetCustomListMetas(void) {
    return g_customListMetaObjects;
}

namespace Gap {
namespace Gfx {

bool igVertexArray2::isVertexDataSupported(const Gap::Gfx::igVertexData *vertexData) const
{
    int *metas = 0;
    int meta;
    switch (vertexData->_componentType) {
    case IG_VERTEX_COMPONENT_POSITION: metas = igVertexArray2_GetPositionListMetas(); break;
    case IG_VERTEX_COMPONENT_COLOR: metas = igVertexArray2_GetColorListMetas(); break;
    case IG_VERTEX_COMPONENT_NORMAL: metas = igVertexArray2_GetNormalListMetas(); break;
    case IG_VERTEX_COMPONENT_TEXCOORD: metas = igVertexArray2_GetTexCoordListMetas(); break;
    case IG_VERTEX_COMPONENT_WEIGHT: metas = igVertexArray2_GetWeightListMetas(); break;
    case IG_VERTEX_COMPONENT_INDEX: metas = igVertexArray2_GetIndexListMetas(); break;
    case IG_VERTEX_COMPONENT_BINORMAL: metas = igVertexArray2_GetBinormalListMetas(); break;
    case IG_VERTEX_COMPONENT_TANGENT: metas = igVertexArray2_GetTangentListMetas(); break;
    case IG_VERTEX_COMPONENT_SIZE: metas = igVertexArray2_GetSizeListMetas(); break;
    case IG_VERTEX_COMPONENT_CUSTOM: metas = igVertexArray2_GetCustomListMetas(); break;
    }
    while ((meta = *metas) != 0) {
        if (meta == (int)((igDataList *)vertexData->_data)->getMeta()) {
            return true;
        }
        metas++;
    }
    return false;
}
}
}

igVertexFormat igVertexFormat::operator&(const igVertexFormat &vertexFormat) const
{
    igVertexFormat result;
    result._flags = _flags & vertexFormat._flags;
    unsigned char textureCoords = getTextureCoordCount() < vertexFormat.getTextureCoordCount() ? getTextureCoordCount() : vertexFormat.getTextureCoordCount();
    unsigned char weights = getBlendWeightCount() < vertexFormat.getBlendWeightCount() ? getBlendWeightCount() : vertexFormat.getBlendWeightCount();
    unsigned char indices = getBlendIndexCount() < vertexFormat.getBlendIndexCount() ? getBlendIndexCount() : vertexFormat.getBlendIndexCount();
    result.setTextureCoordCount(textureCoords);
    result.setBlendWeightCount(weights);
    result.setBlendIndexCount(indices);
    return result;
}

