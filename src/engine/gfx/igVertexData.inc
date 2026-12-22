namespace Gap {
namespace Gfx {

/* The classes of list each component of a vertex may be kept in, each list ended by a null. */
static igMetaObject **getPositionListMetas(void) {
    static igMetaObject *listMetaObjects[6] = { Gap::Math::igVec3fList::getClassMeta(), Gap::Core::igCharList::getClassMeta(), Gap::Core::igUnsignedCharList::getClassMeta(), Gap::Core::igShortList::getClassMeta(), Gap::Core::igUnsignedShortList::getClassMeta() };
    return listMetaObjects;
}

static igMetaObject **getColorListMetas(void) {
    static igMetaObject *listMetaObjects[3] = { Gap::Core::igUnsignedIntList::getClassMeta(), Gap::Math::igVec4ucList::getClassMeta() };
    return listMetaObjects;
}

static igMetaObject **getNormalListMetas(void) {
    static igMetaObject *listMetaObjects[6] = { Gap::Math::igVec3fList::getClassMeta(), Gap::Core::igCharList::getClassMeta(), Gap::Core::igUnsignedCharList::getClassMeta(), Gap::Core::igShortList::getClassMeta(), Gap::Core::igUnsignedShortList::getClassMeta() };
    return listMetaObjects;
}

static igMetaObject **getTexCoordListMetas(void) {
    static igMetaObject *listMetaObjects[6] = { Gap::Math::igVec2fList::getClassMeta(), Gap::Core::igCharList::getClassMeta(), Gap::Core::igUnsignedCharList::getClassMeta(), Gap::Core::igShortList::getClassMeta(), Gap::Core::igUnsignedShortList::getClassMeta() };
    return listMetaObjects;
}

static igMetaObject **getWeightListMetas(void) {
    static igMetaObject *listMetaObjects[9] = { Gap::Core::igFloatList::getClassMeta(), Gap::Math::igVec2fList::getClassMeta(), Gap::Math::igVec3fList::getClassMeta(), g_igVec4fList_metaObject, Gap::Core::igCharList::getClassMeta(), Gap::Core::igUnsignedCharList::getClassMeta(), Gap::Core::igShortList::getClassMeta(), Gap::Core::igUnsignedShortList::getClassMeta() };
    return listMetaObjects;
}

static igMetaObject **getIndexListMetas(void) {
    static igMetaObject *listMetaObjects[4] = { Gap::Core::igUnsignedCharList::getClassMeta(), g_igVec3ucList_metaObject, Gap::Math::igVec4ucList::getClassMeta() };
    return listMetaObjects;
}

static igMetaObject **getBinormalListMetas(void) {
    static igMetaObject *listMetaObjects[2] = { Gap::Math::igVec3fList::getClassMeta() };
    return listMetaObjects;
}

static igMetaObject **getTangentListMetas(void) {
    static igMetaObject *listMetaObjects[2] = { Gap::Math::igVec3fList::getClassMeta() };
    return listMetaObjects;
}

static igMetaObject **getSizeListMetas(void) {
    static igMetaObject *listMetaObjects[7] = { Gap::Core::igFloatList::getClassMeta(), Gap::Math::igVec2fList::getClassMeta(), Gap::Core::igCharList::getClassMeta(), Gap::Core::igUnsignedCharList::getClassMeta(), Gap::Core::igShortList::getClassMeta(), Gap::Core::igUnsignedShortList::getClassMeta() };
    return listMetaObjects;
}

static igMetaObject **getCustomListMetas(void) {
    return g_customListMetaObjects;
}

bool igVertexArray2::isVertexDataSupported(const Gap::Gfx::igVertexData *vertexData) const
{
    igMetaObject **metas = 0;
    igMetaObject *meta;
    switch (vertexData->_componentType) {
    case IG_VERTEX_COMPONENT_POSITION: metas = getPositionListMetas(); break;
    case IG_VERTEX_COMPONENT_COLOR: metas = getColorListMetas(); break;
    case IG_VERTEX_COMPONENT_NORMAL: metas = getNormalListMetas(); break;
    case IG_VERTEX_COMPONENT_TEXCOORD: metas = getTexCoordListMetas(); break;
    case IG_VERTEX_COMPONENT_WEIGHT: metas = getWeightListMetas(); break;
    case IG_VERTEX_COMPONENT_INDEX: metas = getIndexListMetas(); break;
    case IG_VERTEX_COMPONENT_BINORMAL: metas = getBinormalListMetas(); break;
    case IG_VERTEX_COMPONENT_TANGENT: metas = getTangentListMetas(); break;
    case IG_VERTEX_COMPONENT_SIZE: metas = getSizeListMetas(); break;
    case IG_VERTEX_COMPONENT_CUSTOM: metas = getCustomListMetas(); break;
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
