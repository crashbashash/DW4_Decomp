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
