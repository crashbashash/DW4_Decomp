namespace Gap {
namespace Sg {

/* The `_geoSet` field is added to the metaobject at run time (userRegister), so its place in an igGeometry is the
 * handle's offset. */
igMetaField *igGeometry::k_geoSet;

static inline igGeometrySetAttr *geometrySetOf(igGeometry *geometry)
{
    return *(igGeometrySetAttr **)((char *)geometry + igGeometry::k_geoSet->_offset);
}

/* The set draws through the render list the flags ask for: 2 with USE_RENDER_LIST_DELETE_ORIGINAL, 1 with USE_RENDER_LIST. */
static inline void setRenderListState(igGeometrySetAttr *geoSet, int flags)
{
    if (flags & 8) {
        geoSet->_renderListState = 2;
    } else if (flags & 4) {
        geoSet->_renderListState = 1;
    } else {
        geoSet->_renderListState = 0;
    }
}

void igGeometry::userRegister() {
    if (k_geoSet == 0) {
        igSmartPointer<Gap::Core::igObjectRefMetaField> field((Gap::Core::igObjectRefMetaField *)Gap::Core::igObjectRefMetaField::_instantiateFromPool(Memory_GetAllocatorBySelector(kIGMemoryPoolHandleSystem)));
        k_geoSet = field;
        {
            igStringRef name("_geoSet");
            field->setFieldName((void **)&name.p);
        }
        field->_construct = 1;
        field->_persistent = 0;
        field.p->_metaObject = (int)Gap::Attrs::igGeometrySetAttr::getClassTypeSafe();
        igMetaObject_AddFieldAndFinalize(_Meta, (::igMetaField *)field.p);
    }
}

void igGeometry::userPostLoad()
{
    igAttrSet::userPostLoad();
    igGeometrySetAttr *geoSet = geometrySetOf(this);
    int current = _flags;
    setRenderListState(geoSet, current);
}

void igGeometry::setFlags(int flags)
{
    _flags = flags;
    igGeometrySetAttr *geoSet = geometrySetOf(this);
    setRenderListState(geoSet, flags);
}

void igGeometry::setFlags(int flags, const bool b)
{
    if (b) {
        _flags |= flags;
    } else {
        _flags &= ~flags;
    }
    igGeometrySetAttr *geoSet = geometrySetOf(this);
    int current = _flags;
    setRenderListState(geoSet, current);
}

void igGeometry::transform(const igMatrix44f &matrix)
{
    igAttrList *attrs = _attributes;
    unsigned int count = attrs->getCount();
    for (unsigned int i = 0; i < count; i++) {
        igAttr *attr = attrs->get(i);
        if (attr != 0 && attr->isOfType(igGeometryAttr::getClassMeta())) {
            igGeometryAttr *geometry = (igGeometryAttr *)attr;
            if (geometry->_vertexArray->getVertexFormat().getBlendWeightCount() == 0) {
                geometry->transform(matrix);
            }
        }
    }
}

/* Triangle count of the geometry attributes: triangle lists (_primType 3) add one per primitive, triangle
 * strips (4) add the vertex count less two per strip. */
unsigned int igGeometry::getTotalTriangles() const
{
    /* matching construct: the order of the declarations sets the registers (attrs last) */
    unsigned int triangles;
    unsigned int count;
    unsigned int i;
    igGeometryAttr *geometry;
    igAttrList *attrs;

    attrs = _attributes;
    triangles = 0;
    count = attrs->getCount();
    i = 0;
    /* matching construct: retail enters the loop through a zero-trip guard placed after the return (as
     * igGroup::userPostLoad); a for loop has none and is 24 bytes shorter */
    goto guard;
    next:
    geometry = (igGeometryAttr *)attrs->get(i);
    if (geometry->_primType == 3) {
        triangles += geometry->_numPrims;
    } else if (geometry->_primType == 4) {
        triangles += geometry->_vertexArray->_numVerts - geometry->_numPrims * 2;
    }
    i++;
    test:
    if (i < count) goto next;
    done:
    return triangles;
    guard:
    if (i < count) goto test;
    goto done;
}

void igGeometry::reset()
{
    unsigned int count = _attributes->getCount();
    for (unsigned int i = 0; i < count; i++) {
        _attributes->get(i)->reset();
    }
    igGeometrySetAttr *geoSet = geometrySetOf(this);
    if (geoSet != 0) {
        geoSet->reset();
    }
}

/* Sets or clears usage flags of every attribute's vertices. */
void igGeometry::updateUsageFlags(unsigned int flag, bool setUsageFlag)
{
    unsigned int count;
    unsigned int i;
    i = 0;
    count = _attributes->_count;
    for (; i < count; i++) {
        igGeometryAttr *attr = (igGeometryAttr *)_attributes->get(i);
        if (attr != 0) {
            igVertexArray *vertices = attr->_vertexArray;
            if (vertices != 0) {
                const unsigned int flags = vertices->getUsageFlags();
                vertices->setUsageFlags(setUsageFlag ? flags | flag : flags & ~(flags & ~flag));
            }
        }
    }
}
}
}
