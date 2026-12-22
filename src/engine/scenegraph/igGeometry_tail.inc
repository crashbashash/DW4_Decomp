namespace Gap {
namespace Sg {

/* Tests the node's bound with the probe's volume and rays and a geometry's polygons with the rays, as the mode asks,
 * and calls the hit function for each hit. A bound that is missed ends the test of the node with IG_TRAVERSAL_PRUNE. */
int igIntersectTraversal::intersect(igNode *node)
{
    igHit volumeHit;
    igHit boundHit;
    float inverse[16];
    igHit polygonHit;
    igVolume *bound = node->_bound;
    if (bound == 0) {
        return 0;
    }
    if (_matStack->_count > 1) {
        igVolume *own = bound;
        igMetaObject *meta = bound->getMeta();
        igVolumeList *volumes = _volumes;
        bound = volumes->getArray()[meta->_id];
        bound->copy(own, 1);
        bound->transform(getTopMatrix());
    }
    if (_mode & VOLUME_VOLUME) {
        if (_probe->_volume->intersect(bound)) {
            volumeHit._type = VOLUME_VOLUME;
            volumeHit._path = _nodeStack;
            const igMatrix44f *matrix = &getTopMatrix();
            volumeHit._ray = 0;
            volumeHit._modelMat = matrix;
            volumeHit._probe = _probe;
            const int result = _hitProc(this, node, &volumeHit);
            if (result != 0) {
                return result;
            }
        } else {
            return 1;
        }
    }
    if (_mode & RAYS_VOLUME) {
        if (node->isOfType(igGeometry::getClassMeta()) || node->isOfType(g_igCompiledGraph_metaObject)) {
            bool hit;
            unsigned int i;
            igRayList *rays;
            unsigned int count;
            rays = _probe->_rays;
            hit = false;
            count = rays->_count;
            for (i = 0; i < count; i++) {
                igRay *ray = rays->get(i);
                if (bound->intersect(ray)) {
                    boundHit._type = RAYS_VOLUME;
                    boundHit._path = _nodeStack;
                    const igMatrix44f *matrix = &getTopMatrix();
                    boundHit._ray = ray;
                    boundHit._modelMat = matrix;
                    boundHit._probe = _probe;
                    hit = true;
                    const int result = _hitProc(this, node, &boundHit);
                    if (result != 0) {
                        return result;
                    }
                }
            }
            if (!hit) {
                return 1;
            }
        }
    }
    if (_mode & RAYS_POLYGON) {
        if (node->isOfType(igGeometry::getClassMeta())) {
            const igMatrix44f *matrix;
            unsigned int attrCount;
            unsigned int rayCount;
            int whichFaces;
            igAttrList *attrs;
            igRayList *rays;
            unsigned int r;
            igMatrixStack *stack = _matStack;
            const int depth = stack->_count;
            matrix = &stack->get(depth - 1);
            if (depth > 1) {
                igMatrix44f_Invert(inverse, matrix->m);
            }
            attrs = ((igGeometry *)node)->_attributes;
            attrCount = attrs->_count;
            rays = _probe->_rays;
            rayCount = rays->_count;
            for (r = 0; r < rayCount; r++) {
                igRay *ray = rays->get(r);
                whichFaces = _probe->_intersectFaceType->get(r);
                unsigned int a;
                if (_matStack->_count > 1) {
                    _ray->copy(ray, 1);
                    _ray->transform((const igMatrix44f &)inverse);
                    ray = _ray;
                }
                for (a = 0; a < attrCount; a++) {
                    igAttr *attr = attrs->get(a);
                    if (attr->isOfType(igGeometryAttr::getClassMeta()) || attr->isOfType(igGeometryAttr2::getClassMeta())) {
                        polygonHit._primIndex = -1;
                        polygonHit._polyIndex = -1;
                        while (intersectRay(attr, ray, polygonHit._geomPos, polygonHit._normal, polygonHit._primIndex, polygonHit._polyIndex, whichFaces, true)) {
                            igRay *own = rays->get(r);
                            polygonHit._type = RAYS_POLYGON;
                            polygonHit._path = _nodeStack;
                            polygonHit._attrIndex = a;
                            polygonHit._modelMat = matrix;
                            polygonHit._ray = own;
                            polygonHit._probe = _probe;
                            Vec3f_TransformProjective((float *)&polygonHit._pos, (const float *)&polygonHit._geomPos, matrix->m);
                            {
                                float dx = own->_pos[0] - polygonHit._pos[0];
                                float dy = own->_pos[1] - polygonHit._pos[1];
                                float dz = own->_pos[2] - polygonHit._pos[2];
                                polygonHit._len = sqrtf(dx * dx + dy * dy + dz * dz);
                            }
                            const int result = _hitProc(this, node, &polygonHit);
                            if (result != 0) {
                                return result;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
}
}

igSmartPointer<Gap::Gfx::igIndexArray> igGeometryAttr2_GetIndexArray(igGeometryAttr2 *attr) {
    return attr->_indexArray;
}

int igIntersectTraversal_TraverseNode(Gap::Sg::igTraversal *traversal, Gap::Core::igObject *object) {
    return 0;
}

int igIntersectTraversal_TraverseGroup(Gap::Sg::igIntersectTraversal *traversal, Gap::Sg::igGroup *group) {
    int result;
    if (group->getChildCount() == 0) {
        return 0;
    }
    traversal->_nodeStack->append(group);
    result = traversal->intersect(group);
    if (result == 0) {
        result = igTraversal_TraverseChildren((igTraversal *)traversal, (igNode *)group);
    }
    Gap::Sg::igNodeList *stack = traversal->_nodeStack;
    stack->remove(stack->_count - 1);
    if (result == 2) {
        return 2;
    }
    return 0;
}

int igIntersectTraversal_TraverseTransform(Gap::Sg::igIntersectTraversal *traversal, Gap::Sg::igTransform *transform) {
    int result;
    if (traversal->_nodeSelectProcEnabled) {
        const int selection = traversal->_nodeSelectProc((igTraversal *)traversal, (igNode *)transform);
        if (selection == 1) {
            return 0;
        }
        if (selection == 2) {
            igMetaObject *meta = Gap::Sg::igNode::getClassMeta();
            if (transform->getMeta() != meta) {
                return passStop(igTraversal_TraverseChildren((igTraversal *)traversal, (igNode *)transform));
            }
        }
    }
    transform->update(traversal->getTime());
    traversal->_nodeStack->append(transform);
    result = traversal->intersect(transform);
    if (result == 0) {
        traversal->_matStack->pushPreMultiply(transform->_m);
        result = igTraversal_TraverseChildren((igTraversal *)traversal, (igNode *)transform);
        Gap::Utils::igMatrixStack *matrices = traversal->_matStack;
        float popped[16];
        matrices->_count--;
        igMatrix44f_Copy(popped, ((igMatrix44f *)matrices->_data)[matrices->_count].m);
    }
    Gap::Sg::igNodeList *stack = traversal->_nodeStack;
    stack->remove(stack->_count - 1);
    return passStop(result);
}

/* Selects the geometry, gives it a bounding box from its attributes when it has none, and tests it with itself on
 * the node stack. */
int igIntersectTraversal_TraverseGeometry(Gap::Sg::igIntersectTraversal *self, Gap::Sg::igGeometry *geometry) {
    if (self->_nodeSelectProcEnabled) {
        int selection = self->_nodeSelectProc((::igTraversal *)self, (::igNode *)geometry);
        if (selection == 1) {
            return 0;
        }
        if (selection == 2) {
            if (geometry->getMeta() != Gap::Sg::igNode::getClassMeta()) {
                return passStop(igTraversal_TraverseChildren((::igTraversal *)self, (::igNode *)geometry));
            }
        }
    }
    Gap::Math::igVolume *bound = geometry->_bound;
    if (bound == 0) {
        bool found = false;
        unsigned int count = geometry->_attributes->getCount();
        igVec3f min;
        igVec3f max;
        igVec3f boundMin;
        igVec3f boundMax;
        boundMin[0] = boundMin[1] = boundMin[2] = 1e20f;
        boundMax[0] = boundMax[1] = boundMax[2] = -1e20f;
        for (unsigned int i = 0; i < count; i++) {
            Gap::Attrs::igAttr *attr = geometry->_attributes->get(i);
            if (attr->isOfType(Gap::Attrs::igGeometryAttr::getClassMeta())) {
                const igVertexFormat &format = ((Gap::Attrs::igGeometryAttr *)attr)->_vertexArray->getVertexFormat();
                if (format.getBlendIndexCount() != 0 || format.getBlendWeightCount() != 0) {
                    continue;
                }
                found = true;
                igGeometryAttr_GetBound((Gap::Attrs::igGeometryAttr *)attr, &min, &max);
                if (min[0] < boundMin[0]) {
                    boundMin[0] = min[0];
                }
                if (max[0] > boundMax[0]) {
                    boundMax[0] = max[0];
                }
                if (min[1] < boundMin[1]) {
                    boundMin[1] = min[1];
                }
                if (max[1] > boundMax[1]) {
                    boundMax[1] = max[1];
                }
                if (min[2] < boundMin[2]) {
                    boundMin[2] = min[2];
                }
                if (max[2] > boundMax[2]) {
                    boundMax[2] = max[2];
                }
            } else if (attr->isOfType(igGeometryAttr2::getClassMeta())) {
                Gap::Gfx::igVertexData *weights = igGeometryAttr2_GetVertexArray((igGeometryAttr2 *)attr)->findVertexData(IG_VERTEX_COMPONENT_WEIGHT, 0);
                /* Retail skips an attribute with no weight stream, the reverse of the test above. */
                if (weights == 0) {
                    continue;
                }
                found = true;
                igGeometryAttr2_GetBound((igGeometryAttr2 *)attr, &min, &max);
                if (min[0] < boundMin[0]) {
                    boundMin[0] = min[0];
                }
                if (max[0] > boundMax[0]) {
                    boundMax[0] = max[0];
                }
                if (min[1] < boundMin[1]) {
                    boundMin[1] = min[1];
                }
                if (max[1] > boundMax[1]) {
                    boundMax[1] = max[1];
                }
                if (min[2] < boundMin[2]) {
                    boundMin[2] = min[2];
                }
                if (max[2] > boundMax[2]) {
                    boundMax[2] = max[2];
                }
            }
        }
        if (found) {
            igSmartPointer<Gap::Math::igAABox> box(Gap::Math::igAABox::_instantiateFromPool(self->getMemoryPool()));
            box->_min = boundMin;
            box->_max = boundMax;
            geometry->_bound = (Gap::Math::igVolume *)box.p;
            bound = (Gap::Math::igVolume *)box.p;
        }
    }
    int result = 0;
    if (bound != 0) {
        self->_nodeStack->append(geometry);
        result = self->intersect(geometry);
        Gap::Sg::igNodeList *stack = self->_nodeStack;
        stack->remove(stack->getCount() - 1);
    }
    return passStop(result);
}

namespace Gap {
namespace Sg {

/* Moves the joint to a time, gives its blending matrix the matrix it then stands at, and does the same for the joints
 * below it; any other child is traversed with that matrix pushed. */
void igJoint::traverseJoint(igCommonTraversal *traversal, const igMatrix44f &combinedTransform, long long time)
{
    update(time);
    igMatrix44f world;
    igMatrix44f_Multiply(world.m, _m.m, combinedTransform.m);
    igMatrix44f_Multiply(_blendingMatrix->getMatrix()->m, _inverseOriginalTransform.m, world.m);
    const int count = getChildCount();
    for (int i = 0; i < count; i++) {
        igNode *child = getChild(i);
        if (g_igJoint_metaObject == child->getMeta()) {
            ((igJoint *)child)->traverseJoint(traversal, world, time);
        } else {
            igModelViewMatrixAttr *attr = traversal->_matrixPool->allocate();
            attr->setMatrix(world);
            igAttrStackManager *manager = traversal->_attrStack;
            manager->pushAttr(attr);
            traversal->dispatch(child);
            manager->popAttr(attr);
        }
    }
}
}
}
