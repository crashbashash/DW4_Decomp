namespace Gap {
namespace Gfx {

/* The classes of list each component of a vertex may be kept in, each list ended by a null. */
static igMetaObject **getPositionListMetas(void) {
    static igMetaObject *listMetaObjects[6] = { igVec3fList::getClassMeta(), igCharList::getClassMeta(), igUnsignedCharList::getClassMeta(), igShortList::getClassMeta(), igUnsignedShortList::getClassMeta() };
    return listMetaObjects;
}

static igMetaObject **getColorListMetas(void) {
    static igMetaObject *listMetaObjects[3] = { igUnsignedIntList::getClassMeta(), igVec4ucList::getClassMeta() };
    return listMetaObjects;
}

static igMetaObject **getNormalListMetas(void) {
    static igMetaObject *listMetaObjects[6] = { igVec3fList::getClassMeta(), igCharList::getClassMeta(), igUnsignedCharList::getClassMeta(), igShortList::getClassMeta(), igUnsignedShortList::getClassMeta() };
    return listMetaObjects;
}

static igMetaObject **getTexCoordListMetas(void) {
    static igMetaObject *listMetaObjects[6] = { igVec2fList::getClassMeta(), igCharList::getClassMeta(), igUnsignedCharList::getClassMeta(), igShortList::getClassMeta(), igUnsignedShortList::getClassMeta() };
    return listMetaObjects;
}

static igMetaObject **getWeightListMetas(void) {
    static igMetaObject *listMetaObjects[9] = { igFloatList::getClassMeta(), igVec2fList::getClassMeta(), igVec3fList::getClassMeta(), g_igVec4fList_metaObject, igCharList::getClassMeta(), igUnsignedCharList::getClassMeta(), igShortList::getClassMeta(), igUnsignedShortList::getClassMeta() };
    return listMetaObjects;
}

static igMetaObject **getIndexListMetas(void) {
    static igMetaObject *listMetaObjects[4] = { igUnsignedCharList::getClassMeta(), g_igVec3ucList_metaObject, igVec4ucList::getClassMeta() };
    return listMetaObjects;
}

static igMetaObject **getBinormalListMetas(void) {
    static igMetaObject *listMetaObjects[2] = { igVec3fList::getClassMeta() };
    return listMetaObjects;
}

static igMetaObject **getTangentListMetas(void) {
    static igMetaObject *listMetaObjects[2] = { igVec3fList::getClassMeta() };
    return listMetaObjects;
}

static igMetaObject **getSizeListMetas(void) {
    static igMetaObject *listMetaObjects[7] = { igFloatList::getClassMeta(), igVec2fList::getClassMeta(), igCharList::getClassMeta(), igUnsignedCharList::getClassMeta(), igShortList::getClassMeta(), igUnsignedShortList::getClassMeta() };
    return listMetaObjects;
}

}
}

igMetaObject *g_customListMetaObjects[2];

namespace Gap {
namespace Gfx {

static igMetaObject **getCustomListMetas(void) {
    return g_customListMetaObjects;
}

bool igVertexArray2::isVertexDataSupported(const igVertexData *vertexData) const
{
    igMetaObject **metas = 0;
    igMetaObject *meta;
    switch (vertexData->_componentType) {
    case igVertexData::IG_VERTEX_COMPONENT_POSITION: metas = getPositionListMetas(); break;
    case igVertexData::IG_VERTEX_COMPONENT_COLOR: metas = getColorListMetas(); break;
    case igVertexData::IG_VERTEX_COMPONENT_NORMAL: metas = getNormalListMetas(); break;
    case igVertexData::IG_VERTEX_COMPONENT_TEXCOORD: metas = getTexCoordListMetas(); break;
    case igVertexData::IG_VERTEX_COMPONENT_WEIGHT: metas = getWeightListMetas(); break;
    case igVertexData::IG_VERTEX_COMPONENT_INDEX: metas = getIndexListMetas(); break;
    case igVertexData::IG_VERTEX_COMPONENT_BINORMAL: metas = getBinormalListMetas(); break;
    case igVertexData::IG_VERTEX_COMPONENT_TANGENT: metas = getTangentListMetas(); break;
    case igVertexData::IG_VERTEX_COMPONENT_SIZE: metas = getSizeListMetas(); break;
    case igVertexData::IG_VERTEX_COMPONENT_CUSTOM: metas = getCustomListMetas(); break;
    }
    while ((meta = *metas) != 0) {
        if (meta == vertexData->_data->getMeta()) {
            return true;
        }
        metas++;
    }
    return false;
}
}
}
