namespace Gap {
namespace Sg {

/* The `_geoSet` field is added to the metaobject at run time (userRegister), so its place in an igGeometry is the
 * handle's offset. */
igMetaField *igGeometry::k_geoSet;

static inline igGeometrySetAttr *geometrySetOf(igGeometry *geometry)
{
    return (igGeometrySetAttr *)((igObjectRefMetaField *)igGeometry::k_geoSet)->get(geometry);
}

/* The set draws through the render list the node's flags ask for. */
static inline void setRenderListState(igGeometrySetAttr *geoSet, int flags)
{
    if (flags & igNode::USE_RENDER_LIST_DELETE_ORIGINAL) {
        geoSet->_renderListState = igGeometrySetAttr::USE_RENDER_LIST_DELETE_ORIGINAL;
    } else if (flags & igNode::USE_RENDER_LIST) {
        geoSet->_renderListState = igGeometrySetAttr::USE_RENDER_LIST;
    } else {
        geoSet->_renderListState = igGeometrySetAttr::IMMEDIATE;
    }
}

void igGeometry::userRegister() {
    if (k_geoSet == 0) {
        igSmartPointer<igObjectRefMetaField> field = igObjectRefMetaField::_instantiateRefFromPool(igGetMemoryPool(kIGMemoryPoolHandleSystem));
        k_geoSet = field;
        field->setFieldName("_geoSet");
        field->_construct = 1;
        field->_persistent = 0;
        field.p->_metaObject = igGeometrySetAttr::getClassTypeSafe();
        _Meta->appendRunTimeFieldAndValidate(field);
    }
}

void igGeometry::postFileRead()
{
    igAttrSet::postFileRead();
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

/* Sets the flags given (b true) or clears them, and passes the ones for render lists on to the geometry set. */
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

/* Triangle count of the geometry attributes: triangle lists add one per primitive, triangle
 * strips add the vertex count less two per strip. */
unsigned int igGeometry::getTotalTriangles() const
{
    unsigned int triangles = 0;
    unsigned int count = _attributes->getCount();
    for (unsigned int i = 0; i < count; i++) {
        igGeometryAttr *geometry = (igGeometryAttr *)_attributes->get(i);
        if (geometry->_primType == IG_GFX_DRAW_TRIANGLES) {
            triangles += geometry->_numPrims;
        } else if (geometry->_primType == IG_GFX_DRAW_TRIANGLE_STRIP) {
            triangles += geometry->_vertexArray->_numVerts - geometry->_numPrims * 2;
        }
    }
    return triangles;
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

/* Sets a usage flag of every attribute's vertices. A bug of the original: meant to clear the flag when {setUsageFlag} is
 * false, it clears all the others. */
void igGeometry::updateUsageFlags(unsigned int flag, bool setUsageFlag)
{
    unsigned int count;
    unsigned int i = 0;
    count = _attributes->getCount();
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
