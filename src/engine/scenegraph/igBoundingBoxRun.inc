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

igMetaObject *g_igJoint_metaObject;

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
                    if (node->isOfType(g_igJoint_metaObject)) {
                        /* the parent test is made and its answer discarded: a sequenced child never caches */
                        if (parentNode != 0 && parentNode->isOfType(g_igJoint_metaObject)) {
                        }
                        sequenced = false;
                    }
                    ok = ok && sequenced;
                } else if (node->isOfType(g_igJoint_metaObject)) {
                    ok = false;
                } else {
                    igTransform_ExtendBound(box, transform, 0);
                }
            } else if (node->isOfType(g_igJoint_metaObject)) {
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
}
}

