/* Whether `data` holds component `type` number `index`; the last parameter is not used. */
static bool matchesComponent(const igVertexData *data, igVertexData::IG_VERTEX_COMPONENT_TYPE type, unsigned int index, int unused) {
    if (type == data->_componentType) {
        if (index == data->_componentIndex) {
            return true;
        }
    }
    return false;
}

/* Whether `data` holds component `type` number `index` with `userID`. */
static bool matchesUserID(const igVertexData *data, igVertexData::IG_VERTEX_COMPONENT_TYPE type, unsigned int index, unsigned int userID) {
    if (type == data->_componentType) {
        if (userID == data->_userID && index == data->_componentIndex) {
            return true;
        }
    }
    return false;
}

namespace Gap {
namespace Gfx {

/* The first vertex data of the list holding component `type` number `index`, or 0. */
igVertexData *igVertexDataList::findVertexData(igVertexData::IG_VERTEX_COMPONENT_TYPE type, unsigned int index) {
    igVertexData *found = 0;
    for (int i = 0; i < _count; i++) {
        igVertexData *item = ((igVertexData **)_data)[i];
        if (matchesComponent(item, type, index, 0)) { found = item; break; }
    }
    return found;
}

/* The first vertex data of the list holding component `type` number `index` with `userID`, or 0. */
igVertexData *igVertexDataList::findVertexDataByUserID(igVertexData::IG_VERTEX_COMPONENT_TYPE type, unsigned int userID, unsigned int index) {
    igVertexData *found = 0;
    for (int i = 0; i < _count; i++) {
        igVertexData *data = ((igVertexData **)_data)[i];
        if (matchesUserID(data, type, index, userID)) { found = data; break; }
    }
    return found;
}

igVertexData *igVertexArray2::findVertexData(igVertexData::IG_VERTEX_COMPONENT_TYPE type, unsigned int index) const
{
    igVertexData *result = 0;
    int count = _objList->getCount();
    for (int i = 0; i < count; i++) {
        igVertexData *data = igVertexData::dynamicCast(_objList->get(i));
        if (type == data->_componentType && index == data->_componentIndex) {
            result = data;
            break;
        }
    }
    return result;
}

void igVertexArray2::buildVertexDataList(igSmartPointer<igVertexDataList> list)
{
    ((igObjectList *)list.p)->setCount(0);
    for (int i = 0; i < _objList->getCount(); i++) {
        igVertexData *data = igVertexData::dynamicCast(_objList->get(i));
        if (data != 0 && isVertexDataSupported(data)) {
            list->append(data);
        }
    }
}

unsigned int igVertexArray2::getCount(unsigned int index) const
{
    igVertexData *data = findVertexData(igVertexData::IG_VERTEX_COMPONENT_POSITION, index);
    if (data != 0) {
        igMetaObject *meta = igVec3fList::getClassMeta();
        if (meta == data->_data->getMeta()) {
            return data->_data->getCount();
        }
        meta = g_igVec4fList_metaObject;
        if (meta == data->_data->getMeta()) {
            return data->_data->getCount();
        }
    }
    return 0;
}

bool igVertexArray2::configure(IG_GFX_DRAW primitive, igIndexArray *indexArray, igPrimLengthArray *primLengthArray, igVisualContext *vc)
{
    igSmartPointer<igVertexArray> array = igVertexArray::_instantiateRefFromPool(getMemoryPool());
    if (array == 0) {
        return false;
    }
    igSmartPointer<igVertexArray2Helper> helper = igVertexArray2Helper::_instantiateRefFromPool(getMemoryPool());
    if (helper == 0) {
        return false;
    }
    helper->setVertexArray(this);
    igVertexFormat format;
    helper->getVertexFormat(&format);
    unsigned int count = getCount(0);
    array->configure(format, count, helper->getUsageFlags(), vc);
    unsigned int j;
    unsigned int i;
    if (format.hasPositions()) {
        for (i = 0; i < count; i++) {
            array->setPosition(i, *helper->getPosition(i));
        }
    }
    if (format.hasNormals()) {
        for (i = 0; i < count; i++) {
            array->setNormal(i, *helper->getNormal(i));
        }
    }
    if (format.hasVertexColors()) {
        for (i = 0; i < count; i++) {
            array->setColor(i, helper->getColor(i));
        }
    }
    if (format.getBlendWeightCount() != 0) {
        for (i = 0; i < count; i++) {
            for (unsigned int j = 0; j < format.getBlendWeightCount(); j++) {
                array->setWeight(j, i, helper->getWeight(j, i));
            }
        }
    }
    if (format.getBlendIndexCount() != 0) {
        for (i = 0; i < count; i++) {
            for (j = 0; j < format.getBlendIndexCount(); j++) {
                array->setBlendMatrixIndex(j, i, helper->getBlendMatrixIndex(j, i));
            }
        }
    }
    if (format.hasTangents()) {
        for (i = 0; i < count; i++) {
            array->setTangent(i, *helper->getTangent(i));
        }
    }
    if (format.hasBinormals()) {
        for (i = 0; i < count; i++) {
            array->setBinormal(i, *helper->getBinormal(i));
        }
    }
    unsigned char spriteCoordCount = format.getPointSpriteCoordCount();
    if (spriteCoordCount) {
        if (spriteCoordCount == 1) {
            for (i = 0; i < count; i++) {
                array->setPointSpriteSize(i, helper->getPointSpriteSize(i));
            }
        } else if (spriteCoordCount == 2) {
            for (i = 0; i < count; i++) {
                igVec2f size;
                helper->getPointSpriteSize(i, size);
                array->setPointSpriteSize(i, size);
            }
        }
    }
    if (format.getTextureCoordCount() != 0) {
        for (i = 0; i < count; i++) {
            for (unsigned int j = 0; j < format.getTextureCoordCount(); j++) {
                array->setTextureCoord(j, i, *helper->getTextureCoord(j, i));
            }
        }
    }
    _internalBuffer = array;
    return true;
}

void igVertexStream::reset()
{
    _isConfigured = false;
    _vertexDataList = 0;
}
}
}
