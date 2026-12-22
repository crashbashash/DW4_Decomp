/* Bounds of the geometry's vertex positions, grown about their centre by g_unitScale. */
void igGeometryAttr_GetBound(Gap::Attrs::igGeometryAttr *geometry, igVec3f *min, igVec3f *max) {
    igVec3f *v;
    min->vec[0] = min->vec[1] = min->vec[2] = 1.00000002e+20f;
    max->vec[0] = max->vec[1] = max->vec[2] = -1.00000002e+20f;
    igComponentEditInfo lock;
    lock._componentType.setType(IG_GFX_POSITION);
    lock._startIndex = geometry->_offset;
    lock._numComponents = 0;
    geometry->_vertexArray->getEditableComponent(&lock, 0);
    for (unsigned int i = 0; i < lock._numComponents; i++) {
        v = (igVec3f *)((char *)lock._componentData + i * lock._stride);
        if (!(min->vec[0] <= v->vec[0])) min->vec[0] = v->vec[0];
        if (!(min->vec[1] <= v->vec[1])) min->vec[1] = v->vec[1];
        if (!(min->vec[2] <= v->vec[2])) min->vec[2] = v->vec[2];
        v = (igVec3f *)((char *)lock._componentData + i * lock._stride);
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

static inline void makeEmpty(Gap::Math::igAABox *box) {
    box->_min[0] = box->_min[1] = box->_min[2] = 3.402823466e+38f;
    box->_max[0] = box->_max[1] = box->_max[2] = -3.402823466e+38f;
}

/* Extends the bound by itself moved to every keyframe of the sequence; false when the source is no sequence. */
bool igTransformSequence_ExtendBound(Gap::Math::igAABox *bound, Gap::Sg::igTransformSource *source) {
    if (source->isOfType(Gap::Sg::igTransformSequence::getClassMeta())) {
        igSmartPointer<Gap::Math::igAABox> original(Gap::Math::igAABox::_instantiateFromPool(bound->getMemoryPool()));
        original->extendBy(bound);
        igSmartPointer<Gap::Math::igAABox> swept(Gap::Math::igAABox::_instantiateFromPool(bound->getMemoryPool()));
        makeEmpty(swept);
        unsigned int count;
        unsigned int i;
        count = ((Gap::Sg::igTransformSequence *)source)->getKeyFrameCount();
        float matrix[16];
        for (i = 0; i < count; i++) {
            igMatrix44f_SetIdentity(matrix);
            ((Gap::Sg::igTransformSequence *)source)->getMatrix(i, (igMatrix44f *)matrix);
            bound->transform((const igMatrix44f &)matrix);
            swept->extendBy(bound);
            makeEmpty(bound);
            bound->extendBy(original);
        }
        makeEmpty(bound);
        bound->extendBy(swept);
        return true;
    }
    return false;
}

/* A dynamic node never keeps its computed bound; otherwise the caller's request stands. */
static inline bool boundCacheable(const Gap::Sg::igNode *node, const bool &requested) {
    if ((node->_flags & Gap::Sg::igNode::IS_DYNAMIC) == Gap::Sg::igNode::IS_DYNAMIC) return false;
    return requested;
}

igMetaObject *Gap::Sg::igJoint::_Meta;

namespace Gap {
namespace Sg {

/* Extends the bound by the node and what is below it, and the skinned one by the geometry whose vertices blend; the
 * nodes whose bound holds at any time keep it when asked to. False when the bound can change. */
bool igBoundingBoxesMaker::extendByBoundsOfSubtree(igAABox *parentBox, igAABox *skinnedBox, igNode *node, igNode *parentNode, bool useWholeAnimation, bool updateBoundingBoxes, long long time)
{
    igVolume *cached = node->_bound;
    if (cached != 0) {
        if (node->isOfType(igPlanarShadowShader::getClassMeta())) return false;
        parentBox->extendBy(cached);
        return true;
    }
    igSmartPointer<igAABox> box(igAABox::_instantiateFromPool(node->getMemoryPool()));
    makeEmpty(box);
    igSmartPointer<igAABox> nodeSkinnedBox(igAABox::_instantiateFromPool(node->getMemoryPool()));
    makeEmpty(nodeSkinnedBox);
    bool ok = boundCacheable(node, updateBoundingBoxes);
    if (node->isOfType(igGroup::getClassMeta())) {
        igGroup *group = (igGroup *)node;
        unsigned int count = group->getChildCount();
        for (unsigned int i = 0; i < count; i++) {
            ok = extendByBoundsOfSubtree(box, skinnedBox, group->getChild(i), node, useWholeAnimation, updateBoundingBoxes, time) && ok;
        }
    }
    if (node->isOfType(igGeometry::getClassMeta())) {
        if (!igGeometry_ExtendBound(box, (igGeometry *)node)) {
            ok = false;
            igGeometry_ExtendBound(nodeSkinnedBox, (igGeometry *)node);
        }
    } else if (node->isOfType(igTransform::getClassMeta())) {
        igTransform *transform = (igTransform *)node;
        igTransformSource *input = transform->_transformInput;
        if (transform->_target == 0) {
            if (useWholeAnimation) {
                if (input != 0) {
                    bool sequenced = igTransformSequence_ExtendBound(box, input);
                    if (node->isOfType(Gap::Sg::igJoint::getClassMeta())) {
                        /* the parent test is made and its answer discarded: a sequenced child never caches */
                        if (parentNode != 0 && parentNode->isOfType(Gap::Sg::igJoint::getClassMeta())) {
                        }
                        sequenced = false;
                    }
                    ok = ok && sequenced;
                } else if (node->isOfType(Gap::Sg::igJoint::getClassMeta())) {
                    ok = false;
                } else {
                    igTransform_ExtendBound(box, transform, 0);
                }
            } else if (node->isOfType(Gap::Sg::igJoint::getClassMeta())) {
                ok = false;
            } else {
                igTransform_ExtendBound(box, transform, time);
            }
        }
    } else if (node->isOfType(igPlanarShadowShader::getClassMeta())) {
        igAABox *shadowBox = box;
        if (shadowBox->_min[0] <= shadowBox->_max[0] && ok) {
            node->_bound = shadowBox;
        }
        ok = false;
    } else if (node->isOfType(igActor::getClassMeta())) {
        igActor *actor = (igActor *)node;
        extendByBoundsOfSubtree(box, skinnedBox, actor->_appearance->_skin->_skinnedGraph, node, useWholeAnimation, false, time);
        if (box->_min[0] <= box->_max[0]) {
            const igMatrix44f *transform = (const igMatrix44f *)((char *)actor + igActor::k_transform->_offset);
            float w = transform->m[15];
            bool unitW = w >= 0.9999995f && w <= 1.0000005f;
            if (unitW) {
                box->transform(*transform);
            } else if (!(w <= 0.0f) && w < 1.0f) {
                ok = false;
            }
        } else {
            ok = false;
        }
    }
    skinnedBox->extendBy(nodeSkinnedBox);
    parentBox->extendBy(box);
    if (ok && box->_min[0] <= box->_max[0]) {
        node->_bound = box;
    }
    return ok;
}

igAABox *igBoundingBoxesMaker::getBoundingBox(igNode *node)
{
    igAABox *box = igAABox::_instantiateFromPool(node->getMemoryPool());
    getBoundingBox(node, box);
    return box;
}

void igBoundingBoxesMaker::getBoundingBox(igNode *node, igAABox *result)
{
    _setBoundingBoxes = false;
    makeEmpty(result);
    makeEmpty(_skinnedBox);
    extendByBoundsOfSubtree(result, _skinnedBox, node, 0, _useWholeAnimation, _setBoundingBoxes, _time);
}

long long igCommonTraversal::getTimeAsLong()
{
    if (_timeStack->isEmpty()) {
        if (!_timeBuffered) {
            if (_userTimeState) {
                _timeLongBuf = _timeLong;
            } else {
                _timeLongBuf = g_globalTimer->getTimeAsLong();
            }
            _timeBuffered = true;
        }
        return _timeLongBuf;
    }
    return _timeStack->getTop();
}
}
}
