/* Bounds of the geometry's vertex positions, grown about their centre by g_unitScale. */
void igGeometryAttr_GetBound(Gap::Attrs::igGeometryAttr *geometry, igVec3f *min, igVec3f *max) {
    igVertexArrayLock lock;
    igVec3f *v;
    min->vec[0] = min->vec[1] = min->vec[2] = 1.00000002e+20f;
    max->vec[0] = max->vec[1] = max->vec[2] = -1.00000002e+20f;
    igVertexArrayLock_Init(&lock);
    lock.component = IG_GFX_POSITION;
    lock.firstVertex = 0;
    lock.componentIndex = geometry->_offset;
    lock.count = 0;
    geometry->_vertexArray->getEditableComponent(&lock, 0);
    for (unsigned int i = 0; i < lock.count; i++) {
        v = (igVec3f *)(lock.getData() + i * lock.getStride());
        if (!(min->vec[0] <= v->vec[0])) min->vec[0] = v->vec[0];
        if (!(min->vec[1] <= v->vec[1])) min->vec[1] = v->vec[1];
        if (!(min->vec[2] <= v->vec[2])) min->vec[2] = v->vec[2];
        v = (igVec3f *)(lock.getData() + i * lock.getStride());
        if (max->vec[0] < v->vec[0]) max->vec[0] = v->vec[0];
        if (max->vec[1] < v->vec[1]) max->vec[1] = v->vec[1];
        if (max->vec[2] < v->vec[2]) max->vec[2] = v->vec[2];
    }
    igVec3f half = (*max - *min) * 0.5f;
    half.multiply(g_unitScale);
    igVec3f center = (*min + *max) * 0.5f;
    *min = center - half;
    *max = center + half;
    geometry->_vertexArray->commitComponentEdits(lock, 0);
}

void igGeometryAttr2_GetBound(igGeometryAttr2 *geometry, igVec3f *min, igVec3f *max) {
    igVec3f *v;
    min->vec[0] = min->vec[1] = min->vec[2] = 1.00000002e+20f;
    max->vec[0] = max->vec[1] = max->vec[2] = -1.00000002e+20f;
    Gap::Gfx::igVertexData *data = igGeometryAttr2_GetVertexArray(geometry)->findVertexData(IG_VERTEX_COMPONENT_POSITION, 0);
    if (data != 0) {
        unsigned int i;
        Gap::Math::igVec3fList *positions = dw4_cast_or_null<Gap::Math::igVec3fList>((Gap::Core::igObject *)data->_data);
        unsigned int first;
        for (i = geometry->_offset; first = geometry->_offset, i < first + geometry->getNumVerts(); i++) {
            v = &((igVec3f *)positions->_data)[i];
            if (!(min->vec[0] <= v->vec[0])) min->vec[0] = v->vec[0];
            if (!(min->vec[1] <= v->vec[1])) min->vec[1] = v->vec[1];
            if (!(min->vec[2] <= v->vec[2])) min->vec[2] = v->vec[2];
            v = &((igVec3f *)positions->_data)[i];
            if (max->vec[0] < v->vec[0]) max->vec[0] = v->vec[0];
            if (max->vec[1] < v->vec[1]) max->vec[1] = v->vec[1];
            if (max->vec[2] < v->vec[2]) max->vec[2] = v->vec[2];
        }
    }
}

igSmartPointer<Gap::Gfx::igVertexArray2> igGeometryAttr2_GetVertexArray(igGeometryAttr2 *attr) {
    return attr->_vertexArray;
}

/* Extends the bound by the geometry's vertices; false when they are blended, whose place the bound can not tell. */
bool igBoundingBoxesMaker_ComputeBound(Gap::Math::igVolume *bound, Gap::Attrs::igGeometryAttr *geometry) {
    igVec3f min;
    igVec3f max;
    igSmartPointer<Gap::Math::igAABox> box(Gap::Math::igAABox::_instantiateFromPool(bound->getMemoryPool()));
    igGeometryAttr_GetBound(geometry, &min, &max);
    box->_min = min;
    box->_max = max;
    bound->extendBy(box);
    return geometry->_vertexArray->getVertexFormat().getBlendWeightCount() <= 0;
}

bool igBoundingBoxesMaker_ComputeBound2(Gap::Math::igVolume *bound, igGeometryAttr2 *geometry) {
    igSmartPointer<Gap::Math::igAABox> box(Gap::Math::igAABox::_instantiateFromPool(bound->getMemoryPool()));
    igVec3f min;
    igVec3f max;
    igGeometryAttr2_GetBound(geometry, &min, &max);
    box->_min = min;
    box->_max = max;
    bound->extendBy(box);
    Gap::Gfx::igVertexData *weights = igGeometryAttr2_GetVertexArray(geometry)->findVertexData(IG_VERTEX_COMPONENT_WEIGHT, 0);
    return !weights;
}

/* Extends the bound by a geometry node; false when some of its attributes could not be counted in. */
bool igGeometry_ExtendBound(Gap::Math::igVolume *bound, Gap::Sg::igGeometry *geometry) {
    Gap::Attrs::igAttrList *attrs;
    int count;
    bool complete;
    int i;
    Gap::Attrs::igAttr *attr;
    complete = true;
    attrs = geometry->_attributes;
    count = attrs->_count;
    for (i = 0; i < count; i++) {
        attr = attrs->get(i);
        if (attr->isOfType(Gap::Attrs::igGeometryAttr::getClassMeta())) {
            if (!igBoundingBoxesMaker_ComputeBound(bound, (Gap::Attrs::igGeometryAttr *)attr)) {
                complete = false;
            }
        } else if (igGeometryAttr2::getClassMeta() == attr->getMeta()) {
            if (!igBoundingBoxesMaker_ComputeBound2(bound, (igGeometryAttr2 *)attr)) {
                complete = false;
            }
        } else {
            complete = false;
        }
    }
    return complete;
}

/* Moves the bound with the transform, as it is at the time. */
int igTransform_ExtendBound(Gap::Math::igAABox *bound, Gap::Sg::igTransform *transform, long long time) {
    if (transform->_target == 0) {
        transform->update(time);
        bound->transform(transform->_m);
    }
    return 1;
}

namespace Gap {
namespace Sg {

void igTransform::update(long long time)
{
    if (_transformInput != 0) {
        _transformInput->getMatrix(_m, time);
    }
}
}
}

